#version 330 core

in vec2 uv;

uniform sampler2D u_sprite;

out vec4 color;

void main()
{
    vec4 sprite_color = texture(u_sprite, uv);
    if (sprite_color.a == 0.0) {
        discard;
    }
    else {
        color = vec4(1.0, 1.0, 1.0, 1.0);
    }
}
