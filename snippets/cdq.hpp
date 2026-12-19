#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// CDQ 分治与三维偏序 · O(n log² n) · CP DS
// 坐标可负，返回原输入顺序，排除自身。相同三元组互相计入。
// auto v=cp::dominance({{1,1,1},{2,1,2},{1,1,1}});
// assert((v==std::vector<int>{1,2,1}));
inline std::vector<int> dominance(const std::vector<std::array<int, 3>> &a) {
    auto xs = a;
    std::sort(xs.begin(), xs.end());
    xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
    int n = xs.size();
    std::vector<int> z, ids, bit(n + 1), ans(n, -1);
    for (auto &p : xs) z.push_back(p[2]);
    std::sort(z.begin(), z.end());
    struct Point {
        int y, z, id, w;
    };
    std::vector<Point> v;
    for (auto [x, y, h] : xs)
        v.push_back(
            {y, int(std::lower_bound(z.begin(), z.end(), h) - z.begin()) + 1, int(v.size()), 0});
    for (auto &p : a) {
        int i = std::lower_bound(xs.begin(), xs.end(), p) - xs.begin();
        ids.push_back(i);
        ++v[i].w;
        ++ans[i];
    }
    auto add = [&](int i, int w) {
        for (; i <= n; i += i & -i) bit[i] += w;
    };
    auto solve = [&](auto &&self, int l, int r) -> void {
        if (r - l < 2) return;
        int m = (l + r) / 2;
        self(self, l, m);
        self(self, m, r);
        int i = l;
        for (int j = m; j < r; ++j) {
            while (i < m && v[i].y <= v[j].y) {
                add(v[i].z, v[i].w);
                ++i;
            }
            for (int k = v[j].z; k; k -= k & -k) ans[v[j].id] += bit[k];
        }
        // 撤回本层添加，避免污染相邻子问题
        for (int j = l; j < i; ++j) add(v[j].z, -v[j].w);
        std::inplace_merge(v.begin() + l, v.begin() + m, v.begin() + r,
                           [](auto a, auto b) { return a.y < b.y; });
    };
    solve(solve, 0, n);
    for (int &i : ids) i = ans[i];
    return ids;
}

} // namespace cp
