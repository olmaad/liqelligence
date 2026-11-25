#pragma once

#include <boost/signals2/signal.hpp>

namespace liqelligence::core
{
    template<typename... t_args>
    using signal = boost::signals2::signal<t_args...>;

    using connection = boost::signals2::connection;

    class connections
    {
    public:
        connections();
        connections(const connections&);
        connections(connections&&) noexcept;
        ~connections() noexcept = default;

        connections& operator=(const connections&);
        connections& operator=(connections&&) noexcept;

        template<typename... t_args, typename t_handler>
        void add(signal<t_args...>& signal, t_handler handler)
        {
            _connections.emplace_back(signal.connect(handler));
        }

        void clear();

    private:
        std::vector<connection> _connections;

    };
}
