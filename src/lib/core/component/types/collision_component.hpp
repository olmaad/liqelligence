#pragma once

#include <core/component/interface/draw_component.hpp>
#include <core/component/component.hpp>
#include <core/physics/collision/shape/shape.hpp>

namespace liqelligence::core::component
{
    class collision_component : public component, public i_draw_component
    {
    public:
        using shapes_vector = std::vector<physics::collision::shape>;

    public:
        collision_component(shapes_vector shapes);

        void draw() const override;

    private:
        shapes_vector _shapes;

    };
}
