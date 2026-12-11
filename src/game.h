#pragma once

#include "constants.h"
#include "physics.h"

struct GLFWwindow;

struct Game {
    Planet planets[PLANET_COUNT];
    Probe probe;
    float goal_y;
    int score;

    bool aiming;
    bool launched;
    float start_x, start_y;
    float aim_x, aim_y;
};

void start_game(Game& game);
void update_game(Game& game, GLFWwindow* window, float dt);