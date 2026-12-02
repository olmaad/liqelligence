#pragma once

#include <gl/glew.h>

namespace liqelligence::core::draw
{
    template<typename t_value>
    class shader_storage_buffer
    {
    public:
        enum class bind_mode : int8_t
        {
            use = 0,
            write
        };

        struct bind_settings
        {
            bind_mode mode = bind_mode::use;
            GLuint index = 0u;
        };

    public:
        shader_storage_buffer()
        {
            glGenBuffers(1u, &_handle);
        }

        ~shader_storage_buffer() noexcept
        {
            if (_handle) {
                glDeleteBuffers(1u, &_handle);
            }
        }

        void bind(bind_settings settings = {}) const
        {
            if (!_handle) {
                return;
            }

            switch (settings.mode) {
            case bind_mode::use: {
                glBindBufferBase(GL_SHADER_STORAGE_BUFFER, settings.index, _handle);
                break;
            }
            case bind_mode::write: {
                glBindBuffer(GL_SHADER_STORAGE_BUFFER, _handle);
                break;
            }
            }
        }

        void unbind(bind_settings settings = {}) const
        {
            if (!_handle) {
                return;
            }

            switch (settings.mode) {
            case bind_mode::use: {
                glBindBufferBase(GL_SHADER_STORAGE_BUFFER, settings.index, 0u);
                break;
            }
            case bind_mode::write: {
                glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0u);
                break;
            }
            }

        }

        void write_data(const std::vector<t_value>& data, GLenum usage) const
        {
            if (!_handle) {
                return;
            }

            glBufferData(GL_SHADER_STORAGE_BUFFER, data.size() * sizeof(t_value), data.data(), usage);
        }

    private:
        GLuint _handle = 0u;

    };
}
