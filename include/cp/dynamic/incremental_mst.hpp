#ifndef CPG_INCREMENTAL_MST
#define CPG_INCREMENTAL_MST
#include "../detail/exchange_forest.hpp"
#include <climits>
namespace cp {
// Insertion-only minimum spanning forest. Original ids include rejected edges.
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
} // namespace cp
#endif
