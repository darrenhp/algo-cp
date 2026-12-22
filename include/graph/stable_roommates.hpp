#pragma once
#include <algorithm>
#include <iterator>
#include <queue>
#include <set>
#include <utility>
#include <vector>

// 稳定室友配对 · O(n³) 上界，空间 O(n²)
// 每行按严格偏好列出除本人外所有人的 0 起编号。返回 {可行,配偶数组}，奇数人数或非法输入返回失败。
namespace cp {
inline std::pair<bool, std::vector<int>> stable_roommates(const std::vector<std::vector<int>> &pref) {
    int n = pref.size();
    if (n % 2)
        return {false, {}};
    std::vector<std::vector<int>> rank(n, std::vector<int>(n, -1));
    std::vector<std::set<int>> a(n);
    std::queue<int> q;
    for (int x = 0; x < n; ++x) {
        if (int(pref[x].size()) != n - 1)
            return {false, {}};
        for (int i = 0; i < n - 1; ++i) {
            int y = pref[x][i];
            if (y < 0 || y >= n || y == x || rank[x][y] != -1)
                return {false, {}};
            rank[x][y] = i;
            a[x].insert(i);
        }
        q.push(x);
    }
    auto first = [&](int x) { return pref[x][*a[x].begin()]; };
    auto last = [&](int x) { return pref[x][*a[x].rbegin()]; };
    auto drop = [&](int x, int y) {
        if (a[x].erase(rank[x][y])) {
            a[y].erase(rank[y][x]);
            if (a[x].empty() || a[y].empty())
                return false;
            q.push(x);
            q.push(y);
        }
        return true;
    };
    for (;;) {
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            int y = first(x);
            while (last(y) != x)
                if (!drop(y, last(y)))
                    return {false, {}};
        }
        int x = 0;
        while (x < n && a[x].size() == 1)
            ++x;
        if (x == n)
            break;
        std::vector<int> idx(n, -1), seq;
        while (idx[x] < 0) {
            idx[x] = seq.size();
            seq.push_back(x);
            int y = pref[x][*std::next(a[x].begin())];
            x = last(y);
        }
        std::vector<std::pair<int, int>> del;
        for (int i = idx[x]; i < int(seq.size()); ++i)
            del.emplace_back(seq[i], first(seq[i]));
        for (auto [u, v] : del)
            if (!drop(u, v))
                return {false, {}};
    }
    std::vector<int> mate(n);
    for (int i = 0; i < n; ++i)
        mate[i] = first(i);
    return {true, mate};
}
} // namespace cp
