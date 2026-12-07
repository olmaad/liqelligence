#version 430 core

layout(location = 0) in vec2 a_surface_pos;
layout(location = 1) in vec2 a_surface_uv;
layout(location = 2) in vec2 a_pos;
layout(location = 3) in float a_radius;
layout(location = 4) in float a_rotation;

layout(std430, binding = 5) readonly buffer Positions
{
    vec2 offsets[];
};

layout(std430, binding = 6) readonly buffer IDs
{
    int ids[];
};

uniform vec2 u_screen_size;

flat out vec2 pos;
flat out vec2 offset;
out vec3 own_force;
flat out int id;

void main()
{
    pos = a_pos + u_screen_size * 0.5;
    offset = offsets[gl_InstanceID];

    own_force.xy = a_surface_pos;
    own_force.z = length(a_surface_pos);

    id = ids[gl_InstanceID];

    vec2 pos_normalized = (a_pos + a_surface_pos * a_radius) * 2.0 / u_screen_size;
    gl_Position = vec4(pos_normalized, 0.0, 1.0);
}
