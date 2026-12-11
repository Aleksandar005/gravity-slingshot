#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include "opengl.h"
#include "constants.h"
#include "game.h"

using namespace std;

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

    Game game;
    start_game(game);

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
        if (dt > 0.05f) {
            dt = 0.05f;
        }

        update_game(game, window, dt);

        glBindFramebuffer(GL_FRAMEBUFFER, scene_fbo);
        glClearColor(0.05f, 0.03f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glUniform1f(glGetUniformLocation(program, "uTime"), glfwGetTime());
        glUniform1i(glGetUniformLocation(program, "uPlanetCount"), PLANET_COUNT);
        for (int i = 0; i < PLANET_COUNT; i++) {
            string place = "uPlanets[" + to_string(i) + "]";
            string paint = "uPlanetColors[" + to_string(i) + "]";
            glUniform3f(glGetUniformLocation(program, place.c_str()), game.planets[i].x, game.planets[i].y, game.planets[i].radius);
            glUniform3f(glGetUniformLocation(program, paint.c_str()), game.planets[i].r, game.planets[i].g, game.planets[i].b);
        }

        glUniform2f(glGetUniformLocation(program, "uAim"), game.aim_x, game.aim_y);
        glUniform2f(glGetUniformLocation(program, "uProbe"), game.probe.x, game.probe.y);
        glUniform1f(glGetUniformLocation(program, "uProbeRadius"), PROBE_RADIUS);

        glUniform2f(glGetUniformLocation(program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);

        glBindVertexArray(quad_vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glUseProgram(screen_program);
        glUniform2f(glGetUniformLocation(screen_program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);
        glUniform2f(glGetUniformLocation(screen_program, "uGoal"), GOAL_X, game.goal_y);
        glUniform1f(glGetUniformLocation(screen_program, "uGoalRadius"), GOAL_RADIUS);

        glBindTexture(GL_TEXTURE_2D, scene_texture);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
    }

    glfwTerminate();

    return 0;
}