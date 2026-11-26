#pragma once

#include <core/draw/types.hpp>
#include <core/math/types.hpp>
#include <core/draw/unit.hpp>

namespace liqelligence::core::gl
{
    class texture;
}

namespace liqelligence::core::resource
{
    class shader;
}

namespace liqelligence::core::draw
{
    class texture_unit : public unit
    {
    public:
        texture_unit(fvector2d pos, vector2d size, bvector2d flip, float rotation, const gl::texture& texture, const resource::shader& shader);

        fvector2d get_pos() const;
        vector2d get_size() const;
        bvector2d get_flip() const;
        float get_rotation() const;
        const gl::texture& get_texture() const;
        const resource::shader& get_shader() const;

        hash_t get_hash() const override;

    private:
        const fvector2d _pos;
        const vector2d _size;
        const bvector2d _flip;
        const float _rotation;

        const gl::texture& _texture;
        const resource::shader& _shader;

    };

    std::generator<const action&> flush(const std::vector<texture_unit>& units);

}
