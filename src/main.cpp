#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include "opengl.h"
#include <string>
#include <ctime>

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

int main() {
    if (!glfwInit()) {
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, true);
    glfwWindowHint(GLFW_RESIZABLE, false);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Gravity Slingshot", NULL, NULL);
    if (!window) {
        cout << "Prozor nije napravljen." << endl;
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    gladLoadGL((GLADloadfunc)glfwGetProcAddress);

    init_quad();
    GLuint program = make_program("fullscreen.vert", "background.frag");

    srand(time(NULL));
    const int planet_count = 6;
    Planet planets[planet_count];
    for (int i = 0; i < planet_count; i++) {
        planets[i].x = 250.0f + i * 170.0f + random_between(60.0f, 110.0f);
        planets[i].y = random_between(100.0f, 620.0f);
        planets[i].radius = random_between(25.0f, 60.0f);
        planets[i].r = random_between(0.3f, 1.0f);
        planets[i].g = random_between(0.3f, 1.0f);
        planets[i].b = random_between(0.3f, 1.0f);
    }


    Probe probe = {100.0f, 360.0f, 0.0f, 0.0f};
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
        mouse_y = 720 - mouse_y;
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
            probe.x += probe.vx * dt;
            probe.y += probe.vy * dt;
        }

        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
            probe = {100.0f, 360.0f, 0.0f, 0.0f};
            launched = false;
        }

        glClearColor(0.05f, 0.03f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(program);
        glUniform1f(glGetUniformLocation(program, "uTime"), glfwGetTime());
        glUniform1i(glGetUniformLocation(program, "uPlanetCount"), planet_count);
        for (int i = 0; i < planet_count; i++) {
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

        glBindVertexArray(quad_vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
    }

    glfwTerminate();

    return 0;
}