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

    template<typename t_owner, typename t_value>
    class readonly_property_impl : public property_impl<t_owner, t_value>
    {
        friend t_owner;

    protected:
        using property_impl<t_owner, t_value>::set;

    };

    template<typename t_owner, typename t_value>
    class channel_property_impl
    {
        friend t_owner;

    public:
        signal<void(t_value)> on_changed;

    public:
        channel_property_impl()
        {
        }

        channel_property_impl(const channel_property_impl&) = delete;
        channel_property_impl(channel_property_impl&&) = default;
        channel_property_impl& operator=(const channel_property_impl&) = delete;
        channel_property_impl& operator=(channel_property_impl&&) = default;

        t_value get() const
        {
            return std::ranges::fold_left_first(_channels | std::views::values, std::plus<t_value>{}).value_or(t_value{});
        }

        template<typename t_channel>
        t_value get() const
        {
            const auto it = _channels.find(typeid(t_channel));
            if (it != _channels.end()) {
                return it->second;
            }

            return t_value{};
        }

        template<typename t_channel>
        void set(t_value value)
        {
            _channels[typeid(t_channel)] = value;
        }

    protected:
        std::unordered_map<std::type_index, t_value> _channels;

    };

    template<typename t_property, typename t_value>
    concept property_type_of = requires(t_property property) {
        property.get();
        property.set(t_value{});
    };
}

#define PROPERTY(type, name) liqelligence::core::property_impl<property_owner_t, type> name;
#define CHANNEL_PROPERTY(type, name) liqelligence::core::channel_property_impl<property_owner_t, type> name;
#define READONLY_PROPERTY(type, name) liqelligence::core::readonly_property_impl<property_owner_t, type> name;
