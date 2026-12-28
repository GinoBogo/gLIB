#include <benchmark/benchmark.h>

#include <cstring>
#include <vector>

#include "../src/GUtils.hpp"

static void BM_memset_decision(benchmark::State& state) {
    std::vector<char> buffer(static_cast<size_t>(state.range(0)));

    for (auto _ : state) {
        memset(buffer.data(), 0, buffer.size());
        benchmark::DoNotOptimize(buffer.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(state.iterations() * state.range(0));
}

static void BM_gb_zeros_decision(benchmark::State& state) {
    std::vector<char> buffer(static_cast<size_t>(state.range(0)));

    for (auto _ : state) {
        gb_zeros(buffer.data(), buffer.size());
        benchmark::DoNotOptimize(buffer.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(state.iterations() * state.range(0));
}

// 1 KiB ... 64 MiB, x4 each step
BENCHMARK(BM_memset_decision)->RangeMultiplier(4)->Range(1 << 10, 64 << 20);
BENCHMARK(BM_gb_zeros_decision)->RangeMultiplier(4)->Range(1 << 10, 64 << 20);

BENCHMARK_MAIN();
