// 参考并致谢 hitonanode/cplib-cpp

#ifndef CPG_MAX_CLOSURE
#define CPG_MAX_CLOSURE
#include "maxflow.hpp"
#include <climits>
// 最大权闭合子图 · 一次最大流
// 在选择依赖关系下最大化净收益，返回选点方案。
// 输入元素从 0 开始编号。
namespace cp {

struct MaxClosure {
    using W = long long;
    int n;
    std::vector<W> weight;
    std::vector<std::pair<int, int>> deps;
    void reset(int vertices) { *this = MaxClosure(vertices); }
    explicit MaxClosure(int n) : n(n), weight(n) {}
    void set(int u, W w) { weight[u] = w; }
    int node(W w) {
        weight.push_back(w);
        return n++;
    }
    void imply(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        deps.emplace_back(u, v);
    }
    int project(W profit, const std::vector<int> &prerequisites) {
        int u = node(profit);
        for (int v : prerequisites) imply(u, v);
        return u;
    }
    std::pair<W, std::vector<int>> work() const {
        assert((int)weight.size() == n);
        using Cap = __int128;
        Dinic<Cap> f(n + 2);
        Cap total = 0;
        for (int i = 0; i < n; i++) {
            Cap w = weight[i];
            if (w > 0) {
                f.arc(n, i, w);
                total += w;
            }
            if (w < 0) f.arc(i, n + 1, -w);
        }
        for (auto [u, v] : deps) if (u != v) f.arc(u, v, total + 1);
        Cap value = total - f.flow(n, n + 1);
        assert(value <= LLONG_MAX);
        auto side = f.min_cut(n);
        std::vector<int> picked;
        for (int i = 0; i < n; i++) if (side[i]) picked.push_back(i);
        return {W(value), std::move(picked)};
    }
};
}
#endif
