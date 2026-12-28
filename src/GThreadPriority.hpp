////////////////////////////////////////////////////////////////////////////////
/// \file      GThreadPriority.hpp
/// \brief     Queries and changes the POSIX scheduling priority of the current or a given thread.
/// \version   0.1
/// \date      December 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GTHREADPRIORITY_HPP
#define GTHREADPRIORITY_HPP

#include <thread> // thread

namespace GThreadPriority {

    /// \brief Returns the scheduling priority of the current thread.
    int get_priority();

    /// \brief Returns the scheduling priority of the given thread.
    int get_priority(std::thread& thread);

    /// \brief Returns the minimum and maximum scheduling priorities of the current thread.
    void get_priority_range(int *min_priority, int *max_priority);

    /// \brief Returns the minimum and maximum scheduling priorities of the given thread.
    void get_priority_range(std::thread& thread, int *min_priority, int *max_priority);

    /// \brief Sets the scheduling priority of the current thread and returns whether it succeeded.
    bool set_priority(int priority);

    /// \brief Sets the scheduling priority of the given thread and returns whether it succeeded.
    bool set_priority(std::thread& thread, int priority);

} // namespace GThreadPriority

#endif // GTHREADPRIORITY_HPP
