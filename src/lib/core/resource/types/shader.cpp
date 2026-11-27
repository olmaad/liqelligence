#include "shader.hpp"

#include <core/resource/library/shader_library.hpp>
#include <core/resource/library/library.hpp>
#include <core/context/context.hpp>

#define DEFINE_UNIFORM_SETTER(type, ...) \
    void shader::set_uniform(std::string_view name, type value) const \
    { \
        if (const auto uniform = find_uniform(name); uniform >= 0) { \
            __VA_ARGS__; \
        } \
    }

namespace liqelligence::core::resource
{
    DEFINE_UNIFORM_SETTER(int, glUniform1i(uniform, value));
    DEFINE_UNIFORM_SETTER(bool, glUniform1i(uniform, static_cast<int>(value)));
    DEFINE_UNIFORM_SETTER(float, glUniform1f(uniform, value));
    DEFINE_UNIFORM_SETTER(vector2d, glUniform2i(uniform, value.x, value.y));
    DEFINE_UNIFORM_SETTER(vector3d, glUniform3i(uniform, value.x, value.y, value.z));
    DEFINE_UNIFORM_SETTER(vector4d, glUniform4i(uniform, value.x, value.y, value.z, value.w));
    DEFINE_UNIFORM_SETTER(fvector2d, glUniform2f(uniform, value.x, value.y));
    DEFINE_UNIFORM_SETTER(fvector3d, glUniform3f(uniform, value.x, value.y, value.z));
    DEFINE_UNIFORM_SETTER(fvector4d, glUniform4f(uniform, value.x, value.y, value.z, value.w));

    shader::shader(std::vector<uint8_t>&& fragment_code, std::vector<uint8_t>&& vertex_code)
        : _handle(create_program(fragment_code, vertex_code))
    {
    }

    shader::~shader()
    {
        if (_handle) {
            glDeleteProgram(_handle);
        }
    }

    bool shader::valid() const
    {
        if (_handle) {
            glValidateProgram(_handle);

            GLint result = GL_FALSE;
            glGetProgramiv(_handle, GL_VALIDATE_STATUS, &result);

            return !!result;
        }

        return false;
    }

    GLuint shader::get_handle() const
    {
        return _handle;
    }

    void shader::bind() const
    {
        if (_handle) {
            glUseProgram(_handle);
        }
    }

    void shader::unbind() const
    {
        if (_handle) {
            glUseProgram(0u);
        }
    }

    GLuint shader::create_program(const std::vector<uint8_t>& fragment_code, const std::vector<uint8_t>& vertex_code)
    {
        GLuint handle{};

        auto fragment_handle = compile(type::fragment, fragment_code);
        auto vertex_handle = compile(type::vertex, vertex_code);

        if (fragment_handle && vertex_handle) {
            handle = glCreateProgram();

            glAttachShader(handle, fragment_handle);
            glAttachShader(handle, vertex_handle);
            glLinkProgram(handle);

            GLint result = GL_FALSE;
            glGetProgramiv(handle, GL_LINK_STATUS, &result);

            if (!result) {
                glDeleteProgram(handle);
                handle = {};
            }
        }

        glDeleteShader(fragment_handle);
        glDeleteShader(vertex_handle);

        return handle;
    }

    GLuint shader::compile(type type, const std::vector<uint8_t>& code)
    {
        GLuint handle = glCreateShader(static_cast<GLenum>(type));
        if (!handle) {
            return {};
        }

        auto source_code = reinterpret_cast<const GLchar*>(code.data());
        auto source_size = static_cast<GLint>(code.size());

        glShaderSource(handle, 1, &source_code, &source_size);
        glCompileShader(handle);

        GLint compile_result = GL_FALSE;
        glGetShaderiv(handle, GL_COMPILE_STATUS, &compile_result);

        if (!compile_result) {
            return {};
        }

        return handle;
    }

    GLint shader::find_uniform(std::string_view name) const
    {
        return _handle ? glGetUniformLocation(_handle, name.data()) : -1;
    }

    template<>
    std::shared_ptr<shader> find(const std::string& name)
    {
        const auto& shaders = context::get<library>().get<shader_library>();
        return shaders.find(name);
    }
}
