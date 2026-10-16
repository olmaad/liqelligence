#pragma once

#include <core/component/interface_adapter.hpp>
#include <core/component/interface/draw_component.hpp>
#include <core/component/interface/update_component.hpp>

#include <core/component/types/move_component.hpp>
#include <core/component/types/sprite_component.hpp>
#include <core/component/types/lifetime_component.hpp>

#include <game/component/types/spawner_component.hpp>

namespace liqelligence::game
{
    using drawable_components = core::component::interface_adapter<core::component::i_draw_component, core::component::sprite_component>;
    using update_components = core::component::interface_adapter<core::component::i_update_component, spawner_component, core::component::move_component, core::component::lifetime_component>;
}
