#pragma once
#include <cassert>
#include <vector>

// 无非空真 Border 的字符串计数 · O(n) 时间和空间
// 返回下标 0 到 n 的计数，空串记 1。M 可取模整数。sigma 为字母表大小。
namespace cp {
template <class M> std::vector<M> unbordered_counts(int n, M sigma) {
    assert(n >= 0);
    std::vector<M> a(n + 1);
    a[0] = 1;
    for (int i = 1; i <= n; ++i) {
        a[i] = sigma * a[i - 1];
        if (i % 2 == 0)
            a[i] -= a[i / 2];
    }
    return a;
}
} // namespace cp
