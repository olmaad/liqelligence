#pragma once

#include <gl/glew.h>
#include <core/glwrappers/texture.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::gl
{
    class framebuffer
    {
    public:
        framebuffer(uvector2d size);
        ~framebuffer();

        void bind() const;
        void unbind() const;

        operator bool() const;

    private:
        GLuint _handle = 0u;
        texture _texture;

    };
}
