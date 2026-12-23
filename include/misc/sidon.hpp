#pragma once
#include <vector>
#include <algorithm>
#include <cassert>

// Sidon 序列构造 · O(n log n) 时间，O(n) 空间
// 下标从 0 开始，结果严格递增且小于 2p²。n 在 [0,10⁸]，空间以可用内存为限。
namespace cp {
inline std::vector<long long> sidon(int n) {
    assert(n >= 0 && n <= 100000000);
    if (!n)
        return {};
    int limit = std::max(6, 2 * n);
    std::vector<bool> composite(limit);
    for (int i = 2; i * i < limit; ++i)
        if (!composite[i])
            for (int j = i * i; j < limit; j += i)
                composite[j] = true;
    int p = std::max(3, n);
    while (composite[p])
        ++p;
    std::vector<long long> a(n);
    for (long long i = 0; i < n; ++i)
        a[i] = 2 * p * i + i * i % p;
    return a;
}
} // namespace cp
