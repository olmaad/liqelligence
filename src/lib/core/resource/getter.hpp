#pragma once

namespace liqelligence::core::resource
{
    template<typename t_resource>
    std::shared_ptr<t_resource> find(const std::string& name)
    {
        static_assert(false, "Please implement find method for this resource type");
        return {};
    }
}
