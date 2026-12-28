////////////////////////////////////////////////////////////////////////////////
/// \file      GPingPong.hpp
/// \brief     Alternates between two buffers while running a worker on a dedicated thread.
/// \version   0.1
/// \date      October 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GPINGPONG_HPP
#define GPINGPONG_HPP

#include <any>                // any
#include <atomic>             // atomic
#include <condition_variable> // condition_variable
#include <thread>             // thread

#include "GBuffer.hpp"

/// \brief Alternates between two buffers while running a worker on a dedicated thread.
class GPingPong {
   public:
    /// \brief Selects whether the worker reads from or writes to the buffers.
    enum StreamType {
        /// \brief The worker reads from the buffers.
        READER,
        /// \brief The worker writes to the buffers.
        WRITER
    };

    /// \brief Arguments passed to the worker function.
    struct WorkerArgs {
        GBuffer  *buffer;
        size_t   *buffer_counter;
        std::any *user_data;
    };

    /// \brief Signature of the function executed by the worker thread.
    typedef void (*WorkerFunc)(WorkerArgs *args);

    /// \brief Creates two buffers and starts the worker thread.
    GPingPong(size_t chunk_bytes, size_t chunks_number, StreamType stream_type, WorkerFunc worker_func, std::any *user_data = nullptr);

    /// \brief Stops and joins the worker thread, then frees both buffers.
    ~GPingPong();

    GPingPong(const GPingPong&)            = delete;
    GPingPong& operator=(const GPingPong&) = delete;
    GPingPong(GPingPong&&)                 = delete;
    GPingPong& operator=(GPingPong&&)      = delete;

    /// \brief Returns the current scheduling priority of the worker thread.
    int GetThreadPriority();

    /// \brief Changes the scheduling priority of the worker thread and returns whether it succeeded.
    bool SetThreadPriority(int priority);

    /// \brief Reads one chunk from the current buffer and returns whether the operation succeeded.
    bool Read(void *dst_buffer, size_t dst_bytes);

    /// \brief Writes one chunk to the current buffer and returns whether the operation succeeded.
    bool Write(void *src_buffer, size_t src_bytes);

   private:
    template <typename T>
    inline bool UseNext(void *buffer, size_t bytes);

    struct ThreadArgs {
        std::atomic<bool>       *thread_exit;
        std::atomic<bool>       *thread_busy;
        std::mutex              *thread_mutex;
        std::condition_variable *thread_order;
    };

    struct TBufferPair {
        GBuffer *focus;
        GBuffer *after;
    };

    const size_t            m_chunk_bytes;
    const size_t            m_chunks_number;
    const StreamType        m_stream_type;
    TBufferPair             m_buffer_pair[2];
    int                     m_buffer_pair_id;
    size_t                  m_buffer_counter;
    std::atomic<bool>       m_thread_exit;
    std::atomic<bool>       m_thread_busy;
    std::mutex              m_thread_mutex;
    std::condition_variable m_thread_order;
    std::thread             m_thread_loop;
    ThreadArgs              m_thread_args;
    WorkerArgs              m_worker_args;
    WorkerFunc              m_worker_func;
};

#endif // GPINGPONG_HPP
