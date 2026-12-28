////////////////////////////////////////////////////////////////////////////////
/// \file      GTcpClient.cpp
/// \brief     Sends and receives TCP stream data to a remote address through a connected socket.
/// \version   0.1
/// \date      December 2026
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GTcpClient.hpp"

#include <netdb.h>      // addrinfo, freeaddrinfo, gai_strerror, getaddrinfo
#include <strings.h>    // bzero
#include <sys/socket.h> // MSG_NOSIGNAL, setsockopt, socket, SOL_SOCKET, SO_RCVTIMEO
#include <sys/time.h>   // timeval
#include <unistd.h>     // close

#include <cerrno>  // errno
#include <cstring> // size_t, strerror, strlen

#include "GLogger.hpp" // Write, error

// Size of the internal TCP stream buffer: 64 KiB
#define TCP_MAX_SIZE 65536

static void logError_not_ready(const char *file, size_t line) {
    GLogger::Write(GLogger::error, file, line, "Socket not ready");
}

static void logError_strerror(const char *file, size_t line, int error_code) {
    GLogger::Write(GLogger::error, file, line, strerror(error_code));
}

static void logError_gai_strerror(const char *file, size_t line, int error_code) {
    GLogger::Write(GLogger::error, file, line, gai_strerror(error_code));
}

static ssize_t recv_stream(int socket_fd, void *dst_buffer, size_t dst_bytes) {
    ssize_t bytes;

    do {
        bytes = recv(socket_fd, dst_buffer, dst_bytes, 0);
    } while (bytes == -1 && errno == EINTR);

    if (bytes == -1) {
        logError_strerror(__FILE__, __LINE__, errno);
        return -1;
    }
    if (bytes == 0) {
        GLogger::Write(GLogger::error, __FILE__, __LINE__, "Connection closed by peer");
        return 0;
    }

    return bytes;
}

static bool send_stream(int socket_fd, const void *src_buffer, size_t src_bytes) {
    auto        data{static_cast<const char *>(src_buffer)};
    size_t      sent{0};
    ssize_t     bytes;

    while (sent < src_bytes) {
        do {
            bytes = send(socket_fd, data + sent, src_bytes - sent, MSG_NOSIGNAL);
        } while (bytes == -1 && errno == EINTR);

        if (bytes == -1) {
            logError_strerror(__FILE__, __LINE__, errno);
            return false;
        }
        if (bytes == 0) {
            GLogger::Write(GLogger::error, __FILE__, __LINE__, "Connection closed by peer");
            return false;
        }

        sent += static_cast<size_t>(bytes);
    }

    return true;
}

/// \brief Connects to the remote address and port and allocates the stream buffer.
GTcpClient::GTcpClient(const std::string& remote_addr, uint16_t remote_port, uint32_t recv_timeout_ms) {
    struct addrinfo  hints{};
    struct addrinfo *res{nullptr};

    bzero(&hints, sizeof(hints));
    hints.ai_family   = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    auto s_addr{remote_addr.c_str()};
    auto r_port{std::to_string(remote_port)}; // avoid dangling pointer
    auto s_port{r_port.c_str()};

    if (!strlen(s_addr)) {
        s_addr = "127.0.0.1";
    }

    auto error_code{getaddrinfo(s_addr, s_port, &hints, &res)};
    if (error_code != 0) {
        logError_gai_strerror(__FILE__, __LINE__, error_code);
        goto free_and_exit;
    }

    m_socket_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (m_socket_fd == -1) {
        logError_strerror(__FILE__, __LINE__, errno);
        goto free_and_exit;
    }

    if (recv_timeout_ms > 0) {
        timeval tv{};
        tv.tv_sec  = static_cast<time_t>(recv_timeout_ms / 1000);
        tv.tv_usec = static_cast<suseconds_t>((recv_timeout_ms % 1000) * 1000);
        if (setsockopt(m_socket_fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) == -1) {
            logError_strerror(__FILE__, __LINE__, errno);
        }
    }

    if (connect(m_socket_fd, res->ai_addr, res->ai_addrlen) == -1) {
        logError_strerror(__FILE__, __LINE__, errno);
        close(m_socket_fd);
        m_socket_fd = -1;
        goto free_and_exit;
    }

    m_buffer   = new GBuffer(TCP_MAX_SIZE);
    m_is_ready = true;

free_and_exit:
    if (res != nullptr) {
        freeaddrinfo(res);
    }
}

/// \brief Closes the socket and frees the stream buffer.
GTcpClient::~GTcpClient() {
    if (m_socket_fd != -1) {
        close(m_socket_fd);
    }

    if (m_buffer != nullptr) {
        delete m_buffer;
    }
}

/// \brief Receives one chunk of stream data into the internal buffer.
bool GTcpClient::Receive() {
    if (!m_is_ready) {
        logError_not_ready(__FILE__, __LINE__);
        return false;
    }

    auto bytes{recv_stream(m_socket_fd, m_buffer->data(), m_buffer->size())};
    if (bytes <= 0) {
        return false;
    }

    return m_buffer->SetUsed(static_cast<size_t>(bytes));
}

/// \brief Receives one chunk of stream data into the given buffer.
bool GTcpClient::Receive(GBuffer *dst_buffer) {
    if (!m_is_ready) {
        logError_not_ready(__FILE__, __LINE__);
        return false;
    }
    if (dst_buffer == nullptr) {
        return false;
    }

    auto bytes{recv_stream(m_socket_fd, dst_buffer->data(), dst_buffer->size())};
    if (bytes <= 0) {
        return false;
    }

    return dst_buffer->SetUsed(static_cast<size_t>(bytes));
}

/// \brief Receives one chunk of stream data into the given buffer and reports the number of bytes received.
bool GTcpClient::Receive(void *dst_buffer, size_t *dst_bytes) {
    if (!m_is_ready) {
        logError_not_ready(__FILE__, __LINE__);
        return false;
    }
    if (dst_buffer == nullptr || dst_bytes == nullptr) {
        return false;
    }
    if (*dst_bytes == 0) {
        return false;
    }

    auto bytes{recv_stream(m_socket_fd, dst_buffer, *dst_bytes)};
    if (bytes <= 0) {
        return false;
    }

    *dst_bytes = static_cast<size_t>(bytes);
    return true;
}

/// \brief Sends the contents of the internal buffer.
bool GTcpClient::Send() {
    if (!m_is_ready) {
        logError_not_ready(__FILE__, __LINE__);
        return false;
    }

    return send_stream(m_socket_fd, m_buffer->data(), m_buffer->used());
}

/// \brief Sends the contents of the given buffer.
bool GTcpClient::Send(GBuffer *src_buffer) {
    if (!m_is_ready) {
        logError_not_ready(__FILE__, __LINE__);
        return false;
    }
    if (src_buffer == nullptr) {
        return false;
    }

    return send_stream(m_socket_fd, src_buffer->data(), src_buffer->used());
}

/// \brief Sends the given number of bytes from the given buffer.
bool GTcpClient::Send(void *src_buffer, size_t src_bytes) {
    if (!m_is_ready) {
        logError_not_ready(__FILE__, __LINE__);
        return false;
    }
    if (src_buffer == nullptr) {
        return false;
    }

    return send_stream(m_socket_fd, src_buffer, src_bytes);
}
