#pragma once
#include "point2d.hpp"
#include <set>
#include <bit>
#include <array>

namespace geo {
// 横坐标预先登记的动态凸包。参考并致谢 suisen-cp/cp-library-cpp/algorithm/dynamic_convex_hull_offline.hpp。
// 每次插删 O(log³(m+1)+log(n+1))，线性最值 O(log(m+1))，输出 h 个顶点 O(h log(m+1))。
// m 为横坐标数，n 为累计插入数。整数坐标和查询系数的绝对值不超过 10^18。
class IndexedHull {
    using I = long long;
    using W = __int128;
    using P = Point2d<I>;
    struct Bridge {
        int a = -1, b = -1;
    };
    std::vector<I> xs;
    int base, live = 0;
    std::vector<P> points;
    std::vector<int> col;
    std::vector<std::set<std::pair<I, int>>> buckets;
    // 0 为上链，1 为下链。每段只存拼接左右子链的公切线端点编号。
    std::vector<std::array<Bridge, 2>> tree;
    bool has(int u) const { return tree[u][0].a >= 0; }
    W turn(int i, int j, int k, int side) const {
        W d = (points[j] - points[i]).det(points[k] - points[i]);
        return side ? -d : d;
    }
    // 沿凸链的目标函数先增后减。比较桥的两端即可排除一整棵子树。
    int descend(int u, int side, auto go_right) const {
        while (u < base) {
            auto [a, b] = tree[u][side];
            u *= 2;
            if (!has(u) || (b >= 0 && go_right(a, b)))
                ++u;
        }
        return tree[u][side].a;
    }
    Bridge join(int u, int side) const {
        int l = u * 2, r = l + 1;
        if (!has(l) || !has(r))
            return {tree[has(l) ? l : r][side].a, -1};
        // 右链全在左桥下方时保留该桥。共线时向两侧外端延伸，以去掉中间点。
        int a = descend(l, side, [&](int i, int j) {
            auto score = [&](int p) { return turn(i, j, p, side); };
            int t = descend(r, side, [&](int x, int y) { return score(x) < score(y); });
            return score(t) < 0;
        });
        int b = descend(r, side, [&](int i, int j) { return turn(a, i, j, side) >= 0; });
        return {a, b};
    }
    void update(int i) {
        auto &s = buckets[i];
        int u = base + i;
        tree[u][0].a = s.empty() ? -1 : s.rbegin()->second;
        tree[u][1].a = s.empty() ? -1 : s.begin()->second;
        while ((u /= 2) > 0) {
            tree[u][0] = join(u, 0);
            tree[u][1] = join(u, 1);
        }
    }
    std::vector<int> chain(int side) const {
        std::vector<int> ans;
        auto dfs = [&](auto &&self, int u, int l, int r) -> void {
            if (l > r || !has(u))
                return;
            auto [a, b] = tree[u][side];
            if (u >= base) {
                if (l <= col[a] && col[a] <= r)
                    ans.push_back(a);
            } else if (b < 0)
                self(self, 2 * u + !has(2 * u), l, r);
            else {
                self(self, 2 * u, l, std::min(r, col[a]));
                self(self, 2 * u + 1, std::max(l, col[b]), r);
            }
        };
        dfs(dfs, 1, 0, int(xs.size()) - 1);
        return ans;
    }

  public:
    template <class U>
    explicit IndexedHull(const std::vector<U> &columns)
        : IndexedHull(std::vector<I>(columns.begin(), columns.end())) {}
    explicit IndexedHull(std::vector<I> columns) : xs(std::move(columns)) {
        std::ranges::sort(xs);
        xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
        base = std::bit_ceil(xs.size());
        buckets.resize(xs.size());
        tree.resize(2 * base);
    }
    int size() const { return live; }
    bool empty() const { return !live; }
    // 按插入顺序返回 0 基编号，重复点分别编号。横坐标必须已登记。
    int insert(P p) {
        int i = std::ranges::lower_bound(xs, p.x) - xs.begin();
        assert(i < int(xs.size()) && xs[i] == p.x);
        int id = points.size();
        points.push_back(p);
        col.push_back(i);
        buckets[i].emplace(p.y, id);
        ++live;
        update(i);
        return id;
    }
    bool erase(int id) {
        if (id < 0 || id >= int(col.size()) || col[id] < 0)
            return false;
        int i = col[id];
        buckets[i].erase({points[id].y, id});
        col[id] = -1;
        --live;
        update(i);
        return true;
    }
    // 按坐标删除一个副本，若有多个则删除最早插入且仍存在的编号。
    bool erase(P p) {
        auto it = std::ranges::lower_bound(xs, p.x);
        if (it == xs.end() || *it != p.x)
            return false;
        auto &s = buckets[it - xs.begin()];
        auto j = s.lower_bound({p.y, -1});
        return j != s.end() && j->first == p.y && erase(j->second);
    }
    // 非空点集上最大化 ax+by，返回一个最优点的编号。
    int support(I a, I b) const {
        assert(!empty());
        P d{a, b};
        return descend(1, b < 0, [&](int i, int j) { return d.dot(points[i]) < d.dot(points[j]); });
    }
    W linear_max(I a, I b) const { return P{a, b}.dot(points[support(a, b)]); }
    W linear_min(I a, I b) const { return -linear_max(-a, -b); }
    // 仅在横坐标 [l,r) 内最大化 ax+by，返回插入编号，空区间或无点返回 −1。
    // 区间拆成 O(log m) 个节点，每个节点下降一次。最小化时传 −a、−b。
    int support(I l, I r, I a, I b) const {
        assert(l <= r);
        int u = base + (std::ranges::lower_bound(xs, l) - xs.begin());
        int v = base + (std::ranges::lower_bound(xs, r) - xs.begin());
        int best = -1;
        P d{a, b};
        auto less = [&](int i, int j) { return d.dot(points[i]) < d.dot(points[j]); };
        auto take = [&](int i) {
            if (!has(i))
                return;
            int j = descend(i, b < 0, less);
            if (best < 0 || less(best, j))
                best = j;
        };
        while (u < v) {
            if (u & 1)
                take(u++);
            if (v & 1)
                take(--v);
            u /= 2;
            v /= 2;
        }
        return best;
    }
    // 在下链上方、链上、下方分别返回 1、0、−1。横坐标超出有效点范围也返回 −1。
    int lower_side(P p) const {
        if (empty())
            return -1;
        int u = 1;
        while (u < base) {
            auto [a, b] = tree[u][1];
            u *= 2;
            if (b < 0) {
                if (!has(u))
                    ++u;
                continue;
            }
            if (p.x < points[a].x)
                continue;
            if (p.x > points[b].x) {
                ++u;
                continue;
            }
            return sign((points[b] - points[a]).det(p - points[a]));
        }
        auto q = points[tree[u][1].a];
        return p.x == q.x ? sign(p.y - q.y) : -1;
    }
    // 严格上下链均按横坐标递增返回原编号。每个横坐标只保留一个极值点。
    std::vector<int> upper() const { return chain(0); }
    std::vector<int> lower() const { return chain(1); }
    // 完整凸包从字典序最小点开始逆时针排列。
    Polygon<I> hull() const {
        Polygon<I> h;
        for (int i : lower())
            h.push_back(points[i]);
        auto up = upper();
        for (auto it = up.rbegin(); it != up.rend(); ++it) {
            P p = points[*it];
            if (p != h.back() && p != h.front())
                h.push_back(p);
        }
        return h;
    }
};
} // namespace geo
