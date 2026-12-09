#include "spawner_component.hpp"

#include <game/component/types/target_component.hpp>
#include <core/component/types/lifetime_component.hpp>
#include <core/component/types/physics_component.hpp>
#include <core/component/types/sprite_component.hpp>
#include <core/component/types/collision_component.hpp>
#include <core/physics/collision/shape/circle.hpp>
#include <core/component/storage.hpp>
#include <core/component/entity.hpp>
#include <core/math/math.hpp>

namespace liqelligence::game
{
    void spawner_component::update(float dt)
    {
        constexpr float spawn_every = 0.2f;

        _timer += dt;

        while (_timer > spawn_every) {
            _timer -= spawn_every;
            _angle += 1.f;

            auto& storage = core::context::get<core::component::storage>();
            auto& entity = storage.add<core::component::entity>();
            entity.get_transform().set_pos(get_transform().get_pos() + core::math::rotate(fvector2d{ 20.f, 0.f }, _angle));

            auto& sprite = entity.get_or_add<core::component::sprite_component>("particle", "sprite_basic");
            sprite.set_priority(100u);
            sprite.set_size(sprite.get_size() * vector2d { 8, 8 });

            auto& physics = entity.get_or_add<core::component::physics_component>();
            const auto initial_speed = core::math::rotate(fvector2d{ 50.f, 0.f }, _angle);
            physics.speed = initial_speed;
            physics.friction = 0.5f;
            physics.mass = 10.f;

            auto& collision = entity.get_or_add<core::component::collision_component>(core::component::collision_component::shapes_vector
                {
                    core::physics::collision::circle_shape(0.6f * sprite.get_size().x)
                });
            collision.movable = true;
            collision.soft_force_strength = 1.f;
            collision.dense_force_strength = 5.f;
            collision.hard_force_strength = 10.f;
            collision.bounce_factor = 0.4f;
            collision.bounce_time = 0.2f;

            auto& target = entity.get_or_add<target_component>([](core::component::entity* entity) { entity->destroy(); });
            target.target_pos = fvector2d{ 500.f, 0.f };
            target.target_size = 16.f;
            target.gravity_force = 10.f;
            target.gravity_speed_limit = 300.f;
            target.correction_force = 10.f;
        }
    }
}
