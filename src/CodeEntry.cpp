#include "CodeEntry.h"
#include "Lobby.h"
#include "VirtualController.h"
#include "WaitingRoom.h"
#include "core/Engine.h"
#include "core/Input.h"
#include "core/Scene.h"
#include <memory>

constexpr size_t CODE_LENGTH = 4; // Same as in server/relay.py

CodeEntry::CodeEntry() {
    m_obj_name = "CodeEntry";

    m_font = ResourceManager::get().get_font("fonts/determination-mono.otf", static_cast<int>(Engine::SCREEN_HEIGHT * 0.07));
    show_touch_keys(true);
}

void CodeEntry::show_touch_keys(bool show) {
    VirtualController *controller = static_cast<VirtualController *>(Scene::get().find_object_by_name("VirtualController"));
    controller->m_show_letter_keys = show;
    controller->m_show_back_button = show;
}

void CodeEntry::update() {
    if (Input::get().is_key_pressed(SDL_SCANCODE_ESCAPE)) {
        show_touch_keys(false);
        Scene::get().spawn(std::make_unique<Lobby>());
        m_to_be_removed = true;
        return;
    }

    for (int i = 0; i < 26; i++) {
        // SDL's scancodes for A-Z are in alphabetical order
        if (Input::get().is_key_pressed(static_cast<SDL_Scancode>(SDL_SCANCODE_A + i)) && m_typed_code.size() < CODE_LENGTH) {
            m_typed_code += static_cast<char>('A' + i);
        }
    }

    if (Input::get().is_key_pressed(SDL_SCANCODE_BACKSPACE) && !m_typed_code.empty()) {
        m_typed_code.pop_back();
    }

    if (Input::get().is_key_pressed(SDL_SCANCODE_RETURN) && m_typed_code.size() == CODE_LENGTH) {
        show_touch_keys(false);
        Scene::get().spawn(std::make_unique<WaitingRoom>("join " + m_typed_code));
        m_to_be_removed = true;
    }
}

void CodeEntry::render() {
    constexpr SDL_Color WHITE = {255, 255, 255, 0};
    constexpr double X_CENTER = Engine::SCREEN_WIDTH / 2;

    // Shows "BV__" when two letters are typed
    std::string code_and_blanks = m_typed_code + std::string(CODE_LENGTH - m_typed_code.size(), '_');

    Engine::get().draw_text(m_font, "ENTER ROOM CODE", X_CENTER, Engine::SCREEN_HEIGHT * 0.14, WHITE, true);
    Engine::get().draw_text(m_font, code_and_blanks, X_CENTER, Engine::SCREEN_HEIGHT * 0.24, WHITE, true);
}
