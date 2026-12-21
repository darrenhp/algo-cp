#ifndef CPG_LONG_CHAIN
#define CPG_LONG_CHAIN
#include "../detail/chain_layout.hpp"
#include <algorithm>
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
        int depth = std::ranges::max(dep);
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
