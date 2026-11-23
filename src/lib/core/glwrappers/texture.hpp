#pragma once

#include <core/math/types.hpp>
#include <gl/glew.h>

namespace liqelligence::core::gl
{
    class texture
    {
    public:
        texture(uvector2d size);
        texture(uvector2d size, std::vector<uint8_t>&& data);
        texture(const texture&) = delete;
        texture(texture&& other) noexcept;
        ~texture();

        texture& operator=(const texture&) = delete;
        texture& operator=(texture&& other) noexcept;

        GLuint get_handle() const;

        void bind() const;
        void unbind() const;

        operator bool() const;

    private:
        void destroy();

    private:
        GLuint _handle = 0u;

    };
}