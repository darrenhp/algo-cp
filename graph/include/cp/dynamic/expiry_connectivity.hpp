#ifndef CPG_EXPIRY_CONNECTIVITY
#define CPG_EXPIRY_CONNECTIVITY
#include "../detail/exchange_forest.hpp"
namespace cp {
// Same [l,r) timeline as OfflineConnectivity. No segment tree or rollback stack.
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
            // Across the cut of an expiring tree edge, every other edge expires no later.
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
} // namespace cp
#endif
