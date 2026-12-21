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
// 稠密二分图 KM。每次独立求解，时间 O(nm min(n,m))，空间 O(nm)。
// 左右点分别从 0 编号。允许负权、零权和重边，无需手动补边或过滤负权。
struct KuhnMunkres {
    using W = long long;
    using Wide = __int128;
    // weight 为原边总权，超出 long long 时抛出 overflow_error。
    // ids 只含真实边号。match_l[u]、match_r[v] 是对侧点号，未匹配为 -1。
    struct Result : detail::WeightedPairs {
        using WeightedPairs::WeightedPairs;
        // 原图每条边满足 lx[u] + ly[v] >= w + bonus，选中边取等。
        std::vector<Wide> lx, ly;
        Wide bonus = 0; // 仅 max_cardinality 使用，不计入 weight
    };

    explicit KuhnMunkres(int n) : KuhnMunkres(n, n) {}
    KuhnMunkres(int n, int m)
        : rows(std::min(n, m)), cols(std::max(n, m)), flip(n > m),
          a(rows, std::vector<Cell>(cols)) {}
    void reset(int n) { reset(n, n); }
    void reset(int n, int m) { *this = KuhnMunkres(n, m); }

    // 返回从 0 开始的插入编号。重边保留权值最大的，同权保留最早加入的。
    int add(int u, int v, W weight) {
        if (flip) std::swap(u, v);
        assert(0 <= u && u < rows && 0 <= v && v < cols);
        Cell &e = a[u][v];
        if (e.id < 0 || weight > e.w) e = {weight, count};
        return count++;
    }

    // 只最大化总权，允许空匹配。返回方案不包含零权和负权边。
    Result max_weight() const { return solve(Mode::Weight).value(); }

    // 必须匹配较小侧的所有点。方阵即完美匹配，无解返回 nullopt。
    std::optional<Result> perfect() const { return solve(Mode::Perfect); }
    std::optional<Result> work() const { return perfect(); } // 兼容旧接口

    // 先最大化匹配数，再最大化总权。可能必须选负权边。
    Result max_cardinality() const { return solve(Mode::Cardinality).value(); }

  private:
    enum class Mode { Weight, Perfect, Cardinality };
    static constexpr Wide inf = Wide(1) << 100;
    struct Cell {
        W w = 0;
        int id = -1;
    };
    int rows, cols, count = 0;
    bool flip;
    std::vector<std::vector<Cell>> a;

    // 两种允许少选的模式都用零分补齐矩阵。完美匹配模式严格禁止缺边。
    static Wide score(const Cell &e, Mode mode, Wide bonus) {
        if (e.id < 0) return mode == Mode::Perfect ? -inf : 0;
        if (mode == Mode::Weight) return std::max<W>(0, e.w);
        return e.w + bonus;
    }

    std::optional<Result> solve(Mode mode) const {
        Result r(rows, cols);
        // 任意两个匹配的总权差严格小于 rows * 2^64，多选一条真实边一定更优。
        if (mode == Mode::Cardinality) r.bonus = Wide(rows) << 64;
        r.lx.assign(rows, -inf);
        r.ly.assign(cols, 0);
        for (int u = 0; u < rows; ++u) {
            for (const auto &e : a[u]) r.lx[u] = std::max(r.lx[u], score(e, mode, r.bonus));
            if (r.lx[u] == -inf || !augment(u, r, mode)) return std::nullopt;
        }

        // 清掉补边的双向配对，按原始权值计分，最后恢复输入的左右方向。
        Wide sum = 0;
        for (int u = 0; u < rows; ++u) {
            int v = r.match_l[u];
            const auto &e = a[u][v];
            if (e.id < 0 || (mode == Mode::Weight && e.w <= 0)) {
                r.match_l[u] = r.match_r[v] = -1;
                continue;
            }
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

    bool augment(int root, Result &r, Mode mode) const {
        std::vector<Wide> slack(cols, inf);
        std::vector<int> from(cols, -1);
        std::vector<char> seen(cols);
        int u = root;
        while (true) {
            // slack[j] 为交错树中所有左点到右点 j 的最小顶标差。
            int v = -1;
            Wide delta = inf;
            for (int j = 0; j < cols; ++j) if (!seen[j]) {
                Wide w = score(a[u][j], mode, r.bonus);
                Wide gap = w == -inf ? inf : r.lx[u] + r.ly[j] - w;
                if (gap < slack[j]) {
                    slack[j] = gap;
                    from[j] = u;
                }
                if (slack[j] < delta) {
                    delta = slack[j];
                    v = j;
                }
            }
            if (v < 0) return false; // 只有禁止缺边时才可能无法增广

            // 树内左点减 delta，右点加 delta，保持已匹配边取等。
            r.lx[root] -= delta;
            for (int j = 0; j < cols; ++j) {
                if (seen[j]) {
                    r.lx[r.match_r[j]] -= delta;
                    r.ly[j] += delta;
                } else if (slack[j] != inf) {
                    slack[j] -= delta;
                }
            }
            seen[v] = true;
            u = r.match_r[v];
            if (u >= 0) continue;

            // 找到空闲右点，沿前驱反向翻转增广路。
            while (v >= 0) {
                int x = from[v], prev = r.match_l[x];
                r.match_r[v] = x;
                r.match_l[x] = v;
                v = prev;
            }
            return true;
        }
    }
};
using KM = KuhnMunkres;
} // namespace cp
#endif
