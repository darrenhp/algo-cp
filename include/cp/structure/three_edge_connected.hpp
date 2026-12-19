#include "../detail/adj_graph.hpp"
#include "../detail/union_find.hpp"
#include <cassert>
#ifndef CPG_EI_GRAPH_CONNECTED_COMPONENTS_INCREMENTAL_BRIDGE_CONNECTIVITY_HPP
#define CPG_EI_GRAPH_CONNECTED_COMPONENTS_INCREMENTAL_BRIDGE_CONNECTIVITY_HPP
// Adapted from ei1333/library/graph/connected-components/incremental-bridge-connectivity.hpp
// (Unlicense)
#include <cstddef>
#include <unordered_set>
#include <utility>
#include <vector>
namespace cp {
struct BridgeTracker {
  private:
    UnionFind cc, bcc;
    std::vector<int> bbf;
    std::size_t bridge;

    int size() { return bbf.size(); }

    int par(int x) { return bbf[x] == size() ? size() : bcc.find(bbf[x]); }

    int lca(int x, int y) {
        std::unordered_set<int> used;
        for (;;) {
            if (x != size()) {
                if (!used.insert(x).second) return x;
                x = par(x);
            }
            std::swap(x, y);
        }
    }

    void compress(int x, int y) {
        while (bcc.find(x) != bcc.find(y)) {
            int nxt = par(x);
            bbf[x] = bbf[y];
            bcc.unite(x, y);
            x = nxt;
            --bridge;
        }
    }

    void link(int x, int y) {
        int v = x, pre = y;
        while (v != size()) {
            int nxt = par(v);
            bbf[v] = pre;
            pre = v;
            v = nxt;
        }
    }

  public:
    BridgeTracker() = default;

    explicit BridgeTracker(int sz) : cc(sz), bcc(sz), bbf(sz, sz), bridge(0) {}

    int find(int k) { return bcc.find(k); }

    std::size_t bridge_size() const { return bridge; }

    void add_edge(int x, int y) {
        x = bcc.find(x);
        y = bcc.find(y);
        if (cc.find(x) == cc.find(y)) {
            int w = lca(x, y);
            compress(x, w);
            compress(y, w);
        } else {
            if (cc.size(x) > cc.size(y)) std::swap(x, y);
            link(x, y);
            cc.unite(x, y);
            ++bridge;
        }
    }
};
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_CONNECTED_COMPONENTS_THREE_EDGE_CONNECTED_COMPONENTS_HPP
#define CPG_EI_GRAPH_CONNECTED_COMPONENTS_THREE_EDGE_CONNECTED_COMPONENTS_HPP
// Adapted from ei1333/library/graph/connected-components/three-edge-connected-components.hpp
// (Unlicense)
#include <cstddef>
#include <vector>
namespace cp {
template <typename T = int> struct ThreeEdgeConnectedComponents : AdjGraph<T> {
  public:
    using AdjGraph<T>::AdjGraph;
    void reset(int vertices) { *this = ThreeEdgeConnectedComponents(vertices); }
    using AdjGraph<T>::g;
    std::vector<std::vector<int>> group;

    auto work() { return build(); }
    void build() {
        group.clear();
        uf = UnionFind(g.size());
        bcc = BridgeTracker(g.size());
        used.assign(g.size(), 0);
        in.assign(g.size(), 0);
        out.assign(g.size(), 0);
        deg.assign(g.size(), 0);
        low.assign(g.size(), g.size());
        for (std::size_t from = 0; from < g.size(); from++) {
            for (auto &to : g[from]) {
                if ((T)from < to) bcc.add_edge(from, to);
            }
        }
        int cnt = 0;
        for (std::size_t i = 0; i < g.size(); i++) {
            if (used[i]) continue;
            std::vector<int> tmp;
            dfs(i, -1, tmp, cnt);
            cnt++;
        }
        std::vector<int> id(g.size(), -1);
        cnt = 0;
        for (std::size_t i = 0; i < g.size(); i++) {
            if (id[uf.find(i)] == -1) id[uf.find(i)] = cnt++;
        }
        group.resize(cnt);
        for (std::size_t i = 0; i < g.size(); i++) {
            group[id[uf.find(i)]].emplace_back(i);
        }
    }

    int operator[](const int &k) { return uf.find(k); }

  private:
    std::vector<int> used, in, out, low, deg;
    BridgeTracker bcc;
    UnionFind uf;

    void absorb(std::vector<int> &path, int v, int w = -1) {
        while (!path.empty()) {
            int x = path.back();
            if (w != -1 && (in[x] > in[w] or in[w] >= out[x])) break;
            path.pop_back();
            uf.unite(v, x);
            deg[v] += deg[x] - 2;
        }
    }

    void dfs(int idx, int p, std::vector<int> &path, int &k) {
        used[idx] = 1;
        in[idx] = low[idx] = k++;
        for (auto &to : g[idx]) {
            if (idx == to || bcc.find(idx) != bcc.find(to)) continue;
            deg[idx]++;
            if (to == p) {
                p = -1;
                continue;
            }
            if (used[to]) {
                if (in[idx] > in[to]) {
                    if (in[to] < low[idx]) {
                        low[idx] = in[to];
                        absorb(path, idx);
                    }
                } else {
                    deg[idx] -= 2;
                    absorb(path, idx, to);
                }
            } else {
                std::vector<int> ps;
                dfs(to, idx, ps, k);
                if (deg[to] == 2) ps.pop_back();
                if (low[to] < low[idx]) {
                    low[idx] = low[to];
                    absorb(path, idx);
                    path = ps;
                } else {
                    absorb(ps, idx);
                }
            }
        }
        out[idx] = k;
        path.push_back(idx);
    }
};
} // namespace cp
#endif
