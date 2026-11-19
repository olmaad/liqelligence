#include "line_unit.hpp"

#include <core/glwrappers/vertex_array.hpp>
#include <core/resource/library/shader_library.hpp>
#include <core/resource/types/shader.hpp>
#include <core/context/context.hpp>
#include <core/draw/bindable.hpp>
#include <core/draw/screen.hpp>
#include <gl/glew.h>

namespace liqelligence::core::draw
{
    line_unit::line_unit(fvector2d start, fvector2d end, color_vector color)
        : _start(start)
        , _end(end)
        , _color(color)
    {
    }

    fvector2d line_unit::get_start() const
    {
        return _start;
    }

    fvector2d line_unit::get_end() const
    {
        return _end;
    }

    color_vector line_unit::get_color() const
    {
        return _color;
    }

    line_unit::hash_t line_unit::get_hash() const
    {
        return std::hash<color_vector>{}(_color);
    }

    std::generator<const action&> flush(const std::vector<line_unit>& units)
    {
        if (units.empty()) {
            co_return;
        }

        co_yield lambda_action([&units](settings settings)
            {
                const auto shader = core::context::get<core::resource::library>().get<core::resource::shader_library>().find("line_basic");
                if (!shader) {
                    return;
                }

                scoped_bind binded_shader(*shader);

                context::get<screen>().fill_uniforms(*binded_shader);

                const auto& unit = units.front();
                binded_shader->set_uniform("u_color", unit.get_color());

                core::gl::vertex_array<fvector2d, GL_ARRAY_BUFFER> array({ {.index = 0u} });

                scoped_bind binded_array(array);

                const auto verticies = units
                    | std::views::transform([](const auto& it)
                        {
                            return std::array{ it.get_start(), it.get_end() };
                        })
                    | std::views::join
                    | std::ranges::to<std::vector>();

                binded_array->get_buffer().write_data(verticies, GL_STATIC_DRAW);

                glDrawArrays(GL_LINES, 0, units.size() * 2u);
            });
    }
}
