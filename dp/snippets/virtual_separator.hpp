#ifndef CP_DP_TERMINAL_CUT_HPP
#define CP_DP_TERMINAL_CUT_HPP
#include <algorithm>
#include <cassert>
#include <vector>

namespace cp {
// Separate all marked vertices. Delete unmarked vertices and/or edges.
// parent[0]=-1, parent[i]<i. edge[i] prices (parent[i],i).
// Negative prices forbid deletion. O(n). Return -1 if impossible.
// Finite total costs must fit a signed long long.
inline long long terminal_cut(const std::vector<int> &parent, const std::vector<int> &marked,
                              const std::vector<long long> &vertex, const std::vector<long long> &edge) {
    using W = __int128;
    constexpr W inf = W(1) << 100;
    int n = parent.size();
    assert(parent.size() == marked.size() && vertex.size() == parent.size() &&
           edge.size() == parent.size());
    if (!n) return 0;
    assert(parent[0] == -1);
    // zero/one count the terminals still reachable at a kept root.
    struct State {
        W zero, one, removed;
    };
    std::vector<State> dp(n);
    for (int i = 0; i < n; ++i)
        dp[i] = {marked[i] ? inf : 0, marked[i] ? 0 : inf, marked[i] || vertex[i] < 0 ? inf : vertex[i]};
    for (int i = n - 1; i > 0; --i) {
        assert(0 <= parent[i] && parent[i] < i);
        auto &a = dp[parent[i]], b = dp[i];
        W closed = std::min(b.zero, b.removed), best = std::min(closed, b.one);
        if (edge[i] >= 0) closed = std::min(closed, b.one + edge[i]);
        a.one = std::min({inf, a.one + closed, a.zero + b.one});
        a.zero = std::min(inf, a.zero + closed);
        a.removed = std::min(inf, a.removed + best);
    }
    auto a = dp[0];
    W ans = std::min({a.zero, a.one, a.removed});
    return ans == inf ? -1 : static_cast<long long>(ans);
}
} // namespace cp
#endif
#ifndef CP_DP_VIRTUAL_SEPARATOR_HPP
#define CP_DP_VIRTUAL_SEPARATOR_HPP
#include <algorithm>
#include <vector>

namespace cp {
// Unit vertex deletion on a fixed tree. Compatible with cp_graph HLD after work().
// O(k log k + k * LCA) time and O(k) extra space. Duplicates are ignored.
template <class Tree> int virtual_separator(const Tree &tree, std::vector<int> keys) {
    auto before = [&](int a, int b) { return tree.in[a] < tree.in[b]; };
    std::sort(keys.begin(), keys.end(), before);
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    if (keys.size() < 2) return 0;
    auto nodes = keys;
    for (int i = 1; i < int(keys.size()); ++i) nodes.push_back(tree.lca(keys[i - 1], keys[i]));
    std::sort(nodes.begin(), nodes.end(), before);
    nodes.erase(std::unique(nodes.begin(), nodes.end()), nodes.end());
    int n = nodes.size(), j = 0;
    std::vector<int> stack, parent(n, -1), marked(n);
    std::vector<long long> edge(n, -1);
    for (int i = 0; i < n; ++i) {
        int u = nodes[i];
        if (j < int(keys.size()) && keys[j] == u) marked[i] = 1, ++j;
        while (!stack.empty() && !tree.is_ancestor(nodes[stack.back()], u)) stack.pop_back();
        if (!stack.empty()) {
            parent[i] = stack.back();
            // A compressed path can be cut iff it has an internal vertex.
            if (tree.par[u] != nodes[parent[i]]) edge[i] = 1;
        }
        stack.push_back(i);
    }
    return terminal_cut(parent, marked, std::vector<long long>(n, 1), edge);
}
} // namespace cp
#endif
