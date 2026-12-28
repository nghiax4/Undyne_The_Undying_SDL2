#include "GameManager.h"
#include "Attack_Manager_Base_Class.h"
#include "BattleBox.h"
#include "BattleText.h"
#include "CreateAttackFromAttackId.h"
#include "GameplayTypes.h"
#include "HealthPointText.h"
#include "MatchEnded.h"
#include "MultiplayerSession.h"
#include "PartnerHeart.h"
#include "PartnerShield.h"
#include "Player_EnemyTurn_Green.h"
#include "Shield.h"
#include "Turn.h"
#include "Utils.h"
#include "core/Engine.h"
#include "core/Input.h"
#include "core/Scene.h"
#include <cmath>
#include <cstdio>
#include <string>

GameManager::GameManager() {
    m_obj_name = "GameManager";
}

void GameManager::update() {
    if (is_playing_online()) {
        // Checked before reading the messages: if the connection has closed, every message has
        // arrived by now, so a "partner left" can't be missed
        bool connection_closed = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network.is_closed();

        read_partner_messages();

        // Either way the match is over. main.cpp removes the battle at the start of the next frame
        if (m_partner_left) {
            Scene::get().spawn(std::make_unique<MatchEnded>("Your partner left"));
            return;
        }
        if (connection_closed) {
            Scene::get().spawn(std::make_unique<MatchEnded>("Connection lost"));
            return;
        }

        send_hp_to_partner();

        // This heart exists only during red attacks
        if (Scene::get().object_exists("Player_EnemyTurn")) {
            send_heart_to_partner();
        }

        // The shield exists only during green attacks
        if (Scene::get().object_exists("Shield")) {
            send_shield_to_partner();
        }
    }

    if (m_current_turn == Turn::EnemyTurn) {
        Attack_Manager_Base_Class *attack_manager = find_attack_manager();
        if (attack_manager->m_time_elapsed_since_creation <= attack_manager->m_milliseconds_length)
            return;

        m_current_turn = Turn::PlayerTurn;
        attack_manager->ready_to_be_removed();

        Transform *battle_box_transform = (Scene::get().find_object_by_name("BattleBox"))->get_component<Transform>();

        battle_box_transform->m_x_center = Engine::SCREEN_WIDTH / 2;
        battle_box_transform->m_y_center = Engine::SCREEN_HEIGHT * 0.67;
        battle_box_transform->m_width = Engine::SCREEN_WIDTH * 0.9;
        battle_box_transform->m_height = Engine::SCREEN_HEIGHT * 0.3;

        m_current_attack_idx += 1;

        if (!Scene::get().object_exists("BattleText")) {
            Scene::get().spawn(std::make_unique<BattleText>());
        }
    }

    if (Input::get().is_key_pressed(SDL_SCANCODE_RETURN) && !m_i_am_ready) {
        m_i_am_ready = true;

        if (is_playing_online()) {
            send_ready_to_partner();
            static_cast<BattleText *>(Scene::get().find_object_by_name("BattleText"))->show_new_text("* Waiting for partner...");
        }
    }

    if (is_playing_online()) {
        if (m_i_am_ready && m_partner_ready_for_attack_idx >= m_current_attack_idx) {
            start_attack();
        }
    } else {
        if (m_i_am_ready) {
            start_attack();
        }
    }
}

void GameManager::render() {}

bool GameManager::is_playing_online() {
    return Scene::get().object_exists("MultiplayerSession");
}

void GameManager::send_ready_to_partner() {
    static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network.send("ready " + std::to_string(m_current_attack_idx));
}

void GameManager::send_heart_to_partner() {
    Transform *heart_transform = Scene::get().find_object_by_name("Player_EnemyTurn")->get_component<Transform>();
    int x = static_cast<int>(heart_transform->m_x_center);
    int y = static_cast<int>(heart_transform->m_y_center);

    // "heart 3 412 380" means this player's heart is at x = 412, y = 380 in attack 3
    std::string message = "heart " + std::to_string(m_current_attack_idx) + " " + std::to_string(x) + " " + std::to_string(y);

    // Only send it if something changed
    if (message != m_last_heart_message) {
        static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network.send(message);
        m_last_heart_message = message;
    }
}

