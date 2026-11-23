#include "circle_unit.hpp"

#include <core/resource/library/shader_library.hpp>
#include <core/resource/types/shader.hpp>
#include <core/context/context.hpp>
#include <core/draw/bindable.hpp>
#include <core/draw/screen.hpp>
#include <core/glwrappers/circle_surface.hpp>
#include <core/glwrappers/vertex_buffer.hpp>

namespace
{
    using namespace liqelligence;

    struct circle_description
    {
        fvector2d position;
        float radius = 0.f;
        float rotation = 0.f;
    };
}

template<> struct liqelligence::core::gl::vertex_buffer_types<circle_description> {
    using underlying_type = float;
    static constexpr GLenum gl_value_type = GL_FLOAT;
};

namespace liqelligence::core::draw
{
    circle_unit::circle_unit(fvector2d center, float radius, float rotation, color_vector color)
        : _center(center)
        , _radius(radius)
        , _rotation(rotation)
        , _color(color)
    {
    }

    fvector2d circle_unit::get_center() const
    {
        return _center;
    }

    float circle_unit::get_radius() const
    {
        return _radius;
    }

    float circle_unit::get_rotation() const
    {
        return _rotation;
    }

    color_vector circle_unit::get_color() const
    {
        return _color;
    }

    circle_unit::hash_t circle_unit::get_hash() const
    {
        return std::hash<color_vector>{}(_color);
    }

    std::generator<const action&> flush(const std::vector<circle_unit>& units)
    {
        if (units.empty()) {
            co_return;
        }

        co_yield lambda_action([&units](settings settings)
            {
                const auto shader = core::context::get<core::resource::library>().get<core::resource::shader_library>().find("circle_basic");
                if (!shader) {
                    return;
                }

                scoped_bind binded_shader(*shader);
                context::get<screen>().fill_uniforms(*binded_shader);

                const auto& unit = units.front();
                binded_shader->set_uniform("u_color", unit.get_color());

                gl::circle_surface surface;
                scoped_bind binded_surface(surface);

                gl::vertex_buffer<circle_description, GL_ARRAY_BUFFER> descriptions_buffer(
                    {
                        {.index = 2u, .divisor = 1u, .dimension = 2u},
                        {.index = 3u, .divisor = 1u, .dimension = 1u, .offset = 2u},
                        {.index = 4u, .divisor = 1u, .dimension = 1u, .offset = 3u}
                    });
                scoped_bind binded_descriptions_buffer(descriptions_buffer);

                const auto descriptions = units
                    | std::views::transform([](const auto& it)
                        {
                            return circle_description{ it.get_center(), it.get_radius(), it.get_rotation() };
                        })
                    | std::ranges::to<std::vector>();

                binded_descriptions_buffer->write_data(descriptions, GL_STREAM_DRAW);

                glDrawArraysInstanced(binded_surface->get_draw_mode(), 0, binded_surface->get_vertex_count(), units.size());
            });
    }
}
