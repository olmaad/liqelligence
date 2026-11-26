#pragma once

#include <gl/glew.h>
#include <core/glwrappers/vertex_array.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::gl
{
    class rect_surface
    {
    public:
        rect_surface(bvector2d flip = {});

        size_t get_vertex_count() const;
        GLenum get_draw_mode() const;

        void bind() const;
        void unbind() const;

    private:
        static std::vector<fvector4d> build_vertices(bvector2d flip);

    private:
        vertex_array<fvector4d, GL_ARRAY_BUFFER> _array;

    };
}
