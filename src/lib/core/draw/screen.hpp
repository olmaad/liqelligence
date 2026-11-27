#pragma once

#include <core/context/item.hpp>
#include <core/utils/signals.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::resource
{
    class shader;
}

namespace liqelligence::core::draw
{
    struct surface
    {
        uvector2d size;
    };

    class screen : public context_item
    {
    public:
        signal<void(uvector2d)> on_size_changed;

    public:
        screen();

        uvector2d get_size() const;
        void set_size(uvector2d value);

        const surface& get_current_surface() const;
        void push_surface(surface value);
        void pop_surface();

        void fill_uniforms(const resource::shader& shader) const;

    private:
        void apply_current_surface() const;

    private:
        std::deque<surface> _surfaces;

    };
}
