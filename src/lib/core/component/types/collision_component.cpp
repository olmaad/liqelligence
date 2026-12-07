#include "collision_component.hpp"

#include <core/component/types/physics_component.hpp>
#include <core/component/entity.hpp>
#include <core/resource/types/shader.hpp>
#include <core/math/math.hpp>

namespace
{
    struct collision_channel {};
    struct hard_collision_channel {};
}

namespace liqelligence::core::component
{
    collision_component::collision_component(shapes_vector shapes)
        : movable(true)
        , _shapes(std::move(shapes))
    {
    }

    fvector2d collision_component::get_bounding_box() const
    {
        fvector2d result;

        if (const auto* entity = find_entity()) {
            for (const auto& it : _shapes) {
                std::visit([&result, entity](const physics::collision::shape_base& shape)
                    {
                        const auto box = shape.get_bounding_box(*entity);
                        result = math::max(result, box);
                    }, it);
            }
        }

        return result;
    }

    void collision_component::draw_collision() const
    {
        const auto* entity = find_entity();
        if (!entity) {
            return;
        }

        for (const auto& it : _shapes) {
            std::visit([entity](const physics::collision::shape_base& shape) { shape.draw_shape(*entity); }, it);
        }
    }

    void collision_component::draw_collision_force(size_t id, fvector2d output_pos) const
    {
        const auto* entity = find_entity();
        if (!entity) {
            return;
        }

        for (const auto& it : _shapes) {
            std::visit([entity, id, output_pos](const physics::collision::shape_base& shape) { shape.draw_force(*entity, id, output_pos); }, it);
        }
    }

    void collision_component::apply_collision_force(float dt, fvector2d soft, fvector2d hard)
    {
        if (!movable.get()) {
            return;
        }

        auto* entity = find_entity();
        if (!entity) {
            return;
        }

        auto* physics = entity->find<physics_component>();
        if (!physics) {
            return;
        }

        const auto push_force_max = 50000.f * dt;
        const auto push_force = math::clamp(soft * 50000.f * dt, push_force_max);

        physics->force.set<collision_channel>(push_force);

        if (!math::is_null(hard)) {
            const auto push_speed_max = math::length(physics->speed.get()) * dt;
            const auto push_speed = math::clamp(hard * 1000.f * dt, push_speed_max);

            physics->speed = physics->speed.get() + push_speed;
        }
    }
}
