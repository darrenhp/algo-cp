#ifndef CP_DP_WEIGHTED_INTERVALS_HPP
#define CP_DP_WEIGHTED_INTERVALS_HPP
#include <algorithm>
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>

// 带权区间调度与方案还原 · n log n
// 每个项目独占一段时间，选择互不重叠的项目最大化收益。
// 任务占用 [l,r)，相接不冲突，返回原输入下标，从 0 开始。
namespace cp {
template <class X, class T> struct Job { X l, r; T weight; };

template <class X, class T>
std::pair<T, std::vector<int>> weighted_intervals(const std::vector<Job<X,T>> &jobs) {
    int n = jobs.size();
    std::vector<int> ids(n), parent(n+1);
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int i, int j) { return jobs[i].r < jobs[j].r; });
    std::vector<T> dp(n+1);
    std::vector<bool> take(n+1);
    for (int i = 1; i <= n; ++i) {
        const auto &job = jobs[ids[i-1]];
        assert(job.l < job.r);
        int k = std::partition_point(ids.begin(), ids.begin()+i-1, [&](int j) {
            return !(job.l < jobs[j].r);
        }) - ids.begin();
        T val = dp[k] + job.weight;
        take[i] = dp[i-1] < val;
        dp[i] = take[i] ? val : dp[i-1];
        parent[i] = take[i] ? k : i-1;
    }
    std::vector<int> chosen;
    for (int i = n; i; i = parent[i]) if (take[i]) chosen.push_back(ids[i-1]);
    std::reverse(chosen.begin(), chosen.end());
    return {dp.back(), chosen};
}
}
#endif
