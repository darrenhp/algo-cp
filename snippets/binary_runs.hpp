#pragma once
#include "lazy_segtree.hpp"
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

// CUT begin
namespace cp {

// 二进制区间覆盖、翻转、最长同色段和计数，均为 O(log n)。
// cp::BinaryRuns t("00110");
// t.flip(0, 2);
// assert(t.longest(0, 5) == 4);
struct BinaryRunsAction {
    struct S {
        int len = 0, ones = 0, pre[2] = {}, suf[2] = {}, best[2] = {};
    };
    // 标记存储 0 和 1 各自被映射到的值
    struct F {
        int to[2] = {0, 1};
    };
    static S e() { return {}; }
    static F id() { return {}; }
    static F composition(F f, F g) { return {{f.to[g.to[0]], f.to[g.to[1]]}}; }
    static S leaf(char c) {
        int bit = c - '0';
        assert(bit == 0 || bit == 1);
        return mapping({{bit, bit}}, S{1});
    }
    static S op(const S &a, const S &b) {
        S c;
        c.len = a.len + b.len;
        c.ones = a.ones + b.ones;
        for (int i : {0, 1}) {
            c.pre[i] = a.pre[i] + (a.pre[i] == a.len ? b.pre[i] : 0);
            c.suf[i] = b.suf[i] + (b.suf[i] == b.len ? a.suf[i] : 0);
            c.best[i] = std::max({a.best[i], b.best[i], a.suf[i] + b.pre[i]});
        }
        return c;
    }
    static S mapping(F f, S v) {
        if (f.to[0] == f.to[1]) {
            int bit = f.to[0], len = v.len;
            v = {};
            v.len = len;
            v.ones = bit * len;
            v.pre[bit] = v.suf[bit] = v.best[bit] = len;
        } else if (f.to[0]) {
            v.ones = v.len - v.ones;
            std::swap(v.pre[0], v.pre[1]);
            std::swap(v.suf[0], v.suf[1]);
            std::swap(v.best[0], v.best[1]);
        }
        return v;
    }
};

class BinaryRuns {
    using A = BinaryRunsAction;
    LazySegTree<A> t;

  public:
    explicit BinaryRuns(const std::string &s) : t(make_lazy_segtree<A>(s)) {}
    void assign(int l, int r, int bit) {
        assert(bit == 0 || bit == 1);
        t.apply(l, r, {{bit, bit}});
    }
    void flip(int l, int r) { t.apply(l, r, {{1, 0}}); }
    int count(int l, int r) { return t.prod(l, r).ones; }
    int longest(int l, int r, int bit = 1) {
        assert(bit == 0 || bit == 1);
        return t.prod(l, r).best[bit];
    }
};
} // namespace cp
