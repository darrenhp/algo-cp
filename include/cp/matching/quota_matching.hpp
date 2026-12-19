#ifndef CPG_QUOTA_MATCHING
#define CPG_QUOTA_MATCHING
#include "../flow/b-flow.hpp"
#include <climits>
namespace cp {
// Minimum cost bipartite b-matching. Parallel offers are independently selectable.
struct QuotaMatching {
    using W = long long;
    struct Result {
        W cost;
        std::vector<int> ids;
    };
    explicit QuotaMatching(int n, int m) : left(n, {0, 1}), right(m, {0, 1}) {}
    void reset(int n, int m) { *this = QuotaMatching(n, m); }
    void set_left(int i, int lo, int hi) {
        assert(0 <= lo && lo <= hi);
        left.at(i) = {lo, hi};
    }
    void set_right(int i, int lo, int hi) {
        assert(0 <= lo && lo <= hi);
        right.at(i) = {lo, hi};
    }
    int add(int u, int v, W cost) {
        assert(0 <= u && u < (int)left.size() && 0 <= v && v < (int)right.size());
        offers.push_back({u, v, cost});
        return int(offers.size()) - 1;
    }
    std::optional<Result> work() const { return solve(0, offers.size()); }
    std::optional<Result> work(int k) const {
        assert(k >= 0);
        return solve(k, k);
    }

  private:
    struct Offer {
        int u, v;
        W cost;
    };
    std::vector<std::pair<int, int>> left, right;
    std::vector<Offer> offers;
    std::optional<Result> solve(int lo, int hi) const {
        int n = left.size(), m = right.size(), s = n + m, t = s + 1;
        BFlow<W, __int128> g(t + 1);
        for (auto [u, v, w] : offers) g.arc(u, n + v, 0, 1, w);
        for (int i = 0; i < n; i++) g.arc(s, i, left[i].first, left[i].second, 0);
        for (int i = 0; i < m; i++) g.arc(n + i, t, right[i].first, right[i].second, 0);
        g.arc(t, s, lo, hi, 0);
        auto [ok, w] = g.work();
        if (!ok) return std::nullopt;
        assert(LLONG_MIN <= w && w <= LLONG_MAX);
        Result r{W(w), {}};
        for (int i = 0; i < (int)offers.size(); i++) if (g.f[i]) r.ids.push_back(i);
        return r;
    }
};
} // namespace cp
#endif
