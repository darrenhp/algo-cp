#pragma once
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

// CUT begin
namespace cp {

// 二进制区间覆盖、翻转、最长同色段和计数，均为 O(log n)。
// cp::BinaryRuns t("00110");
// t.flip(0,2);
// assert(t.longest(0,5)==4);
class BinaryRuns {
    struct Info {
        int len = 0, ones = 0, pre[2] = {}, suf[2] = {}, best[2] = {};
    };
    // 标记存储 0 和 1 各自被映射到的值
    struct Tag {
        int to[2] = {0, 1};
    };
    int n;
    std::vector<Info> t;
    std::vector<Tag> lazy;
    static Info join(const Info &a, const Info &b) {
        Info c;
        c.len = a.len + b.len;
        c.ones = a.ones + b.ones;
        for (int i : {0, 1}) {
            c.pre[i] = a.pre[i] + (a.pre[i] == a.len ? b.pre[i] : 0);
            c.suf[i] = b.suf[i] + (b.suf[i] == b.len ? a.suf[i] : 0);
            c.best[i] = std::max({a.best[i], b.best[i], a.suf[i] + b.pre[i]});
        }
        return c;
    }
    void apply(int p, Tag f) {
        auto &v = t[p];
        auto &g = lazy[p];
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
        for (int &i : g.to) i = f.to[i];
    }
    void push(int p) {
        if (lazy[p].to[0] == 0 && lazy[p].to[1] == 1) return;
        apply(2 * p, lazy[p]);
        apply(2 * p + 1, lazy[p]);
        lazy[p] = {};
    }
    void build(int p, int l, int r, const std::string &s) {
        if (r - l == 1) {
            int x = s[l] - '0';
            assert(x == 0 || x == 1);
            t[p].len = 1;
            apply(p, {{x, x}});
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m, s);
        build(p * 2 + 1, m, r, s);
        t[p] = join(t[2 * p], t[2 * p + 1]);
    }
    Info visit(int p, int l, int r, int a, int b, Tag f) {
        if (b <= l || r <= a) return {};
        if (a <= l && r <= b) {
            apply(p, f);
            return t[p];
        }
        push(p);
        int m = (l + r) / 2;
        auto left = visit(2 * p, l, m, a, b, f), right = visit(2 * p + 1, m, r, a, b, f);
        t[p] = join(t[2 * p], t[2 * p + 1]);
        return join(left, right);
    }
    Info range(int l, int r, Tag f) {
        assert(0 <= l && l <= r && r <= n);
        return l == r ? Info{} : visit(1, 0, n, l, r, f);
    }

  public:
    explicit BinaryRuns(const std::string &s) : n(s.size()), t(4 * n), lazy(4 * n) {
        if (n) build(1, 0, n, s);
    }
    void assign(int l, int r, int bit) {
        assert(bit == 0 || bit == 1);
        range(l, r, {{bit, bit}});
    }
    void flip(int l, int r) { range(l, r, {{1, 0}}); }
    int count(int l, int r) { return range(l, r, {}).ones; }
    int longest(int l, int r, int bit = 1) {
        assert(bit == 0 || bit == 1);
        return range(l, r, {}).best[bit];
    }
};

} // namespace cp
