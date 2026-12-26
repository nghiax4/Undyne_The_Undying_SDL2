#pragma once
#include <SDL2/SDL.h>
#include <memory>
#include <string>
#include "core/ResourceManager.h"

class GameObject;

// SDL_Texture *loadTexture(std::string path);

void _print_all_objs_names();

void _verify_objs_correct();

void _print_objs_names();

void play_sound_effect(std::string path);

double distance(double x1, double y1, double x2, double y2);

// After this, get_random() gives the same numbers in every game that used the same seed
void seed_random(Uint32 seed);

// Both low and high can come up
int get_random(int low, int high);

double get_random(double low, double high);
