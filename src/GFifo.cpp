////////////////////////////////////////////////////////////////////////////////
/// \file      GFifo.cpp
/// \brief     A fixed-capacity, thread-safe FIFO ring buffer with overflow and underflow metrics.
/// \version   0.1
/// \date      April 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GFifo.hpp"

#include <cstdlib> // free, malloc, size_t
#include <cstring> // memcpy, memset

typedef union {
    size_t *size;
    char   *ptr;
} size_ptr;

/// \brief Constructs a FIFO with the given payload bytes per slot and depth, or leaves it empty when allocation fails.
GFifo::GFifo(size_t bytes, size_t depth) : m_bytes(bytes + sizeof(size_t)), m_depth(depth) {
    m_data = static_cast<char *>(std::malloc(m_bytes * m_depth));
    if (m_data == nullptr) {
        m_iR        = 0;
        m_iW        = 0;
        m_free      = 0;
        m_used      = 0;
        m_overflow  = 0;
        m_underflow = 0;
        return;
    }
    zeros();
}

/// \brief Frees the ring buffer memory.
GFifo::~GFifo() {
    std::free(m_data);
}

void GFifo::reset_metrics() {
    m_overflow  = 0;
    m_underflow = 0;
}

void GFifo::clear() {
    m_iR   = 0;
    m_iW   = 0;
    m_free = m_depth;
    m_used = 0;
    reset_metrics();
}

void GFifo::zeros() {
    clear();
    std::memset(m_data, 0, m_bytes * m_depth);
}

/// \brief Resets the overflow and underflow counters.
void GFifo::ResetMetrics() {
    const std::lock_guard<std::mutex> lock(m_mutex);
    reset_metrics();
}

/// \brief Clears the ring buffer and resets the overflow and underflow counters.
void GFifo::Clear() {
    const std::lock_guard<std::mutex> lock(m_mutex);
    clear();
}

/// \brief Clears the ring buffer and fills all memory with zero bytes.
void GFifo::Zeros() {
    const std::lock_guard<std::mutex> lock(m_mutex);
    zeros();
}

/// \brief Copies the given bytes into the next free slot and returns whether the push succeeded.
bool GFifo::Push(void *src_buffer, size_t src_bytes) {
    auto result{false};
    if (m_data == nullptr) {
        return false;
    }
    if (src_buffer != nullptr && src_bytes <= (m_bytes - sizeof(size_t))) {
        {
            const std::lock_guard<std::mutex> lock(m_mutex);
            if (m_free > 0) {
                --m_free;
                ++m_used;

                char *slot = m_data + (m_iW * m_bytes);

                if (++m_iW == m_depth) {
                    m_iW = 0;
                }

                std::memcpy(slot, &src_bytes, sizeof(size_t));
                std::memcpy(slot + sizeof(size_t), src_buffer, src_bytes);
                result = true;
            } else {
                ++m_overflow;
            }
        }
    }
    return result;
}

/// \brief Copies the oldest slot into the destination and returns whether the pop succeeded.
bool GFifo::Pop(void *dst_buffer, size_t *dst_bytes) {
    auto result{false};
    if (m_data == nullptr) {
        return false;
    }
    if (dst_buffer != nullptr && dst_bytes != nullptr) {
        {
            const std::lock_guard<std::mutex> lock(m_mutex);
            if (m_used > 0) {
                ++m_free;
                --m_used;

                char *slot = m_data + (m_iR * m_bytes);

                if (++m_iR == m_depth) {
                    m_iR = 0;
                }

                std::memcpy(dst_bytes, slot, sizeof(size_t));
                std::memcpy(dst_buffer, slot + sizeof(size_t), *dst_bytes);
                result = true;
            } else {
                ++m_underflow;
            }
        }
    }
    return result;
}
