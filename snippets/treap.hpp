#pragma once
#include <cassert>
#include <random>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 隐式 FHQ Treap · 期望 O(log n) · CP DS
// 位置从 0 开始，区间 [l,r)。删除后节点留在池内，空间随累计插入数增长。
// cp::SequenceTreap t;
// t.insert(0, 2);
// t.insert(1, 5);
// t.reverse(0, 2);
// assert(t.sum(0, 1) == 5);
// t.erase(0);
// assert(t.sum(0, 1) == 2);
class SequenceTreap {
    struct Node {
        long long val, sum;
        unsigned priority;
        int l = 0, r = 0, size = 1;
        bool rev = false;
    };
    std::vector<Node> t = {{0, 0, 0, 0, 0, 0}};
    int root = 0;
    std::mt19937 rng{std::random_device{}()};
    void flip(int p) {
        if (p) {
            std::swap(t[p].l, t[p].r);
            t[p].rev ^= 1;
        }
    }
    void push(int p) {
        auto &u = t[p];
        if (u.rev) {
            flip(u.l);
            flip(u.r);
            u.rev = false;
        }
    }
    int pull(int p) {
        auto &u = t[p];
        u.size = 1 + t[u.l].size + t[u.r].size;
        u.sum = u.val + t[u.l].sum + t[u.r].sum;
        return p;
    }
    // 左侧恰好 k 项
    std::pair<int, int> split(int p, int k) {
        if (!p) return {0, 0};
        push(p);
        auto &u = t[p];
        int s = t[u.l].size;
        if (k <= s) {
            auto [a, b] = split(u.l, k);
            u.l = b;
            return {a, pull(p)};
        }
        auto [a, b] = split(u.r, k - s - 1);
        u.r = a;
        return {pull(p), b};
    }
    int join(int a, int b) {
        if (!a || !b) return a + b;
        if (t[a].priority > t[b].priority) {
            push(a);
            t[a].r = join(t[a].r, b);
            return pull(a);
        }
        push(b);
        t[b].l = join(a, t[b].l);
        return pull(b);
    }
    template <class F> void edit(int l, int r, F fn) {
        assert(0 <= l && l <= r && r <= size());
        auto [ab, c] = split(root, r);
        auto [a, b] = split(ab, l);
        fn(b);
        root = join(join(a, b), c);
    }

  public:
    int size() const { return t[root].size; }
    void insert(int i, long long x) {
        edit(i, i, [&](int &p) {
            p = t.size();
            t.push_back({x, x, unsigned(rng())});
        });
    }
    void erase(int i) {
        edit(i, i + 1, [](int &p) { p = 0; });
    }
    void reverse(int l, int r) {
        edit(l, r, [&](int p) { flip(p); });
    }
    long long sum(int l, int r) {
        long long ans;
        edit(l, r, [&](int p) { ans = t[p].sum; });
        return ans;
    }
};

} // namespace cp
