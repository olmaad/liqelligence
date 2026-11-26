#include "physics_component.hpp"

#include <core/draw/units/circle_unit.hpp>
#include <core/draw/units/line_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/resource/library/shader_library.hpp>
#include <core/resource/library/library.hpp>
#include <core/context/context.hpp>
#include <core/math/math.hpp>

namespace liqelligence::core::component
{
    physics_component::physics_component()
        : mass(1.f)
        , friction(0.2f)
    {
    }

    void physics_component::update(float dt)
    {
        const auto force_sum = force.get() - speed.get() * friction.get();
        const auto acceleration = force_sum / mass.get();
        speed = speed.get() + acceleration * dt;

        angle_speed = angle_speed.get() + angle_acceleration.get() * dt;

        auto transform = get_transform();
        transform.set_pos(transform.get_pos() + speed.get() * dt);
        transform.set_rotation(transform.get_rotation() + angle_speed.get() * dt);
    }

    void physics_component::debug_draw() const
    {
        auto& drawer = context::get<draw::drawer>();

        const auto pos = get_transform().get_pos();

        drawer.draw(0u, draw::line_unit(pos, pos + force.get() / 30.f, { 1.f, 1.f, 0.f, 1.f }));
        drawer.draw(0u, draw::line_unit(pos, pos + speed.get() / 5.f, { 0.f, 0.1f, 1.f, 1.f }));

        if (const auto shader = context::get<resource::library>().get<resource::shader_library>().find("circle_basic")) {
            drawer.draw(0u, draw::circle_unit(pos, 5.f, 0.f, { 0.3059f,  0.8196f, 0.8784f, 1.f }, *shader));
        }
    }
}
