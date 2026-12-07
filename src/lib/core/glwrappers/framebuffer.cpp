#include "framebuffer.hpp"

#include <core/draw/screen.hpp>
#include <core/resource/library/framebuffer_library.hpp>
#include <core/resource/library/library.hpp>
#include <core/context/context.hpp>

namespace liqelligence::core::gl
{
    framebuffer::framebuffer(uvector2d size)
        : _texture(size, GL_RGBA32F, color_vector{})
        , _size(size)
    {
        if (!_texture) {
            return;
        }

        glCreateFramebuffers(1, &_handle);
        if (_handle) {
            glNamedFramebufferTexture(_handle, GL_COLOR_ATTACHMENT0, _texture.get_handle(), 0);

            constexpr std::array<GLenum, 1> output_buffers{ GL_COLOR_ATTACHMENT0 };
            glNamedFramebufferDrawBuffers(_handle, 1, output_buffers.data());
        }
    }

    framebuffer::framebuffer(framebuffer&& other) noexcept
        : _size(other._size)
        , _texture(std::move(other._texture))
    {
        destroy();

        _handle = std::exchange(other._handle, 0u);
    }

    framebuffer::~framebuffer()
    {
        destroy();
    }

    framebuffer& framebuffer::operator=(framebuffer&& other) noexcept
    {
        destroy();

        _size = other._size;
        _handle = std::exchange(other._handle, 0u);
        _texture = std::move(other._texture);

        return *this;
    }

    uvector2d framebuffer::get_size() const
    {
        return _size;
    }

    GLuint framebuffer::get_handle() const
    {
        return _handle;
    }

    const texture& framebuffer::get_texture() const
    {
        return _texture;
    }

    void framebuffer::clear()
    {
        glClearColor(0.f, 0.f, 0.f, 0.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    }

    void framebuffer::bind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, _handle);
        context::get<draw::screen>().push_surface(draw::surface{ .size = _size });
    }

    void framebuffer::unbind() const
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0u);
        context::get<draw::screen>().pop_surface();
    }

    framebuffer::operator bool() const
    {
        return _handle && _texture;
    }

    void framebuffer::destroy()
    {
        if (_handle) {
            glDeleteFramebuffers(1, &_handle);
        }
    }
}

namespace liqelligence::core::resource
{
    template<>
    std::shared_ptr<gl::framebuffer> find(const std::string& name)
    {
        const auto& framebuffers = context::get<library>().get<framebuffer_library>();
        return framebuffers.find(name);
    }
}
