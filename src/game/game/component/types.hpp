#pragma once

#include <core/component/interface_adapter.hpp>
#include <core/component/interface/draw_component.hpp>
#include <core/component/interface/update_component.hpp>
#include <core/component/interface/debug_component.hpp>
#include <core/component/interface/i_collision_component.hpp>

#include <core/component/types/sprite_component.hpp>
#include <core/component/types/lifetime_component.hpp>
#include <core/component/types/physics_component.hpp>
#include <core/component/types/collision_component.hpp>

#include <game/component/types/spawner_component.hpp>
#include <game/component/types/target_component.hpp>

namespace liqelligence::game
{
    using drawable_components = core::component::interface_adapter<core::component::i_draw_component,
        core::component::sprite_component>;

    using collision_components = core::component::interface_adapter<core::component::i_collision_component,
        core::component::collision_component>;

    using update_components = core::component::interface_adapter<core::component::i_update_component,
        spawner_component,
        target_component,
        core::component::physics_component,
        core::component::lifetime_component>;

    using debug_components = core::component::interface_adapter<core::component::i_debug_component,
        target_component,
        core::component::physics_component>;
}
