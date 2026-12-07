#pragma once

#include <core/context/item.hpp>
#include <core/glwrappers/texture.hpp>

namespace liqelligence::core::component
{
    class i_collision_component;
}

namespace liqelligence::core::physics::collision
{
    using component_ref_vector = std::vector<std::reference_wrapper<component::i_collision_component>>;

    class system : public context_item
    {
    public:
        system();
        ~system() noexcept override;

        void apply_collisions(float dt, const component_ref_vector& components);

    };
}
