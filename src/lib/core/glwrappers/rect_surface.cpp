#include "rect_surface.hpp"

#include <core/draw/bindable.hpp>
#include <core/math/types.hpp>

namespace
{
    using namespace liqelligence;
}

namespace liqelligence::core::gl
{
    rect_surface::rect_surface(bvector2d flip)
        : _array(
            {
                {.index = 0u, .dimension = 2u, .offset = 0u},
                {.index = 1u, .dimension = 2u, .offset = 2u}
            })
    {
        draw::scoped_bind binded_array(_array);

        const auto vertices = build_vertices(flip);
        binded_array->get_buffer().write_data(vertices, GL_STATIC_DRAW);
    }

    size_t rect_surface::get_vertex_count() const
    {
        return 6u;
    }

    GLenum rect_surface::get_draw_mode() const
    {
        return GL_TRIANGLES;
    }

    void rect_surface::bind() const
    {
        _array.bind();
    }

    void rect_surface::unbind() const
    {
        _array.unbind();
    }

    std::vector<fvector4d> rect_surface::build_vertices(bvector2d flip)
    {
        const auto x = flip.x ? fvector2d{ 1.f, 0.f } : fvector2d{ 0.f, 1.f };
        const auto y = flip.y ? fvector2d{ 1.f, 0.f } : fvector2d{ 0.f, 1.f };

        return std::vector<fvector4d> {
            { 0.f, 0.f, x.x, y.x },
            { 1.f, 0.f, x.y, y.x },
            { 1.f, 1.f, x.y, y.y },
            { 0.f, 0.f, x.x, y.x },
            { 1.f, 1.f, x.y, y.y },
            { 0.f, 1.f, x.x, y.y }
        };
    }
}
