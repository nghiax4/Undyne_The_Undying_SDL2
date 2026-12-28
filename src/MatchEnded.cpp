#include "MatchEnded.h"
#include "Lobby.h"
#include "VirtualController.h"
#include "core/Engine.h"
#include "core/Input.h"
#include "core/Scene.h"
#include <memory>

MatchEnded::MatchEnded(const std::string &reason) {
    m_obj_name = "MatchEnded";

    m_font = ResourceManager::get().get_font("fonts/determination-mono.otf", static_cast<int>(Engine::SCREEN_HEIGHT * 0.07));
    m_reason = reason;
    show_back_button(true);
}

void MatchEnded::show_back_button(bool show) {
    static_cast<VirtualController *>(Scene::get().find_object_by_name("VirtualController"))->m_show_back_button = show;
}

void MatchEnded::update() {
    if (Input::get().is_key_pressed(SDL_SCANCODE_ESCAPE)) {
        show_back_button(false);
        Scene::get().spawn(std::make_unique<Lobby>());
        m_to_be_removed = true;
    }
}

void MatchEnded::render() {
    constexpr SDL_Color WHITE = {255, 255, 255, 0};
    Engine::get().draw_text(m_font, m_reason, Engine::SCREEN_WIDTH / 2, Engine::SCREEN_HEIGHT * 0.3, WHITE, true);
}
