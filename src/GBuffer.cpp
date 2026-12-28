////////////////////////////////////////////////////////////////////////////////
/// \file      GBuffer.cpp
/// \brief     A fixed-size byte buffer with separate read and write positions.
/// \version   0.2
/// \date      October 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GBuffer.hpp"

#include <fmt/format.h> // format

#include <cstdlib> // free, malloc, size_t
#include <cstring> // memcpy, memset

#include "GLogger.hpp" // LOG_WRITE, error

/// \brief Constructs a buffer of the requested size and zero-initializes it.
GBuffer::GBuffer(size_t bytes) {
    if (bytes == 0) {
        bytes = 1;
    }
    m_size = bytes;
    m_data = static_cast<char *>(std::malloc(m_size));
    if (m_data == nullptr) {
        m_size = 0;
        m_next = nullptr;
        m_rest = 0;
        m_used = 0;
        return;
    }
    Zeros();
}

/// \brief Frees the allocated buffer memory.
GBuffer::~GBuffer() {
    std::free(m_data);
}

/// \brief Resets the read and write positions without changing the buffer contents.
void GBuffer::Clear() {
    if (m_data == nullptr) {
        return;
    }
    m_next = m_data;
    m_rest = m_size;
    m_used = 0;
}

/// \brief Resets the positions and fills the buffer with zero bytes.
void GBuffer::Zeros() {
    if (m_data == nullptr) {
        return;
    }
    m_next = m_data;
    m_rest = m_size;
    m_used = 0;
    std::memset(m_data, 0, m_size);
}

/// \brief Copies the requested number of bytes from the start of the buffer and advances the read position.
bool GBuffer::Read(void *dst_buffer, size_t dst_bytes) {
    if (m_data != nullptr && dst_bytes <= m_size && dst_buffer != nullptr) {
        std::memcpy(dst_buffer, m_data, dst_bytes);
        m_next = m_data + dst_bytes;
        m_rest = m_size - dst_bytes;
        m_used = dst_bytes;
        return true;
    }
    LOG_WRITE(error, fmt::format("\"{}(...)\" has wrong arguments", __func__));
    return false;
}

/// \brief Copies the requested number of bytes from the current read position and reports whether the buffer is empty.
bool GBuffer::ReadNext(void *dst_buffer, size_t dst_bytes, bool *is_empty) {
    if (m_data != nullptr && dst_bytes <= m_rest && dst_buffer != nullptr && is_empty != nullptr) {
        std::memcpy(dst_buffer, m_next, dst_bytes);
        m_next += dst_bytes;
        m_rest -= dst_bytes;
        m_used += dst_bytes;

        *is_empty = (m_rest == 0);
        return true;
    }
    LOG_WRITE(error, fmt::format("\"{}(...)\" has wrong arguments", __func__));
    return false;
}

/// \brief Copies the requested number of bytes from the source to the start of the buffer and advances the write position.
bool GBuffer::Write(const void *src_buffer, size_t src_bytes) {
    if (m_data != nullptr && src_bytes <= m_size && src_buffer != nullptr) {
        std::memcpy(m_data, src_buffer, src_bytes);
        m_next = m_data + src_bytes;
        m_rest = m_size - src_bytes;
        m_used = src_bytes;
        return true;
    }
    LOG_WRITE(error, fmt::format("\"{}(...)\" has wrong arguments", __func__));
    return false;
}

/// \brief Copies the requested number of bytes to the current write position and reports whether the buffer is full.
bool GBuffer::WriteNext(const void *src_buffer, size_t src_bytes, bool *is_full) {
    if (m_data != nullptr && src_bytes <= m_rest && src_buffer != nullptr && is_full != nullptr) {
        std::memcpy(m_next, src_buffer, src_bytes);
        m_next += src_bytes;
        m_rest -= src_bytes;
        m_used += src_bytes;

        *is_full = (m_rest == 0);
        return true;
    }
    LOG_WRITE(error, fmt::format("\"{}(...)\" has wrong arguments", __func__));
    return false;
}

/// \brief Sets the number of valid bytes and adjusts the read and write positions.
bool GBuffer::SetUsed(size_t bytes) {
    if (m_data == nullptr || bytes > m_size) {
        LOG_WRITE(error, fmt::format("\"{}(...)\" has wrong arguments", __func__));
        return false;
    }
    m_next = m_data + bytes;
    m_rest = m_size - bytes;
    m_used = bytes;
    return true;
}

/// \brief Shifts the read position by a signed number of bytes, validating the resulting buffer usage.
bool GBuffer::ShiftNext(long bytes) {
    if (m_data == nullptr) {
        LOG_WRITE(error, fmt::format("\"{}(...)\" has wrong arguments", __func__));
        return false;
    }
    auto used{static_cast<long>(m_used) + bytes};
    if (used < 0 || used > static_cast<long>(m_size)) {
        LOG_WRITE(error, fmt::format("\"{}(...)\" has wrong arguments", __func__));
        return false;
    }
    if (bytes >= 0) {
        m_next += static_cast<size_t>(bytes);
        m_rest -= static_cast<size_t>(bytes);
        m_used += static_cast<size_t>(bytes);
    } else {
        m_next -= static_cast<size_t>(-bytes);
        m_rest += static_cast<size_t>(-bytes);
        m_used -= static_cast<size_t>(-bytes);
    }
    return true;
}
