#version 330 core

in float strength;

uniform vec4 u_color;

out vec4 color;

void main()
{
    color = u_color * strength;
}