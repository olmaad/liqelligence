#include "spawner_component.hpp"

#include <game/component/types/target_component.hpp>
#include <core/component/types/lifetime_component.hpp>
#include <core/component/types/move_component.hpp>
#include <core/component/types/sprite_component.hpp>
#include <core/component/storage.hpp>
#include <core/component/entity.hpp>
#include <core/math/math.hpp>

namespace liqelligence::game
{
    void spawner_component::update(float dt)
    {
        constexpr float spawn_every = 0.05f;
        constexpr std::array<float, 5u> offsets{ -30.f, -15.f, 0.f, 15.f, 30.f };

        _timer += dt;

        while (_timer > spawn_every) {
            _timer -= spawn_every;

            auto& storage = core::context::get<core::component::storage>();
            auto& entity = storage.add<core::component::entity>();
            entity.get_transform().set_pos(get_transform().get_pos());

            auto& sprite = entity.get_or_add<core::component::sprite_component>("particle", "sprite_basic");
            sprite.set_priority(100u);
            sprite.set_size(sprite.get_size() * vector2d { 8, 8 });

            auto& move = entity.get_or_add<core::component::move_component>();
            const auto initial_speed = fvector2d{ offsets.at(_offset % offsets.size()) * 5.f, 300.f };
            move.set_speed(initial_speed);
            move.set_acceleration(initial_speed / 10.f);

            auto& target = entity.get_or_add<target_component>(fvector2d{ 0.f, -700.f }, 0.f, glm::pi<float>() / 10.f, [](core::component::entity* entity) { entity->destroy(); });

            _offset += 1u;
            if (_offset >= 1000u) {
                _offset = 0u;
            }
        }
    }
}
