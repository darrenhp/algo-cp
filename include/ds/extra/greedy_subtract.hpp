#pragma once
#include <cassert>
#include <algorithm>
#include <vector>

// 预算贪心扣减线段树 · 单点改 O(log n + log(c+1))，查询按访问节点与购买份数计
// 下标从 0 开始，查询 [l,r)，不消耗库存。单价为正，份数与预算非负，总价须在 long long 内。M::op 按购买顺序合并。一般无序价格下最坏可访问 O(n) 个节点。
namespace cp {
template <class M> class GreedySubtract {
    using S = typename M::S;
    using I = long long;

  public:
    struct Item {
        I price, count;
        S value;
    };
    struct Result {
        I left, count;
        S value;
    };

  private:
    struct Node {
        I price = 0, count = 0, cost = 0;
        S value = M::e(), unit = M::e();
    };
    int n;
    std::vector<Node> t;
    static S repeat(S x, I c) {
        S a = M::e();
        for (; c; c >>= 1) {
            if (c & 1)
                a = M::op(a, x);
            if (c > 1)
                x = M::op(x, x);
        }
        return a;
    }
    void put(int p, int l, int r, int i, const Item &x) {
        if (r - l == 1) {
            t[p] = {x.price, x.count, x.price * x.count, repeat(x.value, x.count), x.value};
            return;
        }
        int m = (l + r) / 2;
        if (i < m)
            put(2 * p, l, m, i, x);
        else
            put(2 * p + 1, m, r, i, x);
        const auto &a = t[2 * p];
        const auto &b = t[2 * p + 1];
        t[p] = {a.count && b.count ? std::min(a.price, b.price)
                : a.count          ? a.price
                                   : b.price,
                a.count + b.count, a.cost + b.cost, M::op(a.value, b.value)};
    }
    void take(int p, int l, int r, int ql, int qr, Result &out) const {
        auto &x = t[p];
        if (qr <= l || r <= ql || !x.count || x.price > out.left)
            return;
        if (ql <= l && r <= qr && x.cost <= out.left) {
            out.left -= x.cost;
            out.count += x.count;
            out.value = M::op(out.value, x.value);
            return;
        }
        if (r - l == 1) {
            I k = out.left / x.price;
            out.value = M::op(out.value, repeat(x.unit, k));
            out.count += k;
            out.left %= x.price;
            return;
        }
        int m = (l + r) / 2;
        take(2 * p, l, m, ql, qr, out);
        take(2 * p + 1, m, r, ql, qr, out);
    }

  public:
    explicit GreedySubtract(const std::vector<Item> &a) : n(a.size()), t(4 * n) {
        for (int i = 0; i < n; ++i)
            set(i, a[i]);
    }
    void set(int i, const Item &x) {
        assert(0 <= i && i < n && x.price > 0 && x.count >= 0);
        put(1, 0, n, i, x);
    }
    Result buy(int l, int r, I budget) const {
        assert(0 <= l && l <= r && r <= n && budget >= 0);
        Result out{budget, 0, M::e()};
        take(1, 0, n, l, r, out);
        return out;
    }
};
} // namespace cp
