#pragma once
#include <cassert>
#include <cstddef>
#include <vector>

namespace cp {
// 稠密二维对偶线段树，M 必须是交换幺半群。共 4nm 个标记，单次 O(log(n+1) log(m+1))。
// 行列从 0 开始，矩形 [x1,x2) × [y1,y2)。初始值全为 M::e()。
template <class M> class DualSegTree2D {
    using S = typename M::S;
    int n, m;
    std::vector<S> tag;
    std::size_t index(int x, int y) const { return std::size_t(x) * (2 * m) + y; }
    static void cover(int l, int r, int size, auto visit) {
        for (l += size, r += size; l < r; l /= 2, r /= 2) {
            if (l & 1)
                visit(l++);
            if (r & 1)
                visit(--r);
        }
    }

  public:
    DualSegTree2D(int h, int w) : n(h), m(w), tag(std::size_t(4) * h * w, M::e()) {}
    void apply(int x1, int x2, int y1, int y2, const S &v) {
        assert(0 <= x1 && x1 <= x2 && x2 <= n && 0 <= y1 && y1 <= y2 && y2 <= m);
        cover(x1, x2, n, [&](int x) {
            cover(y1, y2, m, [&](int y) {
                auto i = index(x, y);
                tag[i] = M::op(tag[i], v);
            });
        });
    }
    S get(int x, int y) const {
        assert(0 <= x && x < n && 0 <= y && y < m);
        S v = M::e();
        for (int i = n + x; i; i /= 2)
            for (int j = m + y; j; j /= 2)
                v = M::op(v, tag[index(i, j)]);
        return v;
    }
};
} // namespace cp
