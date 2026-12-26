#pragma once
#include <SDL2/SDL.h>

// The player who created the room is red and the one who joined is yellow, on both screens.
// In solo, the player is red.
SDL_Color get_my_soul_color();

// Only for playing online
SDL_Color get_partner_soul_color();
