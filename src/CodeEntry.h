#pragma once
#include "GameObject.h"
#include "core/ResourceManager.h"
#include <string>

// The Join room screen, where the player types their partner's room code.
struct CodeEntry : public GameObject {
    SmartFont m_font;
    std::string m_typed_code;

    CodeEntry();

    void update() override;
    void render() override;

  private:
    void show_letter_keys(bool show);
};
