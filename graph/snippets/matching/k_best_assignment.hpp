#ifndef CPG_K_BEST_ASSIGNMENT
#define CPG_K_BEST_ASSIGNMENT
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
#include <queue>

namespace cp {
// Murty's algorithm. Enumerate distinct assignments in nondecreasing cost order.
// A branch fixes a row prefix and forbids some columns in the next row.
template <class T> class KBestAssignment {
    using W = assignment::detail::Wide<T>;
    using State = assignment::Result<W>;
    struct Node {
        State solution;
        int fixed;
        std::vector<char> banned;
        bool operator<(const Node &rhs) const { return solution.opt > rhs.solution.opt; }
    };
    int rows, cols;
    bool flip;
    std::vector<std::vector<T>> a;
    std::priority_queue<Node> queue;

    // Dummies fill unused columns, but never participate in branching.
    void init() {
        auto r =
            assignment::detail::minimize<W>(rows, cols, [&](int i, int j) { return W(a[i][j]); });
        std::vector<char> used(cols);
        for (int j : r.mate) used[j] = true;
        for (int j = 0; j < cols; ++j) if (!used[j]) r.mate.push_back(j);
        r.f.resize(cols);
        queue.push({std::move(r), 0, std::vector<char>(cols)});
    }

    void branch(const Node &parent, int row) {
        std::vector<char> banned(cols);
        if (row == parent.fixed) banned = parent.banned;
        const auto &mate = parent.solution.mate;
        banned[mate[row]] = true;
        for (int j : mate | std::views::take(row)) banned[j] = true;
        if (!std::ranges::contains(banned, 0)) return;

        // All other matches remain tight. Repair the one removed edge.
        State r = parent.solution;
        assignment::detail::Search<W> search(cols);
        for (int i = 0; i < cols; ++i) if (i != row) search.owner[mate[i]] = i;
        r.mate[row] = -1;
        auto cost = [&](int i, int j) -> std::optional<W> {
            if (i < row || (i == row && banned[j])) return std::nullopt;
            return i < rows ? W(a[i][j]) : W(0);
        };
        search.augment(row, r, cost);
        r.opt = 0;
        for (auto &&[costs, j] : std::views::zip(a, r.mate)) r.opt += W(costs[j]);
        queue.push({std::move(r), row, std::move(banned)});
    }

    assignment::Result<T> output(const State &r) const {
        using assignment::detail::narrow;
        W shift = rows < cols ? r.f[rows] : 0;
        assignment::Result<T> ans{
            narrow<T>(r.opt), std::vector<int>(flip ? cols : rows, -1), {}, {}};
        for (int i = 0; i < rows; ++i) {
            int j = r.mate[i];
            if (flip)
                ans.mate[j] = i;
            else
                ans.mate[i] = j;
            ans.f.push_back(narrow<T>(r.f[i] - shift));
        }
        for (auto x : r.g) ans.g.push_back(narrow<T>(x + shift));
        if (flip) ans.f.swap(ans.g);
        return ans;
    }

  public:
    explicit KBestAssignment(const std::vector<std::vector<T>> &cost)
        : KBestAssignment(cost.size(), cost.empty() ? 0 : cost.front().size(), cost) {}
    KBestAssignment(int n, int m, const std::vector<std::vector<T>> &cost)
        : rows(std::min(n, m)), cols(std::max(n, m)), flip(n > m), a(rows, std::vector<T>(cols)) {
        assert(int(cost.size()) == n);
        for (const auto &row : cost) assert(int(row.size()) == m);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j) a[i][j] = flip ? cost[j][i] : cost[i][j];
        init();
    }
    // Legacy overload. Bans are tracked explicitly, so no penalty argument is needed.
    KBestAssignment(int n, int m, const std::vector<std::vector<T>> &cost, T)
        : KBestAssignment(n, m, cost) {}
    bool finished() const { return queue.empty(); }
    assignment::Result<T> yield() {
        assert(!finished());
        Node best = queue.top();
        queue.pop();
        for (int i = best.fixed; i < rows; ++i) branch(best, i);
        return output(best.solution);
    }
};
template <class T> using best_assignments = KBestAssignment<T>;
} // namespace cp
#endif
