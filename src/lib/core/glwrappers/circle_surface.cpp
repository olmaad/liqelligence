#include "circle_surface.hpp"

#include <core/draw/bindable.hpp>
#include <core/math/math.hpp>

namespace liqelligence::core::gl
{
    circle_surface::circle_surface(size_t segments)
        : _segments(segments)
        , _array(
            {
                {.index = 0u, .dimension = 2u, .offset = 0u},
                {.index = 1u, .dimension = 2u, .offset = 2u}
            })
    {
        draw::scoped_bind binded_array(_array);

        std::vector<fvector4d> vertices;
        vertices.reserve(segments + 2u);
        vertices.emplace_back(fvector4d{ 0.f, 0.f, 0.f, 0.f });
        vertices.emplace_back(fvector4d{ 1.f, 0.f, 1.f, 0.f });

        for (size_t it = 1u; it <= segments; ++it) {
            const auto angle = math::fpi * 2.0f * it / segments;
            const auto x = math::cos(angle);
            const auto y = math::sin(angle);

            vertices.emplace_back(fvector4d{ x, y, x, y });
        }

        binded_array->get_buffer().write_data(vertices, GL_STATIC_DRAW);
    }

    size_t circle_surface::get_vertex_count() const
    {
        return _segments + 2u;
    }

    GLenum circle_surface::get_draw_mode() const
    {
        return GL_TRIANGLE_FAN;
    }

    void circle_surface::bind() const
    {
        _array.bind();
    }

    void circle_surface::unbind() const
    {
        _array.unbind();
    }
}
