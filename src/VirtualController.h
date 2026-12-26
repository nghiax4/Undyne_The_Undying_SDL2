#pragma once
#include "GameObject.h"
#include "Utils.h"
#include <string>
#include <utility>
#include <vector>

struct VirtualController : public GameObject {
    SmartTexture m_arrow_texture;
    SmartTexture m_enter_texture;

    struct ButtonMapping {
        SDL_Rect m_screen_area;
        double m_rotation_angle_deg;
        SDL_Scancode m_scancode_target;
        bool m_is_enter_key;
    };

    std::vector<ButtonMapping> m_buttons;

    struct LetterKey {
        SDL_Rect m_screen_area;
        SDL_Scancode m_scancode_target;
        std::string m_label;
    };

    // A-Z and Backspace, for typing a room code. While shown, they replace the arrow buttons
    std::vector<LetterKey> m_letter_keys;
    bool m_show_letter_keys = false;
    SmartFont m_letter_font;

    VirtualController();

    void update() override;
    void render() override;
};
