#include "rendering.h"
#include "opengl.h"
#include <cstddef>
#include <iostream>
#include <stb_image.h>
#include <string>

using namespace std;

static GLuint scene_program = 0;
static GLuint screen_program = 0;
static GLuint scene_texture = 0;
static GLuint scene_fbo = 0;
static GLuint trail_program = 0;
static GLuint trail_vao = 0;
static GLuint trail_vbo = 0;
static float pixel_scale = 1.0f;
static GLuint probe_program = 0;
static GLuint probe_texture = 0;

static void make_scene_texture(int width, int height) {
    glGenTextures(1, &scene_texture);
    glBindTexture(GL_TEXTURE_2D, scene_texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glGenFramebuffers(1, &scene_fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, scene_fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, scene_texture, 0);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

static void make_trail_buffer() {
    glGenVertexArrays(1, &trail_vao);
    glGenBuffers(1, &trail_vbo);

    glBindVertexArray(trail_vao);
    glBindBuffer(GL_ARRAY_BUFFER, trail_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(TrailPoint) * TRAIL_LENGTH, NULL, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)offsetof(TrailPoint, x));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(TrailPoint), (void*)offsetof(TrailPoint, life));
    glEnableVertexAttribArray(1);
}

static GLuint load_texture(const char* filename) {
    string path = string(ASSET_DIR) + "/" + filename;
    int width, height, channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 4);
    if (!pixels) {
        cout << "Ne mogu da ucitam sliku: " << path << endl;
        return 0;
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    stbi_image_free(pixels);
    return texture;
}

void init_rendering(int screen_width, int screen_height) {
    init_quad();
    scene_program = make_program("fullscreen.vert", "background.frag");
    screen_program = make_program("fullscreen.vert", "screen.frag");
    trail_program = make_program("trail.vert", "trail.frag");
    make_scene_texture(screen_width, screen_height);
    make_trail_buffer();
    pixel_scale = screen_width / WINDOW_WIDTH;

    probe_program = make_program("probe.vert", "probe.frag");
    probe_texture = load_texture("probe.png");
}

static void draw_trail(Game& game) {
    glUseProgram(trail_program);
    glUniform2f(glGetUniformLocation(trail_program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);
    glUniform1f(glGetUniformLocation(trail_program, "uPixelScale"), pixel_scale);

    glBindVertexArray(trail_vao);
    glBindBuffer(GL_ARRAY_BUFFER, trail_vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(game.trail), game.trail);

    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDrawArrays(GL_POINTS, 0, TRAIL_LENGTH);
    glDisable(GL_BLEND);
}

static void draw_probe(Game& game) {
    glUseProgram(probe_program);
    glUniform2f(glGetUniformLocation(probe_program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);
    glUniform2f(glGetUniformLocation(probe_program, "uCenter"), game.probe.x, game.probe.y);
    glUniform2f(glGetUniformLocation(probe_program, "uHalfSize"), PROBE_WIDTH / 2.0f, PROBE_HEIGHT / 2.0f);
    float angle = game.probe_angle - 3.14159f / 2.0f;
    glUniform1f(glGetUniformLocation(probe_program, "uAngle"), angle);

    glBindTexture(GL_TEXTURE_2D, probe_texture);
    glBindVertexArray(quad_vao);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glDisable(GL_BLEND);
}

void draw_scene(Game& game, float time) {
    glBindFramebuffer(GL_FRAMEBUFFER, scene_fbo);
    glClearColor(0.05f, 0.03f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(scene_program);
    glUniform1f(glGetUniformLocation(scene_program, "uTime"), time);
    glUniform2f(glGetUniformLocation(scene_program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);

    glUniform1i(glGetUniformLocation(scene_program, "uPlanetCount"), game.planet_count);
    for (int i = 0; i < game.planet_count; i++) {
        string place = "uPlanets[" + to_string(i) + "]";
        string paint = "uPlanetColors[" + to_string(i) + "]";
        glUniform3f(glGetUniformLocation(scene_program, place.c_str()), game.planets[i].x, game.planets[i].y, game.planets[i].radius);
        glUniform3f(glGetUniformLocation(scene_program, paint.c_str()), game.planets[i].r, game.planets[i].g, game.planets[i].b);
    }

    glUniform2f(glGetUniformLocation(scene_program, "uAim"), game.aim_x, game.aim_y);
    glUniform2f(glGetUniformLocation(scene_program, "uProbe"), game.probe.x, game.probe.y);

    glBindVertexArray(quad_vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    draw_trail(game);
    draw_probe(game);
}

void draw_screen(Game& game) {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glUseProgram(screen_program);
    glUniform2f(glGetUniformLocation(screen_program, "uWindowSize"), WINDOW_WIDTH, WINDOW_HEIGHT);
    glUniform2f(glGetUniformLocation(screen_program, "uGoal"), GOAL_X, game.goal_y);
    glUniform1f(glGetUniformLocation(screen_program, "uGoalRadius"), GOAL_RADIUS);

    glBindTexture(GL_TEXTURE_2D, scene_texture);
    glBindVertexArray(quad_vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}