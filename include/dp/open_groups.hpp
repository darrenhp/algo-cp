#ifndef CP_DP_OPEN_GROUPS_HPP
#define CP_DP_OPEN_GROUPS_HPP
#include <algorithm>
#include <cassert>
#include <vector>

// 连续段 DP 与开放组 · n²K
// 分组代价为每组最大值减最小值之和。
namespace cp {
template <class T> std::vector<T> group_ranges(std::vector<int> a, int K) {
    assert(K >= 0);
    std::sort(a.begin(), a.end());
    int n = a.size();
    using V = std::vector<T>;
    std::vector<V> f(n + 1, V(K + 1)), g;
    f[0][0] = 1;
    for (int i = 0; i < n; ++i) {
        g.assign(n + 1, V(K + 1));
        long long gap = i ? (long long)a[i] - a[i - 1] : 0;
        for (int j = 0; j <= i; ++j)
            for (int s = 0; s + j * gap <= K; ++s) {
                int t = s + j * gap;
                auto x = f[j][s];
                g[j][t] += x * (j + 1);
                g[j + 1][t] += x;
                if (j) g[j - 1][t] += x * j;
            }
        f.swap(g);
    }
    return f[0];
}
}
#endif
