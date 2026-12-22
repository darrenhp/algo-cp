#pragma once
#include <cassert>
#include <numeric>
#include <vector>
#include "../actions.hpp"

// 动态开点对偶线段树 · 更新与单点查询 O(log U)
// 构造域和更新均为 [l,r)，允许负坐标。初始值统一传入叶子摘要，查询不会开点。
namespace cp {
template <class A> class DynamicDual {
    using S = typename A::S;
    using F = typename A::F;
    using I = long long;
    struct Node {
        int c[2]{};
        F f = A::id();
    };
    std::vector<Node> t{2};
    I lo, hi;
    S initial;
    void apply(int p, I l, I r, I a, I b, F f) {
        if (a <= l && r <= b) {
            t[p].f = A::composition(f, t[p].f);
            return;
        }
        for (int i : {0, 1}) {
            if (!t[p].c[i]) {
                t[p].c[i] = t.size();
                t.emplace_back();
            }
            auto &v = t[t[p].c[i]].f;
            v = A::composition(t[p].f, v);
        }
        t[p].f = A::id();
        I m = std::midpoint(l, r);
        if (a < m)
            apply(t[p].c[0], l, m, a, b, f);
        if (m < b)
            apply(t[p].c[1], m, r, a, b, f);
    }

  public:
    DynamicDual(I l, I r, S x) : lo(l), hi(r), initial(x) { assert(l < r); }
    void apply(I l, I r, F f) {
        assert(lo <= l && l <= r && r <= hi);
        if (l != r)
            apply(1, lo, hi, l, r, f);
    }
    S get(I x) const {
        assert(lo <= x && x < hi);
        F f = A::id();
        I l = lo, r = hi;
        int p = 1;
        while (p) {
            f = A::composition(f, t[p].f);
            I m = std::midpoint(l, r);
            p = t[p].c[x >= m];
            if (x < m)
                r = m;
            else
                l = m;
        }
        return A::mapping(f, initial);
    }
};
} // namespace cp
