namespace cp {
// M::op(left,right) 按区间从左到右合并；M::e() 表示空段。
// using M = cp::AffineMonoid<>;
// assert(M::op({2, 1}, {3, 4})(5) == 37);
template <class T> struct SumMonoid {
    using S = T;
    static S op(S a, S b) { return a + b; }
    static S e() { return S{}; }
};
template <class T> struct XorMonoid {
    using S = T;
    static S e() { return T{}; }
    static S op(S a, S b) { return a ^ b; }
};
template <class T> struct MinMaxMonoid {
    using S = std::pair<T, T>;
    static S leaf(T x) { return {x, x}; }
    static S e() { return {std::numeric_limits<T>::max(), std::numeric_limits<T>::lowest()}; }
    static S op(S a, S b) { return {std::min(a.first, b.first), std::max(a.second, b.second)}; }
};
template <class T> struct MaxMonoid {
    using S = T;
    static S op(S a, S b) { return a < b ? b : a; }
    static S e() { return std::numeric_limits<S>::lowest(); }
};
template <class T> struct MinMonoid {
    using S = T;
    static S op(S a, S b) { return a < b ? a : b; }
    static S e() { return std::numeric_limits<S>::max(); }
};
// 非负整数，空段为 0。
template <class T> struct GcdMonoid {
    using S = T;
    static S e() { return 0; }
    static S op(S a, S b) { return std::gcd(a, b); }
};
// 非空最大子段和。空段只用作合并单位元。
template <class T = long long> struct MaxSubarrayMonoid {
    struct S {
        T sum, pref, suff, best;
        bool empty;
    };
    static S e() { return {0, 0, 0, 0, true}; }
    static S leaf(T x) { return {x, x, x, x, false}; }
    static S op(S a, S b) {
        if (a.empty) return b;
        if (b.empty) return a;
        return {a.sum + b.sum, std::max(a.pref, a.sum + b.pref), std::max(b.suff, b.sum + a.suff),
                std::max({a.best, b.best, a.suff + b.pref}), false};
    }
};
template <int Mod = 998244353> struct AffineMonoid {
    static_assert(Mod > 1);
    // 系数及输入均为 [0,Mod) 内的整数。
    struct S {
        int a = 1, b = 0;
        int operator()(int x) const { return (1LL * a * x + b) % Mod; }
        bool operator==(const S &) const = default;
    };
    static S e() { return {}; }
    static S op(S f, S g) { return {int(1LL * g.a * f.a % Mod), g(f.b)}; }
};
template <class M> struct ReverseMonoid {
    using S = typename M::S;
    static S e() { return M::e(); }
    static S op(S a, S b) { return M::op(b, a); }
};
template <class L, class R> struct ProductMonoid {
    using S = std::pair<typename L::S, typename R::S>;
    static S e() { return {L::e(), R::e()}; }
    static S op(S a, S b) { return {L::op(a.first, b.first), R::op(a.second, b.second)}; }
};
// Unmatched parentheses after canceling every adjacent () pair.
struct BracketMonoid {
    struct S {
        int open, close;
        bool balanced() const { return open == 0 && close == 0; }
    };
    static S e() { return {}; }
    static S leaf(char c) {
        assert(c == '(' || c == ')');
        return {c == '(', c == ')'};
    }
    static S op(S l, S r) {
        int pairs = std::min(l.open, r.close);
        return {l.open + r.open - pairs, l.close + r.close - pairs};
    }
};

// 只需要聚合的容器共用空标记。
namespace detail {
template <class M> struct PlainAction {
    using S = typename M::S;
    struct F {
        bool operator==(const F &) const = default;
    };
    static S e() { return M::e(); }
    static S op(S a, S b) { return M::op(a, b); }
    static S initial(long long, long long) { return M::e(); }
    static F id() { return {}; }
    static F composition(F, F) { return {}; }
    static S mapping(F, S x) { return x; }
};
} // namespace detail

} // namespace cp

