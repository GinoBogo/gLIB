////////////////////////////////////////////////////////////////////////////////
/// \file      GLogger.cpp
/// \brief     Logs timestamped messages to standard output and an optional file.
/// \version   0.4
/// \date      November 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GLogger.hpp"

#include <fmt/chrono.h> // chrono formatting
#include <fmt/format.h> // format

#include <algorithm>  // min
#include <cstring>    // memcpy, memset, strnlen
#include <ctime>      // localtime_r
#include <filesystem> // path
#include <fstream>    // ofstream
#include <iostream>   // cout, endl
#include <mutex>

namespace GLogger {

    static bool is_open{false};

    static std::ofstream fout{};

    static std::mutex log_mutex;

    static const char *flags[6] = {"DEBUG", "ERROR", "FATAL", "INFO", "TRACE", "WARNING"};

    /// \brief Returns the current local time with microsecond precision.
    std::string GetDateTime() {
        auto tp{std::chrono::system_clock::now()};
        auto us{std::chrono::duration_cast<std::chrono::microseconds>(tp.time_since_epoch()) % 1'000'000};
        auto tt{std::chrono::system_clock::to_time_t(tp)};

        std::tm tm{};
        if (localtime_r(&tt, &tm) == nullptr) {
            return fmt::format("{}.{}", tp.time_since_epoch().count(), us.count());
        }
        return fmt::format("{:%Y-%m-%d %H:%M:%S}.{:06d}", tm, us.count());
    }

    /// \brief Opens or replaces the log file and reports whether it is already open.
    void Initialize(const std::string& filename) {
        const std::lock_guard<std::mutex> lock(log_mutex);
        is_open = fout.is_open();
        if (is_open) {
            // Avoid recursive lock; write directly.
            auto text{fmt::format(
                "{} | {:<8} | {:>30} ({:04}) | {}", GetDateTime(), flags[warning], "GLogger.cpp", __LINE__, "File stream already opened")};
            std::cout << text << std::endl;
            fout << text << std::endl;
            std::cout.flush();
            fout.flush();
        } else {
            fout    = std::ofstream(filename);
            is_open = fout.is_open();
        }
    }

    /// \brief Writes a timestamped log message to standard output and the log file.
    void Write(Type type, const char *file, const size_t line, const std::string& message) {
        const std::lock_guard<std::mutex> lock(log_mutex);
        auto                              time{GetDateTime()};
        auto                              flag{flags[type]};
        auto                              name{std::filesystem::path(file).filename()};
        auto                              text{fmt::format("{} | {:<8} | {:>30} ({:04}) | {}", time, flag, name.string(), line, message)};

        if (!is_open) {
            fout    = std::ofstream(name.replace_extension(".log").string());
            is_open = fout.is_open();
        }

        using namespace std;
        cout << text << endl;
        if (is_open) {
            fout << text << endl;
            fout.flush();
        }

        cout.flush();
    }

    /// \brief Aligns text within a fixed span and null-terminates the result.
    // WARNING: unsafe function (dst must have capacity >= span + 1)
    char *AlignText(Alignment mode, const char *src, char *dst, size_t span, char filler) {
        if (src == nullptr || dst == nullptr) {
            return nullptr;
        }

        std::memset(dst, filler, span);
        size_t dst_shift = 0;
        size_t src_len   = ::strnlen(src, span);

        switch (mode) {
            case right:
                dst_shift = (span - src_len);
                break;

            case center:
                dst_shift = (span - src_len) / 2;
                break;

            case left:
            default:
                break;
        }

        src_len = std::min(src_len, span - dst_shift);
        std::memcpy(dst + dst_shift, src, src_len);
        dst[span] = '\0';

        return dst;
    }
} // namespace GLogger
