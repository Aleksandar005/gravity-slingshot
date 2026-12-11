#pragma once

#include "game.h"

void init_rendering(int screen_width, int screen_height);
void draw_scene(Game& game, float time);
void draw_screen(Game& game);