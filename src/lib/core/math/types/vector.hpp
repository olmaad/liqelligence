#pragma once

#include <glm/glm.hpp>

namespace liqelligence
{
    using bvector2d = glm::bvec2;
    using bvector3d = glm::bvec3;
    using bvector4d = glm::bvec4;

    using vector2d = glm::ivec2;
    using vector3d = glm::ivec3;
    using vector4d = glm::ivec4;

    using uvector2d = glm::uvec2;
    using uvector3d = glm::uvec3;
    using uvector4d = glm::uvec4;

    using fvector2d = glm::fvec2;
    using fvector3d = glm::fvec3;
    using fvector4d = glm::fvec4;

    using color_vector = glm::fvec4;

    template<typename t_vector>
    concept floating_vector = std::same_as<t_vector, fvector2d>
        || std::same_as<t_vector, fvector3d>
        || std::same_as<t_vector, fvector4d>;
}

template<>
struct std::hash<liqelligence::color_vector>
{
    static void pack(std::size_t& to, float value, uint8_t offset)
    {
        to |= (static_cast<std::size_t>(static_cast<int16_t>(value * 1000.f)) << offset * 16u);
    }

    std::size_t operator()(const liqelligence::color_vector& value) const noexcept
    {
        std::size_t result = 0u;

        pack(result, value.a, 0u);
        pack(result, value.r, 1u);
        pack(result, value.g, 2u);
        pack(result, value.b, 3u);

        return result;
    }
};
