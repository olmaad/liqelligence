#pragma once

#include <gl/glew.h>
#include <core/glwrappers/vertex_array.hpp>

namespace liqelligence::core::gl
{
    class circle_surface
    {
    public:
        circle_surface(size_t segments = 32u);

        size_t get_vertex_count() const;
        GLenum get_draw_mode() const;

        void bind() const;
        void unbind() const;

    private:
        size_t _segments = 0u;
        vertex_array<fvector4d, GL_ARRAY_BUFFER> _array;

    };
}
