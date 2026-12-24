#include "Lobby.h"
#include "MultiplayerSession.h"
#include "Utils.h"
#include "core/Engine.h"
#include "core/Input.h"
#include "core/Scene.h"
#include <memory>
#include <string>
#include <vector>

const std::vector<std::string> MENU_ITEMS = {"Solo", "Create room", "Join room"};
constexpr size_t SOLO = 0;
constexpr size_t CREATE_ROOM = 1;

constexpr SDL_Color WHITE = {255, 255, 255, 0};

Lobby::Lobby() {
    m_obj_name = "Lobby";

    m_font = ResourceManager::get().get_font("fonts/determination-mono.otf", static_cast<int>(Engine::SCREEN_HEIGHT * 0.07));
    m_heart_texture = ResourceManager::get().get_texture("sprites/soul.png");
}

void Lobby::update() {
    if (m_screen == LobbyScreen::Menu) {
        update_menu();
    } else {
        update_waiting_for_partner();
    }
}

void Lobby::render() {
    if (m_screen == LobbyScreen::Menu) {
        render_menu();
    } else {
        render_waiting_for_partner();
    }
}

void Lobby::update_menu() {
    if (Input::get().is_key_pressed(SDL_SCANCODE_UP)) {
        m_selected_item = (m_selected_item + MENU_ITEMS.size() - 1) % MENU_ITEMS.size();
        play_sound_effect("audio/menu_select_sound.ogg");
    }
    if (Input::get().is_key_pressed(SDL_SCANCODE_DOWN)) {
        m_selected_item = (m_selected_item + 1) % MENU_ITEMS.size();
        play_sound_effect("audio/menu_select_sound.ogg");
    }

    // "Join room" doesn't do anything yet (milestone 3 step 3)
    if (Input::get().is_key_pressed(SDL_SCANCODE_RETURN)) {
        if (m_selected_item == SOLO) {
            m_to_be_removed = true;
        } else if (m_selected_item == CREATE_ROOM) {
            Scene::get().spawn(std::make_unique<MultiplayerSession>());
            m_screen = LobbyScreen::WaitingForPartner;
        }
    }
}

void Lobby::update_waiting_for_partner() {
    Network &network = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network;

    if (!m_create_sent && network.is_open()) {
        network.send("create");
        m_create_sent = true;
    }

    // The relay answers "room ABCD", then "start" once a partner joins (see server/relay.py)
    const std::string ROOM_PREFIX = "room ";
    for (const std::string &message : network.poll_messages()) {
        if (message.find(ROOM_PREFIX) == 0) {
            m_room_code = message.substr(ROOM_PREFIX.size());
        } else if (message == "start") {
            m_to_be_removed = true;
        }
    }
}

void Lobby::render_menu() {
    constexpr double HEART_SIZE = Engine::SCREEN_WIDTH * 0.03;
    constexpr double HEART_X_CENTER = Engine::SCREEN_WIDTH * 0.34;
    constexpr double TEXT_LEFT = Engine::SCREEN_WIDTH * 0.38;
    // The menu stays above the touch buttons, which cover the bottom half of the screen
    constexpr double FIRST_ITEM_TOP = Engine::SCREEN_HEIGHT * 0.2;
    constexpr double ITEM_HEIGHT = Engine::SCREEN_HEIGHT * 0.1;

    for (size_t i = 0; i < MENU_ITEMS.size(); i++) {
        double item_top = FIRST_ITEM_TOP + static_cast<double>(i) * ITEM_HEIGHT;
        Engine::get().draw_text(m_font, MENU_ITEMS[i], TEXT_LEFT, item_top, WHITE, false);

        if (i == m_selected_item) {
            double text_height = TTF_FontHeight(m_font.get());
            Engine::get().draw_texture(m_heart_texture, HEART_X_CENTER, item_top + text_height / 2, HEART_SIZE, HEART_SIZE);
        }
    }
}

void Lobby::render_waiting_for_partner() {
    constexpr double X_CENTER = Engine::SCREEN_WIDTH / 2;

    if (m_room_code.empty()) {
        Engine::get().draw_text(m_font, "Connecting...", X_CENTER, Engine::SCREEN_HEIGHT * 0.3, WHITE, true);
        return;
    }

    Engine::get().draw_text(m_font, "ROOM " + m_room_code, X_CENTER, Engine::SCREEN_HEIGHT * 0.25, WHITE, true);
    Engine::get().draw_text(m_font, "Waiting for partner...", X_CENTER, Engine::SCREEN_HEIGHT * 0.37, WHITE, true);
}
