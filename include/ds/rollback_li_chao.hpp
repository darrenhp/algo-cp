#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 预登记查询坐标。默认最小值，RollbackLiChao<true> 取最大值。
// cp::RollbackLiChao<> t({-1, 0, 2});
// auto s = t.snapshot();
// t.add_line(2, 1);
// assert(t.get(-1).second == -1);
// t.rollback(s);
// assert(!t.get(0).first);
template <bool Maximize = false> class RollbackLiChao {
    using I = long long;
    using W = __int128;
    struct Line {
        I a, b;
        W operator()(I x) const { return W(a) * x + b; }
    };
    std::vector<I> xs;
    std::vector<int> tree;
    std::vector<Line> lines;
    std::vector<std::pair<int, int>> history;
    static bool better(W a, W b) { return Maximize ? a > b : a < b; }
    int index(I x) const { return std::lower_bound(xs.begin(), xs.end(), x) - xs.begin(); }
    void put(int p, int l, int r, int a, int b, int id) {
        if (r <= a || b <= l) return;
        int m = (l + r) / 2;
        if (a > l || r > b) {
            put(2 * p, l, m, a, b, id);
            put(2 * p + 1, m, r, a, b, id);
            return;
        }
        auto wins = [&](int i) {
            return better(lines[id](xs[i]), lines[tree[p]](xs[i]));
        };
        if (tree[p] < 0 || wins(m)) {
            history.emplace_back(p, tree[p]);
            std::swap(id, tree[p]);
        }
        if (id < 0 || l + 1 == r) return;
        if (wins(l))
            put(2 * p, l, m, a, b, id);
        else if (wins(r - 1))
            put(2 * p + 1, m, r, a, b, id);
    }
    void add(int l, int r, I a, I b) {
        if (l >= r) return;
        // 每次插入只存一条直线，历史记录存下标。起始标记用于回收直线。
        int id = lines.size();
        lines.push_back({a, b});
        history.emplace_back(0, -1);
        put(1, 0, xs.size(), l, r, id);
    }

  public:
    explicit RollbackLiChao(std::vector<I> x) : xs(std::move(x)) {
        std::sort(xs.begin(), xs.end());
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        tree.assign(4 * xs.size(), -1);
    }
    int snapshot() const { return history.size(); }
    void rollback(int s) {
        assert(0 <= s && s <= snapshot());
        while (snapshot() > s) {
            auto [p, id] = history.back();
            history.pop_back();
            if (p)
                tree[p] = id;
            else
                lines.pop_back();
        }
    }
    void add_line(I a, I b) { add(0, xs.size(), a, b); }
    void add_segment(I l, I r, I a, I b) {
        assert(l <= r);
        add(index(l), index(r), a, b);
    }
    // x 必须预先登记，返回 {是否有直线覆盖, 最优值}，线段覆盖 [l,r)。
    std::pair<bool, W> get(I x) const {
        int i = index(x), l = 0, r = xs.size(), p = 1;
        assert(i < r && xs[i] == x);
        std::pair<bool, W> ans{};
        while (l < r) {
            if (tree[p] >= 0) {
                W v = lines[tree[p]](x);
                if (!ans.first || better(v, ans.second)) ans = {true, v};
            }
            if (l + 1 == r) break;
            int m = (l + r) / 2;
            if (i < m) {
                r = m;
                p *= 2;
            } else {
                l = m;
                p = 2 * p + 1;
            }
        }
        return ans;
    }
};
}
