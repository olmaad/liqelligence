#pragma once

#include <core/component/interface/update_component.hpp>
#include <core/component/interface/debug_component.hpp>
#include <core/component/component.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    class entity;
}

namespace liqelligence::game
{
    class target_component : public core::component::component, public core::component::i_update_component, public core::component::i_debug_component
    {
    public:
        target_component(fvector2d target = {}, float rotation_speed = {}, float rotation_acceleration = {}, std::function<void(core::component::entity*)> on_finish = {});

        void update(float dt) override;
        void debug_draw() const override;

    private:
        void on_finish();

    private:
        fvector2d _target;

        float _rotation_speed = 0.f;
        float _rotation_acceleration = 0.f;

        std::function<void(core::component::entity*)> _on_finish;

    };
}
