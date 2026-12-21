#ifndef CP_DP_LIS_PROFILE_HPP
#define CP_DP_LIS_PROFILE_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
// LIS 中的必选位置 · n log n
// 一个位置是否出现在所有最长严格上升子序列中？
namespace cp {
struct LISProfile {
    int length = 0;
    std::vector<int> left, right, kind, answers;
};
template <class T>
LISProfile lis_profile(const std::vector<T> &a, const std::vector<std::pair<int, T>> &queries = {},
                       bool strict = true) {
    int n = a.size(), q = queries.size();
    LISProfile out;
    std::vector<int> head(n, -1), next(q);
    for (int j = 0; j < q; ++j) {
        int i = queries[j].first;
        assert(0 <= i && i < n);
        next[j] = head[i];
        head[i] = j;
    }
    out.answers.assign(q, 1);
    auto scan = [&](bool rev, std::vector<int> &lens) {
        std::vector<int> tail;
        lens.resize(n);
        auto pos = [&](const T &x) {
            auto it = std::partition_point(tail.begin(), tail.end(), [&](int i) {
                if (rev) return strict ? x < a[i] : !(a[i] < x);
                return strict ? a[i] < x : !(x < a[i]);
            });
            return int(it - tail.begin());
        };
        for (int t = 0; t < n; ++t) {
            int i = rev ? n - 1 - t : t;
            for (int j = head[i]; j >= 0; j = next[j]) out.answers[j] += pos(queries[j].second);
            int p = pos(a[i]);
            lens[i] = p + 1;
            if (p == int(tail.size()))
                tail.push_back(i);
            else
                tail[p] = i;
        }
        out.length = tail.size();
    };
    scan(false, out.left);
    scan(true, out.right);
    out.kind.resize(n);
    std::vector<int> count(out.length + 1);
    for (int i = 0; i < n; ++i)
        if (out.left[i] + out.right[i] == out.length + 1) ++count[out.left[i]];
    for (int i = 0; i < n; ++i)
        if (out.left[i] + out.right[i] == out.length + 1) out.kind[i] = count[out.left[i]] == 1 ? 2 : 1;
    for (int j = 0; j < q; ++j) {
        int skip = out.length - (out.kind[queries[j].first] == 2);
        out.answers[j] = std::max(out.answers[j], skip);
    }
    return out;
}
}
#endif
