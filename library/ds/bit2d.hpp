

#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 通用前缀树状数组 · O(log n) · CP DS
// op 须结合且可交换，e 为单位元。apply 是合并，prefix(r) 查 [0,r)。max_right 要求谓词先真后假。
// cp::MonoidBIT<M> 使用可交换幺半群的 S、op、e。
// cp::FenwickMonoid<int, [](int a, int b) { return (a > b ? a : b); },
//                   []() {
//                       return 0;
//                   }>
//     t(5);
// t.apply(1, 4);
// t.apply(1, 2);
// assert(t.prefix(3) == 4 && t.max_right([](int x) { return x < 4; }) == 1);
namespace detail {
// 统一用 0-based 块编号，r 是前缀长度。
template <class Visit> void fenwick_up(int i, int n, Visit visit) {
    for (; i < n; i |= i + 1)
        visit(i);
}
template <class Visit> void fenwick_down(int r, Visit visit) {
    for (; r; r &= r - 1)
        visit(r - 1);
}
} // namespace detail

template <class T, auto op, auto e> class FenwickMonoid {
  protected:
    int n;
    std::vector<T> bit;

  public:
    explicit FenwickMonoid(int n) : n(n), bit(n + 1, e()) {}
    explicit FenwickMonoid(const std::vector<T> &a) : FenwickMonoid(int(a.size())) {
        for (int i = 1; i <= n; ++i) {
            bit[i] = op(bit[i], a[i - 1]);
            int p = i + (i & -i);
            if (p <= n) bit[p] = op(bit[p], bit[i]);
        }
    }
    int size() const { return n; }
    void reset() { std::fill(bit.begin(), bit.end(), e()); }
    void apply(int i, T v) {
        assert(0 <= i && i < n);
        detail::fenwick_up(i, n, [&](int j) { bit[j + 1] = op(bit[j + 1], v); });
    }
    T prefix(int r) const {
        assert(0 <= r && r <= n);
        T ans = e();
        detail::fenwick_down(r, [&](int j) { ans = op(ans, bit[j + 1]); });
        return ans;
    }
    template <class Pred> int max_right(Pred f) const {
        int p = 0;
        T x = e();
        assert(f(x));
        for (int d = std::bit_floor(unsigned(n)); d; d >>= 1) {
            if (p + d <= n) {
                T y = op(x, bit[p + d]);
                if (f(y)) {
                    x = y;
                    p += d;
                }
            }
        }
        return p;
    }
};

template <class M> using MonoidBIT = FenwickMonoid<typename M::S, M::op, M::e>;

// 树状数组与前缀二分 · O(log n) · CP DS
// 下标和 k 从 0 开始，sum(l,r) 查 [l,r)。kth 要求频数非负，越界返回 n。
// cp::Fenwick<long long> f(4);
// f.add(0, 2);
// f.add(3, 1);
// assert(f.sum(0) == 0 && f.sum(0, 1) == 2);
// assert(f.kth(0) == 0 && f.kth(2) == 3 && f.kth(3) == 4);
namespace detail {
template <class T> T fenwick_add(T a, const T &b) {
    a += b;
    return a;
}
template <class T> T fenwick_zero() {
    return T{};
}
} // namespace detail

template <class T>
struct Fenwick : FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>> {
    using Base = FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>>;
    using Base::Base;
    using Base::bit;
    using Base::n;
    void add(int i, T x) { this->apply(i, x); }
    T sum(int r) const { return this->prefix(r); }
    T sum(int l, int r) const {
        assert(l <= r);
        return sum(r) - sum(l);
    }
    int kth(T k) const {
        if (k < T{}) return n;
        return this->max_right([&](const T &x) { return x <= k; });
    }
};

template <class T> Fenwick(const std::vector<T> &) -> Fenwick<T>;

} // namespace cp


#include <cassert>

