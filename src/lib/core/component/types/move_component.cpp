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
        _speed = _speed + _acceleration * dt;
        _angle_speed = _angle_speed + _angle_acceleration * dt;

        auto transform = get_transform();
        transform.set_pos(transform.get_pos() + _speed * dt);
        transform.set_rotation(transform.get_rotation() + _angle_speed * dt);
    }

    void move_component::debug_draw() const
    {
        auto& drawer = core::context::get<core::draw::drawer>();

        const auto pos = get_transform().get_pos();
        drawer.draw(0u, core::draw::line_unit(pos, pos + _speed, { 1.f, 0.f, 0.f, 1.f }));
        drawer.draw(0u, core::draw::line_unit(pos, pos + _acceleration, { 0.f, 0.f, 1.f, 1.f }));
    }

    fvector2d move_component::get_speed() const
    {
        return _speed;
    }

    void move_component::set_speed(fvector2d value)
    {
        _speed = value;
    }

    fvector2d move_component::get_acceleration() const
    {
        return _acceleration;
    }

    void move_component::set_acceleration(fvector2d value)
    {
        _acceleration = value;
    }

    float move_component::get_angle_speed() const
    {
        return _angle_speed;
    }

    void move_component::set_angle_speed(float value)
    {
        _angle_speed = value;
    }

    float move_component::get_angle_acceleration() const
    {
        return _angle_acceleration;
    }

    void move_component::set_angle_acceleration(float value)
    {
        _angle_acceleration = value;
    }
}
