////////////////////////////////////////////////////////////////////////////////
/// \file      GFifo.hpp
/// \brief     A fixed-capacity, thread-safe FIFO ring buffer with overflow and underflow metrics.
/// \version   0.1
/// \date      April 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GFIFO_HPP
#define GFIFO_HPP

#include <condition_variable> // condition_variable
#include <mutex>              // lock_guard, mutex, unique_lock

/// \brief A fixed-capacity, thread-safe FIFO ring buffer with overflow and underflow metrics.
class GFifo {
   public:
    // clang-format off
    /// \brief Tag type used by Acquire to wait until the FIFO is not empty.
    struct WAIT_IF_EMPTY    { bool _; };
    /// \brief Tag type used by Acquire to wait until the FIFO is not full.
    struct WAIT_IF_FULL     { bool _; };
    /// \brief Tag type used by Release to signal a consumer when the FIFO is not empty.
    struct SIGNAL_NOT_EMPTY { bool _; };
    /// \brief Tag type used by Release to signal a producer when the FIFO is not full.
    struct SIGNAL_NOT_FULL  { bool _; };

    // clang-format on

    /// \brief Constructs a FIFO with the given payload bytes per slot and depth.
    GFifo(size_t bytes, size_t depth);

    /// \brief Frees the ring buffer memory.
    ~GFifo();

    GFifo(const GFifo&)            = delete;
    GFifo& operator=(const GFifo&) = delete;
    GFifo(GFifo&&)                 = delete;
    GFifo& operator=(GFifo&&)      = delete;

    /// \brief Resets the overflow and underflow counters.
    void ResetMetrics() __attribute__((cold));

    /// \brief Clears the ring buffer and resets the overflow and underflow counters.
    void Clear() __attribute__((cold));

    /// \brief Clears the ring buffer and fills all memory with zero bytes.
    void Zeros() __attribute__((cold));

    /// \brief Copies the given bytes into the next free slot and returns whether the push succeeded.
    bool Push(void *src_buffer, size_t src_bytes) __attribute__((hot));

    /// \brief Copies the oldest slot into the destination and returns whether the pop succeeded.
    bool Pop(void *dst_buffer, size_t *dst_bytes) __attribute__((hot));

    /// \brief Waits until the FIFO satisfies the condition encoded by the tag type T.
    template <typename T>
    void Acquire() {
        if constexpr (std::is_same_v<T, WAIT_IF_EMPTY>) {
            std::unique_lock<std::mutex> lock{m_mutex};
            m_event.wait(lock, [this] { return m_data == nullptr || m_used > 0; });
        }
        if constexpr (std::is_same_v<T, WAIT_IF_FULL>) {
            std::unique_lock<std::mutex> lock{m_mutex};
            m_event.wait(lock, [this] { return m_data == nullptr || m_free > 0; });
        }
    }

    /// \brief Notifies a waiter when the condition encoded by the tag type T is true.
    template <typename T>
    void Release() {
        if constexpr (std::is_same_v<T, SIGNAL_NOT_EMPTY>) {
            std::lock_guard<std::mutex> lock{m_mutex};
            if (m_used) {
                m_event.notify_one();
            }
        }
        if constexpr (std::is_same_v<T, SIGNAL_NOT_FULL>) {
            std::lock_guard<std::mutex> lock{m_mutex};
            if (m_free) {
                m_event.notify_one();
            }
        }
    }

    /// \brief Returns the usable payload bytes per slot.
    size_t bytes() { return m_bytes - sizeof(size_t); }

    /// \brief Returns the number of slots in the ring buffer.
    size_t depth() { return m_depth; }

    /// \brief Returns the number of rejected push attempts.
    size_t overflow() {
        const std::lock_guard<std::mutex> lock(m_mutex);
        return m_overflow;
    }

    /// \brief Returns the number of empty pop attempts.
    size_t underflow() {
        const std::lock_guard<std::mutex> lock(m_mutex);
        return m_underflow;
    }

   private:
    const size_t m_bytes;
    const size_t m_depth;
    size_t       m_iR;
    size_t       m_iW;
    char        *m_data;
    size_t       m_free;
    size_t       m_used;
    size_t       m_overflow;
    size_t       m_underflow;

    std::mutex              m_mutex;
    std::condition_variable m_event;

    void reset_metrics();

    void clear();

    void zeros();
};

#endif // GFIFO_HPP
