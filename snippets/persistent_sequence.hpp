#pragma once
#include <cassert>
#include <cstdint>
#include <memory>
#include <random>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
// 可持久化隐式 Treap。复制对象 O(1)，修改时只复制共享路径，prod 不下传。
// 使用与位置无关的逐元素作用，A::op 可不交换。每个输入元素为 A::leaf(x)。
// using A = cp::AffineSumAction<>;
// cp::PersistentSequence<A> t({A::leaf(1), A::leaf(2)});
// auto old = t;
// t.reverse(0, 2);
// assert(old.get(0).sum == 1 && t.get(0).sum == 2);
template <class A> class PersistentSequence {
    using S = typename A::S;
    using F = typename A::F;
    struct Node;
    using P = std::shared_ptr<Node>;
    struct Node {
        P l, r;
        S value, forward, backward;
        F tag = A::id();
        std::uint64_t priority;
        int n = 1;
        bool rev = false, pending = false;
        Node(S x, std::uint64_t key) : value(x), forward(x), backward(x), priority(key) {}
    };
    P root;
    static P leaf(S x) {
        static thread_local std::mt19937_64 rng(std::random_device{}());
        return std::make_shared<Node>(x, rng());
    }
    static int len(const P &p) { return p ? p->n : 0; }
    static S sum(const P &p, bool rev = false) {
        return p ? (rev ? p->backward : p->forward) : A::e();
    }
    static void pull(const P &p) {
        p->n = len(p->l) + 1 + len(p->r);
        p->forward = A::op(A::op(sum(p->l), p->value), sum(p->r));
        p->backward = A::op(A::op(sum(p->r, true), p->value), sum(p->l, true));
    }
    static void own(P &p) {
        if (p.use_count() > 1) p = std::make_shared<Node>(*p);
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
            pull(p);
            return {std::move(a), std::move(p)};
        }
        auto [a, b] = split(std::move(p->r), k - i - 1);
        p->r = std::move(a);
        pull(p);
        return {std::move(p), std::move(b)};
    }
    static P join(P a, P b) {
        if (!a) return b;
        if (!b) return a;
        if (a->priority > b->priority) {
            push(a);
            a->r = join(std::move(a->r), std::move(b));
            pull(a);
            return a;
        }
        push(b);
        b->l = join(std::move(a), std::move(b->l));
        pull(b);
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
    PersistentSequence() = default;
    explicit PersistentSequence(const std::vector<S> &a) {
        // 单调栈中的节点构成当前右链，出栈时左右子树已经确定。
        std::vector<P> st;
        for (const auto &v : a) {
            auto p = leaf(v);
            while (!st.empty() && st.back()->priority <= p->priority) {
                pull(st.back());
                p->l = std::move(st.back());
                st.pop_back();
            }
            if (!st.empty()) st.back()->r = p;
            st.push_back(std::move(p));
        }
        for (auto it = st.rbegin(); it != st.rend(); ++it)
            pull(*it);
        if (!st.empty()) root = st.front();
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
    void apply(int l, int r, F f) { change(l, r, false, f); }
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
} // namespace cp
