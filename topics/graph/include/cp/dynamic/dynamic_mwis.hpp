#ifndef CPG_DYNAMIC_MWIS
#define CPG_DYNAMIC_MWIS
#include "../detail/heavy_light.hpp"
#include <initializer_list>
namespace cp {
// Point updates on a static tree. Sum of absolute weights must stay below 2^59.
struct DynamicMWIS : HLD {
    using W = long long;
    static constexpr W neg = -(1LL << 61);
    struct Mat {
        W a = 0, b = neg, c = neg, d = 0;
        static W plus(W x, W y) { return x == neg || y == neg ? neg : x + y; }
        Mat operator*(Mat r) const {
            return {std::max(plus(a, r.a), plus(b, r.c)), std::max(plus(a, r.b), plus(b, r.d)),
                    std::max(plus(c, r.a), plus(d, r.c)), std::max(plus(c, r.b), plus(d, r.d))};
        }
    };
    int h = 1, root = 0;
    std::vector<int> end;
    std::vector<W> weight;
    std::vector<Mat> seg;
    explicit DynamicMWIS(int n) : HLD(n), end(n), weight(n) {
        while (h < n) h *= 2;
        seg.resize(2 * h);
    }
    void reset(int vertices) { *this = DynamicMWIS(vertices); }
    void work(std::initializer_list<W> a, int r = 0) { work(std::vector<W>(a), r); }
    void work(const std::vector<W> &a, int r = 0) {
        assert((int)a.size() == n);
        weight = a;
        work(r);
    }
    void work(int r = 0) {
        HLD::work(r);
        root = r;
        std::vector<W> off(n), on(n);
        for (int i = n - 1; i >= 0; i--) {
            int u = rev[i];
            Mat m{0, 0, weight[u], neg};
            for (int v : g[u]) if (par[v] == u && v != heavy[u]) {
                m.a += std::max(on[v], off[v]);
                m.c += off[v];
            }
            m.b = m.a;
            seg[h + i] = m;
            int v = heavy[u];
            end[u] = v < 0 ? i + 1 : end[v];
            off[u] = m.a + (v < 0 ? 0 : std::max(on[v], off[v]));
            on[u] = m.c + (v < 0 ? 0 : off[v]);
        }
        for (int i = h - 1; i; i--) seg[i] = seg[i * 2] * seg[i * 2 + 1];
    }
    // Each matrix maps heavy-child states to the parent's two DP states.
    Mat chain(int u) const {
        Mat a, b;
        for (int l = h + in[u], r = h + end[u]; l < r; l /= 2, r /= 2) {
            if (l & 1) a = a * seg[l++];
            if (r & 1) b = seg[--r] * b;
        }
        return a * b;
    }
    W answer() const {
        auto m = chain(root);
        return std::max(m.a, m.c);
    }
    W set(int u, W x) {
        W da = 0, dc = x - weight[u];
        weight[u] = x;
        while (u >= 0) {
            int top = head[u], i = h + in[u];
            Mat old = chain(top);
            seg[i].a += da;
            seg[i].b += da;
            seg[i].c += dc;
            for (i /= 2; i; i /= 2) seg[i] = seg[2 * i] * seg[2 * i + 1];
            Mat cur = chain(top);
            da = std::max(cur.a, cur.c) - std::max(old.a, old.c);
            dc = cur.a - old.a;
            u = par[top];
        }
        return answer();
    }
};
} // namespace cp
#endif
