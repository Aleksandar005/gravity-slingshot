#version 330 core

in vec2 vUV;
out vec4 fragColor;
uniform float uTime;

float random(vec2 p){
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

void main() {
    vec2 position = vUV * vec2(1280.0, 720.0);
    vec2 local = mod(position, 60.0);
    vec2 cell = floor(position / 60.0);

    vec2 star;
    star.x = 5.0 + 50.0 * random(cell);
    star.y = 5.0 + 50.0 * random(cell + 17.0);

    float dist = length(local - star);

    vec3 color = vec3(0.05, 0.03, 0.12);
    if (dist < 2.0) {
        float phase = random(cell + 53.0) * 6.28;
        float blink = 0.6 + 0.4 * sin(uTime * 2.0 + phase);
        color += random(cell + 31.0) * blink;
    }
    fragColor = vec4(color, 1.0);
}