#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"
#include <string>

// Shown when an online match ends: says why, until the player goes back to the menu.
// GameManager spawns it, and main.cpp then removes the battle.
struct MatchEnded : public GameObject {
    SmartFont m_font;
    std::string m_reason; // "Your partner left" or "Connection lost"

    MatchEnded(const std::string &reason);

    void update() override;
    void render() override;

  private:
    void show_back_button(bool show);
};
