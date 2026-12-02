#include "sprite.hpp"

#include <core/draw/units/texture_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/resource/types/shader.hpp>
#include <core/resource/types/sprite.hpp>
#include <core/component/entity.hpp>
#include <core/context/context.hpp>

namespace liqelligence::core::physics::collision
{
    sprite_shape::sprite_shape(std::shared_ptr<resource::sprite> sprite)
        : _sprite(sprite)
    {
    }

    fvector2d sprite_shape::get_bounding_box(const component::entity& entity) const
    {
        return {};
    }

    void sprite_shape::draw_shape(const component::entity& entity) const
    {
        if (!_sprite) {
            return;
        }

        const auto shader = resource::find<resource::shader>("sprite_collision");
        if (!shader) {
            return;
        }

        auto& drawer = context::get<draw::drawer>();

        const auto& transform = entity.get_transform();
        drawer.draw(0u, draw::texture_unit(transform.get_pos(), _sprite->get_original_size(), { false, true }, transform.get_rotation(), _sprite->get_texture(), *shader));
    }

    void sprite_shape::draw_force(const component::entity& entity, size_t id, fvector2d output_pos) const
    {
    }
}
