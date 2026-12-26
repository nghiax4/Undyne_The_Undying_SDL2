#include "PartnerShield.h"
#include "GameManager.h"
#include "SoulColors.h"
#include "Turn.h"
#include "core/Engine.h"
#include "core/Scene.h"
#include <cmath>

PartnerShield::PartnerShield() {
    m_texture = ResourceManager::get().get_texture("sprites/shield_white.png");
    m_color = get_partner_soul_color();
    m_obj_name = "PartnerShield";
    m_z_index = 2; // Above the battle box (1), behind this player's own shield (3)

    // Same size as in Shield.cpp
    add_component<Transform>(0, 0, Engine::SCREEN_WIDTH * 0.1, Engine::SCREEN_HEIGHT * 0.007);
}

void PartnerShield::update() {
    // In green mode, the heart is always in the center of the screen
    constexpr double HEART_X = Engine::SCREEN_WIDTH / 2;
    constexpr double HEART_Y = Engine::SCREEN_HEIGHT / 2;
    constexpr double DISTANCE_FROM_HEART = Engine::SCREEN_HEIGHT * 0.07; // Same as in Shield.cpp

    Transform *transform = get_component<Transform>();
    transform->m_x_center = HEART_X + DISTANCE_FROM_HEART * cos(m_angle * M_PI / 180);
    transform->m_y_center = HEART_Y + DISTANCE_FROM_HEART * sin(m_angle * M_PI / 180);
}

void PartnerShield::render() {
    GameManager *game_manager = static_cast<GameManager *>(Scene::get().find_object_by_name("GameManager"));

    if (game_manager->m_current_turn != Turn::EnemyTurn) {
        return;
    }

    // The partner's last angle is from a different attack, so don't draw it
    if (m_last_shield_message_attack_idx != game_manager->m_current_attack_idx) {
        return;
    }

    constexpr Uint8 SEE_THROUGH = 80; // Fainter than the heart on purpose, just a personal preference
    Transform *transform = get_component<Transform>();
    Engine::get().draw_texture(m_texture, transform->m_x_center, transform->m_y_center, transform->m_width, transform->m_height, m_angle + 90, SEE_THROUGH, m_color);
}
