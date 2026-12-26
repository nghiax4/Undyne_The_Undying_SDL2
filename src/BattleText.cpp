#include "BattleText.h"
#include "BattleBox.h"
#include "GameManager.h"
#include "GameplayTypes.h"
#include "Turn.h"
#include "core/Engine.h"
#include "core/Scene.h"
#include <algorithm>
#include <cassert>

BattleText::BattleText() {
    m_obj_name = "BattleText";
    m_z_index = 3;

    m_font = ResourceManager::get().get_font("fonts/determination-mono.otf", static_cast<int>(Engine::SCREEN_HEIGHT * 0.07));
    // printf("[DEBUG] BattleText created\n");
}

void BattleText::show_new_text(const std::string &text) {
    m_full_text = text;
    m_time_elapsed_since_spawn = 0;
}

void BattleText::update() {
    m_time_elapsed_since_spawn += Engine::get().get_delta_time();

    if (static_cast<GameManager *>(Scene::get().find_object_by_name("GameManager"))->m_current_turn != Turn::PlayerTurn) {
        m_to_be_removed = true;
        return;
    }
}

void BattleText::render() {
    // Calculate how many characters to show
    // Ratio: (current_time / total_time) * total_chars
    double progress = std::min(1.0, m_time_elapsed_since_spawn / TOTAL_DURATION_MS);
    size_t char_count = static_cast<size_t>(progress * static_cast<double>(m_full_text.length()));

    std::string current_text(m_full_text.substr(0, char_count));

    if (current_text.empty())
        return;

    SDL_Color color{255, 255, 255, 0};

    BattleBox *battle_box = static_cast<BattleBox *>(Scene::get().find_object_by_name("BattleBox"));
    Transform *battle_box_transform = battle_box->get_component<Transform>();

    double padding_x = Engine::SCREEN_WIDTH * 0.023;
    double padding_y = Engine::SCREEN_HEIGHT * 0.048;
    double x_pos = (battle_box_transform->m_x_center - battle_box_transform->m_width / 2) + padding_x;
    double y_pos = (battle_box_transform->m_y_center - battle_box_transform->m_height / 2) + padding_y;

    Engine::get().draw_text(m_font, current_text.c_str(), static_cast<int>(x_pos), static_cast<int>(y_pos), color, false);
}
