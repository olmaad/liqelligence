#pragma once

namespace liqelligence::core::component
{
    class entity;
}

namespace liqelligence::core::physics::collision
{
    class shape_base
    {
    public:
        virtual void draw(const component::entity&) const = 0;

    };
}
