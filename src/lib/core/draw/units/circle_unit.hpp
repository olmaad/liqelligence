#pragma once

#include <core/draw/types.hpp>
#include <core/math/types.hpp>
#include <core/draw/unit.hpp>

namespace liqelligence::core::draw
{
    class circle_unit : public unit
    {
    public:
        circle_unit(fvector2d center, float radius, float rotation, color_vector color);

        fvector2d get_center() const;
        float get_radius() const;
        float get_rotation() const;
        color_vector get_color() const;

        hash_t get_hash() const override;

    private:
        fvector2d _center;
        float _radius = 0u;
        float _rotation = 0u;
        color_vector _color;

    };

    std::generator<const action&> flush(const std::vector<circle_unit>& units);
}
