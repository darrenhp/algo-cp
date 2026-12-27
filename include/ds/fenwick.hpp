#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {

// 树状数组与区间最值 · O(log n) · CP DS
// op 须结合且可交换，e 为单位元。apply 是合并，prefix(r) 查 [0,r)。max_right 要求谓词先真后假。
// cp::MonoidBIT<M> 使用可交换幺半群的 S、op、e。
// 前缀和用 Fenwick<T>，任意区间最值用 FenwickMin<T>、FenwickMax<T> 或 FenwickMinMax<T>。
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
}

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
    // 全部恢复为单位元，O(n)。
    void reset() { std::fill(bit.begin(), bit.end(), e()); }
    // 下标从 0 开始，将 a[i] 更新为 op(a[i],v)。
    void apply(int i, T v) {
        assert(0 <= i && i < n);
        detail::fenwick_up(i, n, [&](int j) { bit[j + 1] = op(bit[j + 1], v); });
    }
    // 查询 [0,r) 的聚合值，空前缀返回单位元。
    T prefix(int r) const {
        assert(0 <= r && r <= n);
        T ans = e();
        detail::fenwick_down(r, [&](int j) { ans = op(ans, bit[j + 1]); });
        return ans;
    }
    // 求满足 f(prefix(r)) 的最大 r∈[0,n]。f(e()) 须为真，向右扩展时只能由真变假。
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
// 两个合法的有符号整数之差可能越界。用同宽无符号数做中间运算，最终答案须能用 T 表示。
template <class T> T fenwick_add(T a, const T &b) {
    if constexpr (std::signed_integral<T>) {
        using U = std::make_unsigned_t<T>;
        return T(U(a) + U(b));
    }
    a += b;
    return a;
}
template <class T> T fenwick_sub(T a, const T &b) {
    if constexpr (std::signed_integral<T>) {
        using U = std::make_unsigned_t<T>;
        return T(U(a) - U(b));
    }
    return a - b;
}
template <class T> T fenwick_zero() {
    return T{};
}
}

template <class T>
struct Fenwick : FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>> {
    using Base = FenwickMonoid<T, detail::fenwick_add<T>, detail::fenwick_zero<T>>;
    using Base::Base;
    using Base::bit;
    using Base::n;
    // 下标从 0 开始，将 a[i] 增加 x。
    void add(int i, T x) { this->apply(i, x); }
    // 查询 a[i]。从最后一个块中减去 i 左侧的子块。
    T get(int i) const {
        assert(0 <= i && i < n);
        T x = bit[i + 1];
        for (int r = i; r > (i & (i + 1)); r &= r - 1) x = detail::fenwick_sub(x, bit[r]);
        return x;
    }
    // 将 a[i] 赋为 x，允许增大或减小。
    void set(int i, T x) { add(i, detail::fenwick_sub(x, get(i))); }
    // 查询 [0,r) 的和。
    T sum(int r) const { return this->prefix(r); }
    // 查询 [l,r) 的和。
    T sum(int l, int r) const {
        assert(l <= r);
        return detail::fenwick_sub(sum(r), sum(l));
    }
    // 各项非负时，返回从 0 开始的第 k 个单位所在下标，越界返回 n。
    int kth(T k) const {
        if (k < T{}) return n;
        return this->max_right([&](const T &x) { return x <= k; });
    }
};

template <class T> Fenwick(const std::vector<T> &) -> Fenwick<T>;

