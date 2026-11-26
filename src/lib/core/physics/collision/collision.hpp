#pragma once

#include <core/physics/collision/circle_shape.hpp>
#include <core/physics/collision/sprite_shape.hpp>

namespace liqelligence::core::physics::collision
{
    using shape = std::variant<
        sprite_shape,
        circle_shape>;
}
