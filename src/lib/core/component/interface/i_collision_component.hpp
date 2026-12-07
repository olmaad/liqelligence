#pragma once

#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    /*!
    * Collision component interface. Must be used with interface_adapter
    */
    class i_collision_component
    {
    public:
        virtual fvector2d get_bounding_box() const = 0;

        virtual void draw_collision() const = 0;
        virtual void draw_collision_force(size_t id, fvector2d output_pos) const = 0;
        virtual void apply_collision_force(float dt, fvector2d soft, fvector2d hard) = 0;
    };
}
