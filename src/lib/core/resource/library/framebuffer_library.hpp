#pragma once

#include <core/resource/library/library.hpp>

namespace liqelligence::core::gl
{
    class framebuffer;
}

namespace liqelligence::core::resource
{
    class framebuffer_library : public resource_library<gl::framebuffer>
    {
    public:
        ~framebuffer_library() noexcept override = default;

    };
}
