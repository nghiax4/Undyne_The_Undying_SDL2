#pragma once
#include "GameObject.h"
#include "HealthPointText.h" // Reuse FontDeleter
#include <SDL2/SDL_ttf.h>
#include <memory>
#include <string>

struct BattleText : public GameObject {
    static constexpr double TOTAL_DURATION_MS = 669.0;

    std::string m_full_text = "* The heroine appears.";
    double m_time_elapsed_since_spawn = 0;
    SmartFont m_font;

    BattleText();

    // Replaces the current text, typing the new one out from the start
    void show_new_text(const std::string &text);

    void update() override;
    void render() override;
};
