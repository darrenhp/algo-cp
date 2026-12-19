#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>

// CUT begin
namespace cp {

// 回滚莫队 · 区间内相等元素最大距离，输入已离散至 [0,n)。
// cp::RollbackMo m({1, 0, 1, 1});
// m.add_range(0, 4);
// assert(m.solve()[0] == 3);
class RollbackMo {
    struct Query {
        int l, r, id;
    };
    std::vector<int> a;
    std::vector<Query> qs;

  public:
    explicit RollbackMo(const std::vector<int> &v) : a(v) {
        for (int x : a)
            assert(0 <= x && x < int(a.size()));
    }
    void add_range(int l, int r) {
        assert(0 <= l && l <= r && r <= int(a.size()));
        qs.push_back({l, r, int(qs.size())});
    }
    std::vector<int> solve() const {
        int n = a.size(), B = std::max(1, int(std::sqrt(n)));
        auto order = qs;
        std::sort(order.begin(), order.end(), [&](Query a, Query b) {
            if (a.l / B != b.l / B) return a.l / B < b.l / B;
            return a.r < b.r;
        });
        std::vector<int> ans(qs.size()), first(n, n), last(n, -1);
        int block = -1, end = 0, r = 0, best = 0;
        for (auto q : order) {
            if (block != q.l / B) {
                block = q.l / B;
                end = r = std::min(n, (block + 1) * B);
                best = 0;
                std::fill(first.begin(), first.end(), n);
                std::fill(last.begin(), last.end(), -1);
            }
            // 持久部分 [end,r) 的右端只增不减
            while (r < q.r) {
                int x = a[r];
                first[x] = std::min(first[x], r);
                last[x] = r;
                best = std::max(best, r - first[x]);
                ++r;
            }
            int cur = best;
            // 临时加入左侧散块，只需撤回原本没有出现过的键
            std::vector<int> added;
            for (int i = std::min(end, q.r) - 1; i >= q.l; --i) {
                int x = a[i];
                if (last[x] < 0) {
                    last[x] = i;
                    added.push_back(x);
                }
                cur = std::max(cur, last[x] - i);
            }
            for (int x : added)
                last[x] = -1;
            ans[q.id] = cur;
        }
        return ans;
    }
};

} // namespace cp
