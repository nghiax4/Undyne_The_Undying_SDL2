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

    // A button drawn as a box with text in it, instead of a picture
    struct TextKey {
        SDL_Rect m_screen_area;
        SDL_Scancode m_scancode_target;
        std::string m_label;
    };

    // A-Z and Backspace, for typing a room code. While shown, they replace the arrow buttons
    std::vector<TextKey> m_letter_keys;
    bool m_show_letter_keys = false;

    // Presses Esc, which goes back to the menu
    TextKey m_back_button;
    bool m_show_back_button = false;

    SmartFont m_text_key_font;

    VirtualController();

    void update() override;
    void render() override;

  private:
    void render_text_key(const TextKey &key);
};
