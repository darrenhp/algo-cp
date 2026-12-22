#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>
#include "../z_function.hpp"

// Z、后缀数组与回文半径反构 · O(n log n) 以内
// 下标与输出字符编号从 0 开始，返回 {可行,整数串}，字母表不限。非空时 z[0]=n，奇半径含中心，偶半径以 i 左侧为中心。
namespace cp {
inline std::pair<bool, std::vector<int>> inverse_sa(const std::vector<int> &sa) {
    int n = sa.size();
    std::vector<int> rank(n + 1, -1), a(n);
    for (int i = 0; i < n; ++i) {
        int x = sa[i];
        if (x < 0 || x >= n || rank[x] != -1)
            return {false, {}};
        rank[x] = i;
    }
    for (int i = 1; i < n; ++i) {
        int u = sa[i - 1], v = sa[i];
        a[v] = a[u] + (rank[u + 1] > rank[v + 1]);
    }
    return {true, a};
}
inline std::pair<bool, std::vector<int>> inverse_z(const std::vector<int> &z) {
    int n = z.size(), l = 0, r = 0, alphabet = 1;
    std::vector<int> a(n);
    for (int i = 1; i < n; ++i) {
        if (z[i] < 0 || z[i] > n - i)
            return {false, {}};
        if (i + z[i] > r) {
            l = i;
            r = i + z[i];
        }
        a[i] = i < r ? a[i - l] : alphabet++;
    }
    if (z_function(a) != z)
        return {false, {}};
    return {true, a};
}
inline std::pair<bool, std::vector<int>> inverse_manacher(const std::vector<int> &odd,
                                                          const std::vector<int> &even) {
    int n = odd.size();
    if (even.size() != odd.size())
        return {false, {}};
    std::vector<int> p(n, -1);
    auto find = [&](auto &&self, int x) -> int { return p[x] < 0 ? x : p[x] = self(self, p[x]); };
    auto unite = [&](int a, int b) {
        a = find(find, a);
        b = find(find, b);
        if (a == b)
            return;
        if (p[a] > p[b])
            std::swap(a, b);
        p[a] += p[b];
        p[b] = a;
    };
    std::vector<int> a(n);
    for (int pass = 0; pass < 2; ++pass) {
        for (int b : {0, 1}) {
            const auto &d = b ? even : odd;
            int l = 0, r = -1;
            for (int i = 0; i < n; ++i) {
                int k = i > r ? 1 - b : std::min(d[l + r - i + b], r - i + 1);
                if (d[i] < k || d[i] > std::min(i + 1 - b, n - i))
                    return {false, {}};
                if (pass) {
                    while (i - k - b >= 0 && i + k < n && a[i - k - b] == a[i + k])
                        ++k;
                    if (k != d[i])
                        return {false, {}};
                } else
                    for (; k < d[i]; ++k)
                        unite(i - k - b, i + k);
                if (i + k - 1 > r) {
                    l = i - k + 1 - b;
                    r = i + k - 1;
                }
            }
        }
        for (int i = 0; i < n; ++i)
            a[i] = find(find, i);
    }
    return {true, a};
}
} // namespace cp
