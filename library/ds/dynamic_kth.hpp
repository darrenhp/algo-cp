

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

#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 带修区间第 k 小 · 离线整体二分，O((n+q) log σ log n) 时间、O(n+q) 空间。
// cp::DynamicKth<int> d({4, 1, 4, 2});
// d.query(0, 4, 1);
// d.set(1, 7);
// d.query(0, 4, 1);
// assert((d.solve() == std::vector<int>{2, 4}));
template <class T> class DynamicKth {
    struct Event {
        int pos, delta, id, l, r, k;
    };
    std::vector<T> keys;
    std::vector<int> current;
    std::vector<Event> events;
    int queries = 0;
    void change(int i, T x) {
        current[i] = keys.size();
        keys.push_back(x);
        events.push_back({i, 1, current[i], 0, 0, 0});
    }

  public:
    explicit DynamicKth(const std::vector<T> &a) : current(a.size()) {
        for (int i = 0; i < int(a.size()); i++)
            change(i, a[i]);
    }
    void set(int i, T x) {
        assert(0 <= i && i < int(current.size()));
        events.push_back({i, -1, current[i], 0, 0, 0});
        change(i, x);
    }
    // k 从 0 开始，返回询问编号
    int query(int l, int r, int k) {
        assert(0 <= l && l <= r && r <= int(current.size()) && 0 <= k && k < r - l);
        events.push_back({0, 0, queries, l, r, k});
        return queries++;
    }
    std::vector<T> solve() const {
        if (!queries) return {};
        Compress<T> vals(keys);
        auto a = events, tmp = a;
        for (auto &e : a) {
            if (e.delta) e.id = vals.lower(keys[e.id]);
        }
        std::vector<T> ans(queries, vals[0]);
        Fenwick<int> bit(current.size());
        auto divide = [&](auto &&self, int l, int r, int lo, int hi) -> void {
            if (l == r) return;
            if (hi - lo == 1) {
                for (int i = l; i < r; i++) {
                    if (!a[i].delta) ans[a[i].id] = vals[lo];
                }
                return;
            }
            int mid = lo + (hi - lo) / 2, p = l, q = r;
            for (int i = l; i < r; i++) {
                auto e = a[i];
                bool left;
                if (e.delta) {
                    left = e.id < mid;
                    if (left) bit.add(e.pos, e.delta);
                } else {
                    int c = bit.sum(e.l, e.r);
                    left = e.k < c;
                    if (!left) e.k -= c;
                }
                if (left)
                    tmp[p++] = e;
                else
                    tmp[--q] = e;
            }
            for (int i = l; i < p; i++) {
                if (tmp[i].delta) bit.add(tmp[i].pos, -tmp[i].delta);
            }
            // 两支都要保持事件的原始时间顺序
            std::reverse(tmp.begin() + p, tmp.begin() + r);
            std::copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
            self(self, l, p, lo, mid);
            self(self, p, r, mid, hi);
        };
        divide(divide, 0, a.size(), 0, vals.size());
        return ans;
    }
};

} // namespace cp
