#pragma once
#include <cassert>
#include <random>
#include <vector>

// CUT begin
namespace cp {

// 有序多重集 Treap · 期望 O(log n) · CP DS
// rank(x) 返回严格小于 x 的数量，kth 从 0 起且不能越界。删除缺失键返回 false。节点池空间随累计建点数增长。
// cp::OrderedTreap<int> t;
// t.insert(4);
// t.insert(1);
// t.insert(1);
// assert(t.rank(4)==2 && t.kth(1)==1);
// t.erase(1);
// assert(t.kth(1)==4);
template <class T> class OrderedTreap {
    struct Node {
        T x;
        unsigned priority;
        int l = 0, r = 0, cnt = 1, sz = 1;
    };
    std::vector<Node> t;
    int root = -1;
    std::mt19937 rng{std::random_device{}()};
    int size_of(int p) const { return p < 0 ? 0 : t[p].sz; }
    int pull(int p) {
        auto &u = t[p];
        u.sz = u.cnt + size_of(u.l) + size_of(u.r);
        return p;
    }
    int join(int a, int b) {
        if (a < 0) return b;
        if (b < 0) return a;
        if (t[a].priority < t[b].priority) {
            t[b].l = join(a, t[b].l);
            return pull(b);
        }
        t[a].r = join(t[a].r, b);
        return pull(a);
    }
    int put(int p, const T &x) {
        if (p < 0) {
            t.push_back({x, unsigned(rng()), -1, -1});
            return int(t.size()) - 1;
        }
        if (x < t[p].x) {
            int q = put(t[p].l, x);
            t[p].l = q;
            if (t[q].priority > t[p].priority) {
                t[p].l = t[q].r;
                t[q].r = pull(p);
                return pull(q);
            }
        } else if (t[p].x < x) {
            int q = put(t[p].r, x);
            t[p].r = q;
            if (t[q].priority > t[p].priority) {
                t[p].r = t[q].l;
                t[q].l = pull(p);
                return pull(q);
            }
        } else
            ++t[p].cnt;
        return pull(p);
    }
    int remove(int p, const T &x) {
        if (p < 0) return -1;
        if (x < t[p].x)
            t[p].l = remove(t[p].l, x);
        else if (t[p].x < x)
            t[p].r = remove(t[p].r, x);
        else if (!--t[p].cnt)
            return join(t[p].l, t[p].r);
        return pull(p);
    }

  public:
    int size() const { return size_of(root); }
    void insert(T x) { root = put(root, x); }
    bool erase(T x) {
        int before = size();
        root = remove(root, x);
        return before != size();
    }
    int rank(T x) const {
        int ans = 0, p = root;
        while (p >= 0) {
            if (t[p].x < x) {
                ans += size_of(t[p].l) + t[p].cnt;
                p = t[p].r;
            } else
                p = t[p].l;
        }
        return ans;
    }
    T kth(int k) const {
        assert(0 <= k && k < size());
        int p = root;
        while (true) {
            int l = size_of(t[p].l);
            if (k < l)
                p = t[p].l;
            else if (k < l + t[p].cnt)
                return t[p].x;
            else
                k -= l + t[p].cnt, p = t[p].r;
        }
    }
};

} // namespace cp
