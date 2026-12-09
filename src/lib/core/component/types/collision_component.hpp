#pragma once

#include <core/component/interface/i_collision_component.hpp>
#include <core/component/component.hpp>
#include <core/physics/collision/shape/shape.hpp>
#include <core/utils/property.hpp>

namespace liqelligence::core::component
{
    class collision_component : public component, public property_holder<collision_component>, public i_collision_component
    {
    public:
        using shapes_vector = std::vector<physics::collision::shape>;

    public:
        PROPERTY(bool, movable);

        PROPERTY(float, soft_force_strength);
        PROPERTY(float, dense_force_strength);
        PROPERTY(float, hard_force_strength);

        PROPERTY(float, bounce_factor);
        PROPERTY(float, bounce_time);

    public:
        collision_component(shapes_vector shapes);

        fvector2d get_bounding_box() const override;

        void draw_collision() const override;
        void draw_collision_force(size_t id, fvector2d output_pos) const override;
        void apply_collision_force(float dt, physics::collision::force soft, physics::collision::force dense, physics::collision::force hard) override;

    private:
        shapes_vector _shapes;

    };
}