// 双向树状数组。单点任意赋值和区间最值均 O(log n)，建树 O(n)。
// cp::FenwickMinMax<int> f(std::vector{4, 9, 2, 6});
// f.update(1, 1);
// auto [mn, mx] = f.query(1, 3);  // 闭区间 [1,3]，等价于 f.prod(1,4)，得到 {1,6}
// 只需单调修改和前缀最值时，也可以用 MonoidBIT<MaxMonoid<T>> 或 MonoidBIT<MinMonoid<T>>。
namespace detail {
template <class T, bool Min, bool Max> class FenwickExtrema {
    static constexpr T inf = std::numeric_limits<T>::max();
    static constexpr T neg_inf = std::numeric_limits<T>::lowest();
    static constexpr T initial = Min && Max ? T{} : (Min ? inf : neg_inf);
    using S = std::conditional_t<Min && Max, std::pair<T, T>, T>;
    std::vector<T> a;
    std::vector<S> bit;

    static S unit() {
        if constexpr (Min && Max) return {inf, neg_inf};
        else return initial;
    }
    static S leaf(T x) {
        if constexpr (Min && Max) return {x, x};
        else return x;
    }
    static S merge(S x, S y) {
        if constexpr (Min && Max) return {std::min(x.first, y.first), std::max(x.second, y.second)};
        else if constexpr (Min) return std::min(x, y);
        else return std::max(x, y);
    }
    // 长度为 1 的块直接读原数组。其余对齐块 [l,l+len) 唯一对应到中点 l+len/2。
    S block(int l, int len) const { return len == 1 ? leaf(a[l]) : bit[l + len / 2]; }
    // bit[m] 存 [m-h,m+h) 的最值，其中 h = lowbit(m)。每次只合并两个子块。
    void pull(int m, int h) { bit[m] = merge(block(m - h, h), block(m, h)); }

  public:
    // 单独求最小或最大值时默认用类型极值填充，同时求两者时默认全零。
    explicit FenwickExtrema(int n = 0, T value = initial) { init(n, value); }
    explicit FenwickExtrema(const std::vector<T> &v) : a(v), bit(v.size()) {
        for (int h = 1; h <= size() / 2; h <<= 1)
            for (int m = h; m <= size() - h; m += 2 * h) pull(m, h);
    }
    int size() const { return int(a.size()); }
    // 重新构造 n 个相同的值，O(n)。
    void init(int n, T value = initial) {
        a.assign(n, value);
        bit.assign(n, leaf(value));
    }
    // 恢复默认初值，长度不变。
    void reset() { init(size()); }
    // 下标从 0 开始，读取 a[i]，O(1)。
    T get(int i) const {
        assert(0 <= i && i < size());
        return a[i];
    }
    // 将 a[i] 赋为 x，允许增大或减小。每层只需要重算一个完整块。
    void set(int i, T x) {
        assert(0 <= i && i < size());
        a[i] = x;
        for (int h = 1; h <= size() / 2; h <<= 1) {
            int m = (i & -h) | h;
            if (m > size() - h) break;
            pull(m, h);
        }
    }
    // 与 set 相同，赋值给从 0 开始的第 i 项。
    void update(int i, T x) { set(i, x); }
    // 将 a[i] 取小或取大，允许只朝一个方向更新。
    void chmin(int i, T x) { if (x < get(i)) set(i, x); }
    void chmax(int i, T x) { if (x > get(i)) set(i, x); }
    // 查询 [l,r)。先从右端按 lowbit 跳，剩余部分从左端跳，两侧合计 O(log n)。
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        S res = unit();
        while (l < r && (r & (r - 1)) >= l) {
            int len = r & -r;
            r -= len;
            res = merge(res, block(r, len));
        }
        while (l < r) {
            int len = l & -l;
            res = merge(res, block(l, len));
            l += len;
        }
        return res;
    }
    // 查询闭区间 [from,to]，包含两端。
    S query(int from, int to) const {
        assert(0 <= from && from <= to && to < size());
        return prod(from, to + 1);
    }
    // 查询前缀 [0,r)，空前缀返回单位元。
    S prefix(int r) const { return prod(0, r); }
    // 求满足 pred(prefix(r)) 的最大 r∈[0,n]。空前缀须为真，向右扩展时只能由真变假。
    template <class Pred> int max_right(Pred pred) const {
        S acc = unit();
        assert(pred(acc));
        int p = 0;
        for (int step = std::bit_floor(unsigned(size())); step; step >>= 1) {
            if (p + step > size()) continue;
            S next = merge(acc, block(p, step));
            if (pred(next)) {
                p += step;
                acc = next;
            }
        }
        return p;
    }
};
}

// 同一份实现。FenwickMinMax 的查询结果按 {最小值, 最大值} 排列。
template <class T> using FenwickMin = detail::FenwickExtrema<T, true, false>;
template <class T> using FenwickMax = detail::FenwickExtrema<T, false, true>;
template <class T> using FenwickMinMax = detail::FenwickExtrema<T, true, true>;
template <class T> using MinFenwick = FenwickMin<T>;
template <class T> using MaxFenwick = FenwickMax<T>;
template <class T> using MinMaxFenwick = FenwickMinMax<T>;
}
