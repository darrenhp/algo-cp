#ifndef CPG_CACTUS
#define CPG_CACTUS
#ifndef CPG_HLD
#define CPG_HLD
#ifndef CPG_CHAIN_LAYOUT
#define CPG_CHAIN_LAYOUT
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
namespace cp::detail {
struct ChainLayout {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> par, dep, sz, head, in, rev, heavy;
    explicit ChainLayout(int n)
        : n(n), g(n), par(n), dep(n), sz(n), head(n), in(n), rev(n), heavy(n) {}
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    std::pair<int, int> subtree(int u) const { return {in[u], in[u] + sz[u]}; }
    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] < in[u] + sz[u]; }

  protected:
    // A supplied height array selects the deepest child instead of the largest subtree.
    void build_chains(int r, std::vector<int> *height = nullptr) {
        if (height) height->assign(n, 1);
        assert(r >= 0 && r < n);
        par.assign(n, -2);
        heavy.assign(n, -1);
        sz.assign(n, 1);
        par[r] = -1;
        dep[r] = 0;
        std::vector<int> a{r};
        for (int i = 0; i < (int)a.size(); i++) {
            int u = a[i];
            for (int v : g[u]) if (par[v] == -2) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                a.push_back(v);
            }
        }
        assert((int)a.size() == n);
        for (int i = n - 1; i > 0; i--) {
            int v = a[i], u = par[v];
            sz[u] += sz[v];
            if (height) {
                if ((*height)[v] + 1 > (*height)[u]) {
                    (*height)[u] = (*height)[v] + 1;
                    heavy[u] = v;
                }
            } else if (heavy[u] < 0 || sz[v] > sz[heavy[u]])
                heavy[u] = v;
        }
        a = {r};
        int t = 0;
        while (!a.empty()) {
            int h = a.back();
            a.pop_back();
            for (int u = h; u != -1; u = heavy[u]) {
                head[u] = h;
                rev[t] = u;
                in[u] = t++;
                for (int v : g[u]) if (par[v] == u && v != heavy[u]) a.push_back(v);
            }
        }
    }
};
} // namespace cp::detail
#endif
namespace cp {
struct HLD : detail::ChainLayout {
    using ChainLayout::ChainLayout;
    void reset(int vertices) { *this = HLD(vertices); }
    void work(int r = 0) { build_chains(r); }
    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (dep[head[u]] < dep[head[v]]) std::swap(u, v);
            u = par[head[u]];
        }
        return dep[u] < dep[v] ? u : v;
    }
    int lca(int u, int v, int root) const {
        int a = lca(u, v), b = lca(u, root), c = lca(v, root);
        if (dep[b] > dep[a]) a = b;
        return dep[c] > dep[a] ? c : a;
    }
    // Emit at most two nonempty intervals in the original DFS order.
    template <class F> void rooted_subtree(int u, int root, F f, bool edges = false) const {
        auto emit = [&](int l, int r) {
            if (l < r) f(l, r);
        };
        if (u == root) return emit(edges, n);
        if (!is_ancestor(u, root)) return emit(in[u] + edges, in[u] + sz[u]);
        // Omit the branch towards root, including its entering edge.
        int v = up(root, dep[root] - dep[u] - 1);
        emit(edges, in[v]);
        emit(in[v] + sz[v], n);
    }
    int dist(int u, int v) const { return distance(u, v); }
    int distance(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
    int up(int u, int k) const {
        if (k < 0 || k > dep[u]) return -1;
        while (k > dep[u] - dep[head[u]]) {
            k -= dep[u] - dep[head[u]] + 1;
            u = par[head[u]];
        }
        return rev[in[u] - k];
    }
    int jump(int u, int v, int k) const {
        int w = lca(u, v), a = dep[u] - dep[w];
        return k <= a ? up(u, k) : up(v, a + dep[v] - dep[w] - k);
    }
    // Calls f(l,r,reverse) in path order, [l,r). For edges, store at deeper vertex.
    template <class F> void path(int u, int v, F f, bool edges = false) const {
        // Each jump across a light edge at least doubles subtree size.
        std::pair<int, int> tail[32];
        int count = 0;
        while (head[u] != head[v]) {
            if (dep[head[u]] >= dep[head[v]]) {
                f(in[head[u]], in[u] + 1, true);
                u = par[head[u]];
            } else {
                tail[count++] = {in[head[v]], in[v] + 1};
                v = par[head[v]];
            }
        }
        int l = std::min(in[u], in[v]) + edges, r = std::max(in[u], in[v]) + 1;
        if (l < r) f(l, r, in[u] > in[v]);
        while (count) {
            auto [x, y] = tail[--count];
            f(x, y, false);
        }
    }
    // Returns (parent, child) on virtual tree, in DFS order. Root has parent -1.
    std::vector<std::pair<int, int>> virtual_tree(std::vector<int> a) const {
        auto cmp = [&](int x, int y) { return in[x] < in[y]; };
        std::sort(a.begin(), a.end(), cmp);
        for (int i = (int)a.size() - 1; i > 0; --i) a.push_back(lca(a[i], a[i - 1]));
        std::sort(a.begin(), a.end(), cmp);
        a.erase(std::unique(a.begin(), a.end()), a.end());
        std::vector<std::pair<int, int>> res;
        std::vector<int> st;
        for (int u : a) {
            while (!st.empty() && in[st.back()] + sz[st.back()] <= in[u]) st.pop_back();
            res.emplace_back(st.empty() ? -1 : st.back(), u);
            st.push_back(u);
        }
        return res;
    }
};
} // namespace cp
#endif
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
