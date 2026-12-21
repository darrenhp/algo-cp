#ifndef CPG_EXPIRY_CONNECTIVITY
#define CPG_EXPIRY_CONNECTIVITY
#include "../detail/exchange_forest.hpp"
// 按删除时间维护动态连通性 · O(q + m log(n+1))，每次判连通均摊 O(log n)
// 已知所有边的生效区间，按时间扫描维护分量数与连通性。
// 顶点从 0 开始编号。边在时间区间 [l,r) 有效，时刻从 0 开始。
namespace cp {
struct ExpiryConnectivity {
    using Forest = detail::ExchangeForest<true>;
    struct View {
        const Forest &forest;
        int components;
        bool same(int u, int v) const { return forest.same(u, v); }
    };
    explicit ExpiryConnectivity(int n, int q) : n(n), start(q) {}
    void reset(int n, int q) { *this = ExpiryConnectivity(n, q); }
    void add(int l, int r, int u, int v) {
        assert(0 <= l && l <= r && r <= (int)start.size());
        if (l < r) start[l].push_back({u, v, r});
    }
    template <class F> void work(F &&query) const {
        Forest f(n);
        std::vector<std::vector<int>> stop(start.size() + 1);
        for (int i = 0; i < (int)start.size(); i++) {
            for (int id : stop[i]) f.detach(id);
            for (auto [u, v, r] : start[i]) stop[r].push_back(f.insert(u, v, r));
            const View view{f, f.components};
            query(i, view);
        }
    }

  private:
    struct Event {
        int u, v, r;
    };
    int n;
    std::vector<std::vector<Event>> start;
};
}
#endif
