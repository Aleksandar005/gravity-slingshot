#pragma once

#include "constants.h"
#include "physics.h"

struct GLFWwindow;

struct TrailPoint {
    float x, y;
    float life;
};

struct Game {
    Planet planets[MAX_PLANETS];
    int planet_count;
    Probe probe;
    float goal_y;
    int score;

    bool aiming;
    bool launched;
    float start_x, start_y;
    float aim_x, aim_y;
    float probe_angle;

    TrailPoint trail[TRAIL_LENGTH];
    int trail_next;
    float trail_timer;
};

void start_game(Game& game);
void update_game(Game& game, GLFWwindow* window, float dt);