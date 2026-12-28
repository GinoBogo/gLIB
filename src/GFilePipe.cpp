////////////////////////////////////////////////////////////////////////////////
/// \file      GFilePipe.cpp
/// \brief     Streams fixed-size chunks between files through a ping-pong worker.
/// \version   0.2
/// \date      December 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GFilePipe.hpp"

#include <fmt/format.h> // format

#include <fstream> // ifstream, ofstream

#include "GLogger.hpp" // LOG_WRITE, error

namespace g_file_pipe {
    void fileReader(GPingPong::WorkerArgs *args) {
        if (args == nullptr || args->buffer == nullptr) {
            return;
        }
        auto filename{fmt::format(std::any_cast<std::string>(*args->user_data), *args->buffer_counter)};

        auto stream{std::ifstream(filename, std::ios::binary)};
        if (!stream.is_open()) {
            LOG_WRITE(error, fmt::format("Unable to open file for reading: {}", filename));
            return;
        }
        auto dst_data{args->buffer->data()};
        auto dst_size{args->buffer->size()};
        stream.read(dst_data, static_cast<std::streamsize>(dst_size));
        if (!stream) {
            LOG_WRITE(error, fmt::format("Unable to read file: {}", filename));
        }
        stream.close();
    }

    void fileWriter(GPingPong::WorkerArgs *args) {
        if (args == nullptr || args->buffer == nullptr) {
            return;
        }
        auto filename{fmt::format(std::any_cast<std::string>(*args->user_data), *args->buffer_counter)};

        auto stream{std::ofstream(filename, std::ios::binary)};
        if (!stream.is_open()) {
            LOG_WRITE(error, fmt::format("Unable to open file for writing: {}", filename));
            return;
        }
        auto dst_data{args->buffer->data()};
        auto dst_size{args->buffer->size()};
        stream.write(dst_data, static_cast<std::streamsize>(dst_size));
        if (!stream) {
            LOG_WRITE(error, fmt::format("Unable to write file: {}", filename));
        }
        stream.close();
    }
} // namespace g_file_pipe

/// \brief Creates a reader or writer pipe from a filename format, chunk size, chunk count, and stream direction.
GFilePipe::GFilePipe(const std::string& filename_fmt, size_t chunk_bytes, size_t chunks_number, GPingPong::StreamType stream_type) {
    m_user_data = filename_fmt;

    switch (stream_type) {
        case GPingPong::READER:
            m_ping_pong = new GPingPong(chunk_bytes, chunks_number, GPingPong::READER, g_file_pipe::fileReader, &m_user_data);
            break;
        case GPingPong::WRITER:
            m_ping_pong = new GPingPong(chunk_bytes, chunks_number, GPingPong::WRITER, g_file_pipe::fileWriter, &m_user_data);
            break;
        default:
            m_ping_pong = nullptr;
            LOG_WRITE(error, "Wrong \"stream_type\" value");
            break;
    }
}

/// \brief Frees the underlying ping-pong worker.
GFilePipe::~GFilePipe() {
    delete m_ping_pong;
}
