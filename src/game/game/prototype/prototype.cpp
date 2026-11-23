#include "prototype.hpp"

#include <gl/glew.h>
#include <game/component/types.hpp>
#include <core/application/window.hpp>
#include <core/component/types/sprite_component.hpp>
#include <core/component/storage.hpp>
#include <core/component/entity.hpp>
#include <core/resource/loading/sprite_resource_loader.hpp>
#include <core/resource/library/sprite_library.hpp>
#include <core/resource/types/sprite.hpp>
#include <core/resource/manager.hpp>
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
        const auto& storage = core::context::get<core::component::storage>();
        for (const auto& it : storage.get_all<game::drawable_components>()) {
            it.draw();
        }

        //for (const auto& it : storage.get_all<game::debug_components>()) {
        //    it.debug_draw();
        //}

        core::context::get<core::draw::drawer>().flush({ .pass_type = core::draw::pass::stencil });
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
