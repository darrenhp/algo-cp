#ifndef CPG_VERTEX_CUT
#define CPG_VERTEX_CUT
#include "maxflow.hpp"
#include <climits>
#include <optional>
// 最小点割 · 一次最大流，2n 个点
// 按删除费用断开指定源汇，返回原图顶点编号。
// 顶点从 0 开始编号。
namespace cp {
struct VertexCut {
    using W = long long;
    struct Result {
        W cost;
        std::vector<int> vertices;
    };
    explicit VertexCut(int n) : cost(n, 1) {}
    void reset(int n) { *this = VertexCut(n); }
    void set(int u, W w) {
        assert(w >= 0);
        cost[u] = w;
    }
    void arc(int u, int v) { arcs.emplace_back(u, v); }
    void add(int u, int v) {
        arc(u, v);
        arc(v, u);
    }
    std::optional<Result> work(int s, int t) const { return work(s, t, cost); }
    std::optional<Result> work(int s, int t, const std::vector<W> &prices) const {
        int n = cost.size();
        assert((int)prices.size() == n && 0 <= s && s < n && 0 <= t && t < n && s != t);
        using Cap = __int128;
        Cap inf = 1;
        for (int u = 0; u < n; u++) if (u != s && u != t) {
            assert(prices[u] >= 0);
            inf += prices[u];
        }
        Dinic<Cap> f(2 * n);
        for (int u = 0; u < n; u++) if (u != s && u != t) f.arc(u, u + n, prices[u]);
        for (auto [u, v] : arcs) if (u != v && v != s && u != t) {
            if (u == s && v == t) return std::nullopt;
            f.arc(u + n, v, inf);
        }
        Cap value = f.flow(s + n, t);
        assert(value <= LLONG_MAX);
        auto side = f.min_cut(s + n);
        Result ans{W(value), {}};
        for (int u = 0; u < n; u++)
            if (u != s && u != t && side[u] && !side[u + n]) ans.vertices.push_back(u);
        return ans;
    }

  private:
    std::vector<W> cost;
    std::vector<std::pair<int, int>> arcs;
};
}
#endif
