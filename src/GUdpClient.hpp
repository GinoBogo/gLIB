////////////////////////////////////////////////////////////////////////////////
/// \file      GUdpClient.hpp
/// \brief     Sends and receives UDP datagrams to a remote address through a connected socket.
/// \version   0.1
/// \date      January 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GUDPCLIENT_HPP
#define GUDPCLIENT_HPP

#include <cstdint> // uint16_t
#include <string>  // string

#include "GBuffer.hpp"

/// \brief Sends and receives UDP datagrams to a remote address through a connected socket.
class GUdpClient {
   public:
    /// \brief Connects to the remote address and port and allocates a maximum-size datagram buffer.
    GUdpClient(const std::string& remote_addr, uint16_t remote_port, uint32_t recv_timeout_ms = 1000);
    /// \brief Closes the socket and frees the datagram buffer.
    ~GUdpClient();

    GUdpClient(const GUdpClient&)            = delete;
    GUdpClient& operator=(const GUdpClient&) = delete;
    GUdpClient(GUdpClient&&)                 = delete;
    GUdpClient& operator=(GUdpClient&&)      = delete;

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
    bool Send(void *src_buffer, size_t src_bytes) __attribute__((hot));

    /// \brief Returns a pointer to the internal datagram buffer.
    auto buffer() { return m_buffer; }

   private:
    int      m_socket_fd{-1};
    GBuffer *m_buffer{nullptr};
    bool     m_is_ready{false};
};

#endif // GUDPCLIENT_HPP
