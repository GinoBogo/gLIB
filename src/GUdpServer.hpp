////////////////////////////////////////////////////////////////////////////////
/// \file      GUdpServer.hpp
/// \brief     Sends and receives UDP datagrams on a local address and port through a bound socket.
/// \version   0.1
/// \date      January 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GUDPSERVER_HPP
#define GUDPSERVER_HPP

#include <sys/socket.h> // sockaddr_storage, socklen_t

#include <cstdint> // uint16_t
#include <string>  //string

#include "GBuffer.hpp"

/// \brief Sends and receives UDP datagrams on a local address and port through a bound socket.
class GUdpServer {
   public:
    /// \brief Binds to the local address and port and allocates a maximum-size datagram buffer.
    GUdpServer(const std::string& local_addr, uint16_t local_port, uint32_t recv_timeout_ms = 1000);
    /// \brief Closes the socket and frees the datagram buffer.
    ~GUdpServer();

    GUdpServer(const GUdpServer&)            = delete;
    GUdpServer& operator=(const GUdpServer&) = delete;
    GUdpServer(GUdpServer&&)                 = delete;
    GUdpServer& operator=(GUdpServer&&)      = delete;

    /// \brief Returns whether the socket is ready for sending and receiving.
    auto is_ready() { return m_is_ready; }

    /// \brief Receives one datagram into the internal buffer.
    bool Receive();

    /// \brief Receives one datagram into the given buffer.
    bool Receive(GBuffer *dst_buffer);

    /// \brief Receives one datagram into the given buffer and reports the number of bytes received.
    bool Receive(void *dst_buffer, size_t *dst_bytes) __attribute__((hot));

    /// \brief Sends the contents of the internal buffer.
    bool Send();

    /// \brief Sends the contents of the given buffer.
    bool Send(GBuffer *src_buffer);

    /// \brief Sends the given number of bytes from the given buffer.
    bool Send(void *scr_buffer, size_t src_bytes) __attribute__((hot));

    /// \brief Returns a pointer to the internal datagram buffer.
    auto buffer() { return m_buffer; }

   private:
    int      m_socket_fd{-1};
    GBuffer *m_buffer{nullptr};
    bool     m_is_ready{false};

    struct sockaddr_storage m_peer_addr{};

    socklen_t m_peer_addr_len{sizeof(struct sockaddr_storage)};
    bool      m_has_peer{false};
};

#endif // GUDPSERVER_HPP
