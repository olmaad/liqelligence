#include "collision_component.hpp"



namespace liqelligence::core::component
{
    collision_component::collision_component(shapes_vector shapes)
        :_shapes(std::move(shapes))
    {
    }

    void collision_component::draw() const
    {
        const auto* entity = find_entity();
        if (!entity) {
            return;
        }

        for (const auto& it : _shapes) {
            std::visit([entity](const physics::collision::shape_base& shape) { shape.draw(*entity); }, it);
        }
    }
}