void GameManager::send_shield_to_partner() {
    Shield *shield = static_cast<Shield *>(Scene::get().find_object_by_name("Shield"));
    int angle = static_cast<int>(std::round(shield->m_cur_angle));

    // "shield 5 270" means this player's shield is at 270 degrees (up) in attack 5
    std::string message = "shield " + std::to_string(m_current_attack_idx) + " " + std::to_string(angle);

    // Only send it if something changed
    if (message != m_last_shield_message) {
        static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network.send(message);
        m_last_shield_message = message;
    }
}

void GameManager::send_hp_to_partner() {
    HealthPointText *my_hp = static_cast<HealthPointText *>(Scene::get().find_object_by_name("HealthPointText"));

    // "hp 37" means this player has 37 HP left. HP carries over between attacks, so unlike the
    // other messages, it doesn't need the attack number
    std::string message = "hp " + std::to_string(my_hp->m_hp);

    // Only send it if something changed
    if (message != m_last_hp_message) {
        static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network.send(message);
        m_last_hp_message = message;
    }
}

void GameManager::read_partner_messages() {
    Network &network = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network;

    // "ready 2" means the partner is ready for attack 2
    const std::string READY_PREFIX = "ready ";
    while (network.has_message()) {
        std::string message = network.take_message();
        if (message.find(READY_PREFIX) == 0) {
            m_partner_ready_for_attack_idx = std::stoi(message.substr(READY_PREFIX.size()));
        }

        // This one comes from the relay, not from the partner's game (see server/relay.py)
        if (message == "partner left") {
            m_partner_left = true;
        }

        // See send_heart_to_partner(). If several are waiting, the newest one wins.
        int attack_idx, x, y;
        if (std::sscanf(message.c_str(), "heart %d %d %d", &attack_idx, &x, &y) == 3) {
            PartnerHeart *partner_heart = static_cast<PartnerHeart *>(Scene::get().find_object_by_name("PartnerHeart"));
            partner_heart->m_last_heart_message_attack_idx = attack_idx;

            Transform *partner_transform = partner_heart->get_component<Transform>();
            partner_transform->m_x_center = x;
            partner_transform->m_y_center = y;
        }

        // See send_shield_to_partner()
        int angle;
        if (std::sscanf(message.c_str(), "shield %d %d", &attack_idx, &angle) == 2) {
            PartnerShield *partner_shield = static_cast<PartnerShield *>(Scene::get().find_object_by_name("PartnerShield"));
            partner_shield->m_last_shield_message_attack_idx = attack_idx;
            partner_shield->m_angle = angle;
        }

        // See send_hp_to_partner()
        int hp;
        if (std::sscanf(message.c_str(), "hp %d", &hp) == 1) {
            HealthPointText *partner_hp = static_cast<HealthPointText *>(Scene::get().find_object_by_name("PartnerHealthPointText"));
            partner_hp->m_hp = hp;
        }
    }
}

void GameManager::start_attack() {
    m_i_am_ready = false;
    m_current_turn = Turn::EnemyTurn;

    if (is_playing_online()) {
        use_same_random_numbers_as_partner();
    }

    play_attack(m_current_attack_idx);
}

void GameManager::use_same_random_numbers_as_partner() {
    std::string room_code = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_room_code;

    // Both games know the room code and the attack number, so both get the same seed.
    // Turn the code into a number by reading its letters as digits: A is 0, B is 1, ... Z is 25
    Uint32 seed = 0;
    for (char letter : room_code) {
        seed = seed * 26 + static_cast<Uint32>(letter - 'A');
    }

    // The attack number makes each attack different, and lets the two games line up again
    // at every attack, even if one of them used more random numbers in the last one
    seed = seed * 1000 + static_cast<Uint32>(m_current_attack_idx);

    seed_random(seed);
}

void GameManager::play_attack(int attack_idx) {
    Attack_Manager_Base_Class *attack = create_attack(attack_idx);
    Scene::get().spawn(std::unique_ptr<Attack_Manager_Base_Class>(attack));
}

Attack_Manager_Base_Class *GameManager::find_attack_manager() {
    for (auto &obj : Scene::get().get_objects()) {
        if (obj->m_obj_name.find("Attack_Manager_") == 0) {
            return static_cast<Attack_Manager_Base_Class *>(obj.get());
        }
    }

    throw std::runtime_error("No attack manager object found");
}
