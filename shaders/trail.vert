#version 330 core

layout (location = 0) in vec2 aPosition;
layout (location = 1) in float aLife;

uniform vec2 uWindowSize;
uniform float uPixelScale;

out float vLife;

void main(){
    vLife = aLife;

    vec2 screen = aPosition / uWindowSize * 2.0 - 1.0;
    gl_Position = vec4(screen, 0.0, 1.0);
    gl_PointSize = 8.0 * aLife * uPixelScale;
}