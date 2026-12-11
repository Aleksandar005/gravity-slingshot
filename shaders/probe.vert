#version 330 core

layout (location = 0) in vec2 aPosition;
layout (location = 1) in vec2 aUV;

uniform vec2 uWindowSize;
uniform vec2 uCenter;
uniform vec2 uHalfSize;
uniform float uAngle;

out vec2 vUV;

void main() {
    vUV = aUV;

    vec2 corner = aPosition * uHalfSize;

    float c = cos(uAngle);
    float s = sin(uAngle);
    vec2 turned = vec2(c * corner.x - s * corner.y, s * corner.x + c * corner.y);

    vec2 pixel = uCenter + turned;
    vec2 screen = pixel / uWindowSize * 2.0 - 1.0;
    gl_Position = vec4(screen, 0.0, 1.0);
}