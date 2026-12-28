////////////////////////////////////////////////////////////////////////////////
/// \file      GFFT.hpp
/// \brief     Computes one-dimensional FFTW plans and executes forward or inverse transforms.
/// \version   0.1
/// \date      May 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GFFT_HPP
#define GFFT_HPP

#include <fftw3.h> // FFTW_BACKWARD, FFTW_ESTIMATE, FFTW_FORWARD, ...

#include <cmath> // round
#include <mutex>
#include <type_traits> // is_same_v, is_floating_point_v

namespace G::FFT {
    // clang-format off
    /// \brief Tag type selecting a forward transform.
    struct DIR_FORWARD           { bool _; };
    /// \brief Tag type selecting a backward transform.
    struct DIR_BACKWARD          { bool _; };
    /// \brief Tag type selecting an unscaled, unshifted result.
    struct OP_NORMAL             { bool _; };
    /// \brief Tag type selecting a result scaled by the transform length.
    struct OP_SCALED             { bool _; };
    /// \brief Tag type selecting a frequency-shifted result.
    struct OP_SHIFTED            { bool _; };
    /// \brief Tag type selecting a scaled and frequency-shifted result.
    struct OP_SCALED_AND_SHIFTED { bool _; };

    // clang-format on
} // namespace G::FFT

/// \brief Computes one-dimensional FFTW plans and executes forward or inverse transforms.
template <typename DIR, size_t NUM>
class GFFT {
    static_assert(std::is_same_v<DIR, G::FFT::DIR_FORWARD> || std::is_same_v<DIR, G::FFT::DIR_BACKWARD>,
                  "GFFT DIR must be DIR_FORWARD or DIR_BACKWARD");

    static std::mutex& plan_mutex() {
        static std::mutex m;
        return m;
    }

   public:
    /// \brief Creates an FFTW plan of the requested direction for NUM complex samples.
    GFFT() {
        const std::lock_guard<std::mutex> lock(plan_mutex());
        if constexpr (std::is_same_v<DIR, G::FFT::DIR_FORWARD>) {
            m_plan = fftw_plan_dft_1d(NUM, m_signal, m_middle, FFTW_FORWARD, FFTW_ESTIMATE);
        } else {
            m_plan = fftw_plan_dft_1d(NUM, m_signal, m_middle, FFTW_BACKWARD, FFTW_ESTIMATE);
        }
    }

    /// \brief Destroys the FFTW plan when it was created successfully.
    ~GFFT() {
        const std::lock_guard<std::mutex> lock(plan_mutex());
        if (m_plan != nullptr) {
            fftw_destroy_plan(m_plan);
        }
    }

    /// \brief Copies the signal buffer into the transform input and executes the plan.
    template <typename T = double>
    bool SetSignal(T *signal_buffer, size_t signal_length) {
        if (signal_length == 2 * NUM) {
            for (size_t i{0}; i < NUM; ++i) {
                m_signal[i][0] = signal_buffer[2 * i + 0];
                m_signal[i][1] = signal_buffer[2 * i + 1];
            }
            return true;
        }
        return false;
    }

    /// \brief Executes the plan and applies the result operation selected by OP.
    template <typename OP>
    void Execute() {
        static_assert(std::is_same_v<OP, G::FFT::OP_NORMAL> || std::is_same_v<OP, G::FFT::OP_SCALED> ||
                          std::is_same_v<OP, G::FFT::OP_SHIFTED> || std::is_same_v<OP, G::FFT::OP_SCALED_AND_SHIFTED>,
                      "GFFT OP must be a supported operation type");
        if (m_plan == nullptr) {
            return;
        }
        fftw_execute(m_plan);

        if constexpr (std::is_same_v<OP, G::FFT::OP_NORMAL>) {
            for (size_t i{0}; i < NUM; ++i) {
                m_result[i][0] = m_middle[i][0];
                m_result[i][1] = m_middle[i][1];
            }
        }

        if constexpr (std::is_same_v<OP, G::FFT::OP_SCALED>) {
            for (size_t i{0}; i < NUM; ++i) {
                m_result[i][0] = m_middle[i][0] / NUM;
                m_result[i][1] = m_middle[i][1] / NUM;
            }
        }

        if constexpr (std::is_same_v<OP, G::FFT::OP_SHIFTED>) {
            auto K{NUM / 2};
            if constexpr ((NUM & 1) == 0) {
                for (size_t i{0}; i < K; ++i) {
                    m_result[K + i][0] = m_middle[i][0];
                    m_result[K + i][1] = m_middle[i][1];
                }
                for (size_t i{0}; i < K; ++i) {
                    m_result[i][0] = m_middle[K + i][0];
                    m_result[i][1] = m_middle[K + i][1];
                }
            } else {
                for (size_t i{0}; i <= K; ++i) {
                    m_result[K + i][0] = m_middle[i][0];
                    m_result[K + i][1] = m_middle[i][1];
                }
                for (size_t i{0}; i < K; ++i) {
                    m_result[i][0] = m_middle[K + 1 + i][0];
                    m_result[i][1] = m_middle[K + 1 + i][1];
                }
            }
        }

        if constexpr (std::is_same_v<OP, G::FFT::OP_SCALED_AND_SHIFTED>) {
            auto K{NUM / 2};
            if constexpr ((NUM & 1) == 0) {
                for (size_t i{0}; i < K; ++i) {
                    m_result[K + i][0] = m_middle[i][0] / NUM;
                    m_result[K + i][1] = m_middle[i][1] / NUM;
                }
                for (size_t i{0}; i < K; ++i) {
                    m_result[i][0] = m_middle[K + i][0] / NUM;
                    m_result[i][1] = m_middle[K + i][1] / NUM;
                }
            } else {
                for (size_t i{0}; i <= K; ++i) {
                    m_result[K + i][0] = m_middle[i][0] / NUM;
                    m_result[K + i][1] = m_middle[i][1] / NUM;
                }
                for (size_t i{0}; i < K; ++i) {
                    m_result[i][0] = m_middle[K + 1 + i][0] / NUM;
                    m_result[i][1] = m_middle[K + 1 + i][1] / NUM;
                }
            }
        }
    }

    /// \brief Copies the transform result into the provided buffer and returns whether the length matches.
    template <typename T = double>
    bool GetResult(T *result_buffer, size_t result_length) {
        if (result_length == 2 * NUM) {
            for (size_t i{0}; i < NUM; ++i) {
                if constexpr (std::is_floating_point_v<T>) {
                    result_buffer[2 * i + 0] = m_result[i][0];
                    result_buffer[2 * i + 1] = m_result[i][1];
                } else {
                    result_buffer[2 * i + 0] = std::round(m_result[i][0]);
                    result_buffer[2 * i + 1] = std::round(m_result[i][1]);
                }
            }
            return true;
        }
        return false;
    }

    /// \brief Returns a pointer to the transform input samples.
    auto signal() { return m_signal; }

    /// \brief Returns a pointer to the transform output samples.
    auto result() { return m_result; }

    /// \brief Returns the number of complex samples in the transform.
    auto length() { return NUM; }

   private:
    fftw_plan    m_plan{nullptr};
    fftw_complex m_signal[NUM];
    fftw_complex m_middle[NUM];
    fftw_complex m_result[NUM];
};

#endif // GFFT_HPP
