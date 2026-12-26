#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"

// The partner's heart, drawn see-through. It exists only when playing online.
// GameManager updates it whenever the partner sends where their heart is.
struct PartnerHeart : public GameObject {
    SmartTexture m_texture;
    SDL_Color m_color;

    // The attack number in the partner's last "heart ..." message, or -1 if none yet
    int m_last_heart_message_attack_idx = -1;

    PartnerHeart();

    void render() override;
};
