#pragma once

#include <core/utils/signals.hpp>
#include <core/math/math.hpp>

namespace liqelligence::core
{
    template<typename t_holder>
    class property_holder
    {
    public:
        using property_owner_t = t_holder;
    };

    template<typename t_owner, typename t_value>
    class property_impl
    {
        friend t_owner;

    public:
        signal<void(t_value)> on_changed;

    public:
        property_impl(t_value value = {})
            : _value(value)
        {
        }

        property_impl(const property_impl&) = delete;
        property_impl(property_impl&&) = default;
        property_impl& operator=(const property_impl&) = delete;
        property_impl& operator=(property_impl&&) = default;

        t_value get() const { return _value; }
        void set(t_value value)
        {
            if constexpr (std::floating_point<t_value> || floating_vector<t_value>) {
                if (math::equal(_value, value)) { return; }
            }
            else {
                if (_value == value) { return; }
            }

            _value = std::move(value);

            on_changed(_value);
        }

        operator t_value() const
        {
            return get();
        }

        property_impl& operator=(t_value value)
        {
            set(value);
            return *this;
        }

    protected:
        t_value _value;

    };

    template<typename t_owner, typename t_value, typename t_base = property_impl<t_owner, t_value>>
    class readonly_property_impl : public t_base
    {
        friend t_owner;

    protected:
        using t_base::set;

    };
}

#define PROPERTY(type, name) liqelligence::core::property_impl<property_owner_t, type> name;
#define READONLY_PROPERTY(type, name) liqelligence::core::readonly_property_impl<property_owner_t, type> name;
#define READONLY_PROPERTY_WITH_BASE(type, name, base) liqelligence::core::readonly_property_impl<property_owner_t, type, base> name;
