#pragma once
#include <cassert>
#include <string>
#include <vector>
#include "../de_bruijn.hpp"

// 不同子串数最大的二进制串 · O(n) 时间和空间
// 长度 n≥0。输出不保证字典序最小。窗口从 0 开始，较短窗口覆盖所有状态，较长窗口不重复。
namespace cp {
inline std::string abundant_binary(int n) {
    assert(n >= 0);
    if (n < 2)
        return std::string(n, '0');
    int k = 1;
    while ((2LL << k) + k <= n)
        ++k;
    int m = 1 << k, extra = n - k - m + 1;
    auto bits = de_bruijn(2, k);
    std::vector<int> next(m), insert(m);
    int u = 0;
    for (int i = 0; i < k; ++i)
        u = u * 2 + bits[i];
    for (int i = 0; i < m; ++i) {
        int v = (u * 2 + bits[(i + k) % m]) % m;
        next[u] = v;
        u = v;
    }
    auto other = [&](int x) { return next[x] ^ 1; };
    int start = 0, tail = 0;
    if (extra > 0) {
        --extra;
        std::vector<bool> used(m);
        for (int i = 0; i < m && extra; ++i)
            if (!used[i]) {
                int len = 0, j = i;
                do {
                    used[j] = true;
                    ++len;
                    j = other(j);
                } while (j != i);
                if (len <= extra) {
                    insert[i] = len;
                    extra -= len;
                } else {
                    start = i;
                    tail = extra;
                    break;
                }
            }
    }
    std::string s;
    s.reserve(n);
    for (int i = k - 1; i >= 0; --i)
        s += char('0' + (start >> i & 1));
    u = start;
    auto step = [&](int v) {
        u = v;
        s += char('0' + (v & 1));
    };
    for (int i = 0; i < m; ++i) {
        for (int j = insert[u]; j; --j)
            step(other(u));
        if (i + 1 < m || n >= m + k)
            step(next[u]);
    }
    while (tail--)
        step(other(u));
    return s;
}
} // namespace cp
