#pragma once

#include <core/draw/types.hpp>
#include <core/math/types.hpp>
#include <core/draw/unit.hpp>

namespace liqelligence::core::draw
{
    class line_unit : public unit
    {
    public:
        line_unit(fvector2d start, fvector2d end, color_vector color);

        fvector2d get_start() const;
        fvector2d get_end() const;
        color_vector get_color() const;

        hash_t get_hash() const override;

    private:
        fvector2d _start;
        fvector2d _end;
        color_vector _color;

    };

    std::generator<const action&> flush(const std::vector<line_unit>& units);

}