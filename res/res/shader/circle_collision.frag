#version 330 core

in vec3 force;

out vec4 color;

void main()
{
    vec2 force_packed = (force.xy + vec2(1.0, 1.0)) * 0.5;
    color = vec4(force_packed.x, force_packed.y, 0.0, force.z);
}