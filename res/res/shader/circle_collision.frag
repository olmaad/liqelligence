#version 330 core

in vec3 own_force;

out vec4 color;

void main()
{
    float factor = cos(radians(90.0 * own_force.z));
    float hardness = clamp(factor * factor + 0.2, 0.0, 1.0);
    vec2 force = normalize(own_force.xy) - own_force.xy;
    color = vec4(force.xy * factor, 0.0, hardness);
}