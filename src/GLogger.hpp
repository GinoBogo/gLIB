////////////////////////////////////////////////////////////////////////////////
/// \file      GLogger.hpp
/// \brief     Logs timestamped messages to standard output and an optional file.
/// \version   0.4
/// \date      November 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GLOGGER_HPP
#define GLOGGER_HPP

#include <cstdio> // snprintf
#include <string> // string

/// \brief Maximum length of a formatted log message.
#define LOG_MSG_MAXLEN                512
/// \brief Expands a log level, source file, and source line into logger arguments.
#define LOG_TYPE(type)                GLogger::type, __FILE__, __LINE__
/// \brief Writes a preformatted message at the given log level.
#define LOG_WRITE(type, message)      GLogger::Write(LOG_TYPE(type), message)
/// \brief Formats a message and writes it at the given log level.
#define LOG_FORMAT(type, format, ...) GLogger::Format(LOG_TYPE(type), format, __VA_ARGS__)

namespace GLogger {

    /// \brief Log severity levels.
    enum Type {
        /// \brief Detailed diagnostic information.
        debug,
        /// \brief An error that prevents an operation from completing.
        error,
        /// \brief A critical error that indicates the application cannot continue.
        fatal,
        /// \brief General informational messages.
        info,
        /// \brief Detailed tracing information.
        trace,
        /// \brief A warning about a potentially harmful condition.
        warning
    };

    /// \brief Text alignment modes for formatted output.
    enum Alignment {
        /// \brief Align text to the left.
        left,
        /// \brief Center text within the available span.
        center,
        /// \brief Align text to the right.
        right
    };

    /// \brief Opens or replaces the log file and reports whether it is already open.
    void Initialize(const std::string& filename);

    /// \brief Writes a timestamped log message to standard output and the log file.
    void Write(Type type, const char *file, size_t line, const std::string& message);

    /// \brief Formats a message with the supplied arguments and writes it at the given log level.
    template <class... Args>
    void Format(Type type, const char *file, size_t line, const char *format, Args... args) {
        char msg[LOG_MSG_MAXLEN];
        snprintf(msg, sizeof msg, format, args...);
        Write(type, file, line, msg);
    }

    /// \brief Aligns text within a fixed span and null-terminates the result.
    char *AlignText(Alignment mode, const char *src, char *dst, size_t span, char filler = ' ');

} // namespace GLogger

#endif // GLOGGER_HPP
