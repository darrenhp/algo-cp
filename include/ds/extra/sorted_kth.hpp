#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 多路有序表与隐式矩阵第 k 小 · 每轮 O(n log n + n log m)，共 O(log(N+1)) 轮
// 行列和 k 从 0 开始，每行非降，可有空行。返回第 k 小值和最小 k+1 项的行前缀长度，同值先取行号小的。N 为总项数，m 为最大行长。
namespace cp {
template <class Get> auto sorted_kth(const std::vector<int> &sizes, long long k, Get get) {
    int n = sizes.size();
    std::vector<int> l(n), r = sizes, lo(n), hi(n), ids;
    assert(k >= 0 && k < std::accumulate(r.begin(), r.end(), 0LL));
    while (true) {
        ids.clear();
        long long rem = 0;
        for (int i = 0; i < n; ++i)
            if (l[i] < r[i]) {
                ids.push_back(i);
                rem += r[i] - l[i];
            }
        auto mid = [&](int i) { return get(i, std::midpoint(l[i], r[i])); };
        std::ranges::sort(ids, {}, mid);
        auto half = rem / 2;
        int pivot = 0;
        for (int i : ids)
            if ((half -= r[i] - l[i]) < 0) {
                pivot = i;
                break;
            }
        auto x = mid(pivot);
        long long a = 0, b = 0;
        for (int i = 0; i < n; ++i) {
            auto cut = [&](bool upper) {
                int u = l[i], v = r[i];
                while (u < v) {
                    int m = std::midpoint(u, v);
                    auto y = get(i, m);
                    if (upper ? !(x < y) : y < x)
                        u = m + 1;
                    else
                        v = m;
                }
                return u;
            };
            a += lo[i] = cut(false);
            b += hi[i] = cut(true);
        }
        if (k < a)
            r = lo;
        else if (k >= b)
            l = hi;
        else {
            long long need = k + 1 - a;
            for (int i = 0; i < n; ++i) {
                int t = std::min<long long>(need, hi[i] - lo[i]);
                lo[i] += t;
                need -= t;
            }
            return std::pair{x, lo};
        }
    }
}
template <class T> auto sorted_kth(const std::vector<std::vector<T>> &a, long long k) {
    std::vector<int> sizes;
    for (auto &r : a)
        sizes.push_back(r.size());
    return sorted_kth(sizes, k, [&](int i, int j) { return a[i][j]; });
}
template <class Get> auto sorted_kth(int n, int m, long long k, Get get) {
    return sorted_kth(std::vector<int>(n, m), k, get);
}
} // namespace cp
