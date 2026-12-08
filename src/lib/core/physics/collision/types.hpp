#pragma once

#include <core/math/types.hpp>

namespace liqelligence::core::physics::collision
{
    struct force
    {
        fvector2d direction;
        float coverage = 0.f;
    };
}
