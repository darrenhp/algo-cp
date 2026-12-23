#pragma once
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
// 可持久化动态李超树 · 整线与查询 O(log U)，线段 O(log² U)
// 横坐标与线段范围均为 [l,r)，初始根为 0。查询返回 {有解,最小值}，斜率截距为 long long，求值用 128 位。
namespace cp {
class PersistentLiChao {
    using I = long long;
    struct Line {
        I a, b;
        __int128 operator()(I x) const { return (__int128)a * x + b; }
    };
    struct Node {
        int c[2]{};
        Line f{};
        bool used = false;
    };
    std::vector<Node> t{{}};
    I lo, hi;
    int add(int u, I l, I r, I a, I b, Line f) {
        if (r <= a || b <= l)
            return u;
        int v = t.size();
        t.push_back(t[u]);
        I m = std::midpoint(l, r);
        if (a <= l && r <= b) {
            if (!t[v].used) {
                t[v].f = f;
                t[v].used = true;
                return v;
            }
            if (f(m) < t[v].f(m))
                std::swap(f, t[v].f);
            if (f(l) < t[v].f(l))
                b = m;
            else if (f(r - 1) < t[v].f(r - 1))
                a = m;
            else
                return v;
        }
        if (a < m)
            t[v].c[0] = add(t[u].c[0], l, m, a, b, f);
        if (b > m)
            t[v].c[1] = add(t[u].c[1], m, r, a, b, f);
        return v;
    }

  public:
    PersistentLiChao(I l, I r) : lo(l), hi(r) { assert(l < r); }
    int add_line(int u, I a, I b) { return add(u, lo, hi, lo, hi, {a, b}); }
    int add_segment(int u, I l, I r, I a, I b) {
        assert(l <= r);
        return l == r ? u : add(u, lo, hi, l, r, {a, b});
    }
    std::pair<bool, __int128> get(int u, I x) const {
        assert(lo <= x && x < hi);
        I l = lo, r = hi;
        std::pair<bool, __int128> ans{};
        while (u) {
            auto &z = t[u];
            if (z.used && (!ans.first || z.f(x) < ans.second))
                ans = {true, z.f(x)};
            I m = std::midpoint(l, r);
            if (x < m) {
                u = z.c[0];
                r = m;
            } else {
                u = z.c[1];
                l = m;
            }
        }
        return ans;
    }
};
} // namespace cp
