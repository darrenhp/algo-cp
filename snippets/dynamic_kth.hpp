#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 带修区间第 k 小 · 离线整体二分，O((n+q) log σ log n) 时间、O(n+q) 空间。
// cp::DynamicKth<int> d({4,1,4,2});
// d.query(0,4,1);
// d.set(1,7);
// d.query(0,4,1);
// assert((d.solve()==std::vector<int>{2,4}));
template <class T> class DynamicKth {
    struct Event {
        int pos, delta, id, l, r, k;
    };
    std::vector<T> keys;
    std::vector<int> current;
    std::vector<Event> events;
    int queries = 0;
    void change(int i, T x) {
        current[i] = keys.size();
        keys.push_back(x);
        events.push_back({i, 1, current[i], 0, 0, 0});
    }

  public:
    explicit DynamicKth(const std::vector<T> &a) : current(a.size()) {
        for (int i = 0; i < int(a.size()); i++) change(i, a[i]);
    }
    void set(int i, T x) {
        assert(0 <= i && i < int(current.size()));
        events.push_back({i, -1, current[i], 0, 0, 0});
        change(i, x);
    }
    // k 从 0 开始，返回询问编号
    int query(int l, int r, int k) {
        assert(0 <= l && l <= r && r <= int(current.size()) && 0 <= k && k < r - l);
        events.push_back({0, 0, queries, l, r, k});
        return queries++;
    }
    std::vector<T> solve() const {
        if (!queries) return {};
        auto vals = keys;
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
        auto a = events, tmp = a;
        for (auto &e : a)
            if (e.delta)
                e.id = std::lower_bound(vals.begin(), vals.end(), keys[e.id]) - vals.begin();
        std::vector<T> ans(queries, vals.front());
        std::vector<int> bit(current.size() + 1);
        auto add = [&](int i, int v) {
            for (++i; i < int(bit.size()); i += i & -i) bit[i] += v;
        };
        auto sum = [&](int i) {
            int s = 0;
            for (; i; i -= i & -i) s += bit[i];
            return s;
        };
        auto divide = [&](auto &&self, int l, int r, int lo, int hi) -> void {
            if (l == r) return;
            if (hi - lo == 1) {
                for (int i = l; i < r; i++)
                    if (!a[i].delta) ans[a[i].id] = vals[lo];
                return;
            }
            int mid = lo + (hi - lo) / 2, p = l, q = r;
            for (int i = l; i < r; i++) {
                auto e = a[i];
                bool left;
                if (e.delta) {
                    left = e.id < mid;
                    if (left) add(e.pos, e.delta);
                } else {
                    int c = sum(e.r) - sum(e.l);
                    left = e.k < c;
                    if (!left) e.k -= c;
                }
                if (left)
                    tmp[p++] = e;
                else
                    tmp[--q] = e;
            }
            for (int i = l; i < p; i++)
                if (tmp[i].delta) add(tmp[i].pos, -tmp[i].delta);
            // 两支都要保持事件的原始时间顺序
            std::reverse(tmp.begin() + p, tmp.begin() + r);
            std::copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
            self(self, l, p, lo, mid);
            self(self, p, r, mid, hi);
        };
        divide(divide, 0, a.size(), 0, vals.size());
        return ans;
    }
};

} // namespace cp
