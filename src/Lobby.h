#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"
#include <cstddef>

// The first menu: Solo, Create room, Join room.
//
// Each screen before the battle is its own object. It spawns the next one and removes
// itself, and main.cpp starts the battle once none are left:
//   Solo:        Lobby -> battle
//   Create room: Lobby -> WaitingRoom -> battle
//   Join room:   Lobby -> CodeEntry -> WaitingRoom -> battle
// The back button (Esc) on CodeEntry and WaitingRoom goes back to Lobby.
// When an online match ends: battle -> MatchEnded -> Lobby
struct Lobby : public GameObject {
    SmartFont m_font;
    SmartTexture m_heart_texture;
    size_t m_selected_item = 0;

    Lobby();

    void update() override;
    void render() override;
};
