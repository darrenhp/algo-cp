

#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 坐标离散化 · O(log n) 查询 · CP DS
// id 对未登记的键返回 −1。lower 和 upper 可返回 size()，反查时不能传入尾后下标。
// cp::Compress<int> c({9, -2, 9, 5});
// assert(c.id(5) == 1 && c.lower(6) == 2 && c[2] == 9);
template <class T> struct Compress {
    std::vector<T> vals;
    explicit Compress(std::vector<T> a) : vals(std::move(a)) {
        std::sort(vals.begin(), vals.end());
        vals.erase(std::unique(vals.begin(), vals.end()), vals.end());
    }
    int size() const { return vals.size(); }
    int lower(const T &x) const {
        return std::lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    int upper(const T &x) const {
        return std::upper_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    int id(const T &x) const {
        int i = lower(x);
        return i < size() && vals[i] == x ? i : -1;
    }
    const T &operator[](int i) const {
        assert(0 <= i && i < size());
        return vals[i];
    }
};

} // namespace cp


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

#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {
// 离线矩形加、矩形和，参数 (xl,xr,yl,yr) 左闭右开。所有查询看到全部修改。
// cp::RectangleAddSum<> t;
// t.add(0, 2, 0, 3, 4);
// t.add_query(1, 3, 1, 4);
// assert(t.solve()[0] == 8);
template <class T = long long> class RectangleAddSum {
    using I = long long;
    struct Event {
        I x, y;
        T w;
        int id;
    };
    std::vector<Event> events;
    std::vector<I> ys;
    int q = 0;
    void corners(I l, I r, I d, I u, T w, int id) {
        rectangle_corners(l, r, d, u, w, [&](I x, I y, T v) { events.push_back({x, y, v, id}); });
    }

  public:
    void add(I l, I r, I d, I u, T w) {
        corners(l, r, d, u, w, -1);
        ys.push_back(d);
        ys.push_back(u);
    }
    int add_query(I l, I r, I d, I u) {
        corners(l, r, d, u, T(1), q);
        return q++;
    }
    std::vector<T> solve() {
        Compress<I> coords(ys);
        std::ranges::sort(events, {}, &Event::x);
        using M = RectangleMoment<T>;
        Fenwick<M> bit(coords.size());
        std::vector<T> ans(q);
        for (auto [x, y, w, id] : events) {
            int i = coords.lower(y);
            if (id < 0) bit.add(i, M::point(x, y, w));
            // 同 x 的贡献为零，无需为同坐标事件规定先后次序。
            else
                ans[id] += w * bit.sum(i).eval(x, y);
        }
        return ans;
    }
};
} // namespace cp
