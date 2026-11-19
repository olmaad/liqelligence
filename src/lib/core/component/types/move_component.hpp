#pragma once

#include <core/component/interface/update_component.hpp>
#include <core/component/interface/debug_component.hpp>
#include <core/component/component.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    class move_component : public component, public i_update_component, public i_debug_component
    {
    public:
        void update(float dt) override;
        void debug_draw() const override;

        fvector2d get_speed() const;
        void set_speed(fvector2d value);

        fvector2d get_acceleration() const;
        void set_acceleration(fvector2d value);

    private:
        fvector2d _speed;
        fvector2d _acceleration;

    };
}
