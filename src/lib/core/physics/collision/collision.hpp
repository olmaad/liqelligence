#pragma once

#include <core/context/item.hpp>
#include <core/glwrappers/texture.hpp>

namespace liqelligence::core::component
{
    class i_collision_component;
}

namespace liqelligence::core::physics::collision
{
    class system : public context_item
    {
    public:
        system();
        ~system() noexcept override;

        void calculate_collisions(const std::vector<std::reference_wrapper<component::i_collision_component>>& components);

    private:
        static void prepare_collision_map(const std::vector<std::reference_wrapper<component::i_collision_component>>& components);
        static std::tuple<gl::texture, std::vector<fvector2d>> prepare_force_texture(const std::vector<std::reference_wrapper<component::i_collision_component>>& components);

    };
}
