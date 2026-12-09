#pragma once

#include <core/math/constants.hpp>
#include <core/math/types.hpp>
#include <gl/glew.h>
#include <glm/ext.hpp>
#include <glm/gtx/projection.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>
#include <numbers>
#include <cmath>

namespace liqelligence::core::math
{
    template<floating_vector t_vector>
    bool is_null(const t_vector& value)
    {
        return glm::length2(value) <= glm::epsilon<typename t_vector::value_type>();
    }

    template<floating_vector t_vector>
    t_vector normalize(t_vector value)
    {
        if (is_null(value)) {
            return {};
        }

        return glm::normalize(value);
    }

    template<floating_vector t_vector>
    typename t_vector::value_type length(const t_vector& vector)
    {
        return glm::length(vector);
    }

    template<typename t_value>
        requires std::integral<t_value> || std::floating_point<t_value>
    t_value abs(t_value value)
    {
        return glm::abs(value);
    }

    template<typename t_value>
        requires std::integral<t_value> || std::floating_point<t_value>
    t_value max(t_value first, t_value second)
    {
        return glm::max(first, second);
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

    template<floating_vector t_vector>
    t_vector clamp(const t_vector& value, const t_vector& min, const t_vector& max)
    {
        return glm::clamp(value, min, max);
    }

    template<floating_vector t_vector>
    t_vector clamp(const t_vector& value, typename t_vector::value_type max_length)
    {
        if (is_null(value) || max_length < glm::epsilon<typename t_vector::value_type>()) {
            return {};
        }

        return length(value) > max_length ? normalize(value) * max_length : value;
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
        if (is_null(first) || is_null(second)) {
            return 0.f;
        }

        return glm::orientedAngle(glm::normalize(first), glm::normalize(second));
    }

    template<floating_vector t_vector>
    t_vector project(const t_vector& vector, const t_vector& onto)
    {
        if (is_null(onto) || glm::dot(vector, onto) <= 0.f) {
            return {};
        }

        return clamp(glm::proj(vector, onto), length(onto));
    }

    fvector2d rotate(const fvector2d& vector, float angle);
}
