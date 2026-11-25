#pragma once

#include <core/resource/library/library.hpp>
#include <core/utils/signals.hpp>
#include <core/math/types.hpp>

namespace liqelligence::core::gl
{
    class framebuffer;
}

namespace liqelligence::core::resource
{
    class framebuffer_library : public resource_library<gl::framebuffer>
    {
    public:
        framebuffer_library();
        ~framebuffer_library() noexcept override = default;

        void add_fullscreen(const std::string& name);

    private:
        void process_removed(const std::string& name) override;
        void handle_size_changed(uvector2d size);

    private:
        connections _connections;
        std::unordered_set<std::string> _fullscreen_names;

    };
}
