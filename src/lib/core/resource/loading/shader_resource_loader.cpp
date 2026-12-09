#include "shader_resource_loader.hpp"

#include <core/resource/types/shader.hpp>
#include <core/resource/loading/data_loader.hpp>
#include <core/resource/library/shader_library.hpp>
#include <core/context/context.hpp>

namespace liqelligence::core::resource
{
    bool shader_resource_loader::valid() const
    {
        const auto paths = find_paths();
        return !paths.empty();
    }

    bool shader_resource_loader::loaded() const
    {
        const auto& shaders = context::get<library>().get<shader_library>();
        return shaders.has(get_name());
    }

    void shader_resource_loader::load() const
    {
        if (!_loader || !valid()) {
            return;
        }

        const std::unordered_map<std::filesystem::path, shader::type> types{
            { ".frag", shader::type::fragment },
            { ".vert", shader::type::vertex },
            { ".comp", shader::type::compute }
        };

        auto code = find_paths()
            | std::views::transform([this, &types](const auto& it) { return std::make_pair(types.at(it.extension()), _loader->read_data(it)); })
            | std::ranges::to<std::unordered_map>();

        auto resource = std::make_shared<shader>(std::move(code));
        if (!resource->valid()) {
            return;
        }

        auto& shaders = context::get<library>().get<shader_library>();
        shaders.add(get_name(), std::move(resource));
    }

    void shader_resource_loader::unload() const
    {
        auto& shaders = context::get<library>().get<shader_library>();
        shaders.remove(get_name());
    }

    std::vector<std::filesystem::path> shader_resource_loader::find_paths() const
    {
        constexpr std::array<std::string_view, 3> extensions{
            "frag",
            "vert",
            "comp"
        };

        return extensions
            | std::views::transform([this](const auto& it) { auto path = _path; return path.replace_extension(it); })
            | std::views::filter([](const auto& it) { return std::filesystem::exists(it); })
            | std::ranges::to<std::vector>();
    }

    std::vector<uint8_t> shader_resource_loader::load_data() const
    {
        return {};
    }
}
