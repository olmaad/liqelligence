#include "sprite.hpp"

#include <core/resource/library/sprite_library.hpp>
#include <core/resource/library/library.hpp>
#include <core/context/context.hpp>

namespace liqelligence::core::resource
{
    sprite::sprite(uvector2d size, std::vector<uint8_t>&& data)
        : _size(size)
        , _texture(size, GL_RGBA8, std::forward<std::vector<uint8_t>&&>(data))
    {
    }

    bool sprite::valid() const
    {
        return _texture;
    }

    uvector2d sprite::get_original_size() const
    {
        return _size;
    }

    const gl::texture& sprite::get_texture() const
    {
        return _texture;
    }

    void sprite::bind() const
    {
        _texture.bind();
    }

    void sprite::unbind() const
    {
        _texture.unbind();
    }

    template<>
    std::shared_ptr<sprite> find(const std::string& name)
    {
        const auto& sprites = context::get<library>().get<sprite_library>();
        return sprites.find(name);
    }
}
