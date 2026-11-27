#pragma once

#include <gl/glew.h>
#include <core/glwrappers/texture.hpp>
#include <core/resource/getter.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::gl
{
    class framebuffer
    {
    public:
        framebuffer(uvector2d size);
        framebuffer(const framebuffer&) = delete;
        framebuffer(framebuffer&& other) noexcept;
        ~framebuffer();

        framebuffer& operator=(const framebuffer&) = delete;
        framebuffer& operator=(framebuffer&& other) noexcept;

        uvector2d get_size() const;
        GLuint get_handle() const;
        const texture& get_texture() const;

        void clear();
        void bind() const;
        void unbind() const;

        operator bool() const;

    private:
        void destroy();

    private:
        uvector2d _size;

        GLuint _handle = 0u;
        texture _texture;
    };
}

namespace liqelligence::core::resource
{
    template<>
    std::shared_ptr<gl::framebuffer> find(const std::string& name);
}
