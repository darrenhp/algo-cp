#ifndef CPG_KUHN_MUNKRES
#define CPG_KUHN_MUNKRES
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
#include <algorithm>
#include <cassert>
#include <optional>
#include <utility>
namespace cp {
// Dense maximum-weight assignment. Match all vertices on the smaller side.
// Missing pairs are forbidden. O(n m min(n,m)) time, O(n m) memory.
struct KuhnMunkres {
    using W = long long;
    using Wide = __int128;
    struct Result : detail::WeightedPairs {
        using WeightedPairs::WeightedPairs;
        std::vector<Wide> lx, ly; // lx[u] + ly[v] >= w, equality on matched edges
    };
    explicit KuhnMunkres(int n) : KuhnMunkres(n, n) {}
    KuhnMunkres(int n, int m)
        : rows(std::min(n, m)), cols(std::max(n, m)), flip(n > m),
          a(rows, std::vector<Cell>(cols)) {}
    void reset(int n) { reset(n, n); }
    void reset(int n, int m) { *this = KuhnMunkres(n, m); }
    int add(int u, int v, W weight) {
        if (flip) std::swap(u, v);
        assert(0 <= u && u < rows && 0 <= v && v < cols);
        Cell &e = a[u][v];
        if (e.id < 0 || weight > e.w) e = {weight, count};
        return count++;
    }
    std::optional<Result> work() const {
        Result r(rows, cols);
        r.lx.assign(rows, -inf);
        r.ly.assign(cols, 0);
        for (int u = 0; u < rows; ++u) {
            for (auto e : a[u]) if (e.id >= 0) r.lx[u] = std::max(r.lx[u], Wide(e.w));
            if (r.lx[u] == -inf || !augment(u, r)) return std::nullopt;
        }
        Wide sum = 0;
        for (int u = 0; u < rows; ++u) {
            auto e = a[u][r.match_l[u]];
            sum += e.w;
            r.ids.push_back(e.id);
        }
        r.weight = Result::narrow(sum);
        if (flip) {
            r.lx.swap(r.ly);
            r.match_l.swap(r.match_r);
        }
        return r;
    }

  private:
    static constexpr Wide inf = Wide(1) << 100;
    struct Cell {
        W w = 0;
        int id = -1;
    };
    int rows, cols, count = 0;
    bool flip;
    std::vector<std::vector<Cell>> a;
    bool augment(int root, Result &r) const {
        std::vector<Wide> slack(cols, inf);
        std::vector<int> from(cols, -1);
        std::vector<char> seen(cols);
        int u = root;
        while (true) {
            // Only the newest left vertex can improve a column's slack.
            int v = -1;
            Wide delta = inf;
            for (int j = 0; j < cols; ++j) if (!seen[j]) {
                auto e = a[u][j];
                if (e.id >= 0) {
                    Wide gap = r.lx[u] + r.ly[j] - e.w;
                    if (gap < slack[j]) {
                        slack[j] = gap;
                        from[j] = u;
                    }
                }
                if (slack[j] < delta) {
                    delta = slack[j];
                    v = j;
                }
            }
            if (v < 0) return false;
            // Shift labels on the alternating tree until a new edge is tight.
            r.lx[root] -= delta;
            for (int j = 0; j < cols; ++j) {
                if (seen[j]) {
                    r.lx[r.match_r[j]] -= delta;
                    r.ly[j] += delta;
                } else if (slack[j] != inf)
                    slack[j] -= delta;
            }
            seen[v] = true;
            u = r.match_r[v];
            if (u >= 0) continue;
            while (v >= 0) {
                int x = from[v];
                r.match_r[v] = x;
                std::swap(r.match_l[x], v);
            }
            return true;
        }
    }
};
using KM = KuhnMunkres;
} // namespace cp
#endif
