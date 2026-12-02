#pragma once

#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    class entity;
}

namespace liqelligence::core::physics::collision
{
    class shape_base
    {
    public:
        virtual fvector2d get_bounding_box(const component::entity& entity) const = 0;

        virtual void draw_shape(const component::entity& entity) const = 0;
        virtual void draw_force(const component::entity& entity, size_t id, fvector2d output_pos) const = 0;

    };
}
