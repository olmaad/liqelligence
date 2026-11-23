#version 330 core

layout(location = 0) in vec2 a_surface_pos;
layout(location = 1) in vec2 a_surface_uv;
layout(location = 2) in vec2 a_pos;
layout(location = 3) in vec2 a_size;
layout(location = 4) in float a_rotation;

uniform vec2 u_screen_size;

out vec2 uv;

void main()
{
    uv = a_surface_uv;

    float rotation_cos = cos(a_rotation);
    float rotation_sin = sin(a_rotation);

    mat2 rotation = mat2(
        rotation_cos, rotation_sin,
        -rotation_sin, rotation_cos
    );

    vec2 pos_pixel = a_pos + a_size * vec2(1.0, -1.0) * (a_surface_pos - vec2(0.5, 0.5)) * rotation;
    vec2 pos_normalized = pos_pixel * 2.0 / u_screen_size;

    gl_Position = vec4(pos_normalized, 0.0, 1.0);
}
