////////////////////////////////////////////////////////////////////////////////
/// \file      GConfig.cpp
/// \brief     Loads and saves option files through the shared option storage.
/// \version   0.2
/// \date      November 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GConfig.hpp"

#include <fmt/format.h> // format

#include "GLogger.hpp" // LOG_WRITE, error, trace, warning

/// \brief Reads an option file and returns whether it was loaded successfully.
bool GConfig::ReadOptions(const std::string& filename) {
    if (m_options.Read(filename)) {
        LOG_WRITE(trace, fmt::format("The \"{}\" configuration file has been loaded", filename));
        return true;
    } else {
        LOG_WRITE(error, fmt::format("Unable to load the \"{}\" configuration file", filename));

        if (m_options.size() > 0) {
            m_options.Write("default.cfg");
            LOG_WRITE(warning, "A \"default.cfg\" configuration file was created for reference");
        }
    }
    return false;
}

/// \brief Writes the current options to the given file and returns whether it was written successfully.
bool GConfig::WriteOptions(const std::string& filename) {
    return m_options.Write(filename);
}
