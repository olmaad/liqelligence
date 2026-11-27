#include "screen.hpp"

#include <gl/glew.h>
#include <core/resource/types/shader.hpp>

namespace liqelligence::core::draw
{
    screen::screen()
        : _surfaces({ surface{} })
    {
    }

    uvector2d screen::get_size() const
    {
        return _surfaces.front().size;
    }

    void screen::set_size(uvector2d value)
    {
        _surfaces.front().size = value;
        on_size_changed(value);
    }

    const surface& screen::get_current_surface() const
    {
        return _surfaces.back();
    }

    void screen::push_surface(surface value)
    {
        _surfaces.emplace_back(std::move(value));
        apply_current_surface();
    }

    void screen::pop_surface()
    {
        if (_surfaces.size() <= 1u) {
            return;
        }

        _surfaces.pop_back();
        apply_current_surface();
    }

    void screen::fill_uniforms(const resource::shader& shader) const
    {
        shader.set_uniform("u_screen_size", fvector2d(get_current_surface().size));
    }

    void screen::apply_current_surface() const
    {
        const auto& current = get_current_surface();
        glViewport(0, 0, current.size.x, current.size.y);
    }
}