namespace cp {
// 与 LazySegTree<A> 共用作用规则。稀疏构造额外要求 A::initial(l,r)。
// 版本从 0 开始，查询不改写共享节点。所有区间都使用 [l,r)。
template <class T = long long> class PersistentLazySegTree;

template <class A>
    requires requires {
        typename A::S;
        typename A::F;
    }
class PersistentLazySegTree<A> {
    using I = long long;
    using S = typename A::S;
    using F = typename A::F;
    struct Node {
        int left, right;
        S value;
        [[no_unique_address]] F tag;
    };
    // after 在当前节点的标记之后执行。两条复制路径的祖先标记彼此独立。
    struct View {
        int p;
        F after;
    };
    I lo, hi;
    std::deque<Node> pool{{0, 0, A::e(), A::id()}};
    std::vector<int> roots{0};
    int save(Node u) {
        pool.push_back(u);
        return node_count();
    }
    int version(int p) {
        roots.push_back(p);
        return versions() - 1;
    }
    S value(int p, I l, I r) const {
        if constexpr (requires { A::initial(l, r); }) {
            if (!p) return A::initial(l, r);
        }
        return pool[p].value;
    }
    int join(int a, int b, I l, I m, I r) {
        if (!a && !b) return 0;
        return save({a, b, A::op(value(a, l, m), value(b, m, r)), A::id()});
    }
    int build(const std::vector<S> &v, I l, I r) {
        if (r - l == 1) return save({0, 0, v[l], A::id()});
        I m = std::midpoint(l, r);
        return join(build(v, l, m), build(v, m, r), l, m, r);
    }
    View child(View v, bool right) const {
        const auto &u = pool[v.p];
        return {right ? u.right : u.left, A::composition(v.after, u.tag)};
    }
    int materialize(View v, I l, I r) {
        if constexpr (requires { v.after == A::id(); }) {
            if (v.after == A::id()) return v.p;
        }
        auto u = pool[v.p];
        u.value = A::mapping(v.after, value(v.p, l, r));
        u.tag = A::composition(v.after, u.tag);
        return save(u);
    }
    // 区间内取 src，区间外取 dst。写单点时 src 是新叶，不再向下走。
    template <bool Point = false> int splice(View dst, View src, I l, I r, I x, I y) {
        if (y <= l || r <= x) return materialize(dst, l, r);
        if (x <= l && r <= y) {
            if constexpr (Point) return src.p;
            return materialize(src, l, r);
        }
        I m = std::midpoint(l, r);
        int a = splice<Point>(child(dst, false), Point ? src : child(src, false), l, m, x, y);
        int b = splice<Point>(child(dst, true), Point ? src : child(src, true), m, r, x, y);
        return join(a, b, l, m, r);
    }
    S read(View v, I l, I r, I x, I y) const {
        if (y <= l || r <= x) return A::e();
        if (x <= l && r <= y) return A::mapping(v.after, value(v.p, l, r));
        I m = std::midpoint(l, r);
        return A::op(read(child(v, false), l, m, x, y), read(child(v, true), m, r, x, y));
    }
    int edit(int dst, View src, I l, I r) {
        check(l, r);
        int p = roots.at(dst);
        return version(l == r ? p : splice({p, A::id()}, src, lo, hi, l, r));
    }
    void check(I l, I r) const { assert(lo <= l && l <= r && r <= hi); }

