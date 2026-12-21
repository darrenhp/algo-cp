#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
// 静态非空区间众数，返回任意众数及其频数。构建 O(n sqrt(n))，单次 O(sqrt(n))。
// cp::RangeMode<int> t({2, 3, 2, 1});
// assert(t.query(0, 3).first == 2);
template <class T> class RangeMode {
    int n, b;
    std::vector<T> keys;
    std::vector<int> id, rank;
    std::vector<std::vector<int>> positions;
    std::vector<std::vector<std::pair<int, int>>> best;

  public:
    explicit RangeMode(const std::vector<T> &a)
        : n(a.size()), b(int(std::sqrt(n)) + 1), keys(a), id(n), rank(n) {
        std::sort(keys.begin(), keys.end());
        keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
        positions.resize(keys.size());
        for (int i = 0; i < n; i++) {
            id[i] = std::lower_bound(keys.begin(), keys.end(), a[i]) - keys.begin();
            auto &v = positions[id[i]];
            rank[i] = v.size();
            v.push_back(i);
        }
        int blocks = n / b;
        best.resize(blocks);
        for (int i = 0; i < blocks; i++) {
            std::vector<int> cnt(keys.size());
            std::pair<int, int> ans{-1, 0};
            for (int j = i * b; j < blocks * b; j++) {
                int x = id[j];
                if (++cnt[x] > ans.second) ans = {x, cnt[x]};
                if ((j + 1) % b == 0) best[i].push_back(ans);
            }
        }
    }
    std::pair<T, int> query(int l, int r) const {
        assert(0 <= l && l < r && r <= n);
        int a = (l + b - 1) / b, c = r / b;
        auto [x, count] = a < c ? best[a][c - a - 1] : std::pair{-1, 0};
        // 左侧从当前出现位置往右数，右侧反向。只检查能否超过当前答案。
        for (int i = l; i < std::min(r, a * b); i++) {
            const auto &v = positions[id[i]];
            while (rank[i] + count < int(v.size()) && v[rank[i] + count] < r) {
                x = id[i];
                ++count;
            }
        }
        for (int i = r - 1; i >= std::max(a, c) * b; i--) {
            const auto &v = positions[id[i]];
            while (rank[i] >= count && v[rank[i] - count] >= l) {
                x = id[i];
                ++count;
            }
        }
        return {keys[x], count};
    }
};
} // namespace cp
