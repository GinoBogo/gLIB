////////////////////////////////////////////////////////////////////////////////
/// \file      GUdpLink.cpp
/// \brief     Wraps a UDP client or server and pairs send/receive operations with a worker callback.
/// \version   0.1
/// \date      January 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GUdpLink.hpp"

#include <fmt/format.h> // format

#include "GLogger.hpp"    // Write, error
#include "GUdpClient.hpp" // GUdpClient
#include "GUdpServer.hpp" // GUdpServer

using namespace g_udp_link;

static void logError_invalid_call(const char *file, size_t line, const char *mode, const char *func) {
    auto msg{fmt::format("\"{}\" cannot be called in {} mode", mode, func)};
    GLogger::Write(GLogger::error, file, line, msg);
}

/// \brief Creates a UDP client or server at the given address and port.
template <typename T>
GUdpLink<T>::GUdpLink(const std::string& addr, uint16_t port) {
    if constexpr (std::is_same_v<T, MASTER>) {
        m_udp_link = new GUdpClient(addr, port);
    }
    if constexpr (std::is_same_v<T, SLAVE>) {
        m_udp_link = new GUdpServer(addr, port);
    }
}

/// \brief Destroys the wrapped UDP client or server.
template <typename T>
GUdpLink<T>::~GUdpLink() {
    if (m_udp_link != nullptr) {
        if constexpr (std::is_same_v<T, MASTER>) {
            delete static_cast<GUdpClient *>(m_udp_link);
        }
        if constexpr (std::is_same_v<T, SLAVE>) {
            delete static_cast<GUdpServer *>(m_udp_link);
        }
    }
}

/// \brief Returns whether the wrapped UDP client or server is ready.
template <typename T>
bool GUdpLink<T>::is_ready() {
    auto check{false};
    if (m_udp_link != nullptr) {
        if constexpr (std::is_same_v<T, MASTER>) {
            check = (static_cast<GUdpClient *>(m_udp_link))->is_ready();
        }
        if constexpr (std::is_same_v<T, SLAVE>) {
            check = (static_cast<GUdpServer *>(m_udp_link))->is_ready();
        }
    }
    return check;
}

/// \brief Sends a query, waits for the reply, and invokes func with the reply contents.
template <typename T>
bool GUdpLink<T>::SendQuery_WaitReply(WorkerFunc func, WorkerArgs args) {
    if constexpr (std::is_same_v<T, MASTER>) {
        auto udp_client{static_cast<GUdpClient *>(m_udp_link)};
        if (udp_client == nullptr) {
            return false;
        }
        return udp_client->Send(args.query_buffer) && udp_client->Receive(args.reply_buffer) && func(args);
    }
    if constexpr (std::is_same_v<T, SLAVE>) {
        logError_invalid_call(__FILE__, __LINE__, "SLAVE", __func__);
    }
    return false;
}

/// \brief Waits for a query, invokes func with the query contents, and sends the reply.
template <typename T>
bool GUdpLink<T>::WaitQuery_SendReply(WorkerFunc func, WorkerArgs args) {
    if constexpr (std::is_same_v<T, SLAVE>) {
        auto udp_server{static_cast<GUdpServer *>(m_udp_link)};
        if (udp_server == nullptr) {
            return false;
        }
        return udp_server->Receive(args.query_buffer) && func(args) && udp_server->Send(args.reply_buffer);
    }
    if constexpr (std::is_same_v<T, MASTER>) {
        logError_invalid_call(__FILE__, __LINE__, "MASTER", __func__);
    }
    return false;
}

template class GUdpLink<MASTER>;
template class GUdpLink<SLAVE>;
