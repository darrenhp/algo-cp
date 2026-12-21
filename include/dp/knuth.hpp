#ifndef CP_DP_KNUTH_HPP
#define CP_DP_KNUTH_HPP
#include <algorithm>
#include <vector>

// Knuth 区间优化 · n²
// 合并代价只依赖两端，切口有双侧界。
// 从 0 开始，cost(from,to) 和 dp[from][to] 表示闭区间 [from,to]，切点属于 [from,to)。
namespace cp {
template <class T> struct Knuth {
    std::vector<std::vector<T>> dp;
    std::vector<std::vector<int>> opt;
    template <class Cost>
    Knuth(int n, Cost cost) : dp(n, std::vector<T>(n)), opt(n, std::vector<int>(n)) {
        for (int i = 0; i < n; ++i) opt[i][i] = i;
        for (int d = 1; d < n; ++d) for (int from = 0, to = d; to < n; ++from, ++to) {
            int &j = opt[from][to];
            j = opt[from][to - 1];
            auto eval = [&](int k) { return dp[from][k] + dp[k + 1][to]; };
            for (int k = j + 1; k <= std::min(to - 1, opt[from + 1][to]); ++k)
                if (eval(k) < eval(j)) j = k;
            dp[from][to] = eval(j) + cost(from, to);
        }
    }
};
}
#endif
