////////////////////////////////////////////////////////////////////////////////
/// \file      GBuffer.hpp
/// \brief     A fixed-size byte buffer with separate read and write positions.
/// \version   0.2
/// \date      October 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GBUFFER_HPP
#define GBUFFER_HPP

#include <cstddef> // size_t

/// \brief A fixed-size byte buffer with separate read and write positions.
class GBuffer {
   public:
    /// \brief Constructs a buffer of the requested size and zero-initializes it.
    GBuffer(size_t bytes);

    /// \brief Frees the allocated buffer memory.
    ~GBuffer();

    GBuffer(const GBuffer&)            = delete;
    GBuffer& operator=(const GBuffer&) = delete;
    GBuffer(GBuffer&&)                 = delete;
    GBuffer& operator=(GBuffer&&)      = delete;

    /// \brief Resets the read and write positions without changing the buffer contents.
    void Clear() __attribute__((cold));

    /// \brief Resets the positions and fills the buffer with zero bytes.
    void Zeros() __attribute__((cold));

    /// \brief Copies the requested number of bytes from the start of the buffer and advances the read position.
    bool Read(void *dst_buffer, size_t dst_bytes);

    /// \brief Copies the requested number of bytes from the current read position and reports whether the buffer is empty.
    bool ReadNext(void *dst_buffer, size_t dst_bytes, bool *is_empty) __attribute__((hot));

    /// \brief Copies the requested number of bytes from the source to the start of the buffer and advances the write position.
    bool Write(const void *src_buffer, size_t src_bytes);

    /// \brief Copies the requested number of bytes to the current write position and reports whether the buffer is full.
    bool WriteNext(const void *src_buffer, size_t src_bytes, bool *is_full) __attribute__((hot));

    /// \brief Sets the number of valid bytes and adjusts the read and write positions.
    bool SetUsed(size_t bytes) __attribute__((hot));

    /// \brief Shifts the read position by a signed number of bytes, validating the resulting buffer usage.
    bool ShiftNext(long bytes);

    /// \brief Returns a pointer to the start of the buffer.
    inline auto *data() { return m_data; }

    /// \brief Returns the total buffer capacity in bytes.
    inline auto size() { return m_size; }

    /// \brief Returns the number of bytes remaining before the write position.
    inline auto rest() { return m_rest; }

    /// \brief Returns the number of valid bytes currently in the buffer.
    inline auto used() { return m_used; }

   private:
    char  *m_data;
    char  *m_next;
    size_t m_size;
    size_t m_rest;
    size_t m_used;
};

#endif // GBUFFER_HPP
