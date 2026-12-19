#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 静态区间 MEX · O((n+q) log n) · CP DS
// 询问 [l,r)，允许空区间。答案不超过 n，负数和大于 n 的数都忽略。
// auto v=cp::range_mex({0,1,0,3},{{1,4},{1,2},{0,0}});
// assert((v==std::vector<int>{2,0,0}));
inline std::vector<int> range_mex(const std::vector<int> &a,
                                  const std::vector<std::pair<int, int>> &qs) {
    int n = a.size(), size = 1;
    while (size <= n) size *= 2;
    std::vector<int> t(2 * size, -1), ans(qs.size());
    std::vector<std::vector<int>> at(n + 1);
    for (int i = 0; i < int(qs.size()); i++) {
        auto [l, r] = qs[i];
        assert(0 <= l && l <= r && r <= n);
        at[r].push_back(i);
    }
    for (int r = 0; r <= n; r++) {
        if (r && 0 <= a[r - 1] && a[r - 1] <= n) {
            int p = size + a[r - 1];
            t[p] = r - 1;
            while (p >>= 1) t[p] = std::min(t[2 * p], t[2 * p + 1]);
        }
        for (int i : at[r]) {
            int p = 1;
            while (p < size) {
                p *= 2;
                if (t[p] >= qs[i].first) ++p;
            }
            ans[i] = p - size;
        }
    }
    return ans;
}

} // namespace cp
