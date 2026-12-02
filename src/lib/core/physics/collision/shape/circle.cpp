#include "circle.hpp"

#include <core/draw/units/circle_collision_force_unit.hpp>
#include <core/draw/units/circle_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/resource/types/shader.hpp>
#include <core/component/entity.hpp>
#include <core/context/context.hpp>

namespace liqelligence::core::physics::collision
{
    circle_shape::circle_shape(float radius)
        : _radius(radius)
    {
    }

    fvector2d circle_shape::get_bounding_box(const component::entity&) const
    {
        return { _radius * 2.f, _radius * 2.f };
    }

    void circle_shape::draw_shape(const component::entity& entity) const
    {
        const auto shader = resource::find<resource::shader>("circle_collision");
        if (!shader) {
            return;
        }

        auto& drawer = context::get<draw::drawer>();

        const auto pos = entity.get_transform().get_pos();
        drawer.draw(0u, draw::circle_unit(pos, _radius, {}, { 1.f, 1.f, 1.f, 1.f }, *shader));
    }

    void circle_shape::draw_force(const component::entity& entity, size_t id, fvector2d output_pos) const
    {
        const auto shader = resource::find<resource::shader>("circle_force");
        if (!shader) {
            return;
        }

        auto& drawer = context::get<draw::drawer>();

        const auto pos = entity.get_transform().get_pos();
        drawer.draw(0u, draw::circle_collision_force_unit({
            .center = pos,
            .radius = _radius,
            .id = id,
            .output_center = output_pos }));
    }
}
