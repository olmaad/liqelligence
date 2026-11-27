#pragma once

#include <core/physics/collision/shape/circle.hpp>
#include <core/physics/collision/shape/sprite.hpp>

namespace liqelligence::core::physics::collision
{
    using shape = std::variant<
        sprite_shape,
        circle_shape>;
}
