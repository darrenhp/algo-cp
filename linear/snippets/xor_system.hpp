#pragma once
#include <bitset>
#include <optional>
#include <vector>

namespace cp {
// 异或方程组。第 N 位为右端常数，返回一个特解及自由变量个数。
template <int N> struct XorSystem {
    struct Solution { std::bitset<N> x; int free_variables; };
    std::vector<std::bitset<N+1>> rows;
    void add(std::bitset<N> mask, bool rhs) {
        auto &row = rows.emplace_back();
        for (int j = 0; j < N; ++j) row[j] = mask[j];
        row[N] = rhs;
    }
    std::optional<Solution> solve() const {
        auto a = rows;
        int r = 0, n = a.size();
        std::vector<int> pivots;
        for (int j = 0; j < N && r < n; ++j) {
            int p = r;
            while (p < n && !a[p][j]) ++p;
            if (p == n) continue;
            std::swap(a[r],a[p]);
            for (int i = 0; i < n; ++i) if (i != r && a[i][j]) a[i] ^= a[r];
            pivots.push_back(j);
            ++r;
        }
        for (int i = r; i < n; ++i) if (a[i][N]) return std::nullopt;
        Solution result{{},N-r};
        for (int i = 0; i < r; ++i) result.x[pivots[i]] = a[i][N];
        return result;
    }
};
}
