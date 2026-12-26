#include "PartnerHeart.h"
#include "GameManager.h"
#include "SoulColors.h"
#include "Turn.h"
#include "core/Engine.h"
#include "core/Scene.h"

PartnerHeart::PartnerHeart() {
    m_texture = ResourceManager::get().get_texture("sprites/soul_white.png");
    m_color = get_partner_soul_color();
    m_obj_name = "PartnerHeart";
    m_z_index = 2; // Above the battle box (1), behind this player's own heart (3)

    // The position doesn't matter yet: nothing is drawn until the partner sends theirs
    add_component<Transform>(0, 0, Engine::SCREEN_WIDTH * 0.03, Engine::SCREEN_WIDTH * 0.03);
}

void PartnerHeart::render() {
    GameManager *game_manager = static_cast<GameManager *>(Scene::get().find_object_by_name("GameManager"));

    if (game_manager->m_current_turn != Turn::EnemyTurn) {
        return;
    }

    // The partner's last position is from a different attack, so don't draw it
    if (m_last_heart_message_attack_idx != game_manager->m_current_attack_idx) {
        return;
    }

    constexpr Uint8 SEE_THROUGH = 128;
    Transform *transform = get_component<Transform>();
    Engine::get().draw_texture(m_texture, transform->m_x_center, transform->m_y_center, transform->m_width, transform->m_height, 0, SEE_THROUGH, m_color);
}
