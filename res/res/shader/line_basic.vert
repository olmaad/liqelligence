#version 330 core

layout(location = 0) in vec2 a_surface_pos;

uniform vec2 u_screen_size;

void main()
{
    vec2 pos_normalized = a_surface_pos * 2.0 / u_screen_size;

    gl_Position = vec4(pos_normalized, 0.0, 1.0);
}
