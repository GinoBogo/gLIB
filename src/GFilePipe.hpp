////////////////////////////////////////////////////////////////////////////////
/// \file      GFilePipe.hpp
/// \brief     Streams fixed-size chunks between files through a ping-pong worker.
/// \version   0.2
/// \date      December 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GFILEPIPE_HPP
#define GFILEPIPE_HPP

#include <atomic>
#include <string>

#include "GPingPong.hpp"

/// \brief Streams fixed-size chunks between files through a ping-pong worker.
class GFilePipe {
   public:
    struct UserData {
        std::string       filename_fmt;
        std::atomic<bool> error{false};
    };

    /// \brief Creates a reader or writer pipe from a filename format, chunk size, chunk count, and stream direction.
    GFilePipe(const std::string& filename_fmt, size_t chunk_bytes, size_t chunks_number, GPingPong::StreamType stream_type);

    /// \brief Frees the underlying ping-pong worker.
    ~GFilePipe();

    GFilePipe(const GFilePipe&)            = delete;
    GFilePipe& operator=(const GFilePipe&) = delete;
    GFilePipe(GFilePipe&&)                 = delete;
    GFilePipe& operator=(GFilePipe&&)      = delete;

    /// \brief Reads the next chunk into the destination buffer and returns whether the read succeeded.
    inline bool Read(void *dst_buffer, size_t dst_bytes) {
        return m_ping_pong != nullptr && !m_ud.error.load() && m_ping_pong->Read(dst_buffer, dst_bytes);
    }

    /// \brief Writes the next chunk from the source buffer and returns whether the write succeeded.
    inline bool Write(void *src_buffer, size_t src_bytes) {
        return m_ping_pong != nullptr && !m_ud.error.load() && m_ping_pong->Write(src_buffer, src_bytes);
    }

    /// \brief Returns whether a worker I/O error has been reported.
    inline bool failed() const { return m_ud.error.load(); }

   private:
    UserData   m_ud;
    std::any   m_user_data_any;
    GPingPong *m_ping_pong{nullptr};
};

#endif // GFILEPIPE_HPP
