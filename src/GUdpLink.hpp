////////////////////////////////////////////////////////////////////////////////
/// \file      GUdpLink.hpp
/// \brief     Wraps a UDP client or server and pairs send/receive operations with a worker callback.
/// \version   0.1
/// \date      January 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GUDPLINK_HPP
#define GUDPLINK_HPP

#include <any>     // any
#include <cstdint> // uint16_t
#include <string>  // string

#include "GBuffer.hpp"

namespace g_udp_link {
    /// \brief Tag type selecting the client (master) side of a UDP link.
    struct MASTER {};

    /// \brief Tag type selecting the server (slave) side of a UDP link.
    struct SLAVE {};

    /// \brief Arguments passed to the worker function of a UDP link.
    struct WorkerArgs {
        GBuffer  *query_buffer;
        GBuffer  *reply_buffer;
        std::any *custom_data;
    };

    /// \brief Signature of the worker function executed after a send or receive operation.
    typedef bool (*WorkerFunc)(WorkerArgs args);

} // namespace g_udp_link

/// \brief Wraps a UDP client or server and pairs send/receive operations with a worker callback.
template <typename T>
class GUdpLink {
   public:
    /// \brief Creates a UDP client or server at the given address and port.
    GUdpLink(const std::string& addr, uint16_t port);
    /// \brief Destroys the wrapped UDP client or server.
    ~GUdpLink();

    GUdpLink(const GUdpLink&)            = delete;
    GUdpLink& operator=(const GUdpLink&) = delete;
    GUdpLink(GUdpLink&&)                 = delete;
    GUdpLink& operator=(GUdpLink&&)      = delete;

    /// \brief Returns whether the wrapped UDP client or server is ready.
    bool is_ready();

    /// \brief Sends a query, waits for the reply, and invokes func with the reply contents.
    bool SendQuery_WaitReply(g_udp_link::WorkerFunc func, g_udp_link::WorkerArgs args);

    /// \brief Waits for a query, invokes func with the query contents, and sends the reply.
    bool WaitQuery_SendReply(g_udp_link::WorkerFunc func, g_udp_link::WorkerArgs args);

   private:
    void *m_udp_link{nullptr};
};

#endif // GUDPLINK_HPP
