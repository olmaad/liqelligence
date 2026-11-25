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
    class screen : public context_item
    {
    public:
        signal<void(uvector2d)> on_size_changed;

    public:
        uvector2d get_size() const;
        void set_size(uvector2d value);

        void fill_uniforms(const resource::shader& shader) const;

    private:
        uvector2d _size;

    };
}
