#ifndef CPG_WEIGHTED_PAIRS
#define CPG_WEIGHTED_PAIRS
#include <climits>
#include <stdexcept>
#include <vector>
namespace cp::detail {
struct WeightedPairs {
    long long weight;
    std::vector<int> ids, match_l, match_r;
    int size() const { return int(ids.size()); }
    static long long narrow(__int128 x) {
        if (x < LLONG_MIN || x > LLONG_MAX) throw std::overflow_error("matching weight");
        return (long long)x;
    }
    WeightedPairs(int n, int m, __int128 w = 0)
        : weight(narrow(w)), match_l(n, -1), match_r(m, -1) {}
    void select(int u, int v, int id) {
        ids.push_back(id);
        match_l[u] = v;
        match_r[v] = u;
    }
};
} // namespace cp::detail
#endif
