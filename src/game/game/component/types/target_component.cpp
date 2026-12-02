#include "target_component.hpp"

#include <core/component/types/physics_component.hpp>
#include <core/component/types/force_component.hpp>
#include <core/draw/units/circle_unit.hpp>
#include <core/draw/units/line_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/resource/types/shader.hpp>
#include <core/component/entity.hpp>
#include <core/context/context.hpp>
#include <core/math/math.hpp>

namespace
{
    struct direction_channel {};
    struct gravity_channel {};
}

namespace liqelligence::game
{
    target_component::target_component(std::function<void(core::component::entity*)> on_finish)
        : _on_finish(std::move(on_finish))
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

        auto* physics = entity->find<core::component::physics_component>();
        if (!physics) {
            return;
        }

        const auto direction = target_pos.get() - get_transform().get_pos();
        if (glm::length(direction) < target_size.get()) {
            on_finish();
            return;
        }

        const auto speed = physics->speed.get();
        const auto speed_length = glm::length(speed);

        auto& forces = entity->get_or_add<core::component::force_component>();

        if (speed_length > core::math::fmeaningful_epsilon) {
            const auto angle = core::math::angle(speed, direction);

            const auto angle_sign = glm::sign(angle);
            const auto angle_min = (-core::math::fpi + angle_sign * 3.f * core::math::fpi) / 4.f;
            const auto angle_max = (core::math::fpi + angle_sign * 3.f * core::math::fpi) / 4.f;
            const auto angle_clamped = core::math::clamp(angle, angle_min, angle_max);

            const auto force = core::math::rotate(glm::normalize(speed), angle_clamped) * core::math::abs(core::math::sin(core::math::clamp(angle, -core::math::fpi / 2.f, core::math::fpi / 2.f)));
            forces.set_force_channel<direction_channel>(force * physics->mass.get() * correction_force.get());
        }

        if (speed_length < gravity_speed_limit.get()) {
            const auto gravity = glm::normalize(direction) * physics->mass.get() * gravity_force.get();
            forces.set_force_channel<gravity_channel>(gravity);
        }
    }

    void target_component::debug_draw() const
    {
        auto& drawer = core::context::get<core::draw::drawer>();

        const auto pos = get_transform().get_pos();
        const auto direction = target_pos.get() - pos;
        drawer.draw(0u, core::draw::line_unit(pos, pos + direction, { 0.1f, 0.1f, 0.1f, 1.f }));

        if (const auto shader = core::resource::find<core::resource::shader>("circle_basic")) {
            drawer.draw(0u, core::draw::circle_unit(target_pos.get(), 10.f, 0.f, { 0.5f, 0.f, 0.f, 1.f }, *shader));
        }
    }

    void target_component::on_finish()
    {
        if (_on_finish) {
            _on_finish(find_entity());
        }

        _on_finish = {};
    }
}
