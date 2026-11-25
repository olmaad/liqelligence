#include "move_component.hpp"

#include <core/draw/units/line_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/component/storage.hpp>
#include <core/context/context.hpp>
#include <core/math/math.hpp>

namespace liqelligence::core::component
{
    void move_component::update(float dt)
    {
        speed = speed.get() + acceleration.get() * dt;
        angle_speed = angle_speed.get() + angle_acceleration.get() * dt;

        auto transform = get_transform();
        transform.set_pos(transform.get_pos() + speed.get() * dt);
        transform.set_rotation(transform.get_rotation() + angle_speed.get() * dt);
    }

    void move_component::debug_draw() const
    {
        auto& drawer = core::context::get<core::draw::drawer>();

        const auto pos = get_transform().get_pos();
        drawer.draw(0u, core::draw::line_unit(pos, pos + speed.get(), { 1.f, 0.f, 0.f, 1.f }));
        drawer.draw(0u, core::draw::line_unit(pos, pos + acceleration.get(), { 0.f, 0.f, 1.f, 1.f }));
    }
}
