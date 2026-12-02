#pragma once

#include <core/physics/collision/shape/base.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::physics::collision
{
    class circle_shape : public shape_base
    {
    public:
        circle_shape(float radius);

        fvector2d get_bounding_box(const component::entity&) const override;

        void draw_shape(const component::entity& entity) const override;
        void draw_force(const component::entity& entity, size_t id, fvector2d output_pos) const override;

    private:
        float _radius = {};

    };
}
