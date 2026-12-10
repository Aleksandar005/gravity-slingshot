#version 330 core

in vec2 vUV;
out vec4 fragColor;

uniform sampler2D uScene;
uniform vec2 uWindowSize;
uniform vec2 uGoal;
uniform float uGoalRadius;

void main(){
    vec2 position = vUV * uWindowSize;
    vec2 offset = position - uGoal;
    float dist = length(offset);

    float strength = 2.0 * uGoalRadius;
    float fade = 1.0 - smoothstep(50.0, 200.0, dist);
    float newDist = dist - fade * strength * strength / dist;
    vec2 source = uGoal + offset / dist * newDist;

    vec3 color = texture(uScene, source / uWindowSize).rgb;

    float glow = exp(-(dist - uGoalRadius) / 8.0);
    color += vec3(1.0, 0.5, 0.1) * glow;

    if (dist < uGoalRadius){
        color = vec3(0.0, 0.0, 0.0);
    }
    fragColor = vec4(color, 1.0);
}