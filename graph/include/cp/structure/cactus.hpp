#ifndef CPG_CACTUS
#define CPG_CACTUS
#include "../detail/heavy_light.hpp"
#include <climits>
namespace cp {
// Connected, loopless, nonnegative undirected cactus. Parallel pairs form 2-cycles.
struct Cactus {
    using W = long long;
    explicit Cactus(int n) : g(n) {}
    void reset(int n) { *this = Cactus(n); }
    int add(int u, int v, W w = 1) {
        assert(w >= 0);
        ready = false;
        int id = weight.size();
        weight.push_back(w);
        g[u].emplace_back(v, id);
        g[v].emplace_back(u, id);
        return id;
    }
    bool work(int root = 0) {
        ready = false;
        int n = g.size();
        if (!n) return false;
        assert(0 <= root && root < n);
        std::vector<int> parent(n, -1), edge(n, -1), order(n, -1), next(n), stack{root};
        int timer = 0;
        order[root] = timer++;
        offset.assign(n, 0);
        length.clear();
        rings.clear();
        // Every back edge claims its tree path. A second claim invalidates the cactus.
        while (!stack.empty()) {
            int u = stack.back();
            if (next[u] == (int)g[u].size()) {
                stack.pop_back();
                continue;
            }
            auto [v, id] = g[u][next[u]++];
            if (u == v) return false;
            if (id == edge[u]) continue;
            if (order[v] < 0) {
                parent[v] = u;
                edge[v] = id;
                order[v] = timer++;
                stack.push_back(v);
            } else if (order[v] < order[u]) {
                int block = parent.size();
                parent.push_back(v);
                rings.emplace_back();
                Wide d = weight[id];
                for (int x = u; x != v;) {
                    int p = parent[x];
                    if (p >= n) return false;
                    rings.back().push_back(x);
                    parent[x] = block;
                    offset[x] = d;
                    d += weight[edge[x]];
                    x = p;
                }
                length.push_back(d);
            }
        }
        if (timer != n) return false;
        tree.reset(parent.size());
        for (int i = 0; i < tree.n; i++) if (i != root) tree.add(i, parent[i]);
        tree.work(root);
        dist_root.assign(tree.n, 0);
        count.assign(tree.n, 0);
        for (int v : tree.rev) if (v != root) {
            int p = parent[v];
            count[v] = count[p] + (v >= n);
            dist_root[v] = dist_root[p];
            if (v < n) dist_root[v] += p < n ? Wide(weight[edge[v]]) : around(p, offset[v]);
        }
        ready = true;
        return true;
    }
    int cycles(int u, int v) const {
        assert(ready);
        int a = tree.lca(u, v);
        return count[u] + count[v] - 2 * count[a] + (a >= (int)g.size());
    }
    W dist(int u, int v) const {
        assert(ready);
        int a = tree.lca(u, v);
        Wide d = dist_root[u] + dist_root[v];
        if (a < (int)g.size())
            d -= 2 * dist_root[a];
        else {
            // Enter and leave the LCA cycle at its two path children.
            int x = tree.up(u, tree.dep[u] - tree.dep[a] - 1),
                y = tree.up(v, tree.dep[v] - tree.dep[a] - 1);
            d += around(a, offset[x] - offset[y]) - dist_root[x] - dist_root[y];
        }
        assert(d <= LLONG_MAX);
        return W(d);
    }

    struct IndependentSet {
        W weight;
        std::vector<int> vertices;
    };
    // Condition each cycle on its parent vertex. Its remaining vertices form a path.
    IndependentSet independent_set(const std::vector<W> &values) const {
        int n = g.size();
        assert(ready && (int)values.size() == n);
        struct State {
            Wide skip, take;
        };
        std::vector<State> dp(tree.n), prefix;
        std::vector<bool> chosen(tree.n);
        auto cycle = [&](int block, bool parent_taken, bool restore) {
            auto &a = rings[block - n];
            int k = a.size();
            prefix.resize(k + 1);
            prefix[0] = {0, 0};
            for (int i = 0; i < k; i++) {
                auto [skip, take] = prefix[i];
                auto x = dp[a[i]];
                bool forbidden = parent_taken && (i == 0 || i == k - 1);
                prefix[i + 1] = {std::max(skip, take) + x.skip,
                                 forbidden ? -(Wide(1) << 120) : skip + x.take};
            }
            if (restore)
                for (int i = k - 1; i >= 0; i--)
                    chosen[a[i]] = (i + 1 == k || !chosen[a[i + 1]]) &&
                                   prefix[i + 1].take > prefix[i + 1].skip;
            return std::max(prefix[k].take, prefix[k].skip);
        };
        for (auto it = tree.rev.rbegin(); it != tree.rev.rend(); ++it) {
            int u = *it;
            if (u >= n) {
                dp[u] = {cycle(u, false, false), cycle(u, true, false)};
                continue;
            }
            dp[u] = {0, values[u]};
            for (int v : tree.g[u]) if (tree.par[v] == u) {
                auto [skip, take] = dp[v];
                dp[u].skip += v < n ? std::max(skip, take) : skip;
                dp[u].take += v < n ? skip : take;
            }
        }
        IndependentSet result{0, {}};
        Wide total = 0;
        for (int u : tree.rev) {
            int p = tree.par[u];
            if (u >= n) {
                cycle(u, chosen[p], true);
                continue;
            }
            if (p < n) chosen[u] = (p < 0 || !chosen[p]) && dp[u].take > dp[u].skip;
            if (chosen[u]) {
                total += values[u];
                result.vertices.push_back(u);
            }
        }
        assert(total <= LLONG_MAX);
        result.weight = W(total);
        return result;
    }

  private:
    using Wide = __int128;
    HLD tree{0};
    bool ready = false;
    std::vector<std::vector<std::pair<int, int>>> g;
    std::vector<W> weight;
    std::vector<std::vector<int>> rings;
    std::vector<Wide> offset, length, dist_root;
    std::vector<int> count;
    Wide around(int block, Wide d) const {
        if (d < 0) d = -d;
        return std::min(d, length[block - g.size()] - d);
    }
};
} // namespace cp
#endif
