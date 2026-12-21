#ifndef CPG_OFFLINE_CONNECTIVITY
#define CPG_OFFLINE_CONNECTIVITY
#include <cassert>
#include <utility>
#include <vector>
// 离线动态连通性 · O(m log q log n + q)
// 按时间拆分边的生命周期，支持加边和删边。
// 顶点从 0 开始编号。边在时间区间 [l,r) 有效，时刻从 0 开始。
namespace cp {
struct RollbackDSU {
    std::vector<int> p;
    std::vector<std::pair<int, int>> log;
    int components;
    void reset(int vertices) { *this = RollbackDSU(vertices); }
    explicit RollbackDSU(int n) : p(n, -1), components(n) {}
    int root(int u) const {
        while (p[u] >= 0) u = p[u];
        return u;
    }
    bool same(int u, int v) const { return root(u) == root(v); }
    int size(int u) const { return -p[root(u)]; }
    int snapshot() const { return log.size(); }
    bool unite(int u, int v) {
        u = root(u);
        v = root(v);
        if (u == v) return false;
        if (p[u] > p[v]) std::swap(u, v);
        log.emplace_back(v, p[v]);
        p[u] += p[v];
        p[v] = u;
        --components;
        return true;
    }
    void rollback(int s) {
        while (snapshot() > s) {
            auto [v, w] = log.back();
            log.pop_back();
            p[p[v]] -= w;
            p[v] = w;
            ++components;
        }
    }
};
struct OfflineConnectivity {
    int n, q, h = 1;
    std::vector<std::vector<std::pair<int, int>>> seg;
    void reset(int n, int q) { *this = OfflineConnectivity(n, q); }
    OfflineConnectivity(int n, int q) : n(n), q(q) {
        while (h < q) h *= 2;
        seg.resize(2 * h);
    }
    void add(int l, int r, int u, int v) {
        assert(0 <= l && l <= r && r <= q);
        for (l += h, r += h; l < r; l /= 2, r /= 2) {
            if (l & 1) seg[l++].emplace_back(u, v);
            if (r & 1) seg[--r].emplace_back(u, v);
        }
    }
    template <class F> void work(F query) const {
        RollbackDSU d(n);
        auto visit = [&](auto &&self, int i) -> void {
            int s = d.snapshot();
            for (auto [u, v] : seg[i]) d.unite(u, v);
            if (i < h) {
                self(self, 2 * i);
                self(self, 2 * i + 1);
            } else if (i - h < q)
                query(i - h, std::as_const(d));
            d.rollback(s);
        };
        visit(visit, 1);
    }
};
}
#endif
