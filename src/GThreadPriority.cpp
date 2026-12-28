////////////////////////////////////////////////////////////////////////////////
/// \file      GThreadPriority.cpp
/// \brief     Queries and changes the POSIX scheduling priority of the current or a given thread.
/// \version   0.1
/// \date      December 2020
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GThreadPriority.hpp"

#include <sched.h> // sched_get_priority_max, sched_get_priority_min, sched_priority

namespace GThreadPriority {

    /// \brief Returns the scheduling priority of the current thread.
    int get_priority() {
        int         pol = 0;
        sched_param param{};
        if (pthread_getschedparam(pthread_self(), &pol, &param) != 0) {
            return -1;
        }
        return param.sched_priority;
    }

    /// \brief Returns the scheduling priority of the given thread.
    int get_priority(std::thread& thread) {
        int         pol = 0;
        sched_param param{};
        if (pthread_getschedparam(thread.native_handle(), &pol, &param) != 0) {
            return -1;
        }
        return param.sched_priority;
    }

    /// \brief Returns the minimum and maximum scheduling priorities of the current thread.
    void get_priority_range(int *min_priority, int *max_priority) {
        if (min_priority == nullptr || max_priority == nullptr) {
            return;
        }
        int         pol = 0;
        sched_param param{};
        if (pthread_getschedparam(pthread_self(), &pol, &param) != 0) {
            *min_priority = 0;
            *max_priority = 0;
            return;
        }
        *min_priority = sched_get_priority_min(pol);
        *max_priority = sched_get_priority_max(pol);
    }

    /// \brief Returns the minimum and maximum scheduling priorities of the given thread.
    void get_priority_range(std::thread& thread, int *min_priority, int *max_priority) {
        if (min_priority == nullptr || max_priority == nullptr) {
            return;
        }
        int         pol = 0;
        sched_param param{};
        if (pthread_getschedparam(thread.native_handle(), &pol, &param) != 0) {
            *min_priority = 0;
            *max_priority = 0;
            return;
        }
        *min_priority = sched_get_priority_min(pol);
        *max_priority = sched_get_priority_max(pol);
    }

    /// \brief Sets the scheduling priority of the current thread and returns whether it succeeded.
    bool set_priority(int priority) {
        int         pol = 0;
        sched_param param{};
        if (pthread_getschedparam(pthread_self(), &pol, &param) != 0) {
            return false;
        }
        param.sched_priority = priority;
        return 0 == pthread_setschedparam(pthread_self(), pol, &param);
    }

    /// \brief Sets the scheduling priority of the given thread and returns whether it succeeded.
    bool set_priority(std::thread& thread, int priority) {
        int         pol = 0;
        sched_param param{};
        if (pthread_getschedparam(thread.native_handle(), &pol, &param) != 0) {
            return false;
        }
        param.sched_priority = priority;
        return 0 == pthread_setschedparam(thread.native_handle(), pol, &param);
    }

} // namespace GThreadPriority
