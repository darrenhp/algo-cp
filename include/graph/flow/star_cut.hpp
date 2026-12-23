#pragma once
#include "../detail/heavy_light.hpp"
#include "../../ds/actions.hpp"
#include "../../ds/lazy_segtree.hpp"
#include <functional>
#include <numeric>
#include <queue>
#include <tuple>
// 极端点集与动态星形增广全局最小割 · 建树 O(n(n+m) log(n+m))，修改 O(log² n)
// n≥1，顶点 0 基，所有权非负，和在 long long 内。星边初始为 0，set 是赋值。树上原顶点为叶子，根编号 2n−2。cut 保存未加星边时的原图割值。
namespace cp {
class StarCut {
    using W = long long;
    using A = AddMinCountAction<W>;
    std::vector<W> star;
    LazySegTree<A> seg;

  public:
    HLD tree;
    std::vector<W> cut;
    StarCut(int n, const std::vector<std::tuple<int, int, W>> &edges)
        : star(n), tree(2 * n - 1), cut(2 * n - 1) {
        assert(n > 0);
        int root = 2 * n - 2;
        std::vector<int> id(n);
        std::iota(id.begin(), id.end(), 0);
        std::vector<bool> active(root + 1, true);
        for (int z = n; z <= root; z++) {
            std::vector<std::vector<std::pair<int, W>>> adj(z);
            std::vector<W> d(z);
            for (auto [a, b, w] : edges) {
                assert(w >= 0);
                int u = id[a], v = id[b];
                if (u == v)
                    continue;
                adj[u].emplace_back(v, w);
                adj[v].emplace_back(u, w);
                d[u] += w;
                d[v] += w;
            }
            std::priority_queue<std::pair<W, int>, std::vector<std::pair<W, int>>, std::greater<>> q;
            for (int i = 0; i < z; i++)
                if (active[i])
                    q.emplace(cut[i] = d[i], i);
            int x = -1, y = -1;
            while (!q.empty()) {
                auto [w, u] = q.top();
                q.pop();
                if (d[u] != w)
                    continue;
                d[u] = -1;
                x = y;
                y = u;
                for (auto [v, c] : adj[u])
                    if (d[v] >= 0)
                        q.emplace(d[v] -= c, v);
            }
            tree.add(z, x);
            tree.add(z, y);
            active[x] = active[y] = false;
            for (int &i : id)
                if (i == x || i == y)
                    i = z;
        }
        tree.work(root);
        std::vector<A::S> a(root + 1);
        for (int i = 0; i <= root; ++i)
            a[tree.in[i]] = A::leaf(cut[i]);
        seg = LazySegTree<A>(a);
    }
    W value() const { return seg.all_prod().min; }
    W set(int v, W x) {
        assert(x >= 0 && v >= 0 && v < int(star.size()));
        tree.path(v, int(cut.size()) - 1, [&](int l, int r, bool) { seg.apply(l, r, x - star[v]); });
        star[v] = x;
        return value();
    }
};
} // namespace cp
