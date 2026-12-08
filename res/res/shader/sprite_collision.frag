#version 330 core

in vec2 uv;
in mat2 rotation;

uniform sampler2D u_sprite;

out vec4 color;

void main()
{
    vec4 sprite_color = texture(u_sprite, uv);
    if (sprite_color.a == 0.0) {
        discard;
    }
    else {
        vec2 force = (sprite_color.xy * 2.0 - vec2(1.0)) * rotation;
        color = vec4(force.x, force.y, 0.0, 10.0);
    }
}
