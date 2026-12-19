#pragma once
#include <charconv>
#include <cstdlib>
#include <string_view>

inline unsigned test_seed(unsigned fallback) {
    const char *value = std::getenv("CP_GRAPH_SEED");
    if (!value) return fallback;
    const char *end = value + std::string_view(value).size();
    unsigned seed;
    auto [pos, error] = std::from_chars(value, end, seed);
    if (error != std::errc{} || pos != end) std::abort();
    return seed;
}
