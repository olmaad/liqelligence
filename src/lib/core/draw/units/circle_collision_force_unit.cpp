#include "circle_collision_force_unit.hpp"

#include <core/resource/types/shader.hpp>
#include <core/context/context.hpp>
#include <core/draw/shader_storage_buffer.hpp>
#include <core/draw/bindable.hpp>
#include <core/draw/screen.hpp>
#include <core/glwrappers/circle_surface.hpp>
#include <core/glwrappers/vertex_buffer.hpp>

namespace
{
    using namespace liqelligence;

    struct circle_description
    {
        fvector2d position;
        float radius = 0.f;
        float rotation = 0.f;
    };
}

template<> struct liqelligence::core::gl::vertex_buffer_types<circle_description> {
    using underlying_type = float;
    static constexpr GLenum gl_value_type = GL_FLOAT;
};

namespace liqelligence::core::draw
{
    circle_collision_force_unit::circle_collision_force_unit(data i_data)
        : _data(std::move(i_data))
    {
    }

    circle_collision_force_unit::hash_t circle_collision_force_unit::get_hash() const
    {
        return {};
    }

    const circle_collision_force_unit::data& circle_collision_force_unit::get_data() const
    {
        return _data;
    }

    std::generator<const action&> flush(const std::vector<circle_collision_force_unit>& units)
    {
        if (units.empty()) {
            co_return;
        }

        co_yield lambda_action([&units](settings settings)
            {
                const auto shader = resource::find<resource::shader>("circle_force");
                if (!shader) {
                    return;
                }

                const auto& unit = units.front();

                scoped_bind binded_shader(*shader);
                context::get<screen>().fill_uniforms(*binded_shader);

                gl::circle_surface surface;
                scoped_bind binded_surface(surface);

                gl::vertex_buffer<circle_description, GL_ARRAY_BUFFER> descriptions_buffer(
                    {
                        {.index = 2u, .divisor = 1u, .dimension = 2u},
                        {.index = 3u, .divisor = 1u, .dimension = 1u, .offset = 2u},
                        {.index = 4u, .divisor = 1u, .dimension = 1u, .offset = 3u}
                    });
                scoped_bind binded_descriptions_buffer(descriptions_buffer);

                const auto descriptions = units
                    | std::views::transform([](const auto& it)
                        {
                            const auto& data = it.get_data();
                            return circle_description{ data.center, data.radius, data.rotation };
                        })
                    | std::ranges::to<std::vector>();

                binded_descriptions_buffer->write_data(descriptions, GL_STREAM_DRAW);

                const auto outputs = units
                    | std::views::transform([](const auto& it)
                        {
                            const auto& data = it.get_data();
                            return data.output_center;
                        })
                    | std::ranges::to<std::vector>();

                using outputs_buffer_type = shader_storage_buffer<fvector2d>;
                outputs_buffer_type outputs_buffer;

                {
                    scoped_bind binded_outputs_buffer(outputs_buffer, outputs_buffer_type::bind_settings{ .mode = outputs_buffer_type::bind_mode::write });
                    binded_outputs_buffer->write_data(outputs, GL_STREAM_DRAW);
                }

                const auto ids = units
                    | std::views::transform([](const auto& it)
                        {
                            const auto& data = it.get_data();
                            return static_cast<int>(data.id);
                        })
                    | std::ranges::to<std::vector>();

                using ids_buffer_type = shader_storage_buffer<int>;
                ids_buffer_type ids_buffer;

                {
                    scoped_bind binded_ids_buffer(ids_buffer, ids_buffer_type::bind_settings{ .mode = ids_buffer_type::bind_mode::write });
                    binded_ids_buffer->write_data(ids, GL_STREAM_DRAW);
                }

                scoped_bind binded_outputs_buffer(outputs_buffer, outputs_buffer_type::bind_settings{ .index = 5u });
                scoped_bind binded_ids_buffer(ids_buffer, ids_buffer_type::bind_settings{ .index = 6u });

                glDrawArraysInstanced(binded_surface->get_draw_mode(), 0, binded_surface->get_vertex_count(), units.size());
            });
    }
}