  public:
    explicit PersistentLazySegTree(const std::vector<S> &v) : lo(0), hi(v.size()) {
        if (hi) roots[0] = build(v, 0, hi);
    }
    PersistentLazySegTree(I l, I r)
        requires requires { A::initial(l, r); }
        : lo(l), hi(r) {
        assert(l <= r);
    }
    int versions() const { return int(roots.size()); }
    int node_count() const { return int(pool.size()) - 1; }
    int fork(int v) { return version(roots.at(v)); }
    int apply(int v, I l, I r, F f) {
        if constexpr (requires { f == A::id(); }) {
            if (f == A::id()) {
                check(l, r);
                return fork(v);
            }
        }
        return edit(v, {roots.at(v), f}, l, r);
    }
    int copy_range(int dst, int src, I l, I r) {
        if (roots.at(dst) == roots.at(src)) {
            check(l, r);
            return fork(dst);
        }
        return edit(dst, {roots.at(src), A::id()}, l, r);
    }
    int set(int v, I i, S x) {
        assert(lo <= i && i < hi);
        int p = roots.at(v);
        int q = save({0, 0, x, A::id()});
        return version(splice<true>({p, A::id()}, {q, A::id()}, lo, hi, i, i + 1));
    }
    S prod(int v, I l, I r) const {
        check(l, r);
        int p = roots.at(v);
        return l == r ? A::e() : read({p, A::id()}, lo, hi, l, r);
    }
    S get(int v, I i) const {
        assert(lo <= i && i < hi);
        return prod(v, i, i + 1);
    }
};

// 版本 0 为全零数组。保留原有区间加与求和接口。
// cp::PersistentLazySegTree<> t(5);
// int a = t.add(0, 0, 5, 5), b = t.add(a, 1, 4, -2);
// assert(t.sum(a, 0, 5) == 25 && t.sum(b, 0, 5) == 19);
template <class T> class PersistentLazySegTree {
    struct Add {
        struct S {
            T sum;
            int len;
        };
        using F = T;
        static S e() { return {}; }
        static S initial(long long l, long long r) { return {T{}, int(r - l)}; }
        static S op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
        static F id() { return {}; }
        static F composition(F f, F g) { return f + g; }
        static S mapping(F f, S s) { return {s.sum + f * s.len, s.len}; }
    };
    PersistentLazySegTree<Add> t;

  public:
    explicit PersistentLazySegTree(int n) : t(0, n) {}
    int add(int v, int l, int r, T d) { return t.apply(v, l, r, d); }
    T sum(int v, int l, int r) const { return t.prod(v, l, r).sum; }
    int copy_range(int dst, int src, int l, int r) { return t.copy_range(dst, src, l, r); }
    int node_count() const { return t.node_count(); }
};

// 无区间标记的稀疏版本。空子树表示单位元，空标记不占独立存储。
template <class M> using PersistentDynamicSegTree = PersistentLazySegTree<detail::PlainAction<M>>;
} // namespace cp

