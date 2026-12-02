#version 430 core

layout(location = 0) in vec2 pos;
layout(location = 1) in vec2 offset;
layout(location = 2) in vec3 own_force;
layout(location = 3) flat in int id;

layout(rgba8, binding = 1) uniform readonly image2D input_image;
layout(rgba32f, binding = 2) uniform writeonly image2D output_image;

void main()
{
    vec2 force = normalize(own_force.xy) - own_force.xy;

    vec2 own_force_packed = (force.xy + vec2(1.0, 1.0)) * 0.25;
    vec4 own_color = vec4(own_force_packed, 0.0, cos(radians(90.0 * own_force.z)) * 0.5);

    vec4 forces = (imageLoad(input_image, ivec2(gl_FragCoord.xy)) - own_color) * 2.0;

    vec4 output_color = forces;
    output_color.b = float(id) / 10000.0;

    vec2 output_pos = gl_FragCoord.xy - pos + offset;
    imageStore(output_image, ivec2(output_pos), output_color);
}
