#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include "opengl.h"
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "constants.h"

using namespace std;

struct Planet {
    float x, y;
    float radius;
    float r, g, b;
};

struct Probe {
    float x, y;
    float vx, vy;
};

float random_between(float low, float high) {
    return low + (high - low) * (float)rand() / (float)RAND_MAX;
}

void make_planets(Planet planets[], int count) {
    float column = 850.0f / count;
    for (int i = 0; i < count; i++) {
        planets[i].x = 250.0f + i * column + random_between(60.0f, 110.0f);
        planets[i].y = random_between(100.0f, 620.0f);
        planets[i].radius = random_between(0.15f * column, 0.35f * column);
        planets[i].r = random_between(0.3f, 1.0f);
        planets[i].g = random_between(0.3f, 1.0f);
        planets[i].b = random_between(0.3f, 1.0f);
    }
}

void apply_gravity(Probe& probe, Planet planets[], int count, float dt) {
    for (int i = 0; i < count; i++) {
        float dx = planets[i].x - probe.x;
        float dy = planets[i].y - probe.y;
        float dist = sqrt(dx * dx + dy * dy);
        if (dist < planets[i].radius) {
            dist = planets[i].radius;
        }

        float mass = planets[i].radius * planets[i].radius;
        float pull = GRAVITY * mass / (dist * dist);
        probe.vx += pull * dx / dist * dt;
        probe.vy += pull * dy / dist * dt;
    }
}

float distance_between(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

bool probe_crashed(Probe probe, Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        float dist = distance_between(probe.x, probe.y, planets[i].x, planets[i].y);
        if (dist < planets[i].radius + PROBE_RADIUS) {
            return true;
        }
    }

    return probe.x < -OUT_MARGIN || probe.x > WINDOW_WIDTH + OUT_MARGIN || probe.y < -OUT_MARGIN || probe.y > WINDOW_HEIGHT + OUT_MARGIN;

}

int main() {
    if (!glfwInit()) {
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, true);
    glfwWindowHint(GLFW_RESIZABLE, false);

    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Gravity Slingshot", NULL, NULL);
    if (!window) {
        cout << "Prozor nije napravljen." << endl;
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    gladLoadGL((GLADloadfunc)glfwGetProcAddress);

    init_quad();
    GLuint program = make_program("fullscreen.vert", "background.frag");
    GLuint screen_program = make_program("fullscreen.vert", "screen.frag");

    int screen_width, screen_height;
    glfwGetFramebufferSize(window, &screen_width, &screen_height);

    GLuint scene_texture;
    glGenTextures(1, &scene_texture);
    glBindTexture(GL_TEXTURE_2D, scene_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, screen_width, screen_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    GLuint scene_fbo;
    glGenFramebuffers(1, &scene_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, scene_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, scene_texture, 0);

    srand(time(NULL));
    Planet planets[PLANET_COUNT];
    make_planets(planets, PLANET_COUNT);

    float goal_y = random_between(100.0f, 620.0f);
    int score = 0;


    Probe probe = {START_X, START_Y, 0.0f, 0.0f};
    bool aiming = false;
    bool launched = false;
    double start_x = 0.0, start_y = 0.0;
    float last_time = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }

        double mouse_x, mouse_y;
        glfwGetCursorPos(window, &mouse_x, &mouse_y);
        mouse_y = WINDOW_HEIGHT - mouse_y;
        bool pressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        float now = glfwGetTime();
        float dt = now - last_time;
        last_time = now;

        if (pressed && !launched && !aiming) {
            aiming = true;
            start_x = mouse_x;
            start_y = mouse_y;
        }
        if (!pressed && aiming) {
            probe.vx = (start_x - mouse_x) * 2.0f;
            probe.vy = (start_y - mouse_y) * 2.0f;
            aiming = false;
            launched = true;
        }
        if (launched) {
            apply_gravity(probe, planets, PLANET_COUNT, dt / 2.0f);
            probe.x += probe.vx * dt;
            probe.y += probe.vy * dt;
            apply_gravity(probe, planets, PLANET_COUNT, dt / 2.0f);

            if (distance_between(probe.x, probe.y, GOAL_X, goal_y) < GOAL_RADIUS + PROBE_RADIUS) {
                score++;
                string title = "Gravity Slingshot - poeni: " + to_string(score);
                glfwSetWindowTitle(window, title.c_str());

                make_planets(planets, PLANET_COUNT);
                goal_y = random_between(100.0f, 620.0f);
                probe = {START_X, START_Y, 0.0f, 0.0f};
                launched = false;
            }

            if (probe_crashed(probe, planets, PLANET_COUNT)) {
                probe = {START_X, START_Y, 0.0f, 0.0f};
                launched = false;
            }
        }

        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
            probe = {START_X, START_Y, 0.0f, 0.0f};
            launched = false;
        }

        glBindFramebuffer(GL_FRAMEBUFFER, scene_fbo);
        glClearColor(0.05f, 0.03f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glUniform1f(glGetUniformLocation(program, "uTime"), glfwGetTime());
        glUniform1i(glGetUniformLocation(program, "uPlanetCount"), PLANET_COUNT);
        for (int i = 0; i < PLANET_COUNT; i++) {
            string place = "uPlanets[" + to_string(i) + "]";
            string paint = "uPlanetColors[" + to_string(i) + "]";
            glUniform3f(glGetUniformLocation(program, place.c_str()), planets[i].x, planets[i].y, planets[i].radius);
            glUniform3f(glGetUniformLocation(program, paint.c_str()), planets[i].r, planets[i].g, planets[i].b);
        }
        float aim_x = 0.0f, aim_y = 0.0f;
        if (aiming) {
            aim_x = start_x - mouse_x;
            aim_y = start_y - mouse_y;
        }
        glUniform2f(glGetUniformLocation(program, "uAim"), aim_x, aim_y);
        glUniform2f(glGetUniformLocation(program, "uProbe"), probe.x, probe.y);
        glUniform1f(glGetUniformLocation(program, "uProbeRadius"), PROBE_RADIUS);

        glUniform2f(glGetUniformLocation(program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);

        glBindVertexArray(quad_vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glUseProgram(screen_program);
        glUniform2f(glGetUniformLocation(screen_program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);
        glUniform2f(glGetUniformLocation(screen_program, "uGoal"), GOAL_X, goal_y);
        glUniform1f(glGetUniformLocation(screen_program, "uGoalRadius"), GOAL_RADIUS);

        glBindTexture(GL_TEXTURE_2D, scene_texture);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
    }

    glfwTerminate();

    return 0;
}