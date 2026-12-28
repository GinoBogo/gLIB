////////////////////////////////////////////////////////////////////////////////
/// \file      GConfig.hpp
/// \brief     Loads and saves option files through the shared option storage.
/// \version   0.2
/// \date      November 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GCONFIG_HPP
#define GCONFIG_HPP

#include "GOptions.hpp" // GOptions

/// \brief Loads and saves option files through the shared option storage.
class GConfig {
   public:
    /// \brief Reads an option file and returns whether it was loaded successfully.
    bool ReadOptions(const std::string& filename);

    /// \brief Writes the current options to the given file and returns whether it was written successfully.
    bool WriteOptions(const std::string& filename);

    /// \brief Returns a pointer to the underlying option storage.
    auto options() { return &m_options; }

   private:
    GOptions m_options;
};

#endif // GCONFIG_HPP
