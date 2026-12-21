#pragma once
#include <algorithm>
#include <cmath>
#include <cassert>
#include <vector>

// 筛闭区间 [from,to]。返回值的下标 i 对应整数 from+i，0 和 1 均标记为非素数。
namespace cp {
inline std::vector<bool> segmented_sieve(long long from, long long to) {
    assert(0 <= from && from <= to);
    std::vector<bool> flags(to - from + 1ULL, true);
    for (long long x = from; x < 2 && x <= to; ++x) flags[x - from] = false;
    long long bound = std::sqrt((long double)to);
    while (bound + 1 <= to / (bound + 1)) ++bound;
    std::vector<bool> composite(bound + 1);
    for (long long p = 2; p <= to / p; ++p) {
        if (composite[p]) continue;
        for (long long x = p * p; x <= bound; x += p)
            composite[x] = true;
        long long start = std::max(p * p - from, (p - from % p) % p);
        for (auto i = (unsigned long long)start; i < flags.size(); i += p) flags[i] = false;
    }
    return flags;
}
}
