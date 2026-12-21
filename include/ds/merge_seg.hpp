#pragma once
#include <cassert>
#include <vector>

// kth 的 k 从 0 开始，重复值分别计数，越界返回值域上界 n。
namespace cp {

// 线段树合并与分裂 · 单改 O(log U) · CP DS
// 值域 [0,U)，根 0 为空。meld 消耗两个互不共享的输入根，合并后仅使用返回值。
// cp::MergeSeg s(8);
// int a = s.add(0, 2), b = s.add(0, 5);
// int c = s.meld(a, b);
// assert(s.kth(c, 1) == 5);
class MergeSeg {
    struct Node {
        int ch[2] = {}, cnt = 0;
    };
    std::vector<Node> t = {{}};
    int n;
    int insert(int p, int l, int r, int x) {
        if (!p) {
            p = t.size();
            t.emplace_back();
        }
        ++t[p].cnt;
        if (r - l > 1) {
            int m = l + (r - l) / 2, b = x >= m;
            t[p].ch[b] = insert(t[p].ch[b], b ? m : l, b ? r : m, x);
        }
        return p;
    }

    int take(int &p, int l, int r, int a, int b) {
        if (!p || r <= a || l >= b) return 0;
        if (a <= l && r <= b) {
            int q = p;
            p = 0;
            return q;
        }
        // 递归可能扩容，不能把节点池内部的引用传下去。
        int x = t[p].ch[0], y = t[p].ch[1], m = l + (r - l) / 2;
        int left = take(x, l, m, a, b), right = take(y, m, r, a, b);
        if (!left && !right) return 0;
        if (!x && !y) {
            int q = p;
            p = 0;
            return q;
        }
        t[p] = {{x, y}, t[x].cnt + t[y].cnt};
        t.push_back({{left, right}, t[left].cnt + t[right].cnt});
        return int(t.size()) - 1;
    }

  public:
    // 从 p 中移走值域 [l,r)，返回独立新根。O(log U) 时间及额外空间。
    int split(int &p, int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        return l == r ? 0 : take(p, 0, n, l, r);
    }
    int size(int p) const { return t[p].cnt; }
    explicit MergeSeg(int n) : n(n) { assert(n > 0); }
    int add(int p, int x) {
        assert(0 <= x && x < n);
        return insert(p, 0, n, x);
    }
    int meld(int a, int b) {
        if (!a || !b) return a + b;
        assert(a != b);
        for (int i : {0, 1})
            t[a].ch[i] = meld(t[a].ch[i], t[b].ch[i]);
        t[a].cnt += t[b].cnt;
        return a;
    }
    int kth(int p, int k) const {
        if (k < 0 || k >= t[p].cnt) return n;
        int l = 0, r = n;
        while (r - l > 1) {
            int m = l + (r - l) / 2, c = t[t[p].ch[0]].cnt;
            if (k < c) {
                r = m;
                p = t[p].ch[0];
            } else {
                l = m;
                p = t[p].ch[1];
                k -= c;
            }
        }
        return l;
    }
};

}
