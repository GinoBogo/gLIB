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

#include <cstring>
#include <exception>
#include <fstream> // ifstream, ofstream

#include "GLogger.hpp" // LOG_WRITE, error

namespace g_file_pipe {
    static GFilePipe::UserData *get_user_data(GPingPong::WorkerArgs *args) {
        if (args == nullptr || args->user_data == nullptr) {
            return nullptr;
        }
        return std::any_cast<GFilePipe::UserData>(args->user_data);
    }

    void fileReader(GPingPong::WorkerArgs *args) {
        auto *ud = get_user_data(args);
        if (ud == nullptr || args->buffer == nullptr) {
            if (ud != nullptr) {
                ud->error.store(true);
            }
            return;
        }
        try {
            auto filename{fmt::format(fmt::runtime(ud->filename_fmt), *args->buffer_counter)};

            auto stream{std::ifstream(filename, std::ios::binary)};
            if (!stream.is_open()) {
                LOG_WRITE(error, fmt::format("Unable to open file for reading: {}", filename));
                ud->error.store(true);
                return;
            }
            auto dst_data{args->buffer->data()};
            auto dst_size{args->buffer->size()};
            stream.read(dst_data, static_cast<std::streamsize>(dst_size));
            auto count = static_cast<size_t>(stream.gcount());
            if (count < dst_size) {
                std::memset(dst_data + count, 0, dst_size - count);
                if (!stream.eof()) {
                    LOG_WRITE(error, fmt::format("Unable to read file: {}", filename));
                    ud->error.store(true);
                }
            }
            args->buffer->SetUsed(count);
            stream.close();
        } catch (const std::exception& e) {
            LOG_WRITE(error, fmt::format("fileReader exception: {}", e.what()));
            ud->error.store(true);
        }
    }

    void fileWriter(GPingPong::WorkerArgs *args) {
        auto *ud = get_user_data(args);
        if (ud == nullptr || args->buffer == nullptr) {
            if (ud != nullptr) {
                ud->error.store(true);
            }
            return;
        }
        try {
            auto filename{fmt::format(fmt::runtime(ud->filename_fmt), *args->buffer_counter)};

            auto stream{std::ofstream(filename, std::ios::binary)};
            if (!stream.is_open()) {
                LOG_WRITE(error, fmt::format("Unable to open file for writing: {}", filename));
                ud->error.store(true);
                return;
            }
            auto dst_data{args->buffer->data()};
            auto dst_size{args->buffer->used()};
            stream.write(dst_data, static_cast<std::streamsize>(dst_size));
            if (!stream) {
                LOG_WRITE(error, fmt::format("Unable to write file: {}", filename));
                ud->error.store(true);
            }
            stream.close();
        } catch (const std::exception& e) {
            LOG_WRITE(error, fmt::format("fileWriter exception: {}", e.what()));
            ud->error.store(true);
        }
    }
} // namespace g_file_pipe

/// \brief Creates a reader or writer pipe from a filename format, chunk size, chunk count, and stream direction.
GFilePipe::GFilePipe(const std::string& filename_fmt, size_t chunk_bytes, size_t chunks_number, GPingPong::StreamType stream_type) {
    m_ud.filename_fmt = filename_fmt;
    m_ud.error.store(false);
    m_user_data_any = &m_ud;

    switch (stream_type) {
        case GPingPong::READER:
            m_ping_pong = new GPingPong(chunk_bytes, chunks_number, GPingPong::READER, g_file_pipe::fileReader, &m_user_data_any);
            break;
        case GPingPong::WRITER:
            m_ping_pong = new GPingPong(chunk_bytes, chunks_number, GPingPong::WRITER, g_file_pipe::fileWriter, &m_user_data_any);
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
