#pragma once
#include <algorithm>
#include <functional>
#include <numeric>
#include <queue>
#include <ranges>
#include <utility>
#include <vector>

// 度序列判定与简单图构造 · 判定 O(n log n)，构造 O((n+m) log n)
// 顶点从 0 开始，允许孤立点与空图，禁止自环和重边。构造返回 {可行,边表}。
namespace cp {
inline bool is_graphical(std::vector<int> d) {
    int n = d.size();
    std::ranges::sort(d, std::greater<>{});
    std::vector<long long> s(n + 1);
    for (int i = 0; i < n; ++i) {
        if (d[i] < 0 || d[i] >= n)
            return false;
        s[i + 1] = s[i] + d[i];
    }
    if (s[n] & 1)
        return false;
    for (int k = 1; k <= n; ++k) {
        int j = std::lower_bound(d.begin() + k, d.end(), k, std::greater<>{}) - d.begin();
        if (s[k] > 1LL * k * (j - 1) + s[n] - s[j])
            return false;
    }
    return true;
}
inline std::pair<bool, std::vector<std::pair<int, int>>> realize_degrees(const std::vector<int> &d) {
    if (!is_graphical(d))
        return {false, {}};
    using P = std::pair<int, int>;
    std::priority_queue<P> q;
    std::vector<P> edges;
    for (int i = 0; i < int(d.size()); ++i)
        if (d[i])
            q.emplace(d[i], i);
    while (!q.empty()) {
        auto [k, u] = q.top();
        q.pop();
        std::vector<P> tmp;
        while (k--) {
            auto [x, v] = q.top();
            q.pop();
            edges.emplace_back(u, v);
            if (x > 1)
                tmp.emplace_back(x - 1, v);
        }
        for (auto p : tmp)
            q.push(p);
    }
    return {true, edges};
}
} // namespace cp
