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

namespace
{
    using namespace liqelligence;

    struct force_map
    {
        core::gl::texture texture;
        std::vector<fvector2d> offsets;
    };

    struct collision_data
    {
        core::component::i_collision_component& component;

        size_t count = 0u;

        fvector2d soft;
        size_t soft_count = 0u;
        fvector2d dense;
        size_t dense_count = 0u;
        fvector2d hard;
        size_t hard_count = 0u;
    };

    void prepare_collision_map(const std::vector<std::reference_wrapper<core::component::i_collision_component>>& components)
    {
        if (components.empty()) {
            return;
        }

        const auto collision_buffer = core::resource::find<core::gl::framebuffer>("_collision");
        if (!collision_buffer) {
            return;
        }

        glBlendEquation(GL_FUNC_ADD);
        glBlendFunc(GL_ONE, GL_ONE);

        for (const auto& it : components) {
            it.get().draw_collision();
        }

        core::context::get<core::draw::drawer>().flush({ .pass_type = core::draw::pass::blend }, *collision_buffer, true);

        glBlendEquation(GL_FUNC_ADD);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    force_map prepare_force_map(const core::physics::collision::component_ref_vector& components)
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

        force_map result{
            .texture = core::gl::texture(uvector2d{ force_texture_size }, GL_RGBA32F, color_vector{}),
            .offsets = x_offsets
                | std::views::transform([middle = force_texture_size.y * 0.5](float it) { return fvector2d{ it, middle }; })
                | std::ranges::to<std::vector>()
        };

        const auto collision_buffer = core::resource::find<core::gl::framebuffer>("_collision");
        if (!collision_buffer) {
            return result;
        }

        core::draw::scoped_bind binded_collision_texture(collision_buffer->get_texture(), core::gl::texture::bind_settings{
            .mode = core::gl::texture::bind_mode::bind,
            .index = 1u,
            .access = GL_READ_ONLY });

        core::draw::scoped_bind binded_collision_force_texture(result.texture, core::gl::texture::bind_settings{
            .mode = core::gl::texture::bind_mode::bind,
            .index = 2u,
            .access = GL_WRITE_ONLY });

        for (size_t it = 0u; it < components.size(); ++it) {
            const auto& component = components.at(it).get();
            component.draw_collision_force(it, result.offsets.at(it));
        }

        glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
        core::context::get<core::draw::drawer>().flush({ .pass_type = core::draw::pass::blend });

        return result;
    }

    std::vector<collision_data> calculate_collisions(const core::physics::collision::component_ref_vector& components, const force_map& forces)
    {
        if (const auto size = forces.texture.get_size(); !size.x || !size.y) {
            return {};
        }

        glMemoryBarrier(GL_TEXTURE_UPDATE_BARRIER_BIT);
        const auto pixels = forces.texture.read_pixels();

        auto result = components
            | std::views::transform([](const auto& it) { return collision_data{ .component = it.get() }; })
            | std::ranges::to<std::vector>();

        // TODO: move to gpu
        for (const auto& pixel : pixels) {
            size_t id = std::round(pixel.b);
            if (id >= result.size()) {
                continue;
            }

            auto& data = result[id];
            data.count += 1u;

            if (core::math::equal(pixel.a, 0.f) || pixel.a < 0.f) {
                continue;
            }

            const auto force = fvector2d{ pixel.x, pixel.y };

            data.soft += force;
            data.soft_count += 1u;

            if (pixel.a >= 0.9f && pixel.a < 10.f) {
                data.dense += force;
                data.dense_count += 1u;
            }

            if (pixel.a >= 10.f) {
                data.hard += force;
                data.hard_count += 1u;
            }
        }

        return result;
    }
}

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

    void system::apply_collisions(float dt, const component_ref_vector& components)
    {
        prepare_collision_map(components);

        const auto forces = prepare_force_map(components);
        const auto collisions = calculate_collisions(components, forces);

        for (auto& it : collisions) {
            const auto soft = force{ .direction = it.soft, .coverage = static_cast<float>(it.soft_count) / std::max<size_t>(it.count, 1u) };
            const auto dense = force{ .direction = it.dense, .coverage = static_cast<float>(it.dense_count) / std::max<size_t>(it.count, 1u) };
            const auto hard = force{ .direction = it.hard, .coverage = static_cast<float>(it.hard_count) / std::max<size_t>(it.count, 1u) };

            it.component.apply_collision_force(dt, soft, dense, hard);
        }
    }
}