#include "texture.hpp"

namespace liqelligence::core::gl
{
    texture::texture(uvector2d size, GLenum format)
        : _format(format)
        , _size(size)
    {
        glCreateTextures(GL_TEXTURE_2D, 1, &_handle);
        if (_handle) {
            glTextureStorage2D(_handle, 1, format, size.x, size.y);
            glTextureParameteri(_handle, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTextureParameteri(_handle, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            glTextureParameteri(_handle, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTextureParameteri(_handle, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        }
    }

    texture::texture(uvector2d size, GLenum format, std::vector<uint8_t>&& data)
        : texture(size, format)
    {
        if (_handle) {
            glTextureSubImage2D(_handle, 0, 0, 0, size.x, size.y, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
        }
    }

    texture::texture(texture&& other) noexcept
    {
        *this = std::move(other);
    }

    texture::~texture()
    {
        destroy();
    }

    texture& texture::operator=(texture&& other) noexcept
    {
        destroy();
        _handle = std::exchange(other._handle, 0u);
        _size = std::exchange(other._size, {});

        return *this;
    }

    uvector2d texture::get_size() const
    {
        return _size;
    }

    GLuint texture::get_handle() const
    {
        return _handle;
    }

    void texture::bind(bind_settings settings) const
    {
        switch (settings.mode) {
        case bind_mode::sample: {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, _handle);
            break;
        }
        case bind_mode::bind: {
            glBindImageTexture(settings.index, _handle, 0, GL_FALSE, 0, settings.access, _format);
            break;
        }
        case bind_mode::read: {
            glBindTexture(GL_TEXTURE_2D, _handle);
            break;
        }
        }
    }

    void texture::unbind(bind_settings settings) const
    {
        switch (settings.mode) {
        case bind_mode::sample: {
            glBindTexture(GL_TEXTURE_2D, 0u);
            break;
        }
        case bind_mode::bind: {
            glBindImageTexture(settings.index, 0u, 0, GL_FALSE, 0, settings.access, _format);
            break;
        }
        case bind_mode::read: {
            glBindTexture(GL_TEXTURE_2D, 0u);
            break;
        }
        }
    }

    texture::operator bool() const
    {
        return !!_handle;
    }

    void texture::destroy()
    {
        if (_handle) {
            glDeleteTextures(1u, &_handle);
        }
    }
}
