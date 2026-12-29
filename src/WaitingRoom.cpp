#include "WaitingRoom.h"
#include "Lobby.h"
#include "MultiplayerSession.h"
#include "VirtualController.h"
#include "core/Engine.h"
#include "core/Input.h"
#include "core/Scene.h"
#include <memory>

WaitingRoom::WaitingRoom(const std::string &room_request) {
    m_obj_name = "WaitingRoom";

    m_font = ResourceManager::get().get_font("fonts/determination-mono.otf", static_cast<int>(Engine::SCREEN_HEIGHT * 0.07));
    m_room_request = room_request;
    show_back_button(true);

    // Starts connecting to the relay
    Scene::get().spawn(std::make_unique<MultiplayerSession>());
}

void WaitingRoom::show_back_button(bool show) {
    static_cast<VirtualController *>(Scene::get().find_object_by_name("VirtualController"))->m_show_back_button = show;
}

void WaitingRoom::go_back_to_menu() {
    show_back_button(false);

    // Removing the session closes the connection
    Scene::get().find_object_by_name("MultiplayerSession")->m_to_be_removed = true;

    Scene::get().spawn(std::make_unique<Lobby>());
    m_to_be_removed = true;
}

void WaitingRoom::reconnect() {
    // Replace the closed connection with a new one
    Scene::get().find_object_by_name("MultiplayerSession")->m_to_be_removed = true;
    Scene::get().spawn(std::make_unique<MultiplayerSession>());

    // The relay keeps our room for 2 minutes, so we join it again like a partner would
    m_room_request = "join " + m_room_code;
    m_request_sent = false;
}

void WaitingRoom::update() {
    if (Input::get().is_key_pressed(SDL_SCANCODE_ESCAPE)) {
        go_back_to_menu();
        return;
    }

    if (!m_error.empty()) {
        return; // Only going back is left to do
    }

    MultiplayerSession *session = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"));
    Network &network = session->m_network;

    if (!m_request_sent && network.is_open()) {
        network.send(m_room_request);
        m_request_sent = true;
    }

    // The relay answers "create" with "room ABCD", and sends both players "start"
    // once the partner joins. If joining fails, it sends the reason (see server/relay.py)
    const std::string ROOM_PREFIX = "room ";
    while (network.has_message()) {
        std::string message = network.take_message();
        if (message == "start") {
            if (!m_room_code.empty()) { // Only the creator gets the code from the relay
                session->m_i_created_the_room = true;
                session->m_room_code = m_room_code;
            } else {
                session->m_i_created_the_room = false;
                const std::string JOIN_PREFIX = "join ";
                session->m_room_code = m_room_request.substr(JOIN_PREFIX.size()); // The player typed it
            }

            show_back_button(false);
            m_to_be_removed = true;
            // Stop reading here: the next messages are for GameManager
            return;
        } else if (message == "no such room") {
            m_error = "No such room";
            return;
        } else if (message == "room full") { // Checked before ROOM_PREFIX, which it also starts with
            m_error = "Room is full";
            return;
        } else if (message.find(ROOM_PREFIX) == 0) {
            m_room_code = message.substr(ROOM_PREFIX.size());
        }
    }

    if (network.is_closed()) {
        // If we never got to send the request, connecting failed, so don't try again
        if (!m_room_code.empty() && m_request_sent) {
            reconnect();
        } else {
            m_error = "Can't reach the server";
        }
    }
}

void WaitingRoom::render() {
    constexpr SDL_Color WHITE = {255, 255, 255, 0};
    constexpr double X_CENTER = Engine::SCREEN_WIDTH / 2;

    if (!m_error.empty()) {
        Engine::get().draw_text(m_font, m_error, X_CENTER, Engine::SCREEN_HEIGHT * 0.3, WHITE, true);
        return;
    }

    if (m_room_code.empty()) {
        Engine::get().draw_text(m_font, "Connecting...", X_CENTER, Engine::SCREEN_HEIGHT * 0.3, WHITE, true);
        return;
    }

    Engine::get().draw_text(m_font, "ROOM " + m_room_code, X_CENTER, Engine::SCREEN_HEIGHT * 0.25, WHITE, true);
    Engine::get().draw_text(m_font, "Waiting for partner...", X_CENTER, Engine::SCREEN_HEIGHT * 0.37, WHITE, true);
}
