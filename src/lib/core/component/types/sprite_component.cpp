#include "sprite_component.hpp"

#include <core/resource/types/shader.hpp>
#include <core/resource/types/sprite.hpp>
#include <core/draw/units/texture_unit.hpp>
#include <core/draw/drawer.hpp>
#include <core/context/context.hpp>

namespace liqelligence::core::component
{
    sprite_component::sprite_component(const std::string& sprite, const std::string& shader)
    {
        _sprite = resource::find<resource::sprite>(sprite);

        if (_sprite) {
            const auto size = _sprite->get_original_size();
            set_size(size);
        }

        _shader = resource::find<resource::shader>(shader);
    }

    void sprite_component::draw() const
    {
        if (!_sprite || !_shader) {
            return;
        }

        const auto& transform = get_transform();
        core::context::get<core::draw::drawer>().draw(_priority + 1u, core::draw::texture_unit(transform.get_pos(), _size, { false, true }, transform.get_rotation(), _sprite->get_texture(), *_shader));
    }

    core::draw::priority_t sprite_component::get_priority() const
    {
        return _priority;
    }

    void sprite_component::set_priority(core::draw::priority_t value)
    {
        _priority = value;
    }

    vector2d sprite_component::get_size() const
    {
        return _size;
    }

    void sprite_component::set_size(vector2d value)
    {
        _size = value;
    }
}
