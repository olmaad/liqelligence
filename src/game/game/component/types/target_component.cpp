#include "target_component.hpp"

#include <core/component/types/move_component.hpp>
#include <core/draw/units/line_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/component/entity.hpp>
#include <core/context/context.hpp>
#include <core/math/math.hpp>

namespace liqelligence::game
{
    target_component::target_component(fvector2d target, float rotation_speed, float rotation_acceleration, std::function<void(core::component::entity*)> on_finish)
        : _target(target)
        , _rotation_speed(rotation_speed)
        , _rotation_acceleration(rotation_acceleration)
        , _on_finish(std::move(on_finish))
    {
    }

    void target_component::update(float dt)
    {
        if (!_on_finish) {
            return;
        }

        auto* entity = find_entity();
        if (!entity) {
            return;
        }

        auto* move = entity->find<core::component::move_component>();
        if (!move) {
            return;
        }

        const auto direction = _target - get_transform().get_pos();
        if (glm::length(direction) < 32.f) {
            on_finish();
            return;
        }

        _rotation_speed += _rotation_acceleration * dt;

        const auto old_speed = move->get_speed();

        const auto angle = core::math::angle(old_speed, direction);
        const auto max_angle = core::math::abs(_rotation_speed * dt);
        const auto clamp_angle = core::math::clamp(angle, -max_angle, max_angle);

        const auto new_speed = core::math::rotate(old_speed, clamp_angle);
        const auto new_acceleration = core::math::rotate(move->get_acceleration(), clamp_angle);

        move->set_speed(new_speed);
        move->set_acceleration(new_acceleration);
    }

    void target_component::debug_draw() const
    {
        auto& drawer = core::context::get<core::draw::drawer>();

        const auto pos = get_transform().get_pos();
        const auto direction = _target - pos;
        drawer.draw(0u, core::draw::line_unit(pos, pos + direction, { 1.f, 1.f, 0.f, 1.f }));
    }

    void target_component::on_finish()
    {
        if (_on_finish) {
            _on_finish(find_entity());
        }

        _on_finish = {};
    }
}
