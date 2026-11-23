#pragma once

#include <gl/glew.h>
#include <core/glwrappers/vertex_array.hpp>

namespace liqelligence::core::gl
{
    class rect_surface
    {
    public:
        rect_surface();

        size_t get_vertex_count() const;
        GLenum get_draw_mode() const;

        void bind() const;
        void unbind() const;

    private:
        vertex_array<fvector4d, GL_ARRAY_BUFFER> _array;

    };
}
