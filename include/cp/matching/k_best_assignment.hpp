#ifndef CPG_K_BEST_ASSIGNMENT
#define CPG_K_BEST_ASSIGNMENT
#include "linear_sum_assignment.hpp"
#include <algorithm>
#include <queue>
#include <ranges>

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
        auto cost = [&](int i, int j) -> W {
            if (i >= rows) return 0;
            if ((i == row && banned[j]) || (i < row && j != mate[i]))
                return std::numeric_limits<W>::max() / 4;
            return a[i][j];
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
