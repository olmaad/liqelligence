#pragma once

namespace liqelligence::core::component
{
    /*!
    * Debug component interface. Must be used with interface_adapter
    */
    class i_debug_component
    {
    public:
        virtual void debug_draw() const = 0;
    };
}
