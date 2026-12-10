// Pomocne funkcije preuzete sa vezbi (Termin 3 i Termin 5), malo prilagodjene.
#pragma once
#include <glad/gl.h>

extern GLuint quad_vao;

GLuint make_program(const char* vertex_file, const char* fragment_file);
void init_quad();
void cleanup_quad();
