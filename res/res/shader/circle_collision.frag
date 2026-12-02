#version 330 core

in vec3 own_force;

out vec4 color;

void main()
{
    vec2 force = normalize(own_force.xy) - own_force.xy;

    vec2 own_force_packed = (force.xy + vec2(1.0, 1.0)) * 0.25;
    color = vec4(own_force_packed, 0.0, cos(radians(90.0 * own_force.z)) * 0.5);
}