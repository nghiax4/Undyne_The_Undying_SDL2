#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"
#include <cstddef>

// The menu shown before the battle. It removes itself once the player has chosen
// how to play, and main.cpp then starts the battle.
struct Lobby : public GameObject {
    SmartFont m_font;
    SmartTexture m_heart_texture;
    size_t m_selected_item = 0;

    Lobby();

    void update() override;
    void render() override;
};
