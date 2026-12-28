////////////////////////////////////////////////////////////////////////////////
/// \file      GXCorr.hpp
/// \brief     Computes cross-correlations between two signals using FFTW plans.
/// \version   0.1
/// \date      May 2021
/// \author    Gino Francesco Bogo (ᛊᛟᚱᚱᛖ ᛗᛖᚨ ᛁᛊᛏᚨᛗᛁ ᚨcᚢᚱᛉᚢ)
/// \copyright This file is released under the MIT license
////////////////////////////////////////////////////////////////////////////////

#ifndef GXCORR_HPP
#define GXCORR_HPP

#include <fftw3.h> // FFTW_BACKWARD, FFTW_ESTIMATE, FFTW_FORWARD, fftw_complex, fftw_destroy_plan

#include <cmath> // sqrt
#include <mutex>
#include <type_traits>

namespace G::XCorr {
    // clang-format off
    /// \brief Tag type selecting a normal cross-correlation result.
    struct OP_NORMAL  { bool _; };
    /// \brief Tag type selecting a shifted cross-correlation result.
    struct OP_SHIFTED { bool _; };

    // clang-format on
} // namespace G::XCorr

/// \brief Computes cross-correlations between two signals using FFTW plans.
template <size_t NUM>
class GXCorr {
    static std::mutex& plan_mutex() {
        static std::mutex m;
        return m;
    }

   public:
    /// \brief Creates FFTW plans for the two input signals and the cross-correlation result.
    GXCorr() {
        for (size_t i{0}; i < X_NUM; ++i) {
            m_signal_A[i][0] = 0;
            m_signal_A[i][1] = 0;
            m_result_A[i][0] = 0;
            m_result_A[i][1] = 0;
            m_signal_B[i][0] = 0;
            m_signal_B[i][1] = 0;
            m_result_B[i][0] = 0;
            m_result_B[i][1] = 0;
            m_signal_X[i][0] = 0;
            m_signal_X[i][1] = 0;
            m_middle_X[i][0] = 0;
            m_middle_X[i][1] = 0;
            m_result_X[i][0] = 0;
            m_result_X[i][1] = 0;
        }
        const std::lock_guard<std::mutex> lock(plan_mutex());
        m_plan_A = fftw_plan_dft_1d(X_NUM, m_signal_A, m_result_A, FFTW_FORWARD, FFTW_ESTIMATE);
        m_plan_B = fftw_plan_dft_1d(X_NUM, m_signal_B, m_result_B, FFTW_FORWARD, FFTW_ESTIMATE);
        m_plan_X = fftw_plan_dft_1d(X_NUM, m_signal_X, m_middle_X, FFTW_BACKWARD, FFTW_ESTIMATE);
    }

    /// \brief Destroys the FFTW plans.
    ~GXCorr() {
        const std::lock_guard<std::mutex> lock(plan_mutex());
        if (m_plan_A != nullptr)
            fftw_destroy_plan(m_plan_A);
        if (m_plan_B != nullptr)
            fftw_destroy_plan(m_plan_B);
        if (m_plan_X != nullptr)
            fftw_destroy_plan(m_plan_X);
    }

    GXCorr(const GXCorr&)            = delete;
    GXCorr& operator=(const GXCorr&) = delete;
    GXCorr(GXCorr&&)                 = delete;
    GXCorr& operator=(GXCorr&&)      = delete;

    /// \brief Copies signal A into the transform input, zero-pads it, and executes the forward plan.
    template <typename T = double>
    bool SetSignalA(T *signal_buffer, size_t signal_length) {
        if (!(signal_length & 1) && (signal_length <= 2 * NUM) && signal_buffer != nullptr && m_plan_A != nullptr) {
            auto K{signal_length / 2};
            for (size_t i{0}; i < K; ++i) {
                m_signal_A[i][0] = signal_buffer[2 * i + 0];
                m_signal_A[i][1] = signal_buffer[2 * i + 1];
            }
            for (size_t i{K}; i < X_NUM; ++i) {
                m_signal_A[i][0] = 0;
                m_signal_A[i][1] = 0;
            }
            fftw_execute(m_plan_A);
            m_has_A = true;
            return true;
        }
        m_has_A = false;
        return false;
    }

    /// \brief Copies signal B into the transform input, zero-pads it, and executes the forward plan.
    template <typename T = double>
    bool SetSignalB(T *signal_buffer, size_t signal_length) {
        if (!(signal_length & 1) && (signal_length <= 2 * NUM) && signal_buffer != nullptr && m_plan_B != nullptr) {
            auto K{signal_length / 2};
            for (size_t i{0}; i < K; ++i) {
                m_signal_B[i][0] = signal_buffer[2 * i + 0];
                m_signal_B[i][1] = signal_buffer[2 * i + 1];
            }
            for (size_t i{K}; i < X_NUM; ++i) {
                m_signal_B[i][0] = 0;
                m_signal_B[i][1] = 0;
            }
            fftw_execute(m_plan_B);
            m_has_B = true;
            return true;
        }
        m_has_B = false;
        return false;
    }

