#pragma once

#include <core/component/interface/update_component.hpp>
#include <core/component/interface/debug_component.hpp>
#include <core/component/component.hpp>
#include <core/utils/property.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    class entity;
}

namespace liqelligence::game
{
    class target_component : public core::component::component, public core::property_holder<target_component>, public core::component::i_update_component, public core::component::i_debug_component
    {
    public:
        PROPERTY(fvector2d, target_pos);
        PROPERTY(float, target_size);
        PROPERTY(float, gravity_force);
        PROPERTY(float, gravity_speed_limit);
        PROPERTY(float, correction_force);

    public:
        target_component(std::function<void(core::component::entity*)> on_finish = {});

        void update(float dt) override;
        void debug_draw() const override;

    private:
        void on_finish();

    private:
        std::function<void(core::component::entity*)> _on_finish;

    };
}
