#include "sprite_unit.hpp"

#include <core/resource/types/sprite.hpp>
#include <core/resource/types/shader.hpp>
#include <core/glwrappers/vertex_buffer.hpp>
#include <core/glwrappers/rect_surface.hpp>
#include <core/context/context.hpp>
#include <core/draw/bindable.hpp>
#include <core/draw/screen.hpp>

namespace
{
    using namespace liqelligence;

    struct sprite_description
    {
        fvector2d position;
        fvector2d size;
        float rotation = 0.f;
    };
}

template<> struct liqelligence::core::gl::vertex_buffer_types<sprite_description> {
    using underlying_type = float;
    static constexpr GLenum gl_value_type = GL_FLOAT;
};

namespace liqelligence::core::draw
{
    sprite_unit::sprite_unit(fvector2d pos, vector2d size, float rotation, const resource::sprite& sprite, const resource::shader& shader)
        : _pos(pos)
        , _size(size)
        , _rotation(rotation)
        , _sprite(sprite)
        , _shader(shader)
    {
    }

    fvector2d sprite_unit::get_pos() const
    {
        return _pos;
    }

    vector2d sprite_unit::get_size() const
    {
        return _size;
    }

    float sprite_unit::get_rotation() const
    {
        return _rotation;
    }

    const resource::sprite& sprite_unit::get_sprite() const
    {
        return _sprite;
    }

    const resource::shader& sprite_unit::get_shader() const
    {
        return _shader;
    }

    sprite_unit::hash_t sprite_unit::get_hash() const
    {
        auto result = (static_cast<hash_t>(_sprite.get_texture().get_handle()) << sizeof(hash_t) * 4u) | _shader.get_handle();
        return result;
    }

    std::generator<const action&> flush(const std::vector<sprite_unit>& units)
    {
        if (units.empty()) {
            co_return;
        }

        co_yield lambda_action([&units](settings settings)
            {
                auto& unit = units.front();

                scoped_bind binded_shader(unit.get_shader());
                binded_shader->set_uniform("u_discard", settings.pass_type == pass::stencil);
                context::get<screen>().fill_uniforms(*binded_shader);

                scoped_bind binded_sprite(unit.get_sprite());

                gl::rect_surface surface;
                scoped_bind binded_surface(surface);

                gl::vertex_buffer<sprite_description, GL_ARRAY_BUFFER> descriptions_buffer(
                    {
                        {.index = 2u, .divisor = 1u, .dimension = 2u},
                        {.index = 3u, .divisor = 1u, .dimension = 2u, .offset = 2u},
                        {.index = 4u, .divisor = 1u, .dimension = 1u, .offset = 4u}
                    });
                scoped_bind binded_descriptions_buffer(descriptions_buffer);

                const auto descriptions = units
                    | std::views::transform([](const auto& it)
                        {
                            return sprite_description{ it.get_pos(), it.get_size(), it.get_rotation() };
                        })
                    | std::ranges::to<std::vector>();

                binded_descriptions_buffer->write_data(descriptions, GL_STREAM_DRAW);

                glDrawArraysInstanced(binded_surface->get_draw_mode(), 0, binded_surface->get_vertex_count(), units.size());
            });
    }
}
