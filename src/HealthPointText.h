#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"
#include <SDL2/SDL_ttf.h>
#include <memory>
#include <string>

// Shows one player's HP. Solo has one of these; online has two, one for each player (see main.cpp).
struct HealthPointText : public GameObject {
    int m_font_size;
    SmartFont m_font;
    SDL_Color m_color;
    int m_hp = 50;

    HealthPointText(const std::string &obj_name, double x_center, double y_center, SDL_Color color);

    void update() override;
    void render() override;
};
