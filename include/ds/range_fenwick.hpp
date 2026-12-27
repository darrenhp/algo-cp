#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <type_traits>
#include <vector>

namespace cp {
// 双树状数组。下标从 0 开始，区间 [l,r)。建树 O(n)，修改、查询和前缀二分 O(log n)。
// cp::RangeFenwick<long long> f(std::vector{1, 2, 3});
// f.add(0, 2, 4);  // 5, 6, 3
// assert(f.get(1) == 6 && f.sum(0, 3) == 14);
template <class T = long long> class RangeFenwick {
    // 整数差分和下标加权可能溢出有符号类型。内部按同宽无符号数运算，查询结果须能用 T 表示。
    using U = typename std::conditional_t<std::is_integral_v<T>, std::make_unsigned<T>,
                                          std::type_identity<T>>::type;
    struct Node {
        U d{}, w{}; // 同一个块内的差分和、下标乘差分的和
        void add(const Node &b) { d += b.d; w += b.w; }
        U eval(int r) const { return d * unsigned(r) - w; }
    };
    std::vector<Node> bit;

    // 只改一个差分点，两项沿同一条路径累加。
    void change(int i, U x) {
        Node v{x, U(x * unsigned(i))};
        for (; i < size(); i |= i + 1) bit[i].add(v);
    }
    Node collect(int r) const {
        assert(0 <= r && r <= size());
        Node res;
        for (; r; r &= r - 1) res.add(bit[r - 1]);
        return res;
    }

  public:
    // 构造 n 个零，或用原数组线性建树。先转成累加类型再做差分。
    explicit RangeFenwick(int n = 0) : bit(n) {}
    template <class V = T>
    explicit RangeFenwick(const std::vector<V> &a) : bit(a.size()) {
        U prev{};
        for (int i = 0; i < size(); ++i) {
            U cur = U(a[i]), x = cur - prev;
            bit[i].add({x, U(x * unsigned(i))});
            int p = i | (i + 1);
            if (p < size()) bit[p].add(bit[i]);
            prev = cur;
        }
    }
    int size() const { return int(bit.size()); }
    // 保持长度不变，将所有元素清零，O(n)。
    void reset() { std::fill(bit.begin(), bit.end(), Node{}); }
    // 将 [l,r) 中每个数加 x。区间乘法或赋值后求和请用懒线段树。
    void add(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        change(l, U(x));
        if (r < size()) change(r, U{} - U(x));
    }
    // 将 a[i] 加 x。
    void add(int i, T x) { add(i, i + 1, x); }
    // 差分的前缀和就是 a[i]。
    T get(int i) const {
        assert(0 <= i && i < size());
        return T(collect(i + 1).d);
    }
    // 单点赋值，将 a[i] 改为 x。
    void set(int i, T x) { add(i, T(U(x) - U(get(i)))); }
    // 查询 [0,r) 的和，每个差分点 j 贡献 (r-j) 次。
    T sum(int r) const { return T(collect(r).eval(r)); }
    // 查询 [l,r) 的和，空区间返回零。
    T sum(int l, int r) const {
        assert(l <= r);
        return T(collect(r).eval(r) - collect(l).eval(l));
    }
    // 求满足 pred(sum(r)) 的最大 r∈[0,n]。空前缀须为真，扩展时只能由真变假。
    template <class Pred> int max_right(Pred pred) const {
        assert(pred(T{}));
        int p = 0;
        Node acc;
        for (int step = std::bit_floor(unsigned(size())); step; step >>= 1) {
            int r = p + step;
            if (r > size()) continue;
            Node next = acc;
            next.add(bit[r - 1]);
            if (pred(T(next.eval(r)))) {
                p = r;
                acc = next;
            }
        }
        return p;
    }
    // 当前各项非负时，返回从 0 开始的第 k 个单位所在下标，越界返回 n。
    int kth(T k) const {
        if (k < T{}) return size();
        return max_right([&](T x) { return x <= k; });
    }
};
template <class T> RangeFenwick(const std::vector<T> &) -> RangeFenwick<T>;
}
