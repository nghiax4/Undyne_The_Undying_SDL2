#include "Lobby.h"
#include "Utils.h"
#include "core/Engine.h"
#include "core/Input.h"
#include <string>
#include <vector>

const std::vector<std::string> MENU_ITEMS = {"Solo", "Create room", "Join room"};
constexpr size_t SOLO = 0;

Lobby::Lobby() {
    m_obj_name = "Lobby";

    m_font = ResourceManager::get().get_font("fonts/determination-mono.otf", static_cast<int>(Engine::SCREEN_HEIGHT * 0.07));
    m_heart_texture = ResourceManager::get().get_texture("sprites/soul.png");
}

void Lobby::update() {
    if (Input::get().is_key_pressed(SDL_SCANCODE_UP)) {
        m_selected_item = (m_selected_item + MENU_ITEMS.size() - 1) % MENU_ITEMS.size();
        play_sound_effect("audio/menu_select_sound.ogg");
    }
    if (Input::get().is_key_pressed(SDL_SCANCODE_DOWN)) {
        m_selected_item = (m_selected_item + 1) % MENU_ITEMS.size();
        play_sound_effect("audio/menu_select_sound.ogg");
    }

    // "Create room" and "Join room" don't do anything yet (milestone 3 steps 2 and 3)
    if (Input::get().is_key_pressed(SDL_SCANCODE_RETURN) && m_selected_item == SOLO) {
        m_to_be_removed = true;
    }
}

void Lobby::render() {
    constexpr SDL_Color WHITE = {255, 255, 255, 0};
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
