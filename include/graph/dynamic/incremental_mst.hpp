#ifndef CPG_INCREMENTAL_MST
#define CPG_INCREMENTAL_MST
#include "../detail/exchange_forest.hpp"
#include <climits>
// 增量最小生成森林 · 每次加边均摊 O(log n)
// 在线加入任意权值的无向边，维护最小生成森林及原始入选边号。
// 顶点从 0 开始编号。
namespace cp {
struct IncrementalMST {
    using W = long long;
    explicit IncrementalMST(int n) : f(n) {}
    void reset(int n) { *this = IncrementalMST(n); }
    int add(int u, int v, W w = 1) { return f.insert(u, v, w); }
    int components() const { return f.components; }
    bool connected() const { return components() <= 1; }
    bool same(int u, int v) const { return f.same(u, v); }
    bool contains(int id) const { return f.contains(id); }
    int max_edge(int u, int v) const { return f.worst(u, v); }
    W cost() const {
        assert(LLONG_MIN <= f.total && f.total <= LLONG_MAX);
        return (W)f.total;
    }
    std::vector<int> ids() const {
        std::vector<int> a;
        for (int i = 0; i < (int)f.edges.size(); i++) if (contains(i)) a.push_back(i);
        return a;
    }

  private:
    detail::ExchangeForest<false> f;
};
}
#endif
