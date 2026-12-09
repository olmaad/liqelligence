#include "collision_component.hpp"

#include <core/component/types/physics_component.hpp>
#include <core/component/entity.hpp>
#include <core/resource/types/shader.hpp>
#include <core/math/math.hpp>

namespace
{
    struct soft_collision_channel {};
    struct dense_collision_channel {};
    struct hard_collision_channel {};
}

namespace liqelligence::core::component
{
    collision_component::collision_component(shapes_vector shapes)
        : _shapes(std::move(shapes))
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

    void collision_component::apply_collision_force(float dt, physics::collision::force soft, physics::collision::force dense, physics::collision::force hard)
    {
        if (!movable) {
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

        {
            const auto force = soft.direction * soft.coverage * soft_force_strength.get();
            physics->force.set<soft_collision_channel>(force);
        }

        if (math::is_null(dense.direction)) {
            physics->force.set<dense_collision_channel>({});
        }
        else {
            const auto max = math::length(physics->speed.get() * physics->mass.get());
            const auto force = math::clamp(dense.direction * dense.coverage * dense_force_strength.get() * 100.f, max);

            physics->force.set<dense_collision_channel>(force);
        }

        if (math::is_null(hard.direction)) {
            physics->force.set<hard_collision_channel>({});
        }
        else {
            const auto speed = physics->speed.get();
            const auto speed_compensation_vector = math::project(math::normalize(hard.direction) * math::length(speed), -speed) * (1 - math::clamp(bounce_factor.get(), 0.f, 1.f));

            const auto bounce_vector = hard.direction * hard.coverage * hard_force_strength.get() * bounce_factor.get();

            const auto bounce_force = (speed_compensation_vector + bounce_vector) * physics->mass.get() / math::max(bounce_time.get() * bounce_factor.get(), 0.005f);

            const auto current_force = physics->force.get() - physics->force.get<hard_collision_channel>();
            const auto opposite_force = math::project(-current_force, math::normalize(hard.direction) * math::length(current_force));

            physics->force.set<hard_collision_channel>(bounce_force + opposite_force);
        }
    }
}
