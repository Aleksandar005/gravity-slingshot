#include "game.h"
#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cmath>

using namespace std;

static float random_between(float low, float high) {
    return low + (high - low) * (float)rand() / (float)RAND_MAX;
}

static void make_planets(Planet planets[], int count) {
    float column = 850.0f / count;
    for (int i = 0; i < count; i++) {
        planets[i].x = 250.0f + i * column + random_between(0.35f * column, 0.65f * column);
        planets[i].y = random_between(100.0f, 620.0f);

        float size = column;
        if (size > 170.0f) {
            size = 170.0f;
        }
        planets[i].radius = random_between(0.15f * size, 0.35f * size);

        planets[i].r = random_between(0.3f, 1.0f);
        planets[i].g = random_between(0.3f, 1.0f);
        planets[i].b = random_between(0.3f, 1.0f);
    }
}

static void reset_probe(Game& game) {
    game.probe = {START_X, START_Y, 0.0f, 0.0f};
    game.launched = false;

    for (int i = 0; i < TRAIL_LENGTH; i++) {
        game.trail[i].life = 0.0f;
    }
}

static void new_level(Game& game) {
    make_planets(game.planets, game.planet_count);
    game.goal_y = random_between(100.0f, 620.0f);
    reset_probe(game);
}

static void update_trail(Game& game, float dt) {
    for (int i = 0; i < TRAIL_LENGTH; i++) {
        game.trail[i].life -= dt / TRAIL_LIFETIME;
        if (game.trail[i].life < 0.0f) {
            game.trail[i].life = 0.0f;
        }
    }

    if (!game.launched) {
        return;
    }

    game.trail_timer += dt;
    if (game.trail_timer >= TRAIL_INTERVAL) {
        game.trail_timer = 0.0f;
        game.trail[game.trail_next] = {game.probe.x, game.probe.y, 1.0f};
        game.trail_next = (game.trail_next + 1) % TRAIL_LENGTH;
    }
}

void start_game(Game& game) {
    srand(time(NULL));
    game.score = 0;
    game.planet_count = START_PLANETS;
    game.aiming = false;
    game.aim_x = 0.0f;
    game.aim_y = 0.0f;
    game.probe_angle = 0.0f;

    for (int i = 0; i < TRAIL_LENGTH; i++) {
        game.trail[i] = {0.0f, 0.0f, 0.0f};
    }
    game.trail_next = 0;
    game.trail_timer = 0.0f;

    new_level(game);
}

void update_game(Game& game, GLFWwindow* window, float dt) {
    double mouse_x, mouse_y;
    glfwGetCursorPos(window, &mouse_x, &mouse_y);
    mouse_y = WINDOW_HEIGHT - mouse_y;
    bool pressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;

    if (pressed && !game.launched && !game.aiming) {
        game.aiming = true;
        game.start_x = mouse_x;
        game.start_y = mouse_y;
    }

    game.aim_x = 0.0f;
    game.aim_y = 0.0f;
    if (game.aiming) {
        game.aim_x = game.start_x - mouse_x;
        game.aim_y = game.start_y - mouse_y;
    }

    if (!pressed && game.aiming) {
        game.probe.vx = game.aim_x * 2.0f;
        game.probe.vy = game.aim_y * 2.0f;
        game.aiming = false;
        game.launched = true;
    }

    if (game.launched) {
        move_probe(game.probe, game.planets, game.planet_count, game.goal_y, dt);

        if (distance_between(game.probe.x, game.probe.y, GOAL_X, game.goal_y) < GOAL_RADIUS + PROBE_RADIUS) {
            game.score++;
            if (game.planet_count < MAX_PLANETS) {
                game.planet_count++;
            }
            string title = "Gravity Slingshot - points: " + to_string(game.score);
            glfwSetWindowTitle(window, title.c_str());
            new_level(game);
        }

        if (probe_crashed(game.probe, game.planets, game.planet_count)) {
            reset_probe(game);
        }
    }

    if (game.launched) {
        game.probe_angle = atan2(game.probe.vy, game.probe.vx);
    } else if (game.aiming && (game.aim_x != 0.0f || game.aim_y != 0.0f)) {
        game.probe_angle = atan2(game.aim_y, game.aim_x);
    }

    update_trail(game, dt);

    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        reset_probe(game);
    }
}