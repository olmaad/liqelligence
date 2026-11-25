#pragma once

#include <core/component/interface/update_component.hpp>
#include <core/component/interface/debug_component.hpp>
#include <core/component/component.hpp>
#include <core/utils/property.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    class move_component : public component, public property_holder<move_component>, public i_update_component, public i_debug_component
    {
    public:
        PROPERTY(fvector2d, speed);
        PROPERTY(fvector2d, acceleration);
        PROPERTY(float, angle_speed);
        PROPERTY(float, angle_acceleration)

    public:
        void update(float dt) override;
        void debug_draw() const override;

    };
}