namespace cp {
// composition(newer,older) 先旧后新。用足够宽的 T 避免中间值溢出。
// using A = cp::AffineSumAction<long long>;
// assert(A::mapping(A::composition(A::add(2), A::assign(4)), A::leaf(1)).sum == 6);
template <class T = long long> struct AffineSumAction {
    struct S {
        T sum;
        long long len;
    };
    struct F {
        T a, b;
        bool operator==(const F &) const = default;
    };
    // 初始全零，每段长度须能用 long long 表示。
    static S initial(long long l, long long r) { return {T{}, r - l}; }
    static S leaf(T x) { return {x, 1}; }
    static S e() { return {}; }
    static S op(S l, S r) { return {l.sum + r.sum, l.len + r.len}; }
    static F id() { return {1, 0}; }
    static F add(T x) { return {1, x}; }
    static F multiply(T x) { return {x, 0}; }
    static F assign(T x) { return {0, x}; }
    static S mapping(F f, S s) { return {T(f.a * s.sum + f.b * s.len), s.len}; }
    static F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
};
// 规范化到 [0,Mod)，传给 apply 的标记系数使用相同范围。
template <int Mod = 998244353> struct ModAffineSumAction {
    static_assert(Mod > 1);
    struct S {
        int sum, len;
    };
    struct F {
        int a, b;
        bool operator==(const F &) const = default;
    };
    static S leaf(int x) { return {x, 1}; }
    static S initial(long long l, long long r) {
        return {0, int((static_cast<unsigned long long>(r) - l) % Mod)};
    }
    static S e() { return {}; }
    static S op(S l, S r) {
        return {int((0LL + l.sum + r.sum) % Mod), int((0LL + l.len + r.len) % Mod)};
    }
    static F id() { return {1, 0}; }
    static F add(int x) { return {1, x}; }
    static F multiply(int x) { return {x, 0}; }
    static F assign(int x) { return {0, x}; }
    static S mapping(F f, S s) {
        return {int((1LL * f.a * s.sum + 1LL * f.b * s.len) % Mod), s.len};
    }
    static F composition(F f, F g) {
        return {int(1LL * f.a * g.a % Mod), int((1LL * f.a * g.b + f.b) % Mod)};
    }
};
// 区间加、最小值和达到最小值的位置个数。空段以 count==0 标记。
template <class T = long long> struct AddMinCountAction {
    struct S {
        T min;
        long long count;
    };
    using F = T;
    static S e() { return {}; }
    static S initial(long long l, long long r) { return {T{}, r - l}; }
    static S leaf(T x) { return {x, 1}; }
    static S op(S x, S y) {
        if (!x.count) return y;
        if (!y.count) return x;
        if (x.min == y.min) return {x.min, x.count + y.count};
        return x.min < y.min ? x : y;
    }
    static F id() { return T{}; }
    static F composition(F f, F g) { return f + g; }
    static S mapping(F f, S x) {
        if (x.count) x.min += f;
        return x;
    }
};
// a[i] <- mul*a[i]+slope*i+bias，i 是原数组的绝对下标。
template <class T = long long> struct IndexedAffineAction {
    struct S {
        T sum, index_sum, len;
    };
    struct F {
        T mul, slope, bias;
        bool operator==(const F &) const = default;
    };
    static S e() { return {}; }
    static S leaf(long long i, T x) { return {x, T(i), T(1)}; }
    static S initial(long long l, long long r) {
        T len = T(r) - T(l);
        return {T{}, (T(l) + T(r) - 1) * len / 2, len};
    }
    static S op(S x, S y) { return {x.sum + y.sum, x.index_sum + y.index_sum, x.len + y.len}; }
    static F id() { return {1, 0, 0}; }
    static F progression(long long l, T first, T step) { return {1, step, first - step * T(l)}; }
    static F composition(F f, F g) {
        return {f.mul * g.mul, f.mul * g.slope + f.slope, f.mul * g.bias + f.bias};
    }
    static S mapping(F f, S x) {
        x.sum = f.mul * x.sum + f.slope * x.index_sum + f.bias * x.len;
        return x;
    }
};
// 将任意幺半群变成区间覆盖规则。mapping 用二进制幂，O(log len)。
template <class M> struct AssignAction {
    using V = typename M::S;
    struct S {
        V value;
        int len;
    };
    using F = std::optional<V>;
    static S leaf(V x) { return {x, 1}; }
    static S e() { return {M::e(), 0}; }
    static S op(S a, S b) { return {M::op(a.value, b.value), a.len + b.len}; }
    static F id() { return std::nullopt; }
    static F composition(F f, F g) { return f ? f : g; }
    static S mapping(F f, S s) {
        if (!f) return s;
        auto x = *f;
        s.value = M::e();
        for (int k = s.len; k; k >>= 1) {
            if (k & 1) s.value = M::op(s.value, x);
            if (k > 1) x = M::op(x, x);
        }
        return s;
    }
};
// 复用提供 leaf(x)、op、e 且 S 为 (min,max) 的规则。乘以负数时交换端点。
template <class M> struct AffineMinMaxAction {
    using S = typename M::S;
    using T = typename S::first_type;
    struct F {
        T a, b;
    };
    static S leaf(T x) { return M::leaf(x); }
    static S e() { return M::e(); }
    static S initial(long long l, long long r) { return l == r ? e() : leaf(T{}); }
    static S op(S x, S y) { return M::op(x, y); }
    static F id() { return {1, 0}; }
    static F add(T x) { return {1, x}; }
    static F multiply(T x) { return {x, 0}; }
    static F assign(T x) { return {0, x}; }
    static F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
    static S mapping(F f, S s) {
        if (s.first > s.second) return s;
        if (f.a < 0) std::swap(s.first, s.second);
        return {f.a * s.first + f.b, f.a * s.second + f.b};
    }
};
struct FlipInversions {
    struct S {
        long long zeros, ones, inv;
    };
    using F = bool;
    static S initial(long long l, long long r) { return {r - l, 0, 0}; }
    static S leaf(bool x) { return {!x, x, 0}; }
    static S e() { return {}; }
    static S op(S a, S b) {
        return {a.zeros + b.zeros, a.ones + b.ones, a.inv + b.inv + a.ones * b.zeros};
    }
    static F id() { return false; }
    static S mapping(F flip, S s) {
        return flip ? S{s.ones, s.zeros, s.zeros * s.ones - s.inv} : s;
    }
    static F composition(F f, F g) { return f != g; }
};
// 区间按位与、或，维护最值和总和。仅用于 Beats，不能交给普通 LazySegTree。
struct BitwiseBeatsAction {
    using U = std::uint32_t;
    struct S {
        U all, any, lo, hi;
        std::uint64_t sum;
        int len;
        bool fail;
    };
    // keep 中的 1 表示保留原位，其余位由 ones 给出。
    struct F {
        U keep, ones;
    };
    static S e() { return {~U(0), 0, ~U(0), 0, 0, 0, false}; }
    static S leaf(U x) { return {x, x, x, x, x, 1, false}; }
    static S op(S x, S y) {
        return {
            x.all & y.all, x.any | y.any, std::min(x.lo, y.lo), std::max(x.hi, y.hi), x.sum + y.sum,
            x.len + y.len, false};
    }
    static F id() { return {~U(0), 0}; }
    static F bit_and(U mask) { return {mask, 0}; }
    static F bit_or(U mask) { return {~mask, mask}; }
    static F composition(F f, F g) { return {g.keep & f.keep, (g.ones & f.keep) | f.ones}; }
    static S mapping(F f, S x) {
        if (!x.len) return x;
        if ((x.any ^ x.all) & ~f.keep) {
            x.fail = true;
            return x;
        }
        auto apply = [f](U v) {
            return (v & f.keep) | f.ones;
        };
        // 被改动的位在区间内一致，所有值发生相同的平移。
        x.sum -= std::uint64_t(x.all & ~f.keep) * x.len;
        x.sum += std::uint64_t(f.ones) * x.len;
        x.all = apply(x.all);
        x.any = apply(x.any);
        x.lo = apply(x.lo);
        x.hi = apply(x.hi);
        return x;
    }
};

// Reuse affine tags for the first three moments. T must hold intermediate products.
template <class T = long long> struct AffineMomentsAction : AffineSumAction<T> {
    using F = typename AffineSumAction<T>::F;
    struct S { T sum, square, cube; long long len; };
    static S e() { return {}; }
    static S leaf(T x) { return {x, x*x, x*x*x, 1}; }
    static S initial(long long l, long long r) { return {0, 0, 0, r-l}; }
    static S op(S x, S y) {
        return {x.sum+y.sum, x.square+y.square, x.cube+y.cube, x.len+y.len};
    }
    static S mapping(F f, S x) {
        auto [a, b] = f;
        return {a*x.sum + b*x.len,
                a*a*x.square + 2*a*b*x.sum + b*b*x.len,
                a*a*a*x.cube + 3*a*a*b*x.square + 3*a*b*b*x.sum + b*b*b*x.len,
                x.len};
    }
};
} // namespace cp

