#include "prototype.hpp"

#include <gl/glew.h>
#include <game/component/types.hpp>
#include <core/application/window.hpp>
#include <core/component/types/sprite_component.hpp>
#include <core/component/storage.hpp>
#include <core/component/entity.hpp>
#include <core/resource/loading/sprite_resource_loader.hpp>
#include <core/resource/library/framebuffer_library.hpp>
#include <core/resource/library/sprite_library.hpp>
#include <core/resource/library/shader_library.hpp>
#include <core/resource/types/sprite.hpp>
#include <core/resource/manager.hpp>
#include <core/glwrappers/framebuffer.hpp>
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
        framebuffers.add("debug", std::make_shared<core::gl::framebuffer>(core::context::get<core::draw::screen>().get_size()));

        auto& storage = core::context::get<core::component::storage>();

        {
            auto& entity = storage.add<core::component::entity>();
            entity.get_transform().set_pos({ 0.f, -500.f });

            auto& spawner = entity.get_or_add<game::spawner_component>();

            auto& sprite = entity.get_or_add<core::component::sprite_component>("icon", "sprite_basic");
            sprite.set_priority(1000u);

            auto& move = entity.get_or_add<core::component::move_component>();
            move.set_angle_speed(core::math::fpi / 2.f);
        }

        {
            auto& entity = storage.add<core::component::entity>();
            entity.get_transform().set_pos({ 0.f, 500.f });

            auto& sprite = entity.get_or_add<core::component::sprite_component>("icon", "sprite_basic");
            sprite.set_priority(1000u);

            auto& move = entity.get_or_add<core::component::move_component>();
            move.set_angle_speed(core::math::fpi / -2.f);
        }

        {
            auto& entity = storage.add<core::component::entity>();

            auto& sprite = entity.get_or_add<core::component::sprite_component>("fan", "sprite_basic");
            sprite.set_priority(1000u);

            auto& move = entity.get_or_add<core::component::move_component>();
            move.set_angle_speed(core::math::fpi);
        }
    }

    void update(float dt)
    {
        const auto& storage = core::context::get<core::component::storage>();
        for (auto& it : storage.get_all<game::update_components>()) {
            it.update(dt);
        }

        core::context::update();
    }

    void draw()
    {
        auto& drawer = core::context::get<core::draw::drawer>();
        const auto& storage = core::context::get<core::component::storage>();

        // Debug draw
        const auto debug_buffer = core::context::get<core::resource::library>().get<core::resource::framebuffer_library>().find("debug");
        if (debug_buffer) {
            for (const auto& it : storage.get_all<game::debug_components>()) {
                it.debug_draw();
            }

            drawer.flush({ .pass_type = core::draw::pass::stencil }, *debug_buffer, true);
        }

        // Normal draw
        for (const auto& it : storage.get_all<game::drawable_components>()) {
            it.draw();
        }

        drawer.flush({ .pass_type = core::draw::pass::stencil });

        if (debug_buffer) {
            if (const auto shader = core::context::get<core::resource::library>().get<core::resource::shader_library>().find("sprite_basic")) {
                const auto screen_size = core::context::get<core::draw::screen>().get_size();
                const auto size = fvector2d(screen_size) * 0.2f;
                const auto pos = fvector2d(screen_size) * -0.5f + size * 0.5f + fvector2d{ 50.f, 50.f };

                drawer.draw(0u, core::draw::texture_unit(pos, size, 0.f, debug_buffer->get_texture(), *shader));
            }
        }

        drawer.flush({ .pass_type = core::draw::pass::blend });
    }

    void on_size_changed(vector2d size)
    {
        auto& screen = core::context::get<core::draw::screen>();
        screen.set_size(size);

        constexpr std::array<std::string_view, 1> fullscreen_buffers{
            "debug"
        };

        auto& framebuffers = core::context::get<core::resource::library>().get<core::resource::framebuffer_library>();
        for (const auto it : fullscreen_buffers) {
            if (auto buffer = framebuffers.find(std::string(it))) {
                *buffer = core::gl::framebuffer(size);
            }
        }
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