// CUT begin
namespace cp {
// 对 [l,r) × [d,u) 做二维差分，回调依次收到 (x,y,带符号权值)。
template <class C, class T, class Emit> void rectangle_corners(C l, C r, C d, C u, T w, Emit emit) {
    assert(l <= r && d <= u);
    if (l == r || d == u) return;
    emit(l, d, w);
    emit(l, u, -w);
    emit(r, d, -w);
    emit(r, u, w);
}

// 只聚合 x0<x 且 y0<y 的差分点。所有中间乘积须在 T 范围内。
// auto m = cp::RectangleMoment<>::point(1, 2, 3);
// assert(m.eval(4, 6) == 36);
template <class T = long long> struct RectangleMoment {
    T w{}, wx{}, wy{}, wxy{};
    template <class C> static RectangleMoment point(C x, C y, T v) {
        return {v, T(v * x), T(v * y), T(v * x * y)};
    }
    RectangleMoment &operator+=(const RectangleMoment &b) {
        w += b.w;
        wx += b.wx;
        wy += b.wy;
        wxy += b.wxy;
        return *this;
    }
    RectangleMoment &operator-=(const RectangleMoment &b) {
        w -= b.w;
        wx -= b.wx;
        wy -= b.wy;
        wxy -= b.wxy;
        return *this;
    }
    template <class C> T eval(C x, C y) const { return (w * x - wx) * y - wy * x + wxy; }
};
} // namespace cp

#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 二维树状数组 · O(log n log m) · darrenhp-ex/fenwick_trees/fenwick_2d_range_sum.hpp
// 参数按 r1,c1,r2,c2 排列，行列均从 0 开始，范围 [r1,r2) × [c1,c2)。
// cp::Fenwick2DRangeSum<long long> t(3, 4);
// t.add_rect(0, 1, 2, 4, 2);
// assert(t.sum(0, 0, 3, 4) == 12);
// 10. 二维区间加 + 子矩阵求和 (0-based: [0, R - 1] x [0, C - 1])
// 注意：模板类型 T 建议使用 long long 防溢出
template <typename T> class Fenwick2DRangeSum {
    using M = RectangleMoment<T>;
    int R = 0, C = 0;
    std::vector<std::vector<M>> tree;
    T prefix(int r, int c) const {
        M total;
        auto collect_row = [&](int i) {
            detail::fenwick_down(c, [&](int j) { total += tree[i][j]; });
        };
        detail::fenwick_down(r, collect_row);
        return total.eval(r, c);
    }

  public:
    Fenwick2DRangeSum() = default;
    Fenwick2DRangeSum(int rows, int cols) { init(rows, cols); }
    explicit Fenwick2DRangeSum(const std::vector<std::vector<T>> &grid) { init(grid); }

    void init(int rows, int cols) {
        assert(rows >= 0 && cols >= 0);
        R = rows;
        C = cols;
        tree.assign(R, std::vector<M>(C));
    }
    // 先沿列再沿行传播二维差分，建树 O(R*C)。
    void init(const std::vector<std::vector<T>> &grid) {
        init(grid.size(), grid.empty() ? 0 : grid[0].size());
        for (int i = 0; i < R; ++i) {
            assert(int(grid[i].size()) == C);
            T prev{};
            for (int j = 0; j < C; ++j) {
                T cur = grid[i][j] - (i ? grid[i - 1][j] : T{});
                tree[i][j] += M::point(i, j, cur - prev);
                prev = cur;
                int p = j | (j + 1);
                if (p < C) tree[i][p] += tree[i][j];
            }
        }
        for (int i = 0; i < R; ++i) {
            int p = i | (i + 1);
            if (p >= R) continue;
            for (int j = 0; j < C; ++j)
                tree[p][j] += tree[i][j];
        }
    }
    void add_rect(int r1, int c1, int r2, int c2, T delta) {
        assert(0 <= r1 && r2 <= R && 0 <= c1 && c2 <= C);
        rectangle_corners(r1, r2, c1, c2, delta, [&](int r, int c, T w) {
            if (r == R || c == C) return;
            M point = M::point(r, c, w);
            detail::fenwick_up(r, R, [&](int i) {
                detail::fenwick_up(c, C, [&](int j) { tree[i][j] += point; });
            });
        });
    }
    T sum(int r1, int c1, int r2, int c2) const {
        assert(0 <= r1 && r1 <= r2 && r2 <= R && 0 <= c1 && c1 <= c2 && c2 <= C);
        return prefix(r2, c2) - prefix(r1, c2) - prefix(r2, c1) + prefix(r1, c1);
    }
};
} // namespace cp
