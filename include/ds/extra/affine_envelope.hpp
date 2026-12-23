#pragma once
#include <algorithm>
#include <cassert>
#include <vector>
// 可区间加的李超树 · 整线 O(log n)，区间修改 O(log² n)
// 坐标递增且互异，操作按 0 基下标 [l,r)。初始正无穷。默认加常数并支持区间最小值，AffineEnvelope<true> 支持加一次函数和单点查询。最大值可取负转换。有限中间值须在 ±2¹¹⁰ 内。
namespace cp {
template <bool Linear = false> class AffineEnvelope {
    using W = __int128;
    using T = long long;

  public:
    static constexpr W inf = W(1) << 110;

  private:
    struct Line {
        W a = 0, b = 0;
        W operator()(T x) const { return a * x + b; }
        void add(Line f) {
            a += f.a;
            b += f.b;
        }
    };
    struct Node {
        Line f{0, inf}, tag{};
        W low = inf;
    };
    std::vector<T> x;
    int n;
    std::vector<Node> d;
    void pull(int k, int l, int r) {
        if constexpr (!Linear) {
            auto &z = d[k];
            z.low = std::min(z.f(x[l]), z.f(x[r - 1]));
            if (r - l > 1)
                z.low = std::min({z.low, d[2 * k].low, d[2 * k + 1].low});
        }
    }
    void apply(int k, Line g) {
        auto &z = d[k];
        if (z.f.b != inf)
            z.f.add(g);
        z.tag.add(g);
        if constexpr (!Linear)
            if (z.low != inf)
                z.low += g.b;
    }
    void push(int k) {
        auto &t = d[k].tag;
        if (t.a || t.b) {
            apply(2 * k, t);
            apply(2 * k + 1, t);
            t = {};
        }
    }
    void insert(int k, int l, int r, Line f) {
        auto &g = d[k].f;
        int m = (l + r) / 2;
        if (f(x[m]) < g(x[m]))
            std::swap(f, g);
        if (r - l > 1) {
            push(k);
            if (f(x[l]) < g(x[l]))
                insert(2 * k, l, m, f);
            else if (f(x[r - 1]) < g(x[r - 1]))
                insert(2 * k + 1, m, r, f);
        }
        pull(k, l, r);
    }
    void update(int k, int l, int r, int a, int b, Line f, bool plus) {
        if (r <= a || b <= l)
            return;
        if (a <= l && r <= b) {
            if (plus)
                apply(k, f);
            else
                insert(k, l, r, f);
            return;
        }
        int m = (l + r) / 2;
        push(k);
        auto &g = d[k].f;
        if (plus && g.b != inf) {
            insert(k * 2, l, m, g);
            insert(k * 2 + 1, m, r, g);
            g = {0, inf};
        }
        update(2 * k, l, m, a, b, f, plus);
        update(2 * k + 1, m, r, a, b, f, plus);
        pull(k, l, r);
    }
    W query(int k, int l, int r, int a, int b) {
        if (b <= l || r <= a)
            return inf;
        if constexpr (!Linear)
            if (a <= l && r <= b)
                return d[k].low;
        auto f = d[k].f;
        W v = std::min(f(x[std::max(l, a)]), f(x[std::min(r, b) - 1]));
        if (r - l == 1)
            return v;
        push(k);
        int m = (l + r) / 2;
        return std::min({v, query(2 * k, l, m, a, b), query(2 * k + 1, m, r, a, b)});
    }

  public:
    explicit AffineEnvelope(std::vector<T> xs) : x(std::move(xs)), n(x.size()), d(4 * n) {
        assert(n > 0 && std::ranges::is_sorted(x) && std::ranges::adjacent_find(x) == x.end());
    }
    void chmin(int l, int r, T a, T b) {
        if (l < r)
            update(1, 0, n, l, r, {a, b}, false);
    }
    void add(int l, int r, T b) {
        if (l < r)
            update(1, 0, n, l, r, {0, b}, true);
    }
    void add(int l, int r, T a, T b)
        requires Linear
    {
        if (l < r)
            update(1, 0, n, l, r, {a, b}, true);
    }
    W get(int i) { return query(1, 0, n, i, i + 1); }
    W minimum(int l, int r)
        requires(!Linear)
    {
        return l < r ? query(1, 0, n, l, r) : inf;
    }
};
} // namespace cp
