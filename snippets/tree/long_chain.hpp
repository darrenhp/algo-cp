#ifndef CPG_LONG_CHAIN
#define CPG_LONG_CHAIN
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
#include <bit>
namespace cp {
struct LongChain : detail::ChainLayout {
    using ChainLayout::ChainLayout;
    std::vector<int> height; // Number of vertices on a longest downward path.
    void reset(int vertices) { *this = LongChain(vertices); }
    void work(int root = 0) {
        build_chains(root, &height);
        jump_table.clear();
        ladder.clear();
    }
    // Only ancestor queries need the O(n log n) jump table.
    void prepare_up() const {
        if (!jump_table.empty()) return;
        ladder.assign(n, -1);
        for (int h = 0; h < n; h++) if (head[h] == h) {
            int x = h;
            for (int i = 0; i < height[h] && x != -1; i++, x = par[x]) ladder[in[h] + i] = x;
        }
        jump_table.push_back(par);
        int depth = *std::max_element(dep.begin(), dep.end());
        for (int j = 1; (1LL << j) <= depth; j++) {
            jump_table.emplace_back(n, -1);
            auto &prev = jump_table[j - 1];
            for (int u = 0; u < n; u++) if (prev[u] >= 0) jump_table[j][u] = prev[prev[u]];
        }
    }
    int up(int u, int k) const {
        if (k < 0 || k > dep[u]) return -1;
        if (k == 0) return u;
        prepare_up();
        int j = std::bit_width((unsigned)k) - 1;
        int v = jump_table[j][u], h = head[v];
        int offset = dep[u] - k - dep[h];
        return offset >= 0 ? rev[in[h] + offset] : ladder[in[h] - offset];
    }
    // Most frequent relative depth in every subtree, breaking ties towards the root.
    // The longest child's histogram already begins one slot after its parent's.
    std::vector<int> dominant_depths() const {
        std::vector<int> cnt(n), ans(n);
        for (int i = n - 1; i >= 0; i--) {
            int u = rev[i];
            cnt[i] = 1;
            int best = heavy[u] < 0 ? 0 : ans[heavy[u]] + 1;
            for (int v : g[u]) if (par[v] == u && v != heavy[u]) {
                for (int d = 1; d <= height[v]; d++) {
                    int x = cnt[i + d] += cnt[in[v] + d - 1];
                    if (x > cnt[i + best] || (x == cnt[i + best] && d < best)) best = d;
                }
            }
            ans[u] = cnt[i + best] == 1 ? 0 : best;
        }
        return ans;
    }

  private:
    mutable std::vector<std::vector<int>> jump_table;
    mutable std::vector<int> ladder;
};
} // namespace cp
#endif
