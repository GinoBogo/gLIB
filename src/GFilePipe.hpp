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

#include "GPingPong.hpp"

/// \brief Streams fixed-size chunks between files through a ping-pong worker.
class GFilePipe {
   public:
    /// \brief Creates a reader or writer pipe from a filename format, chunk size, chunk count, and stream direction.
    GFilePipe(const std::string& filename_fmt, size_t chunk_bytes, size_t chunks_number, GPingPong::StreamType stream_type);

    /// \brief Frees the underlying ping-pong worker.
    ~GFilePipe();

    /// \brief Reads the next chunk into the destination buffer and returns whether the read succeeded.
    inline bool Read(void *dst_buffer, size_t dst_bytes) { return m_ping_pong->Read(dst_buffer, dst_bytes); }

    /// \brief Writes the next chunk from the source buffer and returns whether the write succeeded.
    inline bool Write(void *src_buffer, size_t src_bytes) { return m_ping_pong->Write(src_buffer, src_bytes); }

   private:
    std::any   m_user_data;
    GPingPong *m_ping_pong;
};

#endif // GFILEPIPE_HPP
