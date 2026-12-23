#pragma once
#include <algorithm>
#include <vector>
#include <utility>
// 参数化顶点覆盖 · O(m log m + (n+m)2^k)
// 顶点从 0 开始，允许重边、自环。返回 {可行,顶点表}，不要求最小。适合 k 较小的实例。
namespace cp {
inline std::pair<bool, std::vector<int>>
bounded_vertex_cover(int n, std::vector<std::pair<int, int>> edges, int k) {
    for (auto &[u, v] : edges)
        if (u > v)
            std::swap(u, v);
    std::ranges::sort(edges);
    edges.erase(std::unique(edges.begin(), edges.end()), edges.end());
    std::vector<int> ans, d(n);
    std::vector<bool> taken(n);
    auto add = [&](int u) {
        if (!taken[u]) {
            taken[u] = true;
            ans.push_back(u);
        }
    };
    for (auto [u, v] : edges)
        if (u == v)
            add(u);
    auto restore = [&](int size) {
        while (int(ans.size()) > size) {
            taken[ans.back()] = false;
            ans.pop_back();
        }
    };
    auto solve = [&](auto &&self) -> bool {
        int s = ans.size();
        if (s > k)
            return false;
        std::ranges::fill(d, 0);
        int a = -1;
        for (auto [u, v] : edges)
            if (!taken[u] && !taken[v]) {
                if (++d[u] > (a < 0 ? 0 : d[a]))
                    a = u;
                if (++d[v] > d[a])
                    a = v;
            }
        if (a < 0)
            return true;
        if (s == k)
            return false;
        int deg = d[a];
        add(a);
        if (self(self))
            return true;
        restore(s);
        if (deg > k - s)
            return false;
        for (auto [u, v] : edges)
            if (u == a || v == a)
                add(u ^ v ^ a);
        if (self(self))
            return true;
        restore(s);
        return false;
    };
    bool ok = solve(solve);
    if (!ok)
        ans.clear();
    return {ok, std::move(ans)};
}
} // namespace cp
