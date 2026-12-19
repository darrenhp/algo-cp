#pragma once
#include "segtree.hpp"
#include "monoid.hpp"
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 静态区间 MEX · O((n+q) log n) · CP DS
// 询问 [l,r)，允许空区间。答案不超过 n，负数和大于 n 的数都忽略。
// auto v = cp::range_mex({0, 1, 0, 3}, {{1, 4}, {1, 2}, {0, 0}});
// assert((v == std::vector<int>{2, 0, 0}));
inline std::vector<int> range_mex(const std::vector<int> &a,
                                  const std::vector<std::pair<int, int>> &qs) {
    int n = a.size();
    SegTree<MinMonoid<int>> t(std::vector<int>(n + 1, -1));
    std::vector<int> ans(qs.size());
    std::vector<std::vector<int>> at(n + 1);
    for (int i = 0; i < int(qs.size()); i++) {
        auto [l, r] = qs[i];
        assert(0 <= l && l <= r && r <= n);
        at[r].push_back(i);
    }
    for (int r = 0; r <= n; r++) {
        if (r && 0 <= a[r - 1] && a[r - 1] <= n) t.set(a[r - 1], r - 1);
        for (int i : at[r]) {
            // 所有值都在 [l,r) 出现过的最长值域前缀，其长度正好是 MEX。
            int l = qs[i].first;
            ans[i] = t.max_right(0, [l](int last) { return last >= l; });
        }
    }
    return ans;
}

} // namespace cp
