#pragma once
#include <cassert>
#include <map>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 静态区间不同值数 · O((n+q) log n) · CP DS
// 按输入次序返回 [l,r) 的答案，空区间为 0。键可为负，要求支持排序。
// auto v=cp::range_distinct<int>({4,4,-2,1},{{0,3},{1,4},{0,0}});
// assert((v==std::vector<int>{2,3,0}));
template <class T>
std::vector<int> range_distinct(const std::vector<T> &a,
                                const std::vector<std::pair<int, int>> &qs) {
    int n = a.size();
    std::vector<std::vector<int>> at(n + 1);
    for (int i = 0; i < int(qs.size()); i++) {
        auto [l, r] = qs[i];
        assert(0 <= l && l <= r && r <= n);
        at[r].push_back(i);
    }
    std::vector<int> bit(n + 1), ans(qs.size());
    std::map<T, int> last;
    auto add = [&](int i, int x) {
        for (; i <= n; i += i & -i) bit[i] += x;
    };
    for (int r = 1; r <= n; r++) {
        int &old = last[a[r - 1]];
        if (old) add(old, -1);
        old = r;
        add(r, 1);
        for (int i : at[r]) {
            ans[i] = last.size();
            for (int j = qs[i].first; j; j -= j & -j) ans[i] -= bit[j];
        }
    }
    return ans;
}

} // namespace cp
