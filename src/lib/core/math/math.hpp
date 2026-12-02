#pragma once

#include <core/math/constants.hpp>
#include <core/math/types.hpp>
#include <gl/glew.h>
#include <glm/ext.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>
#include <numbers>
#include <cmath>

namespace liqelligence::core::math
{
    template<typename t_value>
        requires std::integral<t_value> || std::floating_point<t_value>
    t_value abs(t_value value)
    {
        return glm::abs(value);
    }

    template<floating_vector t_vector>
    t_vector max(const t_vector& first, const t_vector& second)
    {
        return glm::max(first, second);
    }

    template<typename t_value>
        requires std::integral<t_value> || std::floating_point<t_value>
    t_value clamp(t_value value, t_value min, t_value max)
    {
        return glm::clamp(value, min, max);
    }

    template<std::floating_point t_value>
    bool equal(t_value first, t_value second)
    {
        return glm::equal(first, second, glm::epsilon<t_value>());
    }

    template<floating_vector t_vector>
    bool equal(const t_vector& first, const t_vector& second)
    {
        return glm::all(glm::equal(first, second, glm::epsilon<typename t_vector::value_type>()));
    }

    template<floating_vector t_vector>
    bool equal_any(const t_vector& first, const t_vector& second)
    {
        return glm::any(glm::equal(first, second, glm::epsilon<typename t_vector::value_type>()));
    }

    template<floating_vector t_vector>
    t_vector normalize(t_vector value)
    {
        if (glm::length2(value) <= glm::epsilon<typename t_vector::value_type>()) {
            return value;
        }

        return glm::normalize(value);
    }

    template<std::floating_point t_value>
    t_value sqrt(t_value value)
    {
        return glm::sqrt(value);
    }

    template<floating_vector t_vector>
    t_vector sqrt(t_vector value)
    {
        return glm::sqrt(value);
    }

    template<std::floating_point t_value>
    float cos(t_value value)
    {
        return glm::cos(value);
    }

    template<std::floating_point t_value>
    float sin(t_value value)
    {
        return glm::sin(value);
    }

    template<floating_vector t_vector>
    float angle(const t_vector& first, const t_vector& second)
    {
        if (glm::length2(first) <= glm::epsilon<typename t_vector::value_type>() || glm::length2(second) <= glm::epsilon<typename t_vector::value_type>()) {
            return 0.f;
        }

        return glm::orientedAngle(glm::normalize(first), glm::normalize(second));
    }

    template<floating_vector t_vector>
    float length(const t_vector& vector)
    {
        return glm::length(vector);
    }

    fvector2d rotate(const fvector2d& vector, float angle);
}
