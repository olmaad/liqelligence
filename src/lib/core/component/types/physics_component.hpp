#pragma once

#include <core/component/interface/update_component.hpp>
#include <core/component/interface/debug_component.hpp>
#include <core/component/component.hpp>
#include <core/utils/property.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    class physics_component : public component, public property_holder<physics_component>, public i_update_component, public i_debug_component
    {
    public:
        PROPERTY(float, mass);
        PROPERTY(float, friction);

        CHANNEL_PROPERTY(fvector2d, force);
        PROPERTY(fvector2d, speed);

        PROPERTY(float, angle_speed);
        PROPERTY(float, angle_acceleration);

    public:
        physics_component();

        void update(float dt) override;
        void debug_draw() const override;

    private:

    };
}
