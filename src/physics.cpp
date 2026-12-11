#include "physics.h"
#include "constants.h"
#include <cmath>
#include <iterator>

using namespace std;

float distance_between(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

static void pull_towards(Probe& probe, float x, float y, float mass, float min_dist, float dt) {
    float dx = x - probe.x;
    float dy = y - probe.y;
    float dist = distance_between(probe.x, probe.y, x, y);
    if (dist < min_dist) {
        dist = min_dist;
    }

    float pull = GRAVITY * mass / (dist * dist);
    probe.vx += pull * dx / dist * dt;
    probe.vy += pull * dy / dist * dt;

}

void apply_gravity(Probe& probe, Planet planets[], int count, float goal_y, float dt) {
    for (int i = 0; i < count; i++) {
        float mass = planets[i].radius * planets[i].radius;
        pull_towards(probe, planets[i].x, planets[i].y, mass, planets[i].radius, dt);
    }

    pull_towards(probe, GOAL_X, goal_y, BLACK_HOLE_MASS, GOAL_RADIUS, dt);
}

void move_probe(Probe& probe, Planet planets[], int count, float goal_y, float dt) {
    apply_gravity(probe, planets, count, goal_y, dt / 2.0f);
    probe.x += probe.vx * dt;
    probe.y += probe.vy * dt;
    apply_gravity(probe, planets, count, goal_y, dt / 2.0f);
}

bool probe_crashed(Probe probe, Planet planets[], int count) {
    for (int i=0; i<count; i++) {
        float dist = distance_between(probe.x, probe.y, planets[i].x, planets[i].y);
        if (dist < planets[i].radius + PROBE_RADIUS) {
            return true;
        }
    }

    return probe.x < -OUT_MARGIN || probe.x > WINDOW_WIDTH + OUT_MARGIN
    || probe.y < -OUT_MARGIN || probe.y > WINDOW_HEIGHT + OUT_MARGIN;
}
