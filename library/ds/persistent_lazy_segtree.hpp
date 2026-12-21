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
