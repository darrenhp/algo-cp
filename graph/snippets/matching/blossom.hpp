#ifndef CPG_BLOSSOM
#define CPG_BLOSSOM
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
namespace cp {
// Edmonds' alternating forest, maximum cardinality in an undirected graph.
struct Blossom {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> mate, p, base;
    explicit Blossom(int n) : n(n), g(n), mate(n, -1), p(n), base(n) {}
    void add(int u, int v) {
        if (u != v) {
            g[u].push_back(v);
            g[v].push_back(u);
        }
    }
    int lca(int u, int v) {
        std::vector<bool> seen(n);
        while (true) {
            u = base[u];
            seen[u] = true;
            if (mate[u] < 0) break;
            u = p[mate[u]];
        }
        while (!seen[base[v]]) v = p[mate[base[v]]];
        return base[v];
    }
    bool augment(int s) {
        std::ranges::iota(base, 0);
        p.assign(n, -1);
        std::vector<bool> outer(n);
        outer[s] = true;
        std::vector<int> q{s};
        for (int i = 0; i < (int)q.size(); ++i) {
            int u = q[i];
            for (int v : g[u]) {
                if (base[u] == base[v] || mate[u] == v) continue;
                if (outer[v]) {
                    int b = lca(u, v);
                    std::vector<bool> inside(n);
                    // Rewire both sides so a later augmentation can exit at any vertex.
                    auto mark = [&](int x, int y) {
                        while (base[x] != b) {
                            inside[base[x]] = inside[base[mate[x]]] = true;
                            p[x] = y;
                            y = mate[x];
                            x = p[y];
                        }
                    };
                    mark(u, v);
                    mark(v, u);
                    for (int x = 0; x < n; ++x) if (inside[base[x]]) {
                        base[x] = b;
                        if (!outer[x]) {
                            outer[x] = true;
                            q.push_back(x);
                        }
                    }
                } else if (p[v] < 0) {
                    p[v] = u;
                    if (mate[v] < 0) {
                        while (v >= 0) {
                            int a = p[v], next = mate[a];
                            mate[v] = a;
                            mate[a] = v;
                            v = next;
                        }
                        return true;
                    }
                    outer[mate[v]] = true;
                    q.push_back(mate[v]);
                }
            }
        }
        return false;
    }
    void reset(int vertices) { *this = Blossom(vertices); }
    std::vector<std::pair<int, int>> pairs() const {
        std::vector<std::pair<int, int>> ans;
        for (int i = 0; i < n; i++) if (i < mate[i]) ans.emplace_back(i, mate[i]);
        return ans;
    }
    int work() {
        mate.assign(n, -1);
        int ans = 0;
        for (int s = 0; s < n; ++s) if (mate[s] < 0) ans += augment(s);
        return ans;
    }
};
} // namespace cp
#endif
