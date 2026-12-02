#pragma once

namespace liqelligence::core::draw
{
    template<typename t_bindable>
    concept bindable_type = requires(t_bindable bindable) {
        bindable.bind();
        bindable.unbind();
    };

    template<bindable_type t_bindable, typename t_bind_settings = bool>
    class scoped_bind
    {
    public:
        scoped_bind(t_bindable& bindable)
            : _bindable(bindable)
        {
            _bindable.bind();
        }

        scoped_bind(t_bindable& bindable, t_bind_settings settings)
            : _bindable(bindable)
            , _settings(settings)
        {
            _bindable.bind(_settings);
        }

        ~scoped_bind()
        {
            if constexpr (std::invocable<decltype(&t_bindable::bind), t_bindable&, t_bind_settings>) {
                _bindable.unbind(_settings);
            }
            else {
                _bindable.unbind();
            }
        }

        t_bindable& operator*() { return _bindable; }
        const t_bindable& operator*() const { return _bindable; }
        t_bindable* operator->() { return &_bindable; }
        const t_bindable* operator->() const { return &_bindable; }

    private:
        t_bindable& _bindable;
        t_bind_settings _settings = {};

    };
}
