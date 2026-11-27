#pragma once

#include <core/physics/collision/shape/base.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::physics::collision
{
    class circle_shape : public shape_base
    {
    public:
        circle_shape(float radius);

        void draw(const component::entity& entity) const override;

    private:
        float _radius = {};

    };
}
