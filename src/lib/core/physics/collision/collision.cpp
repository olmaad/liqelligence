#include "collision.hpp"

#include <core/component/interface/i_collision_component.hpp>
#include <core/resource/library/framebuffer_library.hpp>
#include <core/resource/library/library.hpp>
#include <core/glwrappers/vertex_buffer.hpp>
#include <core/glwrappers/framebuffer.hpp>
#include <core/context/context.hpp>
#include <core/draw/shader_storage_buffer.hpp>
#include <core/draw/bindable.hpp>
#include <core/draw/drawer.hpp>
#include <core/math/math.hpp>

namespace liqelligence::core::physics::collision
{
    system::system()
    {
        auto& framebuffers = context::get<resource::library>().get<resource::framebuffer_library>();
        framebuffers.add_fullscreen("_collision");
    }

    system::~system() noexcept
    {
        auto& framebuffers = context::get<resource::library>().get<resource::framebuffer_library>();
        framebuffers.remove("_collision");
    }

    void system::calculate_collisions(const std::vector<std::reference_wrapper<component::i_collision_component>>& components)
    {
        prepare_collision_map(components);

        const auto& [texture, offsets] = prepare_force_texture(components);

        if (!texture.get_size().x || !texture.get_size().y) {
            return;
        }

        std::vector<float> pixels(texture.get_size().x * texture.get_size().y * 4);

        {
            draw::scoped_bind binded_texture(texture, gl::texture::bind_settings{ .mode = gl::texture::bind_mode::read });
            glGetTexImage(
                GL_TEXTURE_2D,
                0,
                GL_RGBA,
                GL_FLOAT,
                pixels.data()
            );
        }

        std::vector<fvector3d> forces(components.size() + 2u, fvector3d{});

        for (size_t it = 0u; it < pixels.size(); it += 4u) {
            fvector4d pixel(
                pixels.at(it),
                pixels.at(it + 1u),
                pixels.at(it + 2u),
                pixels.at(it + 3u));

            if (math::equal(pixel.a, 0.f)) {
                continue;
            }

            size_t id = std::round(pixel.b * 10000.f);

            auto force = fvector2d{ pixel.x, pixel.y } *2.f - fvector2d{ 1.f, 1.f };
            force = force * pixel.a;

            forces[id] += fvector3d{ force.x, force.y, 1.f };
        }

        for (auto& it : forces) {
            if (!it.z) {
                continue;
            }

            it = fvector3d(it.x / it.z, it.y / it.z, it.z);
        }

        for (size_t it = 0u; it < components.size(); ++it) {
            const auto& force = forces.at(it);

            auto& component = components.at(it).get();
            component.apply_collision_force(fvector2d{ force.x, force.y });
        }
    }

    void system::prepare_collision_map(const std::vector<std::reference_wrapper<component::i_collision_component>>& components)
    {
        if (components.empty()) {
            return;
        }

        const auto collision_buffer = resource::find<gl::framebuffer>("_collision");
        if (!collision_buffer) {
            return;
        }

        glBlendEquation(GL_FUNC_ADD);
        glBlendFunc(GL_ONE, GL_ONE);

        for (const auto& it : components) {
            it.get().draw_collision();
        }

        context::get<draw::drawer>().flush({ .pass_type = draw::pass::blend }, *collision_buffer, true);

        glBlendEquation(GL_FUNC_ADD);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    std::tuple<gl::texture, std::vector<fvector2d>> system::prepare_force_texture(const std::vector<std::reference_wrapper<component::i_collision_component>>& components)
    {
        fvector2d force_texture_size;

        std::vector<float> x_offsets;
        x_offsets.reserve(components.size());

        for (const auto& it : components) {
            const auto box = it.get().get_bounding_box();

            x_offsets.emplace_back(force_texture_size.x + box.x * 0.5f);

            force_texture_size.x += box.x;
            force_texture_size.y = std::max(force_texture_size.y, box.y);
        }

        auto offsets = x_offsets
            | std::views::transform([middle = force_texture_size.y * 0.5](float it) { return fvector2d{ it, middle }; })
            | std::ranges::to<std::vector>();

        gl::texture collision_force_texture(uvector2d{ force_texture_size }, GL_RGBA32F);

        const auto collision_buffer = resource::find<gl::framebuffer>("_collision");
        if (!collision_buffer) {
            return std::make_tuple(std::move(collision_force_texture), std::move(offsets));
        }

        draw::scoped_bind binded_collision_texture(collision_buffer->get_texture(), gl::texture::bind_settings{
            .mode = gl::texture::bind_mode::bind,
            .index = 1u,
            .access = GL_READ_ONLY });

        draw::scoped_bind binded_collision_force_texture(collision_force_texture, gl::texture::bind_settings{
            .mode = gl::texture::bind_mode::bind,
            .index = 2u,
            .access = GL_WRITE_ONLY });

        for (size_t it = 0u; it < components.size(); ++it) {
            const auto& component = components.at(it).get();
            component.draw_collision_force(it, offsets.at(it));
        }

        context::get<draw::drawer>().flush({ .pass_type = draw::pass::blend });

        return std::make_tuple(std::move(collision_force_texture), std::move(offsets));
    }
}