#include "WaitingRoom.h"
#include "MultiplayerSession.h"
#include "core/Engine.h"
#include "core/Scene.h"
#include <memory>

WaitingRoom::WaitingRoom(const std::string &room_request) {
    m_obj_name = "WaitingRoom";

    m_font = ResourceManager::get().get_font("fonts/determination-mono.otf", static_cast<int>(Engine::SCREEN_HEIGHT * 0.07));
    m_room_request = room_request;

    // Starts connecting to the relay
    Scene::get().spawn(std::make_unique<MultiplayerSession>());
}

void WaitingRoom::update() {
    Network &network = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"))->m_network;

    if (!m_request_sent && network.is_open()) {
        network.send(m_room_request);
        m_request_sent = true;
    }

    // The relay answers "create" with "room ABCD", and sends both players "start"
    // once the partner joins (see server/relay.py)
    const std::string ROOM_PREFIX = "room ";
    for (const std::string &message : network.poll_messages()) {
        if (message.find(ROOM_PREFIX) == 0) {
            m_room_code = message.substr(ROOM_PREFIX.size());
        } else if (message == "start") {
            m_to_be_removed = true;
        }
    }
}

void WaitingRoom::render() {
    constexpr SDL_Color WHITE = {255, 255, 255, 0};
    constexpr double X_CENTER = Engine::SCREEN_WIDTH / 2;

    if (m_room_code.empty()) {
        Engine::get().draw_text(m_font, "Connecting...", X_CENTER, Engine::SCREEN_HEIGHT * 0.3, WHITE, true);
        return;
    }

    Engine::get().draw_text(m_font, "ROOM " + m_room_code, X_CENTER, Engine::SCREEN_HEIGHT * 0.25, WHITE, true);
    Engine::get().draw_text(m_font, "Waiting for partner...", X_CENTER, Engine::SCREEN_HEIGHT * 0.37, WHITE, true);
}
