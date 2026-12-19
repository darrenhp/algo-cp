#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>

// CUT begin
namespace cp {

// 排序分块 · O(√n log n) · CP DS
// 区间 [l,r)，比较严格小于。阈值减偏移量和累加结果须在 T 内。
// cp::SortedBlocks<long long> s({4, 2, 1, 6});
// s.add(1, 4, 3);
// assert(s.count_less(0, 4, 5) == 2);
template <class T> class SortedBlocks {
    int n, b;
    std::vector<T> a, lazy;
    std::vector<std::vector<T>> sorted;
    int end(int j) const { return std::min(n, (j + 1) * b); }
    void rebuild(int j) {
        auto &v = sorted[j];
        v.assign(a.begin() + j * b, a.begin() + end(j));
        std::sort(v.begin(), v.end());
    }

  public:
    explicit SortedBlocks(const std::vector<T> &v)
        : n(v.size()), b(int(std::sqrt(n)) + 1), a(v), lazy((n + b - 1) / b), sorted(lazy.size()) {
        for (int j = 0; j < int(sorted.size()); ++j)
            rebuild(j);
    }
    void add(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= n);
        while (l < r) {
            int j = l / b, e = std::min(r, end(j));
            if (l == j * b && e == end(j))
                lazy[j] += x;
            else {
                for (int i = l; i < e; ++i)
                    a[i] += x;
                rebuild(j);
            }
            l = e;
        }
    }
    int count_less(int l, int r, T x) const {
        assert(0 <= l && l <= r && r <= n);
        int ans = 0;
        while (l < r) {
            int j = l / b, e = std::min(r, end(j));
            if (l == j * b && e == end(j)) {
                auto &v = sorted[j];
                ans += std::lower_bound(v.begin(), v.end(), x - lazy[j]) - v.begin();
            } else
                for (int i = l; i < e; ++i)
                    ans += a[i] + lazy[j] < x;
            l = e;
        }
        return ans;
    }
};

} // namespace cp
