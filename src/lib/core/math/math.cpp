#include "math.hpp"

namespace liqelligence::core::math
{
    fvector2d rotate(const fvector2d& vector, float angle)
    {
        if (glm::length2(vector) <= fepsilon || equal(angle, 0.f)) {
            return vector;
        }

        return glm::rotate(vector, angle);
    }
}
