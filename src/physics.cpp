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

void apply_gravity(Probe& probe, Planet planets[], int count, float dt) {
    for (int i=0; i<count; i++) {
        float dx = planets[i].x - probe.x;
        float dy = planets[i].y - probe.y;
        float dist = distance_between(probe.x, probe.y, planets[i].x, planets[i].y);
        if (dist < planets[i].radius) {
            dist = planets[i].radius;
        }

        float mass = planets[i].radius * planets[i].radius;
        float pull = GRAVITY * mass / (dist * dist);
        probe.vx += pull * dx / dist * dt;
        probe.vy += pull * dy / dist * dt;
    }
}

void move_probe(Probe& probe, Planet planets[], int count, float dt) {
    apply_gravity(probe, planets, count, dt / 2.0f);
    probe.x += probe.vx * dt;
    probe.y += probe.vy * dt;
    apply_gravity(probe, planets, count, dt / 2.0f);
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
