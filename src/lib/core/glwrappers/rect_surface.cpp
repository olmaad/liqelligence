#include "rect_surface.hpp"

#include <core/draw/bindable.hpp>
#include <core/math/types.hpp>

namespace
{
    using namespace liqelligence;

    const std::vector<fvector4d> vertices
    {
        {0.f, 0.f, 0.f, 0.f},
        {1.f, 0.f, 1.f, 0.f},
        {1.f, 1.f, 1.f, 1.f},
        {0.f, 0.f, 0.f, 0.f},
        {1.f, 1.f, 1.f, 1.f},
        {0.f, 1.f, 0.f, 1.f}
    };
}

namespace liqelligence::core::gl
{
    rect_surface::rect_surface()
        : _array(
            {
                {.index = 0u, .dimension = 2u, .offset = 0u},
                {.index = 1u, .dimension = 2u, .offset = 2u}
            })
    {
        draw::scoped_bind binded_array(_array);

        binded_array->get_buffer().write_data(vertices, GL_STATIC_DRAW);
    }

    size_t rect_surface::get_vertex_count() const
    {
        return vertices.size();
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
}
