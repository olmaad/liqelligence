#include "prototype.hpp"

#include <gl/glew.h>
#include <game/component/types.hpp>
#include <core/application/window.hpp>
#include <core/component/types/collision_component.hpp>
#include <core/component/types/sprite_component.hpp>
#include <core/component/storage.hpp>
#include <core/component/entity.hpp>
#include <core/resource/loading/sprite_resource_loader.hpp>
#include <core/resource/types/shader.hpp>
#include <core/resource/types/sprite.hpp>
#include <core/resource/manager.hpp>
#include <core/resource/library/framebuffer_library.hpp>
#include <core/resource/library/library.hpp>
#include <core/glwrappers/framebuffer.hpp>
#include <core/physics/collision/collision.hpp>
#include <core/draw/units/texture_unit.hpp>
#include <core/draw/screen.hpp>
#include <core/draw/drawer.hpp>
#include <core/context/context.hpp>
#include <core/math/math.hpp>

namespace
{
    using namespace liqelligence;

    void setup(core::application::window& window)
    {
        auto& resources = core::context::get<core::resource::manager>();
        resources.load(core::resource::manager::load_mode::all);

        if (const auto* icon = resources.find_resource<core::resource::sprite_resource_loader>("icon")) {
            const auto data = icon->load_data_impl();
            window.set_icon(vector2d{ data.size }, data.data);
        }

        auto& framebuffers = core::context::get<core::resource::library>().get<core::resource::framebuffer_library>();
        framebuffers.add("collision", std::make_shared<core::gl::framebuffer>(uvector2d{ 1680, 720 }));
        framebuffers.add("debug", std::make_shared<core::gl::framebuffer>(uvector2d{ 1680, 720 }));

        auto& storage = core::context::get<core::component::storage>();

        {
            auto& entity = storage.add<core::component::entity>();
            entity.get_transform().set_pos({ -500.f, 0.f });

            auto& spawner = entity.get_or_add<game::spawner_component>();

            auto& sprite = entity.get_or_add<core::component::sprite_component>("icon", "sprite_basic");
            sprite.set_priority(1000u);

            auto& move = entity.get_or_add<core::component::physics_component>();
            move.angle_speed = core::math::fpi / 2.f;
        }

        {
            auto& entity = storage.add<core::component::entity>();
            entity.get_transform().set_pos({ 500.f, 0.f });

            auto& sprite = entity.get_or_add<core::component::sprite_component>("icon", "sprite_basic");
            sprite.set_priority(1000u);

            auto& move = entity.get_or_add<core::component::physics_component>();
            move.angle_speed = core::math::fpi / -2.f;
        }

        {
            const auto add_fan = [&storage](fvector2d pos, float rotation)
                {
                    auto& entity = storage.add<core::component::entity>();
                    entity.get_transform().set_pos(pos);

                    auto& sprite = entity.get_or_add<core::component::sprite_component>("fan_sprite", "sprite_basic");
                    sprite.set_priority(1000u);

                    auto& move = entity.get_or_add<core::component::physics_component>();
                    move.angle_speed = rotation;

                    auto& collision = entity.get_or_add<core::component::collision_component>(core::component::collision_component::shapes_vector
                        {
                            core::physics::collision::sprite_shape(core::resource::find<core::resource::sprite>("fan_collision"))
                        });
                    collision.movable = false;
                };

            add_fan(fvector2d{}, core::math::fpi);
            add_fan(fvector2d{ 700.f, 0.f }, core::math::fpi);
            add_fan(fvector2d{ -300.f, 100.f }, {});
            add_fan(fvector2d{ -300.f, 200.f }, {});
            add_fan(fvector2d{ -300.f, -100.f }, {});
            add_fan(fvector2d{ -300.f, -200.f }, {});
        }
    }

    void update(float dt)
    {
        const auto& storage = core::context::get<core::component::storage>();

        for (auto& it : storage.get_all<game::update_components>()) {
            it.update(dt);
        }

        const auto collision_components = storage.get_all<game::collision_components>()
            | std::views::transform([](auto& it) { return std::reference_wrapper(it); })
            | std::ranges::to<std::vector>();
        core::context::get<core::physics::collision::system>().apply_collisions(dt, collision_components);

        core::context::update();
    }

    void draw()
    {
        auto& drawer = core::context::get<core::draw::drawer>();
        const auto& storage = core::context::get<core::component::storage>();

        // Debug draw
        const auto debug_buffer = core::resource::find<core::gl::framebuffer>("debug");
        if (debug_buffer) {
            for (const auto& it : storage.get_all<game::debug_components>()) {
                it.debug_draw();
            }

            drawer.flush({ .pass_type = core::draw::pass::stencil }, *debug_buffer, true);
        }

        // Normal draw
        for (const auto& it : storage.get_all<game::collision_components>()) {
            it.draw_collision();
        }

        for (const auto& it : storage.get_all<core::component::physics_component>()) {
            it.debug_draw();
        }

        for (const auto& it : storage.get_all<game::drawable_components>()) {
            it.draw();
        }

        drawer.flush({ .pass_type = core::draw::pass::stencil });

        if (debug_buffer) {
            if (const auto shader = core::resource::find<core::resource::shader>("sprite_basic")) {
                const auto screen_size = core::context::get<core::draw::screen>().get_size();
                const auto size = fvector2d(debug_buffer->get_size()) * 0.25f;
                const auto pos = fvector2d(screen_size) * -0.5f + size * 0.5f + fvector2d{ 20.f, 20.f };

                drawer.draw(0u, core::draw::texture_unit(pos, size, {}, 0.f, debug_buffer->get_texture(), *shader));
            }
        }

        const auto collision_buffer = core::resource::find<core::gl::framebuffer>("_collision");
        if (collision_buffer) {
            if (const auto shader = core::resource::find<core::resource::shader>("sprite_basic")) {
                const auto screen_size = core::context::get<core::draw::screen>().get_size();
                const auto size = fvector2d(collision_buffer->get_size()) * 0.25f;
                const auto pos = fvector2d(screen_size) * -0.5f + size * fvector2d{ 0.5f, 1.5f } + fvector2d{ 20.f, 40.f };

                drawer.draw(0u, core::draw::texture_unit(pos, size, {}, 0.f, collision_buffer->get_texture(), *shader));
            }
        }

        drawer.flush({ .pass_type = core::draw::pass::blend });
    }

    void on_size_changed(vector2d size)
    {
        auto& screen = core::context::get<core::draw::screen>();
        screen.set_size(size);
    }
}

namespace liqelligence::prototype
{
    core::application::window_delegate create_delegate()
    {
        core::application::window_delegate delegate{
            .onCreate = setup,

            .onUpdate = update,
            .onDraw = draw,

            .onScreenSizeChanged = on_size_changed
        };

        return delegate;
    }
}
