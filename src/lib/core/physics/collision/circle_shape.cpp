#include "circle_shape.hpp"

#include <core/draw/units/circle_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/resource/library/shader_library.hpp>
#include <core/resource/library/library.hpp>
#include <core/component/entity.hpp>
#include <core/context/context.hpp>

namespace liqelligence::core::physics::collision
{
    circle_shape::circle_shape(float radius)
        : _radius(radius)
    {
    }

    void circle_shape::draw(const component::entity& entity) const
    {
        const auto shader = context::get<resource::library>().get<resource::shader_library>().find("circle_collision");
        if (!shader) {
            return;
        }

        auto& drawer = context::get<draw::drawer>();

        const auto pos = entity.get_transform().get_pos();
        drawer.draw(0u, draw::circle_unit(pos, _radius, {}, { 1.f, 1.f, 1.f, 1.f }, *shader));
    }
}
