#pragma once
#include <functional>
#include <iterator>
#include <queue>
#include <set>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>
#include "../suffix_array.hpp"

// 所有前缀的最小、最大与非支配后缀 · O(n log n) 时间和空间
// 结果下标 i 表示前缀 [0,i)，空前缀记为 0。非支配后缀指所有比它小的后缀都是它的前缀，按长度递增返回。
namespace cp {
inline std::pair<std::vector<int>, std::vector<int>> prefix_suffix_lengths(std::string_view s) {
    int n = s.size();
    SuffixArray sa(s, true);
    auto run = [&](bool minimum) {
        std::vector<int> ans(n + 1);
        std::set<int> alive;
        using Event = std::tuple<int, int, int>;
        std::priority_queue<Event, std::vector<Event>, std::greater<>> q;
        auto schedule = [&](int i, int j) {
            int end = j + sa.lcp(i, j);
            if (end < n)
                q.emplace(end, i, j);
        };
        for (int i = 0; i < n; ++i) {
            if (!alive.empty())
                schedule(*alive.rbegin(), i);
            alive.insert(i);
            while (!q.empty() && std::get<0>(q.top()) <= i) {
                auto [at, u, v] = q.top();
                q.pop();
                if (!alive.contains(u) || !alive.contains(v))
                    continue;
                int loser = ((sa.rank[u] < sa.rank[v]) == minimum) ? v : u;
                auto it = alive.erase(alive.find(loser));
                if (it != alive.begin() && it != alive.end())
                    schedule(*std::prev(it), *it);
            }
            ans[i + 1] = i + 1 - (minimum ? *alive.rbegin() : *alive.begin());
        }
        return ans;
    };
    return {run(true), run(false)};
}
inline std::vector<int> non_dominated_suffixes(std::string_view s) {
    SuffixArray a(s);
    std::vector<int> out;
    for (int i = 0; i < a.n; ++i) {
        if (i && a.lcp(a.sa[i - 1], a.sa[i]) != a.n - a.sa[i - 1])
            break;
        out.push_back(a.n - a.sa[i]);
    }
    return out;
}
} // namespace cp
