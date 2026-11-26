#pragma once

#include <core/physics/collision/shape_base.hpp>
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

        void draw(const component::entity& entity) const override;

    private:
        std::shared_ptr<resource::sprite> _sprite;

    };
}
