#pragma once

#include <core/component/component.hpp>
#include <core/utils/property.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::component
{
    class force_component : public component
    {
    public:
        template<typename t_channel>
        void set_force_channel(fvector2d value)
        {
            _channels[typeid(t_channel)] = value;

            apply_forces();
        }

    private:
        void apply_forces();

    private:
        std::unordered_map<std::type_index, fvector2d> _channels;

    };
}
