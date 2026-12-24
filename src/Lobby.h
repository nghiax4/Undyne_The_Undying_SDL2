#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"
#include <cstddef>
#include <string>

enum class LobbyScreen { Menu, WaitingForPartner };

// The menu shown before the battle. It removes itself once the battle can start
// (Solo was picked, or a partner joined), and main.cpp then starts it.
struct Lobby : public GameObject {
    SmartFont m_font;
    SmartTexture m_heart_texture;
    LobbyScreen m_screen = LobbyScreen::Menu;
    size_t m_selected_item = 0;
    bool m_create_sent = false;
    std::string m_room_code; // Empty until the relay sends it

    Lobby();

    void update() override;
    void render() override;

  private:
    void update_menu();
    void update_waiting_for_partner();
    void render_menu();
    void render_waiting_for_partner();
};
