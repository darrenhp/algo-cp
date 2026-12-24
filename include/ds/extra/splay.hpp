#pragma once
#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>
#include "../monoid.hpp"

// 隐式 Splay 与序列操作 · 操作均摊 O(log n)
// 位置从 0 开始，区间 [l,r)。根编号 0 表示空树，操作消耗旧根。作用应与翻转相容。节点下标只增不回收。
namespace cp {
template <class Rule> class Splay {
    static constexpr bool lazy = requires { typename Rule::F; };
    using A = std::conditional_t<lazy, Rule, detail::PlainAction<Rule>>;
    using S = typename A::S;
    using F = typename A::F;
    struct Node {
        int c[2]{}, p = 0, n = 0;
        S v = A::e(), f = A::e(), b = A::e();
        F tag = A::id();
        bool rev = false, pending = false;
    };
    std::vector<Node> t{1};
    void pull(int x) {
        auto &u = t[x];
        auto &l = t[u.c[0]];
        auto &r = t[u.c[1]];
        u.n = l.n + r.n + 1;
        u.f = A::op(A::op(l.f, u.v), r.f);
        u.b = A::op(A::op(r.b, u.v), l.b);
    }
    void flip(int x) {
        if (x) {
            auto &u = t[x];
            std::swap(u.c[0], u.c[1]);
            std::swap(u.f, u.b);
            u.rev ^= 1;
        }
    }
    void act(int x, F f) {
        if (x) {
            auto &u = t[x];
            u.v = A::mapping(f, u.v);
            u.f = A::mapping(f, u.f);
            u.b = A::mapping(f, u.b);
            u.tag = A::composition(f, u.tag);
            u.pending = true;
        }
    }
    void push(int x) {
        auto &u = t[x];
        for (int y : u.c) {
            if (u.rev)
                flip(y);
            if (u.pending)
                act(y, u.tag);
        }
        u.rev = u.pending = false;
        u.tag = A::id();
    }
    void rotate(int x) {
        int y = t[x].p, z = t[y].p, k = t[y].c[1] == x, w = t[x].c[!k];
        if (z)
            t[z].c[t[z].c[1] == y] = x;
        t[x].p = z;
        t[x].c[!k] = y;
        t[y].p = x;
        t[y].c[k] = w;
        if (w)
            t[w].p = y;
        pull(y);
        pull(x);
    }
    void expose(int &root, int k) {
        assert(0 <= k && k < size(root));
        int x = root;
        while (true) {
            push(x);
            int l = size(t[x].c[0]);
            if (l == k)
                break;
            if (k < l)
                x = t[x].c[0];
            else {
                k -= l + 1;
                x = t[x].c[1];
            }
        }
        splay(x);
        root = x;
    }
    void splay(int x) {
        while (int y = t[x].p) {
            int z = t[y].p;
            if (z)
                rotate((t[y].c[0] == x) == (t[z].c[0] == y) ? y : x);
            rotate(x);
        }
    }
    void range(int &root, int l, int r, auto fn) {
        assert(0 <= l && l <= r && r <= size(root));
        auto [ab, c] = split(root, r);
        auto [a, b] = split(ab, l);
        fn(b);
        root = merge(merge(a, b), c);
    }

    // 整棵子树从一端起最多能接纳多少个元素。将最后访问的节点伸展到根。
    template<bool Left> int accept(int &root, auto pred) {
        S acc = A::e();
        assert(pred(acc));
        int x = root, count = 0;
        auto join = [&](S part) { return Left ? A::op(part, acc) : A::op(acc, part); };
        while (x) {
            push(x);
            int first = t[x].c[Left];
            auto next = join(t[first].f);
            if (!pred(next)) {
                x = first;
                continue;
            }
            count += size(first);
            acc = next;
            next = join(t[x].v);
            if (!pred(next)) break;
            ++count;
            acc = next;
            if (!t[x].c[!Left]) break;
            x = t[x].c[!Left];
        }
        if (x) splay(root = x);
        return count;
    }

  public:
    // 0 基区间 [l,r)。求满足谓词的最大 r 或最小 l。谓词对空积为真，向外扩展只能由真变假。
    int max_right(int &root, int l, auto pred) {
        auto [a, b] = split(root, l);
        int r = l + accept<false>(b, pred);
        root = merge(a, b);
        return r;
    }
    int min_left(int &root, int r, auto pred) {
        auto [a, b] = split(root, r);
        int l = r - accept<true>(a, pred);
        root = merge(a, b);
        return l;
    }
    int size(int root) const { return t[root].n; }
    // 由稳定节点号访问。返回 {旋转前的根,0 基排名}，访问后 x 为新根，旧根失效。
    std::pair<int,int> access_node(int x) {
        assert(0<x && x<int(t.size()));
        std::vector<int> path;
        for(int i=x;i;i=t[i].p) path.push_back(i);
        for(auto it=path.rbegin();it!=path.rend();++it) push(*it);
        splay(x);
        return {path.back(), size(t[x].c[0])};
    }
    // 取前 k 个元素作为左树，两个返回根互不共享节点。
    std::pair<int, int> split(int root, int k) {
        assert(0 <= k && k <= size(root));
        if (!k)
            return {0, root};
        if (k == size(root))
            return {root, 0};
        expose(root, k);
        int l = t[root].c[0];
        t[root].c[0] = t[l].p = 0;
        pull(root);
        return {l, root};
    }
    int merge(int a, int b) {
        if (!a || !b)
            return a + b;
        assert(a != b);
        expose(a, size(a) - 1);
        t[a].c[1] = b;
        t[b].p = a;
        pull(a);
        return a;
    }
    void insert(int &root, int i, S x) {
        auto [a, b] = split(root, i);
        int k = t.size();
        t.emplace_back();
        t[k].v = x;
        pull(k);
        root = merge(merge(a, k), b);
    }
    void erase(int &root, int i) {
        expose(root, i);
        int a = t[root].c[0], b = t[root].c[1];
        t[a].p = t[b].p = 0;
        root = merge(a, b);
    }
    S get(int &root, int i) {
        expose(root, i);
        return t[root].v;
    }
    void set(int &root, int i, S x) {
        expose(root, i);
        t[root].v = x;
        pull(root);
    }
    void reverse(int &root, int l, int r) {
        range(root, l, r, [&](int x) { flip(x); });
    }
    void apply(int &root, int l, int r, F f)
        requires lazy
    {
        range(root, l, r, [&](int x) { act(x, f); });
    }
    S prod(int &root, int l, int r, bool backward = false) {
        S s = A::e();
        range(root, l, r, [&](int x) { s = backward ? t[x].b : t[x].f; });
        return s;
    }
};
} // namespace cp
