#ifndef CPG_GRAPH_MAXIMUM_INDEPENDENT_SET_HPP
#define CPG_GRAPH_MAXIMUM_INDEPENDENT_SET_HPP
// 参考并致谢 hitonanode/cplib-cpp/graph/maximum_independent_set.hpp
#include <bitset>
#include <cassert>
#include <vector>

// 最大独立集 · 指数搜索
// 用位集和分支剪枝精确求解小规模一般图。
// 顶点从 0 开始编号。
namespace cp {
template <int BS = 64> struct MaximumIndependentSet {
    using Mask = std::bitset<BS>;
    int V = 0, nret = 0;
    Mask ret;
    std::vector<Mask> conn;

    explicit MaximumIndependentSet(int n = 0) { reset(n); }
    MaximumIndependentSet(const std::vector<std::vector<int>> &g)
        : MaximumIndependentSet(int(g.size())) {
        for (int u = 0; u < V; ++u)
            for (int v : g[u]) add(u, v);
        work();
    }
    void reset(int n) {
        assert(0 <= n && n <= BS);
        V = n;
        conn.assign(n, {});
        ret.reset();
        nret = 0;
    }
    void add(int u, int v) {
        assert(0 <= u && u < V && 0 <= v && v < V);
        if (u == v) return;
        conn[u].set(v);
        conn[v].set(u);
    }
    int work() {
        Mask left;
        for (int u = 0; u < V; ++u) left.set(u);
        ret.reset();
        nret = 0;
        search(left, {});
        return nret;
    }
    std::vector<int> vertices() const {
        std::vector<int> ans;
        for (int u = 0; u < V; ++u) if (ret[u]) ans.push_back(u);
        return ans;
    }

  private:
    bool can_improve(Mask left, int size) const {
        for (int u = 0; u < V; ++u) if (left[u]) {
            if (++size > nret) return true;
            left.reset(u);
            Mask next = left & conn[u];
            for (int v = u + 1; v < V; ++v) if (next[v]) {
                left.reset(v);
                next &= conn[v];
            }
        }
        return false;
    }
    void search(Mask left, Mask chosen) {
        while (int(left.count() + chosen.count()) > nret) {
            int pivot = -1, degree = -1;
            for (int u = 0; u < V; ++u) if (left[u]) {
                int d = (left & conn[u]).count();
                if (d <= 1) {
                    chosen.set(u);
                    left.reset(u);
                    left &= ~conn[u];
                    pivot = -1;
                    break;
                }
                if (d > degree) {
                    degree = d;
                    pivot = u;
                }
            }
            if (left.none()) {
                nret = chosen.count();
                ret = chosen;
                return;
            }
            if (pivot < 0) continue;
            if (!can_improve(left, chosen.count())) return;
            left.reset(pivot);
            search(left & ~conn[pivot], Mask(chosen).set(pivot));
        }
    }
};

struct SmallIndependentSet {
    int V, nret;
    unsigned long long ret;
    std::vector<unsigned long long> conn;
    SmallIndependentSet(const std::vector<std::vector<int>> &g) : V(g.size()) {
        MaximumIndependentSet<> solver(g);
        nret = solver.nret;
        ret = solver.ret.to_ullong();
        for (const auto &row : solver.conn) conn.push_back(row.to_ullong());
    }
};
}
#endif
