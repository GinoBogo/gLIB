////////////////////////////////////////////////////////////////////////////////
/// \file      GPtr.hpp
/// \brief     Provides a non-copyable, move-only pointer wrapper with explicit array and object deletion.
/// \version   0.1
/// \date      May 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GPTR_HPP
#define GPTR_HPP

#include <type_traits> // is_same_v, is_void_v

namespace G::Ptr {
    /// \brief Tag type selecting array deletion for GPtr.
    struct K_ARRAY {
        bool _;
    };

    /// \brief Tag type selecting object deletion for GPtr.
    struct K_OBJECT {
        bool _;
    };

} // namespace G::Ptr

/// \brief Provides a non-copyable, move-only pointer wrapper with explicit array and object deletion.
template <typename T, typename K = G::Ptr::K_ARRAY>
class GPtr {
   public:
    /// \brief Takes ownership of the given pointer.
    explicit GPtr(T *ptr = nullptr) { m_ptr = ptr; }

    /// \brief Deletes the owned pointer, if any.
    ~GPtr() { reset(); }

    /// \brief Deletes the owned pointer and releases ownership.
    void reset() {
        static_assert(!std::is_void_v<T>, "can't delete pointer to incomplete type");

        if (m_ptr == nullptr) {
            return;
        }
        if constexpr (std::is_same_v<K, G::Ptr::K_ARRAY>) {
            delete[] m_ptr;
        } else {
            delete m_ptr;
        }
        m_ptr = nullptr;
    }

    /// \brief Deleted copy constructor.
    GPtr(const GPtr&) = delete;
    /// \brief Deleted copy assignment operator.
    GPtr& operator=(const GPtr&) = delete;

    /// \brief Transfers ownership from another GPtr.
    GPtr(GPtr&& other) noexcept : m_ptr(other.m_ptr) { other.m_ptr = nullptr; }

    /// \brief Transfers ownership from another GPtr and releases the previously owned pointer.
    GPtr& operator=(GPtr&& other) noexcept {
        if (this != &other) {
            reset();
            m_ptr       = other.m_ptr;
            other.m_ptr = nullptr;
        }
        return *this;
    }

    /// \brief Returns the owned pointer.
    T *operator()() const { return m_ptr; }

    /// \brief Returns the owned pointer.
    T *operator->() const { return m_ptr; }

    /// \brief Returns a reference to the owned object.
    T& operator*() const { return *m_ptr; }

   private:
    T *m_ptr;
};

#endif // GPTR_HPP
