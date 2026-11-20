#include "framebuffer.hpp"

namespace liqelligence::core::gl
{
    framebuffer::framebuffer(uvector2d size)
        : _texture(size)
    {
        if (!_texture) {
            return;
        }

        glCreateFramebuffers(1, &_handle);
        if (_handle) {
            glFramebufferTexture(_handle, GL_COLOR_ATTACHMENT0, _texture.get_handle(), 0);

            constexpr std::array<GLenum, 1> output_buffers{ GL_COLOR_ATTACHMENT0 };
            glNamedFramebufferDrawBuffers(_handle, 1, output_buffers.data());
        }
    }

    framebuffer::~framebuffer()
    {
        if (_handle) {
            glDeleteFramebuffers(1, &_handle);
        }
    }

    void framebuffer::bind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, _handle);
    }

    void framebuffer::unbind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0u);
    }

    framebuffer::operator bool() const
    {
        return _handle && _texture;
    }
}
