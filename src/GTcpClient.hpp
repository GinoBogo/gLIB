////////////////////////////////////////////////////////////////////////////////
/// \file      GTcpClient.hpp
/// \brief     Sends and receives TCP stream data to a remote address through a connected socket.
/// \version   0.1
/// \date      December 2026
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GTCPCLIENT_HPP
#define GTCPCLIENT_HPP

#include <cstdint> // uint16_t
#include <string>  // string

#include "GBuffer.hpp"

/// \brief Sends and receives TCP stream data to a remote address through a connected socket.
class GTcpClient {
   public:
    /// \brief Connects to the remote address and port and allocates the stream buffer.
    GTcpClient(const std::string& remote_addr, uint16_t remote_port, uint32_t recv_timeout_ms = 1000);
    /// \brief Closes the socket and frees the stream buffer.
    ~GTcpClient();

    GTcpClient(const GTcpClient&)            = delete;
    GTcpClient& operator=(const GTcpClient&) = delete;
    GTcpClient(GTcpClient&&)                 = delete;
    GTcpClient& operator=(GTcpClient&&)      = delete;

    /// \brief Returns whether the socket is ready for sending and receiving.
    auto is_ready() { return m_is_ready; }

    /// \brief Receives one chunk of stream data into the internal buffer.
    bool Receive();

    /// \brief Receives one chunk of stream data into the given buffer.
    bool Receive(GBuffer *dst_buffer);

    /// \brief Receives one chunk of stream data into the given buffer and reports the number of bytes received.
    bool Receive(void *dst_buffer, size_t *dst_bytes) __attribute__((hot));

    /// \brief Sends the contents of the internal buffer.
    bool Send();

    /// \brief Sends the contents of the given buffer.
    bool Send(GBuffer *src_buffer);

    /// \brief Sends the given number of bytes from the given buffer.
    bool Send(void *src_buffer, size_t src_bytes) __attribute__((hot));

    /// \brief Returns a pointer to the internal stream buffer.
    auto buffer() { return m_buffer; }

   private:
    int      m_socket_fd{-1};
    GBuffer *m_buffer{nullptr};
    bool     m_is_ready{false};
};

#endif // GTCPCLIENT_HPP
