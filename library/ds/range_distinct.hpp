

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
#include <map>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 静态区间不同值数 · O((n+q) log n) · CP DS
// 按输入次序返回 [l,r) 的答案，空区间为 0。键可为负，要求支持排序。
// auto v = cp::range_distinct<int>({4, 4, -2, 1}, {{0, 3}, {1, 4}, {0, 0}});
// assert((v == std::vector<int>{2, 3, 0}));
template <class T>
std::vector<int> range_distinct(const std::vector<T> &a,
                                const std::vector<std::pair<int, int>> &qs) {
    int n = a.size();
    std::vector<std::vector<int>> at(n + 1);
    for (int i = 0; i < int(qs.size()); i++) {
        auto [l, r] = qs[i];
        assert(0 <= l && l <= r && r <= n);
        at[r].push_back(i);
    }
    Fenwick<int> bit(n);
    std::vector<int> ans(qs.size());
    std::map<T, int> last;
    for (int r = 1; r <= n; r++) {
        int &old = last[a[r - 1]];
        if (old) bit.add(old - 1, -1);
        old = r;
        bit.add(r - 1, 1);
        for (int i : at[r])
            ans[i] = bit.sum(qs[i].first, r);
    }
    return ans;
}

} // namespace cp
