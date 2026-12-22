#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <map>
#include <ranges>
#include <utility>
#include <vector>

// 离线集合交大小 · 预处理 O(M log M)，查询总计 O(n + M√q + q)
// 集合编号从 0 开始，输入允许重复值。M 是总输入长度，q 是询问数，答案与询问顺序一致。
namespace cp {
template <class T>
std::vector<int> offline_set_intersection(std::vector<std::vector<T>> sets,
                                          const std::vector<std::pair<int, int>> &queries) {
    int n = sets.size(), q = queries.size();
    std::map<T, int> id;
    std::vector<std::vector<int>> a(n);
    for (int i = 0; i < n; ++i) {
        auto &v = sets[i];
        std::ranges::sort(v);
        v.erase(std::unique(v.begin(), v.end()), v.end());
        for (auto &x : v)
            a[i].push_back(id.try_emplace(x, id.size()).first->second);
    }
    std::vector<std::vector<std::pair<int, int>>> g(n);
    std::vector<int> ans(q), mark(id.size(), -1), cache(n), stamp(n, -1);
    for (int i = 0; i < q; ++i) {
        auto [x, y] = queries[i];
        assert(0 <= x && x < n && 0 <= y && y < n);
        if (a[x].size() < a[y].size())
            std::swap(x, y);
        g[x].emplace_back(y, i);
    }
    for (int x = 0; x < n; ++x)
        if (!g[x].empty()) {
            for (int v : a[x])
                mark[v] = x;
            for (auto [y, i] : g[x]) {
                if (stamp[y] != x) {
                    stamp[y] = x;
                    cache[y] = 0;
                    for (int v : a[y])
                        cache[y] += mark[v] == x;
                }
                ans[i] = cache[y];
            }
        }
    return ans;
}
} // namespace cp
