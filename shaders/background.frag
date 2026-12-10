#version 330 core

in vec2 vUV;
out vec4 fragColor;
uniform float uTime;
uniform int uPlanetCount;
uniform vec3 uPlanets[10];
uniform vec3 uPlanetColors[10];
uniform vec2 uProbe;
uniform float uProbeRadius;
uniform vec2 uAim;
uniform vec2 uGoal;
uniform float uGoalRadius;

float random(vec2 p){
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

vec3 draw_planet(vec3 color, vec2 position, vec2 center, float radius, vec3 planetColor) {
    float planetDist = length(position - center);
    if (planetDist < radius) {
        vec2 offset = position - center;
        float height = sqrt(radius * radius - planetDist * planetDist);
        vec3 normal = vec3(offset, height) / radius;
        vec3 light = normalize(vec3(-1.0, 1.0, 1.0));
        float brightness = max(dot(normal, light), 0.05);
        color = planetColor * brightness;
    }

    return color;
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

    for(int i = 0; i < uPlanetCount; i++){
        color = draw_planet(color, position, uPlanets[i].xy, uPlanets[i].z, uPlanetColors[i]);
    }

    float goalDist = length(position - uGoal);
    float ring = uGoalRadius + 3.0 * sin(uTime * 4.0);
    if(abs(goalDist - ring) < 2.0){
        color = vec3(0.4, 1.0, 0.6);
    }

    for(int i = 1; i <= 8; i++){
        vec2 point = uProbe + uAim * float(i) / 8.0;
        if (length(position - point) < 3.0){
            color = vec3(1.0, 1.0, 1.0);
        }
}

    color = draw_planet(color, position, uProbe, uProbeRadius, vec3(1.0, 1.0, 1.0));

    fragColor = vec4(color, 1.0);
}