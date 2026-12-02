#pragma once

#include <core/physics/collision/shape/base.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::resource
{
    class sprite;
}

namespace liqelligence::core::physics::collision
{
    class sprite_shape : public shape_base
    {
    public:
        sprite_shape(std::shared_ptr<resource::sprite> sprite);

        fvector2d get_bounding_box(const component::entity& entity) const override;

        void draw_shape(const component::entity& entity) const override;
        void draw_force(const component::entity& entity, size_t id, fvector2d output_pos) const override;

    private:
        std::shared_ptr<resource::sprite> _sprite;

    };
}
