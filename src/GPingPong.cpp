////////////////////////////////////////////////////////////////////////////////
/// \file      GPingPong.cpp
/// \brief     Alternates between two buffers while running a worker on a dedicated thread.
/// \version   0.1
/// \date      October 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GPingPong.hpp"

#include <fmt/format.h> // format

#include <stdexcept>

#include "GLogger.hpp"         // LOG_WRITE, error, info, trace
#include "GThreadPriority.hpp" // get_priority, get_priority_range, set_priority

#define PING 0
#define PONG 1

/// \brief Creates two buffers and starts the worker thread.
GPingPong::GPingPong(size_t chunk_bytes, size_t chunks_number, StreamType stream_type, WorkerFunc worker_func, std::any *user_data)
    : m_chunk_bytes{chunk_bytes}, m_chunks_number{chunks_number}, m_stream_type{stream_type} {
    if (m_chunk_bytes == 0 || m_chunks_number == 0 || m_chunks_number > (static_cast<size_t>(-1) / m_chunk_bytes)) {
        throw std::invalid_argument("GPingPong: invalid buffer size");
    }

    m_buffer_pair[0].focus = new GBuffer(m_chunk_bytes * m_chunks_number);
    m_buffer_pair[0].after = new GBuffer(m_chunk_bytes * m_chunks_number);
    m_buffer_pair[1].focus = m_buffer_pair[0].after;
    m_buffer_pair[1].after = m_buffer_pair[0].focus;
    m_buffer_pair_id       = PING;
    m_buffer_counter       = 0;
    m_thread_exit          = false;
    m_thread_busy          = false;

    m_thread_args.thread_exit  = &m_thread_exit;
    m_thread_args.thread_busy  = &m_thread_busy;
    m_thread_args.thread_mutex = &m_thread_mutex;
    m_thread_args.thread_order = &m_thread_order;

    m_worker_args.buffer         = nullptr;
    m_worker_args.buffer_counter = &m_buffer_counter;
    m_worker_args.user_data      = user_data;
    m_worker_func                = worker_func;

    if (m_stream_type == READER) { // fill both buffers before the first Read()
        for (auto *buf : {m_buffer_pair[0].focus, m_buffer_pair[0].after}) {
            m_worker_args.buffer = buf;
            m_worker_func(&m_worker_args);
            ++m_buffer_counter;
        }
    }

    auto t_loop = [](ThreadArgs *t_args, WorkerArgs *w_args, WorkerFunc w_func) {
        std::unique_lock<std::mutex> lock(*t_args->thread_mutex);
        while (true) {
            t_args->thread_order->wait(lock, [t_args] { return t_args->thread_exit->load() || t_args->thread_busy->load(); });
            if (!t_args->thread_busy->load()) {
                break; // exit requested and no work pending
            }
            lock.unlock(); // do not hold the mutex during I/O
            w_func(w_args);
            ++(*w_args->buffer_counter);
            lock.lock();
            t_args->thread_busy->store(false);
            t_args->thread_order->notify_all();
        }
    };

    m_thread_loop = std::thread(t_loop, &m_thread_args, &m_worker_args, m_worker_func);
}

/// \brief Stops and joins the worker thread, then frees both buffers.
GPingPong::~GPingPong() {
    {
        std::unique_lock<std::mutex> lock(m_thread_mutex);
        m_thread_order.wait(lock, [this] { return !m_thread_busy.load(); });
        auto *focus = m_buffer_pair[m_buffer_pair_id].focus;
        if (m_stream_type == WRITER && focus != nullptr && focus->used() > 0) { // flush the partial buffer
            m_worker_args.buffer = focus;
            m_thread_busy        = true;
        }
        m_thread_exit = true;
    }
    m_thread_order.notify_all();

    if (m_thread_loop.joinable()) {
        m_thread_loop.join();
    }

    delete m_buffer_pair[0].focus;
    delete m_buffer_pair[0].after;
}

/// \brief Returns the current scheduling priority of the worker thread.
int GPingPong::GetThreadPriority() {
    return GThreadPriority::get_priority(m_thread_loop);
}

/// \brief Changes the scheduling priority of the worker thread and returns whether it succeeded.
bool GPingPong::SetThreadPriority(int priority) {
    int min_priority, max_priority;
    GThreadPriority::get_priority_range(m_thread_loop, &min_priority, &max_priority);

    if (min_priority <= priority and priority <= max_priority) {
        if (GThreadPriority::set_priority(m_thread_loop, priority)) {
            LOG_WRITE(trace, "Thread priority has been changed");
            return true;
        } else {
            LOG_WRITE(error, "Unable to change the thread priority");
        }
    } else {
        LOG_WRITE(error, "Wrong thread priority value");
        LOG_WRITE(info, fmt::format("Valid thread priority values: [{} → {}]", min_priority, max_priority));
    }
    return false;
}

/// \brief Reads one chunk from the current buffer and returns whether the operation succeeded.
bool GPingPong::Read(void *dst_buffer, size_t dst_bytes) {
    if (m_stream_type == READER && dst_buffer != nullptr && dst_bytes == m_chunk_bytes) {
        return UseNext<bool>(dst_buffer, dst_bytes);
    }
    LOG_WRITE(error, fmt::format("Wrong \"{}\" function usage", __func__));
    return false;
}

/// \brief Writes one chunk to the current buffer and returns whether the operation succeeded.
bool GPingPong::Write(void *src_buffer, size_t src_bytes) {
    if (m_stream_type == WRITER && src_buffer != nullptr && src_bytes == m_chunk_bytes) {
        return UseNext<long>(src_buffer, src_bytes);
    }
    LOG_WRITE(error, fmt::format("Wrong \"{}\" function usage", __func__));
    return false;
}

template <typename T>
bool GPingPong::UseNext(void *buffer, size_t bytes) {
    auto  toggle_buffer{false};
    auto *_focus{m_buffer_pair[m_buffer_pair_id].focus};
    auto *_after{m_buffer_pair[m_buffer_pair_id].after};

    // Last chunk of this buffer: wait for the worker BEFORE consuming it
    if (_focus->rest() == bytes) {
        std::unique_lock<std::mutex> lock(m_thread_mutex);
        m_thread_order.wait(lock, [this] { return !m_thread_busy.load(); });
    }

    bool ok;
    if constexpr (std::is_same_v<T, bool>) {
        ok = _focus->ReadNext(buffer, bytes, &toggle_buffer);
    } else {
        ok = _focus->WriteNext(buffer, bytes, &toggle_buffer);
    }

    if (ok && toggle_buffer) {
        {
            std::lock_guard<std::mutex> lock(m_thread_mutex);
            m_worker_args.buffer = _focus;
            m_thread_busy        = true;
        }
        m_thread_order.notify_all();
        _after->Clear();
        m_buffer_pair_id = !m_buffer_pair_id;
    }
    return ok;
}
