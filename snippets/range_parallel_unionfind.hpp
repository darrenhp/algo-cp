#pragma once
#include <bit>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
// unite(a,b,len) 逐对合并 a+i 与 b+i，返回合并成功的点对数。
// cp::RangeParallelUnionFind d(6);
// assert(d.unite(0, 2, 4) == 4 && d.same(1, 5));
class RangeParallelUnionFind {
    std::vector<std::vector<int>> p;
    int root(int k, int x) {
        int &r = p[k][x];
        return r < 0 ? x : r = root(k, r);
    }
    template <class Fn> void link(int k, int a, int b, Fn &f) {
        int x = root(k, a), y = root(k, b);
        if (x == y) return;
        auto &d = p[k];
        if (d[x] > d[y]) std::swap(x, y);
        d[x] += d[y];
        d[y] = x;
        if (!k) {
            --components;
            f(x, y);
            return;
        }
        int half = 1 << (k - 1);
        link(k - 1, a, b, f);
        link(k - 1, a + half, b + half, f);
    }
    int components;

  public:
    explicit RangeParallelUnionFind(int n) : components(n) {
        assert(n >= 0);
        for (int k = 0; k < int(std::bit_width(unsigned(n))); ++k)
            p.emplace_back(n - (1 << k) + 1, -1);
    }
    int find(int x) {
        assert(0 <= x && !p.empty() && x < int(p[0].size()));
        return root(0, x);
    }
    int count(int x) { return -p[0][find(x)]; }
    bool same(int a, int b) { return find(a) == find(b); }
    int groups() const { return components; }
    // f(保留根,被并根) 只在底层有效合并后调用。
    template <class Fn> int unite(int a, int b, int len, Fn &&f) {
        int n = p.empty() ? 0 : int(p[0].size());
        assert(0 <= len && 0 <= a && 0 <= b && a <= n - len && b <= n - len);
        if (!len || a == b) return 0;
        int k = std::bit_width(unsigned(len)) - 1, off = len - (1 << k), before = components;
        link(k, a, b, f);
        if (off) link(k, a + off, b + off, f);
        return before - components;
    }
    int unite(int a, int b, int len) {
        return unite(a, b, len, [](int, int) {});
    }
};
} // namespace cp
