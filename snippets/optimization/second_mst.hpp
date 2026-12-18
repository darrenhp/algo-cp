#ifndef CPG_SECOND_MST
#define CPG_SECOND_MST
#include <algorithm>
#include <cassert>
#include <climits>
#include <numeric>
#include <optional>
#include <utility>
#include <vector>
namespace cp {
// Both the cheapest different edge set and the strictly heavier tree.
struct SecondMST {
    using W = long long;
    struct Edge {
        int u, v;
        W w;
    };
    struct Result {
        W cost = 0;
        std::optional<W> alternative, strict;
        std::vector<int> ids;
    };
    struct TopTwo {
        W first = LLONG_MIN, second = LLONG_MIN;
        void insert(W w) {
            if (w > first) {
                second = first;
                first = w;
            } else if (w < first && w > second)
                second = w;
        }
        void merge(TopTwo other) {
            insert(other.first);
            insert(other.second);
        }
    };
    int n;
    std::vector<Edge> edges;
    explicit SecondMST(int n) : n(n) { assert(n > 0); }
    int add(int u, int v, W w) {
        assert(w > LLONG_MIN);
        edges.push_back({u, v, w});
        return (int)edges.size() - 1;
    }
    std::optional<Result> work() const {
        Result ans;
        std::vector<int> ids(edges.size()), dsu(n, -1);
        std::vector<bool> used(edges.size());
        std::vector<std::vector<std::pair<int, W>>> tree(n);
        std::iota(ids.begin(), ids.end(), 0);
        std::sort(ids.begin(), ids.end(), [&](int i, int j) { return edges[i].w < edges[j].w; });
        auto root = [&](int u) {
            while (dsu[u] >= 0)
                u = dsu[u];
            return u;
        };
        for (int i : ids) {
            auto [u, v, w] = edges[i];
            int a = root(u), b = root(v);
            if (a == b)
                continue;
            if (dsu[a] > dsu[b])
                std::swap(a, b);
            dsu[a] += dsu[b];
            dsu[b] = a;
            tree[u].emplace_back(v, w);
            tree[v].emplace_back(u, w);
            ans.ids.push_back(i);
            ans.cost += w;
            used[i] = true;
        }
        if ((int)ans.ids.size() != n - 1)
            return std::nullopt;
        int h = 1;
        while ((1LL << h) < n)
            ++h;
        std::vector<std::vector<int>> up(h, std::vector<int>(n));
        std::vector<std::vector<TopTwo>> mx(h, std::vector<TopTwo>(n));
        std::vector<int> dep(n), ord{0};
        for (int i = 0; i < n; i++) {
            int u = ord[i];
            for (auto [v, w] : tree[u])
                if (v != up[0][u]) {
                    up[0][v] = u;
                    dep[v] = dep[u] + 1;
                    mx[0][v].insert(w);
                    ord.push_back(v);
                }
        }
        for (int j = 1; j < h; j++)
            for (int v = 0; v < n; v++) {
                int p = up[j - 1][v];
                up[j][v] = up[j - 1][p];
                mx[j][v] = mx[j - 1][v];
                mx[j][v].merge(mx[j - 1][p]);
            }
        auto path = [&](int u, int v) {
            TopTwo a;
            if (dep[u] < dep[v])
                std::swap(u, v);
            for (int j = h - 1; j >= 0; j--)
                if (dep[u] - dep[v] >= (1 << j)) {
                    a.merge(mx[j][u]);
                    u = up[j][u];
                }
            if (u == v)
                return a;
            for (int j = h - 1; j >= 0; j--)
                if (up[j][u] != up[j][v]) {
                    a.merge(mx[j][u]);
                    a.merge(mx[j][v]);
                    u = up[j][u];
                    v = up[j][v];
                }
            a.merge(mx[0][u]);
            a.merge(mx[0][v]);
            return a;
        };
        auto relax = [](std::optional<W> &best, W w) {
            if (!best || w < *best)
                best = w;
        };
        for (int i : ids)
            if (!used[i]) {
                auto [u, v, w] = edges[i];
                if (u == v)
                    continue;
                auto [a, b] = path(u, v);
                relax(ans.alternative, ans.cost + w - a);
                W drop = w == a ? b : a;
                if (drop != LLONG_MIN)
                    relax(ans.strict, ans.cost + w - drop);
            }
        return ans;
    }
};
} // namespace cp
#endif
