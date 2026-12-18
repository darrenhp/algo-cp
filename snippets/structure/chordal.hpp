#ifndef CPG_CHORDAL
#define CPG_CHORDAL
#include <algorithm>
#include <cassert>
#include <queue>
#include <utility>
#include <vector>
namespace cp {
// Maximum cardinality search on a simple undirected graph.
struct Chordal {
    int n;
    std::vector<std::vector<int>> g;
    std::vector<int> peo, color;
    int omega = 0;
    explicit Chordal(int n) : n(n), g(n) {}
    void add(int u, int v) {
        assert(u != v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    bool work() {
        peo.clear();
        color.assign(n, -1);
        omega = 0;
        std::vector<int> score(n), mark(n, -1), pos(n);
        std::priority_queue<std::pair<int, int>> pq;
        for (int u = 0; u < n; u++)
            pq.emplace(0, u);
        while (!pq.empty()) {
            auto [k, u] = pq.top();
            pq.pop();
            if (color[u] != -1)
                continue;
            pos[u] = peo.size();
            peo.push_back(u);
            for (int v : g[u]) {
                if (color[v] != -1)
                    mark[color[v]] = u;
                else
                    pq.emplace(++score[v], v);
            }
            int c = 0;
            while (mark[c] == u)
                ++c;
            color[u] = c;
            omega = std::max(omega, c + 1);
        }
        // Earlier neighbors must form a clique. Group checks by latest earlier neighbor.
        std::vector<std::vector<int>> children(n);
        for (int u : peo) {
            int p = -1;
            for (int v : g[u])
                if (pos[v] < pos[u] && (p < 0 || pos[p] < pos[v]))
                    p = v;
            if (p != -1)
                children[p].push_back(u);
        }
        mark.assign(n, -1);
        for (int p : peo) {
            mark[p] = p;
            for (int v : g[p])
                mark[v] = p;
            for (int u : children[p])
                for (int v : g[u]) {
                    if (pos[v] < pos[u] && mark[v] != p) {
                        omega = 0;
                        peo.clear();
                        color.clear();
                        return false;
                    }
                }
        }
        std::reverse(peo.begin(), peo.end());
        return true;
    }
};
} // namespace cp
#endif
