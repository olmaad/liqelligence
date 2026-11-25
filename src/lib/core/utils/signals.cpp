#include "signals.hpp"

namespace liqelligence::core
{
    connections::connections()
    {
    }

    connections::connections(const connections&)
    {
    }

    connections::connections(connections&&) noexcept
    {
    }

    connections& connections::operator=(const connections&)
    {
        return *this;
    }

    connections& connections::operator=(connections&&) noexcept
    {
        return *this;
    }

    void connections::clear()
    {
        _connections.clear();
    }
}
