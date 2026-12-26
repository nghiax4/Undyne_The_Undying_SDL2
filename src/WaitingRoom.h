#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"
#include <string>

// Connects to the relay, asks it to create or join a room, and waits until both players
// are in. Create room and Join room both end up here; only the request differs.
// If something goes wrong, it shows the error until the player goes back to the menu.
struct WaitingRoom : public GameObject {
    SmartFont m_font;
    std::string m_room_request; // "create" or "join ABCD", sent once connected
    bool m_request_sent = false;
    std::string m_room_code; // Only the room's creator gets it. Empty until the relay sends it
    std::string m_error;     // Empty unless something went wrong

    WaitingRoom(const std::string &room_request);

    void update() override;
    void render() override;

  private:
    void show_back_button(bool show);
    void go_back_to_menu();
};
