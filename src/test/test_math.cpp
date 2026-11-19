#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <core/math/math.hpp>

namespace liqelligence::test
{
    TEST_CASE("Compare", "[math]")
    {
        SECTION("Equal")
        {
            REQUIRE(core::math::equal(0.f, 0.f));
        }
    }

    TEST_CASE("Angle", "[math]")
    {
        SECTION("Angle 2d")
        {
            struct test_item {
                fvector2d first;
                fvector2d second;
                float angle = 0.f;
                bool abs = false;
            };

            constexpr std::array<test_item, 11u> test_data
            {
                test_item { {}, {}, 0.f },
                test_item { { 10.f, 0.f }, { -42.f, 0.f }, core::math::fpi, true },
                test_item { { 0.f, 22.f }, { 0.f, -33.f }, core::math::fpi, true },
                test_item { { 10.f, 22.f }, { -20.f, -44.f }, core::math::fpi, true },
                test_item { { 15.f, 0.f }, { 100.f, 100.f }, core::math::fpi / 4.f },
                test_item { { 12.f, 0.f }, { 0.f, -2.f }, -core::math::fpi / 2.f },
                test_item { { 12.f, 12.f }, { -15.f, 15.f }, core::math::fpi / 2.f },
                test_item { { -15.f, 15.f }, { 12.f, 12.f }, -core::math::fpi / 2.f },
                test_item { { -67.f, 67.f }, { -3.f, -3.f }, core::math::fpi / 2.f },
                test_item { { 10.f, 0.f }, { 5.f, -8.66025403784438646764f }, -core::math::fpi / 3.f },
                test_item { { 0.f, 10.f }, { 5.f, -8.66025403784438646764f }, -core::math::fpi * 5.f / 6.f }
            };

            for (const auto& it : test_data) {
                const auto angle = core::math::angle(it.first, it.second);
                REQUIRE_THAT(it.abs ? core::math::abs(angle) : angle, Catch::Matchers::WithinAbs(it.angle, 100.f * core::math::fepsilon));
            }
        }

        SECTION("Vector rotate 2d")
        {
            struct test_item {
                fvector2d source;
                fvector2d result;
                float angle = 0.f;
            };

            constexpr std::array<test_item, 100u> test_data
            {
                test_item { {}, {}, 0.f },
                test_item { {}, {}, core::math::fpi },
                test_item { { 1.f, 1.f }, { 1.f, 1.f }, 0.f },
                test_item { { 1.f, 0.f }, { 0.f, 1.f }, core::math::fpi / 2.f },
                test_item { { 1.f, 0.f }, { 0.f, 1.f }, core::math::fpi * 5 / 2.f },
                test_item { { 1.f, 0.f }, { 0.f, -1.f }, -core::math::fpi / 2.f },
                test_item { { 1.f, 0.f }, { 0.f, -1.f }, -core::math::fpi * 5 / 2.f },
                test_item { { 10.f, 5.f }, { -5.f, 10.f }, core::math::fpi / 2.f },
                test_item { { 0.866025403784438646764f, 0.5f }, { -0.866025403784438646764f, 0.5f }, core::math::fpi / 3.f * 2.f }
            };

            for (const auto& it : test_data) {
                const auto rotated = core::math::rotate(it.source, it.angle);
                CHECK_THAT(rotated.x, Catch::Matchers::WithinAbs(it.result.x, 100.f * core::math::fepsilon));
                CHECK_THAT(rotated.y, Catch::Matchers::WithinAbs(it.result.y, 100.f * core::math::fepsilon));
                REQUIRE_THAT(core::math::length(rotated), Catch::Matchers::WithinAbs(core::math::length(it.source), 100.f * core::math::fepsilon));
            }
        }
    }
}
