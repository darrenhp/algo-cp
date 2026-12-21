#ifndef CPG_COMBINATORIAL_OPT_LINEAR_SUM_ASSIGNMENT_HPP
#define CPG_COMBINATORIAL_OPT_LINEAR_SUM_ASSIGNMENT_HPP
// Adapted from hitonanode/cplib-cpp/combinatorial_opt/linear_sum_assignment.hpp
#include <algorithm>
#include <cassert>
#include <limits>
#include <optional>
#include <ranges>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp::linear_sum_assignment {
template <class T> struct Result {
    T opt;
    std::vector<int> mate; // column for each original row, -1 if unmatched
    std::vector<T> f, g;   // minimum: f[i] + g[j] <= cost[i][j], equality on matches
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

// Scratch space belongs to one solve, shared by all its augmentations.
template <class T> struct Search {
    int m;
    std::vector<int> owner, from;
    std::vector<T> dist;
    std::vector<char> used;
    explicit Search(int m) : m(m), owner(m, -1), from(m), dist(m), used(m) {}

    // Among unvisited columns at equal distance prefer an unmatched one.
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

        // Dijkstra on columns. An absent cost forbids that edge.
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

        // Make the shortest path tight, then reverse its matching edges.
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

// Jonker–Volgenant shortest augmenting paths. The smaller side supplies the rows.
template <class T, class Cost> Result<T> minimize(int n, int m, Cost cost) {
    Result<T> r{0, std::vector<int>(n, -1), std::vector<T>(n), std::vector<T>(m)};
    Search<T> search(m);
    if (n == m) {
        // Column reduction is valid only when every column must be used.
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
} // namespace detail

// O(n m min(n,m)) time, O(n+m) extra memory, no matrix copy.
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
} // namespace cp::linear_sum_assignment
namespace cp {
namespace assignment = linear_sum_assignment;
} // namespace cp
#endif
/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
