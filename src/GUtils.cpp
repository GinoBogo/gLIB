////////////////////////////////////////////////////////////////////////////////
/// \file      GUtils.cpp
/// \brief     Provides macros and helpers for bit manipulation, byte access, and memory buffers.
/// \version   0.2
/// \date      October 2022
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#include "GUtils.hpp"

/*
         HIGHER ADDRESS
    ┌──────────────────────┐
    │                      │
    │ Unmapped or Reserved │  Command-line argument & Environment Variables
    │                      │
    └──────────────────────┘ ....................
    ┌──────────────────────┐ ....................
    │    Stack Segment     │  Stack Frame
    │          ↓           │
    │                      │
    │                      │
    │                      │
    │          ↑           │
    │     Heap Segment     │  Dynamic Memory
    └──────────────────────┘ ....................
    ┌──────────────────────┐ ....................
    │  Uninitialized Data  │
    └──────────────────────┘  Data Segment
    ┌──────────────────────┐
    │   Initialized Data   │
    └──────────────────────┘ ....................
    ┌──────────────────────┐ ....................
    │                      │
    │     Text Segment     │  Executable Code
    │                      │
    └──────────────────────┘
         LOWER ADDRESS
 */

// *****************************************************************************
// *****************************************************************************
// SEGMENT Functions
// *****************************************************************************
// *****************************************************************************

// NOTE not all compilers support the __attribute__((fallthrough))
#define FALL_THROUGH /* fall through */

// Duff's Device (loop unrolling without leftover extra code)
#define DUFF_DEVICE(x) \
    case 7:            \
        _dst[i] = x;   \
        ++i;           \
        FALL_THROUGH;  \
    case 6:            \
        _dst[i] = x;   \
        ++i;           \
        FALL_THROUGH;  \
    case 5:            \
        _dst[i] = x;   \
        ++i;           \
        FALL_THROUGH;  \
    case 4:            \
        _dst[i] = x;   \
        ++i;           \
        FALL_THROUGH;  \
    case 3:            \
        _dst[i] = x;   \
        ++i;           \
        FALL_THROUGH;  \
    case 2:            \
        _dst[i] = x;   \
        ++i;           \
        FALL_THROUGH;  \
    case 1:            \
        _dst[i] = x;   \
        ++i;

/// \brief Copies len bytes from src to dst and returns without doing anything when either pointer is null.
void gb_memcpy(void *dst, void *src, size_t len) {
    if (dst == nullptr || src == nullptr) {
        return;
    }
    char       *_dst = static_cast<char *>(dst);
    const char *_src = static_cast<const char *>(src);
    for (size_t i = 0; i < len; ++i) {
        _dst[i] = _src[i];
    }
}

/// \brief Fills len bytes of dst with val and returns without doing anything when dst is null.
void gb_memset(void *dst, char val, size_t len) {
    if (dst == nullptr) {
        return;
    }
    char *_dst = static_cast<char *>(dst);
    for (size_t i = 0; i < len; ++i) {
        _dst[i] = val;
    }
}

/// \brief Fills len bytes of dst with zeros.
void gb_zeros(void *dst, size_t len) {
    gb_memset(dst, 0, len);
}

/* *****************************************************************************
 End of File
  */
