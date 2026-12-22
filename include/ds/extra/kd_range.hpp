#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>
#include "../monoid.hpp"

// KD 树矩形作用与聚合 · 建树 O(n log n)，最坏查询 O(n)
// 点编号从 0 开始，矩形 [xl,xr) × [yl,yr)。重合点按编号分别维护，要求交换幺半群，作用需与聚合相容。
namespace cp {
template <class Rule, class C = int> class KdRange {
    static constexpr bool lazy = requires { typename Rule::F; };
    using A = std::conditional_t<lazy, Rule, detail::PlainAction<Rule>>;
    using S = typename A::S;
    using F = typename A::F;
    struct Node {
        C x, X, y, Y;
        int l = -1, r = -1, p = -1;
        S v;
        F f = A::id();
    };
    std::vector<Node> t;
    std::vector<int> pos;
    void apply(int i, F f) {
        t[i].v = A::mapping(f, t[i].v);
        t[i].f = A::composition(f, t[i].f);
    }
    void push(int i) {
        auto &u = t[i];
        apply(u.l, u.f);
        apply(u.r, u.f);
        u.f = A::id();
    }
    void pull(int i) {
        auto &u = t[i];
        u.v = A::op(t[u.l].v, t[u.r].v);
    }
    S range(int i, C l, C r, C b, C e, const F *f) {
        if (i < 0)
            return A::e();
        auto &u = t[i];
        if (u.x >= r || u.X < l || u.y >= e || u.Y < b)
            return A::e();
        if (l <= u.x && u.X < r && b <= u.y && u.Y < e) {
            if (f)
                apply(i, *f);
            return u.v;
        }
        push(i);
        S a = range(u.l, l, r, b, e, f), z = range(u.r, l, r, b, e, f);
        if (f)
            pull(i);
        return A::op(a, z);
    }

  public:
    KdRange(const std::vector<std::pair<C, C>> &p, const std::vector<S> &a) : pos(p.size()) {
        int n = p.size();
        assert(a.size() == p.size());
        std::vector<int> id(n);
        std::iota(id.begin(), id.end(), 0);
        t.reserve(2 * n);
        auto build = [&](auto &&self, int l, int r, int d, int par) -> int {
            int i = t.size(), m = (l + r) / 2;
            auto [x, y] = p[id[l]];
            t.push_back({x, x, y, y, -1, -1, par, a[id[l]]});
            if (r - l == 1) {
                pos[id[l]] = i;
                return i;
            }
            std::nth_element(id.begin() + l, id.begin() + m, id.begin() + r, [&](int a, int b) {
                return d ? p[a].second < p[b].second : p[a].first < p[b].first;
            });
            auto &u = t[i];
            u.l = self(self, l, m, d ^ 1, i);
            u.r = self(self, m, r, d ^ 1, i);
            auto &v = t[u.l];
            auto &w = t[u.r];
            u.x = std::min(v.x, w.x);
            u.y = std::min(v.y, w.y);
            u.X = std::max(v.X, w.X);
            u.Y = std::max(v.Y, w.Y);
            pull(i);
            return i;
        };
        if (n)
            build(build, 0, n, 0, -1);
    }
    S prod(C l, C r, C b, C e) {
        assert(l <= r && b <= e);
        return range(t.empty() ? -1 : 0, l, r, b, e, nullptr);
    }
    void apply(C l, C r, C b, C e, F f)
        requires lazy
    {
        assert(l <= r && b <= e);
        range(t.empty() ? -1 : 0, l, r, b, e, &f);
    }
    S get(int id) const {
        int i = pos.at(id);
        S v = t[i].v;
        while ((i = t[i].p) >= 0)
            v = A::mapping(t[i].f, v);
        return v;
    }
    void set(int id, S v) {
        int x = pos.at(id);
        std::vector<int> path;
        for (int i = t[x].p; i >= 0; i = t[i].p)
            path.push_back(i);
        for (auto it = path.rbegin(); it != path.rend(); ++it)
            push(*it);
        t[x].v = v;
        for (int i : path)
            pull(i);
    }
};
} // namespace cp
