#pragma once

#include <glm/ext/scalar_constants.hpp>

namespace liqelligence::core::math
{
    constexpr inline auto fpi = glm::pi<float>();
    constexpr inline auto dpi = glm::pi<double>();

    constexpr inline auto fepsilon = glm::epsilon<float>();
    constexpr inline auto depsilon = glm::epsilon<double>();
}
