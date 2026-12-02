#pragma once

#include <chrono>
#include <print>

#define BENCHMARK(fn, name)                                                    \
  {                                                                            \
    using ns = std::chrono::nanoseconds;                                       \
    using clock = std::chrono::steady_clock;                                   \
    using std::chrono::duration_cast;                                          \
    constexpr int iterations = 100;                                            \
    ns total{0};                                                               \
    for (int i = 0; i < iterations; ++i) {                                     \
      const auto start = clock::now();                                         \
      fn;                                                                      \
      const auto end = clock::now();                                           \
      total += duration_cast<ns>(end - start);                                 \
    }                                                                          \
    const double avg_ns = static_cast<double>(total.count()) / iterations;     \
    std::println("'{}' took {:.2f} ns", name, avg_ns);                         \
  };
