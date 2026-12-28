////////////////////////////////////////////////////////////////////////////////
/// \file      GCircularBuffer.hpp
/// \brief     A fixed-capacity circular buffer for power-of-two sizes.
/// \version   0.1
/// \date      March, 2025
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GCIRCULARBUFFER_HPP
#define GCIRCULARBUFFER_HPP

#include <cassert> // assert
#include <cstddef> // size_t
#include <vector>  // vector

// *****************************************************************************
// *****************************************************************************
// SEGMENT Class
// *****************************************************************************
// *****************************************************************************

/// \brief A fixed-capacity circular buffer for power-of-two sizes.
template <typename T, size_t N>
class GCircularBuffer {
   private:
    std::vector<T> m_buffer;
    size_t         m_head{0};
    size_t         m_tail{0};
    size_t         m_size;
    bool           m_full{false};

   public:
    /// \brief Constructs a buffer with N slots, where N must be a power of two.
    explicit GCircularBuffer() : m_buffer(N), m_size(N) { static_assert((N & (N - 1)) == 0, "Buffer size must be a power of 2"); }

    /// \brief Adds a default-constructed element and returns whether the buffer was not full.
    bool push() {
        if (m_full) {
            return false;
        }

        m_buffer[m_head] = T{};

        m_head = (m_head + 1) & (m_size - 1); // valid for power of 2 sizes
        m_full = (m_head == m_tail);

        return true;
    }

    /// \brief Adds the given element and returns whether the buffer was not full.
    bool push(const T& item) {
        if (m_full) {
            return false;
        }

        m_buffer[m_head] = item;

        m_head = (m_head + 1) & (m_size - 1); // valid for power of 2 sizes
        m_full = (m_head == m_tail);

        return true;
    }

    /// \brief Removes and returns the oldest element, or returns null when the buffer is empty.
    T *pop() {
        if (is_empty()) {
            return nullptr;
        }

        T *item = &m_buffer[m_tail];

        m_tail = (m_tail + 1) & (m_size - 1); // valid for power of 2 sizes
        m_full = false;

        return item;
    }

    /// \brief Clears the buffer contents and resets both read and write positions.
    void clear() {
        m_head = 0;
        m_tail = 0;
        m_full = false;
    }

    /// \brief Resizes the buffer to contain new_count elements by pushing or popping as needed.
    bool resize(size_t new_count) {
        if (new_count > m_size) {
            return false;
        }

        size_t current_count = count();

        if (new_count > current_count) {
            size_t add_items = new_count - current_count;

            for (size_t i = 0; i < add_items; ++i) {
                if (!push()) {
                    return false;
                }
            }
        } else if (new_count < current_count) {
            size_t rem_items = current_count - new_count;

            for (size_t i = 0; i < rem_items; ++i) {
                if (pop() == nullptr) {
                    return false;
                }
            }
        }

        return true;
    }

    /// \brief Returns whether the buffer contains the given element.
    [[nodiscard]] bool contains(const T& item) const {
        for (size_t i = 0; i < count(); ++i) {
            if (at(i) == item) {
                return true;
            }
        }
        return false;
    }

    /// \brief Returns the index of the given element, or -1 when it is not present.
    [[nodiscard]] int find(const T& item) const {
        for (size_t i = 0; i < count(); ++i) {
            if (at(i) == item) {
                return (int)i;
            }
        }
        return -1;
    }

    /// \brief Returns the number of elements currently stored in the buffer.
    [[nodiscard]] constexpr size_t count() const {
        return m_full ? m_size : (m_head >= m_tail ? m_head - m_tail : m_size + m_head - m_tail);
    }

    /// \brief Returns whether the buffer contains no elements.
    [[nodiscard]] inline bool is_empty() const { return (!m_full && (m_head == m_tail)); }

    /// \brief Returns whether the buffer is at its full capacity.
    [[nodiscard]] inline bool is_full() const { return m_full; }

    /// \brief Returns the total capacity of the buffer in elements.
    [[nodiscard]] constexpr size_t capacity() const { return m_size; }

    /// \brief Returns a reference to the element at the given position, asserting that it is within the current count.
    T& operator[](size_t index) {
        assert(index < count());
        return m_buffer[(m_tail + index) & (m_size - 1)];
    } // valid for power of 2 sizes

    /// \brief Returns a const reference to the element at the given position, asserting that it is within the current count.
    const T& at(size_t index) const {
        assert(index < count());
        return m_buffer[(m_tail + index) & (m_size - 1)];
    } // valid for power of 2 sizes
};

#endif // GCIRCULARBUFFER_HPP

/*******************************************************************************
 End of File
 */
