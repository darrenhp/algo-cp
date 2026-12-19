#pragma once
#include <cassert>
#include <deque>
#include <numeric>
#include <vector>

namespace cp {
// 版本 0 的每个位置均为 M::e()。所有版本共享同一坐标域。
template <class M> class PersistentDynamicSegTree {
    using I = long long;
    using S = typename M::S;
    struct Node {
        int l, r;
        S val;
    };
    I lo, hi;
    std::deque<Node> pool{{0, 0, M::e()}};
    std::vector<int> roots{0};
    int join(int l, int r) {
        if (!l && !r) return 0;
        pool.push_back({l, r, M::op(pool[l].val, pool[r].val)});
        return int(pool.size()) - 1;
    }
    // 在 [a,b) 内以 y 替换 x。单点写入时 y 是新叶，直到目标位置才读取。
    template <bool Point> int replace(int x, int y, I l, I r, I a, I b) {
        if (b <= l || r <= a) return x;
        if (a <= l && r <= b) return y;
        if constexpr (!Point)
            if (x == y) return x;
        I m = std::midpoint(l, r);
        int u = replace<Point>(pool[x].l, Point ? y : pool[y].l, l, m, a, b);
        int v = replace<Point>(pool[x].r, Point ? y : pool[y].r, m, r, a, b);
        return u == pool[x].l && v == pool[x].r ? x : join(u, v);
    }
    S read(int x, I l, I r, I a, I b) const {
        if (!x || b <= l || r <= a) return M::e();
        if (a <= l && r <= b) return pool[x].val;
        I m = std::midpoint(l, r);
        return M::op(read(pool[x].l, l, m, a, b), read(pool[x].r, m, r, a, b));
    }
    int root(int v) const {
        assert(0 <= v && v < versions());
        return roots[v];
    }
    int save(int x) {
        roots.push_back(x);
        return versions() - 1;
    }

  public:
    PersistentDynamicSegTree(I l, I r) : lo(l), hi(r) { assert(l < r); }
    int versions() const { return int(roots.size()); }
    int node_count() const { return int(pool.size()) - 1; }
    int set(int v, I i, S x) {
        assert(lo <= i && i < hi);
        pool.push_back({0, 0, x});
        return save(replace<true>(root(v), node_count(), lo, hi, i, i + 1));
    }
    int copy_range(int dst, int src, I l, I r) {
        assert(lo <= l && l <= r && r <= hi);
        return save(replace<false>(root(dst), root(src), lo, hi, l, r));
    }
    S prod(int v, I l, I r) const {
        assert(lo <= l && l <= r && r <= hi);
        return read(root(v), lo, hi, l, r);
    }
    S get(int v, I i) const {
        assert(lo <= i && i < hi);
        return prod(v, i, i + 1);
    }
};
} // namespace cp
