#include "collision_component.hpp"

#include <core/component/types/physics_component.hpp>
#include <core/component/entity.hpp>
#include <core/resource/types/shader.hpp>
#include <core/math/math.hpp>

namespace
{
    struct collision_channel {};
    struct dense_collision_channel {};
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

        physics->force.set<collision_channel>(soft.direction * soft.coverage * 200.f * dt);

        if (!math::is_null(dense.direction)) {
            const auto speed = physics->speed.get();
            const auto push_speed = math::clamp(dense.direction * dense.coverage * 500.f, math::length(speed));

            physics->speed += push_speed * dt;
        }

        if (!math::is_null(hard.direction)) {
            constexpr auto bounce_time = 0.2f;

            const auto speed = physics->speed.get();
            const auto push_speed = math::project(math::normalize(hard.direction) * math::length(speed), -speed) + hard.direction * hard.coverage * 10.f;

            physics->speed += push_speed * (dt / bounce_time);

            const auto current_force = physics->force.get() - physics->force.get<hard_collision_channel>();
            const auto bounce_force = math::project(-current_force, math::normalize(hard.direction) * math::length(current_force));

            physics->force.set<hard_collision_channel>(bounce_force);
        }
        else {
            physics->force.set<hard_collision_channel>({});
        }
    }
}
