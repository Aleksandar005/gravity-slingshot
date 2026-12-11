#version 330 core

in vec2 vUV;
out vec4 fragColor;

uniform sampler2D uScene;
uniform vec2 uWindowSize;
uniform vec2 uGoal;
uniform float uGoalRadius;

vec3 read_scene(vec2 position) {
    return texture(uScene, position / uWindowSize).rgb;
}

vec3 bright_part(vec3 color){
    float brightness = max(color.r, max(color.g, color.b));
    if(brightness < 0.8){
        return vec3(0.0, 0.0, 0.0);
    }
    return color;
}

vec3 glow_around(vec2 position){
    vec3 sum = vec3(0.0, 0.0, 0.0);
    float total = 0.0;
    for(int dy = -3; dy <= 3; dy++){
        for (int dx = -3; dx <= 3; dx++){
            float weight = exp(-float(dx*dx + dy*dy) / 4.0);
            vec2 neighbour = position + vec2(dx, dy) * 4.0;
            sum += bright_part(read_scene(neighbour)) * weight;
            total += weight;
        }
    }

    return sum / total;
}

void main(){
    vec2 position = vUV * uWindowSize;
    vec2 offset = position - uGoal;
    float dist = length(offset);

    float strength = 2.0 * uGoalRadius;
    float fade = 1.0 - smoothstep(50.0, 200.0, dist);
    float newDist = dist - fade * strength * strength / dist;
    vec2 source = uGoal + offset / dist * newDist;

    vec3 color = read_scene(source);
    color += 0.8 * glow_around(source);

    float glow = exp(-(dist - uGoalRadius) / 8.0);
    color += vec3(1.0, 0.5, 0.1) * glow;

    if (dist < uGoalRadius){
        color = vec3(0.0, 0.0, 0.0);
    }
    fragColor = vec4(color, 1.0);
}