#version 330 core

in float vLife;
out vec4 fragColor;

void main() {
    float dist = length(gl_PointCoord - vec2(0.5, 0.5));
    float alpha = 1.0 - smoothstep(0.2, 0.5, dist);

    vec3 oldColor = vec3(1.0, 0.35, 0.1);
    vec3 newColor = vec3(1.0, 0.95, 0.7);
    vec3 color = mix(oldColor, newColor, vLife);
    fragColor = vec4(color, alpha * vLife);
}