namespace cp {

// 可持久化仿射变换与同下标区间复制，O(log n) 时间与新增空间。版本 0 为初始数组。
// cp::PersistentAffine<> t({1, 2, 3});
// int a = t.apply(0, 0, 3, 2, 1);
// int b = t.copy(a, 0, 1, 3);
// assert(t.sum(b, 0, 3) == 8 && t.sum(a, 0, 3) == 15);
template <int MOD = 998244353> class PersistentAffine {
    using A = ModAffineSumAction<MOD>;
    using S = typename A::S;
    PersistentLazySegTree<A> t;
    static int norm(long long x) { return int((x % MOD + MOD) % MOD); }
    static std::vector<S> leaves(const std::vector<int> &v) {
        std::vector<S> result;
        result.reserve(v.size());
        for (int x : v)
            result.push_back(A::leaf(norm(x)));
        return result;
    }

  public:
    explicit PersistentAffine(const std::vector<int> &v) : t(leaves(v)) {}
    int apply(int v, int l, int r, long long a, long long b) {
        return t.apply(v, l, r, {norm(a), norm(b)});
    }
    int copy(int dst, int src, int l, int r) { return t.copy_range(dst, src, l, r); }
    int sum(int v, int l, int r) const { return t.prod(v, l, r).sum; }
};
} // namespace cp
