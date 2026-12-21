#ifndef CPG_COMBINATORIAL_OPT_LINEAR_SUM_ASSIGNMENT_HPP
#define CPG_COMBINATORIAL_OPT_LINEAR_SUM_ASSIGNMENT_HPP
// 参考并致谢 hitonanode/cplib-cpp/combinatorial_opt/linear_sum_assignment.hpp
#include <algorithm>
#include <cassert>
#include <limits>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

// 矩形线性指派 · O(nm min(n,m))
// 完整矩阵上求最小费用或最大收益，匹配较小侧所有点。
namespace cp::linear_sum_assignment {
template <class T> struct Result {
    T opt;
    std::vector<int> mate;
    std::vector<T> f, g;
};

namespace detail {
template <class T> using Wide = std::conditional_t<std::is_integral_v<T>, __int128, T>;
template <class T> T narrow(Wide<T> x) {
    if constexpr (std::is_integral_v<T>) {
        if (x < std::numeric_limits<T>::lowest() || x > std::numeric_limits<T>::max())
            throw std::overflow_error("assignment result");
    }
    return T(x);
}

template <class T> struct Search {
    int m;
    std::vector<int> owner, from;
    std::vector<T> dist;
    std::vector<char> used;
    explicit Search(int m) : m(m), owner(m, -1), from(m), dist(m), used(m) {}

    int closest() const {
        auto available = [&](int j) { return !used[j] && from[j] >= 0; };
        auto columns = std::views::iota(0, m) | std::views::filter(available);
        auto key = [&](int j) { return std::pair{dist[j], owner[j] >= 0}; };
        return std::ranges::min(columns, {}, key);
    }

    template <class Cost> void augment(int root, Result<T> &r, Cost cost) {
        auto &[opt, mate, f, g] = r;
        std::ranges::fill(used, false);
        std::ranges::fill(from, -1);
        f[root] = 0;

        int u = root, v;
        T base = 0;
        while (true) {
            for (int j = 0; j < m; ++j) if (!used[j]) {
                std::optional<T> edge = cost(u, j);
                if (!edge) continue;
                T next = base + *edge - f[u] - g[j];
                if (from[j] >= 0 && next >= dist[j]) continue;
                dist[j] = next;
                from[j] = u;
            }
            v = closest();
            u = owner[v];
            if (u < 0) break;
            used[v] = true;
            base = dist[v];
        }

        f[root] = dist[v];
        for (int j = 0; j < m; ++j) if (used[j]) {
            T delta = dist[v] - dist[j];
            f[owner[j]] += delta;
            g[j] -= delta;
        }
        while (v >= 0) {
            u = from[v];
            int previous = mate[u];
            owner[v] = u;
            mate[u] = v;
            v = previous;
        }
    }
};

template <class T, class Cost> Result<T> minimize(int n, int m, Cost cost) {
    Result<T> r{0, std::vector<int>(n, -1), std::vector<T>(n), std::vector<T>(m)};
    Search<T> search(m);
    if (n == m) {
        for (int j = 0; j < m; ++j) {
            auto column = [&](int i) { return cost(i, j); };
            int u = std::ranges::min(std::views::iota(0, n), {}, column);
            r.g[j] = cost(u, j);
            if (r.mate[u] >= 0) continue;
            r.mate[u] = j;
            search.owner[j] = u;
        }
    }
    for (int i = 0; i < n; ++i) if (r.mate[i] < 0) search.augment(i, r, cost);
    for (int i = 0; i < n; ++i) r.opt += cost(i, r.mate[i]);
    return r;
}

template <class T> Result<T> run(int n, int m, const std::vector<std::vector<T>> &a, bool maximum) {
    assert(n >= 0 && m >= 0 && int(a.size()) == n);
    for (const auto &row : a) assert(int(row.size()) == m);
    bool flip = n > m;
    auto cost = [&](int i, int j) {
        Wide<T> x = flip ? a[j][i] : a[i][j];
        return maximum ? -x : x;
    };
    auto r = minimize<Wide<T>>(std::min(n, m), std::max(n, m), cost);
    if (flip) {
        std::vector<int> mate(n, -1);
        for (int j = 0; j < m; ++j) mate[r.mate[j]] = j;
        r.mate.swap(mate);
        r.f.swap(r.g);
    }
    auto value = [&](Wide<T> x) { return narrow<T>(maximum ? -x : x); };
    Result<T> ans{value(r.opt), std::move(r.mate), {}, {}};
    for (auto x : r.f) ans.f.push_back(value(x));
    for (auto x : r.g) ans.g.push_back(value(x));
    return ans;
}
}

template <class T> Result<T> solve(int n, int m, const std::vector<std::vector<T>> &a) {
    return detail::run(n, m, a, false);
}
template <class T> Result<T> solve(const std::vector<std::vector<T>> &a) {
    return solve(a.size(), a.empty() ? 0 : a.front().size(), a);
}
template <class T> Result<T> maximize(int n, int m, const std::vector<std::vector<T>> &a) {
    return detail::run(n, m, a, true);
}
template <class T> Result<T> maximize(const std::vector<std::vector<T>> &a) {
    return maximize(a.size(), a.empty() ? 0 : a.front().size(), a);
}
}
// 左右两侧分别从 0 开始编号。
namespace cp {
namespace assignment = linear_sum_assignment;
}
#endif
