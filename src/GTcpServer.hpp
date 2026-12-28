////////////////////////////////////////////////////////////////////////////////
/// \file      GTcpServer.hpp
/// \brief     Accepts TCP connections and exchanges stream data on a bound local address and port.
/// \version   0.1
/// \date      December 2026
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GTCPSERVER_HPP
#define GTCPSERVER_HPP

#include <cstdint> // uint16_t
#include <string>  // string

#include "GBuffer.hpp"

/// \brief Accepts TCP connections and exchanges stream data on a bound local address and port.
class GTcpServer {
   public:
    /// \brief Binds to the local address and port, starts listening, and allocates the stream buffer.
    GTcpServer(const std::string& local_addr, uint16_t local_port, uint32_t recv_timeout_ms = 1000);
    /// \brief Closes the sockets and frees the stream buffer.
    ~GTcpServer();

    GTcpServer(const GTcpServer&)            = delete;
    GTcpServer& operator=(const GTcpServer&) = delete;
    GTcpServer(GTcpServer&&)                 = delete;
    GTcpServer& operator=(GTcpServer&&)      = delete;

    /// \brief Returns whether the listening socket is ready.
    auto is_ready() { return m_is_ready; }

    /// \brief Returns whether a client connection has been accepted.
    auto is_connected() { return m_is_connected; }

    /// \brief Waits for an incoming connection, accepts it, and replaces any existing connection.
    bool Accept();

    /// \brief Closes the accepted client connection.
    void Disconnect();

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
    int      m_client_fd{-1};
    GBuffer *m_buffer{nullptr};
    bool     m_is_ready{false};
    bool     m_is_connected{false};
    uint32_t m_recv_timeout_ms{0};
};

#endif // GTCPSERVER_HPP
