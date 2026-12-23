#pragma once
#include <set>
#include <vector>
#include <array>
#include <utility>
#include <algorithm>
// 双连通外平面图的外圈 · O((n+m) log n)
// 顶点 0 基，要求 n≥3。返回外圈顶点序列，首点不重复。空结果表示不存在这样的外圈，不用于判定带割点图的外平面性。
namespace cp {
inline std::vector<int> outer_cycle(int n, const std::vector<std::pair<int, int>> &edges) {
    if (n < 3 || int(edges.size()) > 2 * n - 3)
        return {};
    std::vector<std::set<int>> adj(n);
    for (auto [a, b] : edges)
        if (a == b || !adj[a].insert(b).second)
            return {};
        else
            adj[b].insert(a);
    std::set<int> ears;
    for (int i = 0; i < n; i++)
        if (adj[i].size() == 2)
            ears.insert(i);
    std::vector<std::array<int, 3>> steps;
    while (int(steps.size()) < n - 2) {
        if (ears.empty())
            return {};
        int v = *ears.begin();
        ears.erase(v);
        int a = *adj[v].begin(), b = *adj[v].rbegin();
        steps.push_back({a, b, v});
        adj[v].clear();
        for (int x : {a, b}) {
            adj[x].erase(v);
            adj[x].insert(a ^ b ^ x);
            if (adj[x].size() == 2)
                ears.insert(x);
            else
                ears.erase(x);
        }
    }
    std::vector<int> to(n, -1), p, pos(n, -1);
    for (int i = 0; i < n; i++)
        if (adj[i].size() == 1)
            to[i] = *adj[i].begin();
    while (!steps.empty()) {
        auto [a, b, v] = steps.back();
        steps.pop_back();
        if (to[a] != b)
            std::swap(a, b);
        if (to[a] != b)
            return {};
        to[a] = v;
        to[v] = b;
    }
    for (int v = 0; v != -1 && pos[v] < 0; v = to[v]) {
        pos[v] = p.size();
        p.push_back(v);
    }
    if (int(p.size()) != n)
        return {};
    int rim = 0;
    std::vector<std::pair<int, int>> chords;
    for (auto [a, b] : edges) {
        if (to[a] == b || to[b] == a) {
            rim++;
            continue;
        }
        int x = pos[a], y = pos[b];
        chords.emplace_back(std::min(x, y), -std::max(x, y));
    }
    if (rim != n)
        return {};
    std::ranges::sort(chords);
    std::vector<int> stack;
    for (auto [l, neg] : chords) {
        while (!stack.empty() && stack.back() <= l)
            stack.pop_back();
        if (!stack.empty() && -neg > stack.back())
            return {};
        stack.push_back(-neg);
    }
    return p;
}
} // namespace cp
