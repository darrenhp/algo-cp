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
// 按位置分裂。Rule 可以是幺半群，也可以是与翻转可交换的逐元素作用。
// prod_reverse 逆序聚合，move_range 的目标位置按剪下后的序列计。
// cp::SequenceTreap t({1, 2, 3});
// t.move_range(0, 1, 2);
// assert(t.get(2) == 1 && t.sum(0, 2) == 5);
template <class Rule, bool Shared = false> class ImplicitTreap {
    static constexpr bool lazy = requires { typename Rule::F; };
    using A = std::conditional_t<lazy, Rule, detail::PlainAction<Rule>>;
    using S = typename A::S;
    using F = typename A::F;
    struct Node;
    using P = std::conditional_t<Shared, std::shared_ptr<Node>, std::unique_ptr<Node>>;
    struct Node {
        P l, r;
        S value, forward, backward;
        [[no_unique_address]] F tag = A::id();
        std::uint32_t priority;
        int n = 1;
        bool rev = false, pending = false;
        Node(S x, std::uint32_t key) : value(x), forward(x), backward(x), priority(key) {}
    };
    P root;
    std::minstd_rand rng;
    P leaf(S x) {
        if constexpr (Shared)
            return std::make_shared<Node>(x, rng());
        else
            return std::make_unique<Node>(x, rng());
    }
    static P clone(const P &p) {
        if constexpr (Shared)
            return p;
        else {
            if (!p) return {};
            auto q = std::make_unique<Node>(p->value, p->priority);
            q->l = clone(p->l);
            q->r = clone(p->r);
            q->forward = p->forward;
            q->backward = p->backward;
            q->tag = p->tag;
            q->rev = p->rev;
            q->pending = p->pending;
            q->n = p->n;
            return q;
        }
    }
    static int len(const P &p) { return p ? p->n : 0; }
    static S sum(const P &p, bool rev = false) {
        return p ? (rev ? p->backward : p->forward) : A::e();
    }
    static void pull(Node *p) {
        p->n = len(p->l) + 1 + len(p->r);
        p->forward = A::op(A::op(sum(p->l), p->value), sum(p->r));
        p->backward = A::op(A::op(sum(p->r, true), p->value), sum(p->l, true));
    }
    static void own(P &p) {
        if constexpr (Shared) {
            if (p.use_count() > 1) p = std::make_shared<Node>(*p);
        }
    }
    static void mark(P &p, bool rev, bool apply, const F &f) {
        if (!p) return;
        own(p);
        if (rev) {
            std::swap(p->l, p->r);
            std::swap(p->forward, p->backward);
            p->rev = !p->rev;
        }
        if (apply) {
            p->value = A::mapping(f, p->value);
            p->forward = A::mapping(f, p->forward);
            p->backward = A::mapping(f, p->backward);
            p->tag = A::composition(f, p->tag);
            p->pending = true;
        }
    }
    static void push(P &p) {
        own(p);
        if (!p->rev && !p->pending) return;
        mark(p->l, p->rev, p->pending, p->tag);
        mark(p->r, p->rev, p->pending, p->tag);
        p->rev = p->pending = false;
        p->tag = A::id();
    }
    static std::pair<P, P> split(P p, int k) {
        if (!k) return {nullptr, std::move(p)};
        if (k == len(p)) return {std::move(p), nullptr};
        push(p);
        int i = len(p->l);
        if (k <= i) {
            auto [a, b] = split(std::move(p->l), k);
            p->l = std::move(b);
            pull(p.get());
            return {std::move(a), std::move(p)};
        }
        auto [a, b] = split(std::move(p->r), k - i - 1);
        p->r = std::move(a);
        pull(p.get());
        return {std::move(p), std::move(b)};
    }
    static P join(P a, P b) {
        if (!a) return b;
        if (!b) return a;
        if (a->priority > b->priority) {
            push(a);
            a->r = join(std::move(a->r), std::move(b));
            pull(a.get());
            return a;
        }
        push(b);
        b->l = join(std::move(a), std::move(b->l));
        pull(b.get());
        return b;
    }
    static S fold(const P &p, int l, int r, bool rev, F carry) {
        if (l == r) return A::e();
        if (!l && r == len(p)) return A::mapping(carry, sum(p, rev));
        const P &a = rev ? p->r : p->l, &b = rev ? p->l : p->r;
        int i = len(a);
        F f = A::composition(carry, p->tag);
        bool flip = rev != p->rev;
        if (r <= i) return fold(a, l, r, flip, f);
        if (l > i) return fold(b, l - i - 1, r - i - 1, flip, f);
        S mid = A::mapping(carry, p->value);
        return A::op(A::op(fold(a, l, i, flip, f), mid), fold(b, 0, r - i - 1, flip, f));
    }
    void change(int l, int r, bool rev, F f) {
        assert(0 <= l && l <= r && r <= size());
        if (l == r) return;
        auto [a, b] = split(std::move(root), l);
        auto [c, d] = split(std::move(b), r - l);
        mark(c, rev, !rev, f);
        root = join(join(std::move(a), std::move(c)), std::move(d));
    }

  public:
    ImplicitTreap() : rng(std::random_device{}()) {}
    explicit ImplicitTreap(const std::vector<S> &a, unsigned seed = std::random_device{}())
        : rng(seed) {
        // 栈中只有右链的非拥有指针，根和父子链接始终持有节点。
        std::vector<Node *> st;
        for (const auto &x : a) {
            P p = leaf(x);
            while (!st.empty() && st.back()->priority <= p->priority) {
                pull(st.back());
                st.pop_back();
            }
            P &slot = st.empty() ? root : st.back()->r;
            p->l = std::move(slot);
            slot = std::move(p);
            st.push_back(slot.get());
        }
        for (Node *p : std::views::reverse(st))
            pull(p);
    }
    ImplicitTreap(const ImplicitTreap &other) : root(clone(other.root)), rng(other.rng) {}
    ImplicitTreap(ImplicitTreap &&) = default;
    ImplicitTreap &operator=(ImplicitTreap other) {
        root = std::move(other.root);
        rng = other.rng;
        return *this;
    }
    int size() const { return len(root); }
    void insert(int i, S x) {
        assert(0 <= i && i <= size());
        auto [a, b] = split(std::move(root), i);
        root = join(join(std::move(a), leaf(x)), std::move(b));
    }
    void set(int i, S x) {
        assert(0 <= i && i < size());
        auto [a, b] = split(std::move(root), i);
        auto [c, d] = split(std::move(b), 1);
        own(c);
        c->forward = c->backward = c->value = x;
        c->tag = A::id();
        c->rev = c->pending = false;
        root = join(join(std::move(a), std::move(c)), std::move(d));
    }
    S erase(int i) {
        assert(0 <= i && i < size());
        auto [a, b] = split(std::move(root), i);
        auto [c, d] = split(std::move(b), 1);
        root = join(std::move(a), std::move(d));
        return c->value;
    }
    void apply(int l, int r, F f)
        requires(lazy)
    {
        change(l, r, false, f);
    }
    // 将 [l,r) 移动到剩余序列的第 k 个空隙，0 为最前端。
    void move_range(int l, int r, int k) {
        assert(0 <= l && l <= r && r <= size() && 0 <= k && k <= size() - (r - l));
        if (l == r || l == k) return;
        auto [a, b] = split(std::move(root), l);
        auto [mid, c] = split(std::move(b), r - l);
        auto [u, v] = split(join(std::move(a), std::move(c)), k);
        root = join(join(std::move(u), std::move(mid)), std::move(v));
    }
    S prod_reverse(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        return fold(root, size() - r, size() - l, true, A::id());
    }
    void reverse(int l, int r) { change(l, r, true, A::id()); }
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        return fold(root, l, r, false, A::id());
    }
    S get(int i) const {
        assert(0 <= i && i < size());
        return prod(i, i + 1);
    }
    S all_prod() const { return sum(root); }
};
class SequenceTreap : public ImplicitTreap<SumMonoid<long long>> {
    using Base = ImplicitTreap<SumMonoid<long long>>;

  public:
    using Base::Base;
    long long sum(int l, int r) const { return prod(l, r); }
};

// 可持久化隐式 Treap。复制对象 O(1)，修改时只复制共享路径，prod 不下传。
// 使用与位置无关的逐元素作用，A::op 可不交换。每个输入元素为 A::leaf(x)。
// using A = cp::AffineSumAction<>;
// cp::PersistentSequence<A> t({A::leaf(1), A::leaf(2)});
// auto old = t;
// t.reverse(0, 2);
// assert(old.get(0).sum == 1 && t.get(0).sum == 2);
template <class A> using PersistentSequence = ImplicitTreap<A, true>;
} // namespace cp
