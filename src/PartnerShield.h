#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"

// The partner's shield in green mode, drawn see-through. It exists only when playing online.
// GameManager updates it whenever the partner sends their shield's angle.
struct PartnerShield : public GameObject {
    SmartTexture m_texture;
    SDL_Color m_color;

    // The attack number in the partner's last "shield ..." message, or -1 if none yet
    int m_last_shield_message_attack_idx = -1;

    // In degrees: 0 is right, 90 is down, 180 is left, 270 is up. It can be negative: -90 is also up
    int m_angle = 0;

    PartnerShield();

    void update() override;
    void render() override;
};
