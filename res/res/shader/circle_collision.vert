#version 330 core

layout(location = 0) in vec2 a_surface_pos;
layout(location = 1) in vec2 a_surface_uv;
layout(location = 2) in vec2 a_pos;
layout(location = 3) in float a_radius;
layout(location = 4) in float a_rotation;

uniform vec2 u_screen_size;

out vec3 force;

void main()
{
    vec2 pos_normalized = (a_pos * 2.0 + a_surface_pos * a_radius) / u_screen_size;

    gl_Position = vec4(pos_normalized, 0.0, 1.0);

    force.xy = a_surface_pos;
    force.z = cos(radians(clamp(90.0 * length(a_surface_pos), 0.0, 90.0)));
}
