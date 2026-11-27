#pragma once

#include <gl/glew.h>
#include <core/resource/getter.hpp>
#include <core/math/types.hpp>

#define DECLARE_UNIFORM_SETTER(type) void set_uniform(std::string_view name, type value) const;

namespace liqelligence::core::resource
{
    class shader
    {
    public:
        enum class type
        {
            fragment = GL_FRAGMENT_SHADER,
            vertex = GL_VERTEX_SHADER
        };

    public:
        shader(std::vector<uint8_t>&& fragment_code, std::vector<uint8_t>&& vertex_code);
        ~shader();

        bool valid() const;
        GLuint get_handle() const;

        void bind() const;
        void unbind() const;

        DECLARE_UNIFORM_SETTER(int);
        DECLARE_UNIFORM_SETTER(bool);
        DECLARE_UNIFORM_SETTER(float);
        DECLARE_UNIFORM_SETTER(vector2d);
        DECLARE_UNIFORM_SETTER(vector3d);
        DECLARE_UNIFORM_SETTER(vector4d);
        DECLARE_UNIFORM_SETTER(fvector2d);
        DECLARE_UNIFORM_SETTER(fvector3d);
        DECLARE_UNIFORM_SETTER(fvector4d);

    private:
        static GLuint create_program(const std::vector<uint8_t>& fragment_code, const std::vector<uint8_t>& vertex_code);
        static GLuint compile(type type, const std::vector<uint8_t>& code);
        GLint find_uniform(std::string_view name) const;

    private:
        GLuint _handle = 0u;

    };

    template<>
    std::shared_ptr<shader> find(const std::string& name);
}

#undef DECLARE_UNIFORM_SETTER
