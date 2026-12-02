#pragma once

#include <core/draw/types.hpp>
#include <core/math/types.hpp>
#include <core/draw/unit.hpp>

namespace liqelligence::core::draw
{
    class circle_collision_force_unit : public unit
    {
    public:
        struct data
        {
            fvector2d center;
            float radius = 0u;
            float rotation = 0u;
            size_t id = 0u;
            fvector2d output_center;
        };

    public:
        circle_collision_force_unit(data i_data);

        hash_t get_hash() const override;
        const data& get_data() const;

    public:
        const data _data;

    };

    std::generator<const action&> flush(const std::vector<circle_collision_force_unit>& units);
}
