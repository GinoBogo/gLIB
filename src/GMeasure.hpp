////////////////////////////////////////////////////////////////////////////////
/// \file      GMeasure.hpp
/// \brief     Measures the elapsed time of callable expressions in milliseconds, microseconds, and nanoseconds.
/// \version   0.1
/// \date      March 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GMEASURE_HPP
#define GMEASURE_HPP

#include <chrono> // duration_cast, microseconds, milliseconds, nanoseconds, system_clock
#include <utility>

/// \brief Measures the elapsed time of callable expressions in milliseconds, microseconds, and nanoseconds.
struct GMeasure {
    /// \brief Invokes func with args and returns the elapsed time in milliseconds.
    template <typename Func, typename... Args>
    static auto ms(Func func, Args&&...args) {
        auto T0 = std::chrono::steady_clock::now();
        func(std::forward<Args>(args)...);
        auto T1 = std::chrono::steady_clock::now();

        return std::chrono::duration_cast<std::chrono::milliseconds>(T1 - T0).count();
    }

    /// \brief Invokes func with args and returns the elapsed time in microseconds.
    template <typename Func, typename... Args>
    static auto us(Func func, Args&&...args) {
        auto T0 = std::chrono::steady_clock::now();
        func(std::forward<Args>(args)...);
        auto T1 = std::chrono::steady_clock::now();

        return std::chrono::duration_cast<std::chrono::microseconds>(T1 - T0).count();
    }

    /// \brief Invokes func with args and returns the elapsed time in nanoseconds.
    template <typename Func, typename... Args>
    static auto ns(Func func, Args&&...args) {
        auto T0 = std::chrono::steady_clock::now();
        func(std::forward<Args>(args)...);
        auto T1 = std::chrono::steady_clock::now();

        return std::chrono::duration_cast<std::chrono::nanoseconds>(T1 - T0).count();
    }
};

#endif // GMEASURE_HPP
