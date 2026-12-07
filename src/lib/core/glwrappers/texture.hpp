#pragma once

#include <core/math/types.hpp>
#include <gl/glew.h>

namespace liqelligence::core::gl
{
    class texture
    {
    public:
        enum class bind_mode : int8_t
        {
            sample = 0,
            bind,
            read
        };

        struct bind_settings
        {
            bind_mode mode = bind_mode::sample;
            uint8_t index = 0;
            GLenum access = 0;
        };

    public:
        texture(uvector2d size, GLenum format, color_vector fill);
        texture(uvector2d size, GLenum format, std::vector<uint8_t>&& data);
        texture(const texture&) = delete;
        texture(texture&& other) noexcept;
        ~texture();

        texture& operator=(const texture&) = delete;
        texture& operator=(texture&& other) noexcept;

        uvector2d get_size() const;
        GLuint get_handle() const;

        void bind(bind_settings settings = {}) const;
        void unbind(bind_settings settings = {}) const;

        std::vector<fvector4d> read_pixels() const;

        operator bool() const;

    private:
        texture(uvector2d size, GLenum format);

        void destroy();

    private:
        GLenum _format = 0u;
        GLuint _handle = 0u;
        uvector2d _size;

    };
}