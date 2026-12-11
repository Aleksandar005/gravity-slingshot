#pragma once

struct Planet {
    float x, y;
    float radius;
    float r, g, b;
};

struct Probe {
    float x, y;
    float vx, vy;
};

float distance_between(float x1, float y1, float x2, float y2);
void apply_gravity(Probe& probe, Planet planets[], int count, float goal_y, float dt);
void move_probe(Probe& probe, Planet planets[], int count, float goal_y, float dt);
bool probe_crashed(Probe probe, Planet planets[], int count);