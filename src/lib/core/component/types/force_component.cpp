#include "force_component.hpp"

#include <core/component/types/physics_component.hpp>
#include <core/component/entity.hpp>

namespace liqelligence::core::component
{
    void force_component::apply_forces()
    {
        auto* entity = find_entity();
        if (!entity) {
            return;
        }

        auto* physics = entity->find<physics_component>();
        if (!physics) {
            return;
        }

        fvector2d force;
        for (const auto& it : _channels | std::views::values) {
            force += it;
        }

        physics->force = force;
    }
}
