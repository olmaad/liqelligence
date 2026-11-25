#include "framebuffer_library.hpp"

#include <core/glwrappers/framebuffer.hpp>
#include <core/context/context.hpp>
#include <core/draw/screen.hpp>

namespace liqelligence::core::resource
{
    framebuffer_library::framebuffer_library()
    {
        _connections.add(context::get<draw::screen>().on_size_changed, [this](uvector2d size) { handle_size_changed(size); });
    }

    void framebuffer_library::add_fullscreen(const std::string& name)
    {
        if (has(name)) {
            return;
        }

        auto buffer = std::make_shared<gl::framebuffer>(context::get<draw::screen>().get_size());
        add(name, std::move(buffer));

        _fullscreen_names.emplace(name);
    }

    void framebuffer_library::process_removed(const std::string& name)
    {
        _fullscreen_names.erase(name);
    }

    void framebuffer_library::handle_size_changed(uvector2d size)
    {
        auto names = std::move(_fullscreen_names);
        _fullscreen_names.clear();

        for (const auto& it : names) {
            remove(it);
            add(it, std::make_shared<gl::framebuffer>(size));
        }

        _fullscreen_names = std::move(names);
    }
}