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

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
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
        glBindVertexArray(quad_vao);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
    }

    glfwTerminate();

    return 0;
}