    /// \brief Multiplies the transformed signals, executes the inverse plan, and applies the result operation selected by OP.
    template <typename OP>
    void Execute() {
        static_assert(std::is_same_v<OP, G::XCorr::OP_NORMAL> || std::is_same_v<OP, G::XCorr::OP_SHIFTED>,
                      "GXCorr OP must be OP_NORMAL or OP_SHIFTED");
        const auto Re{0};
        const auto Im{1};

        if (!m_has_A || !m_has_B || m_plan_X == nullptr) {
            return;
        }

        for (size_t i{0}; i < X_NUM; ++i) {
            m_signal_X[i][Re] = m_result_A[i][Re] * m_result_B[i][Re] + m_result_A[i][Im] * m_result_B[i][Im];
            m_signal_X[i][Im] = m_result_A[i][Im] * m_result_B[i][Re] - m_result_A[i][Re] * m_result_B[i][Im];
        }
        fftw_execute(m_plan_X);

        const double scale = 1.0 / static_cast<double>(X_NUM);
        if constexpr (std::is_same_v<OP, G::XCorr::OP_NORMAL>) {
            for (size_t i{0}; i < X_NUM; ++i) {
                m_result_X[i][Re] = m_middle_X[i][Re] * scale;
                m_result_X[i][Im] = m_middle_X[i][Im] * scale;
            }
        }

        if constexpr (std::is_same_v<OP, G::XCorr::OP_SHIFTED>) {
            auto K{X_NUM / 2};
            for (size_t i{0}; i <= K; ++i) {
                m_result_X[K + i][Re] = m_middle_X[i][Re] * scale;
                m_result_X[K + i][Im] = m_middle_X[i][Im] * scale;
            }
            for (size_t i{0}; i < K; ++i) {
                m_result_X[i][Re] = m_middle_X[K + 1 + i][Re] * scale;
                m_result_X[i][Im] = m_middle_X[K + 1 + i][Im] * scale;
            }
        }
        m_has_result = true;
    }

    /// \brief Copies the cross-correlation result into the provided buffer and returns whether the length matches.
    template <typename T = double>
    bool GetResultX(T *result_buffer, size_t result_length) {
        if (result_length == 2 * X_NUM) {
            for (size_t i{0}; i < X_NUM; ++i) {
                if constexpr (std::is_floating_point_v<T>) {
                    result_buffer[2 * i + 0] = m_result_X[i][0];
                    result_buffer[2 * i + 1] = m_result_X[i][1];
                } else {
                    result_buffer[2 * i + 0] = std::round(m_result_X[i][0]);
                    result_buffer[2 * i + 1] = std::round(m_result_X[i][1]);
                }
            }
            return true;
        }
        return false;
    }

    /// \brief Returns the peak magnitude and its index in the cross-correlation result.
    void MaxPeak(double *value, size_t *index) {
        const auto Re{0};
        const auto Im{1};

        if (value == nullptr || index == nullptr) {
            return;
        }
        *value = 0;
        *index = 0;
        if (!m_has_result) {
            return;
        }
        for (size_t i{0}; i < X_NUM; ++i) {
            auto peak{m_result_X[i][Re] * m_result_X[i][Re] + m_result_X[i][Im] * m_result_X[i][Im]};
            if (peak > *value) {
                *value = peak;
                *index = i;
            }
        }
        *value = std::sqrt(*value);
    }

    /// \brief Returns a pointer to the signal A samples.
    auto signal_A() { return m_signal_A; }

    /// \brief Returns a pointer to the signal B samples.
    auto signal_B() { return m_signal_B; }

    /// \brief Returns a pointer to the cross-correlation result samples.
    auto result_X() { return m_result_X; }

    /// \brief Returns the number of complex samples in the cross-correlation result.
    auto length() { return X_NUM; }

   private:
    const size_t X_NUM{2 * NUM - 1};

    fftw_plan m_plan_A{nullptr};
    fftw_plan m_plan_B{nullptr};
    fftw_plan m_plan_X{nullptr};

    bool m_has_A{false};
    bool m_has_B{false};
    bool m_has_result{false};

    fftw_complex m_signal_A[2 * NUM - 1];
    fftw_complex m_result_A[2 * NUM - 1];
    fftw_complex m_signal_B[2 * NUM - 1];
    fftw_complex m_result_B[2 * NUM - 1];
    fftw_complex m_signal_X[2 * NUM - 1];
    fftw_complex m_middle_X[2 * NUM - 1];
    fftw_complex m_result_X[2 * NUM - 1];
};

#endif // GXCORR_HPP
