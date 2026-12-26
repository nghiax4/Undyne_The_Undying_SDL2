#include "SoulColors.h"
#include "MultiplayerSession.h"
#include "core/Scene.h"

constexpr SDL_Color RED = {254, 0, 0, 255}; // The same red as sprites/soul.png
constexpr SDL_Color YELLOW = {255, 255, 0, 255};

SDL_Color get_my_soul_color() {
    if (!Scene::get().object_exists("MultiplayerSession")) {
        return RED; // Solo
    }

    MultiplayerSession *session = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"));
    if (session->m_i_created_the_room) {
        return RED;
    } else {
        return YELLOW;
    }
}

SDL_Color get_partner_soul_color() {
    MultiplayerSession *session = static_cast<MultiplayerSession *>(Scene::get().find_object_by_name("MultiplayerSession"));
    if (session->m_i_created_the_room) {
        return YELLOW;
    } else {
        return RED;
    }
}
