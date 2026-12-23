#pragma once
#include <vector>
#include <numeric>
#include <cassert>
#include <utility>
#include <algorithm>
// 有界整数线性规划 · 最坏指数级，每个搜索节点 O(nm+n)
// 变量 0 基，默认取 0 或 1，bound 设置闭区间。约束和目标用稠密系数向量。solve(c,false) 求最小值，使用有符号 128 位中间和，需保证不溢出。
namespace cp {
class IntegerProgram {
    using T = long long;
    using W = __int128;
    using V = std::vector<T>;
    struct Row {
        V a;
        T rhs;
        int sign;
    };
    V lo, hi;
    std::vector<Row> rows;
    void add(V a, T b, int sign) {
        assert(a.size() == lo.size());
        rows.push_back({std::move(a), b, sign});
    }

  public:
    struct Result {
        bool ok = false;
        W value = 0;
        V x;
    };
    explicit IntegerProgram(int n) : lo(n), hi(n, 1) {}
    void bound(int i, T l, T r) {
        assert(l <= r);
        lo[i] = l;
        hi[i] = r;
    }
    void le(V a, T b) { add(std::move(a), b, 1); }
    void ge(V a, T b) { add(std::move(a), b, -1); }
    void eq(const V &a, T b) {
        le(a, b);
        ge(a, b);
    }
    Result solve(const V &c, bool maximize = true) const {
        assert(c.size() == lo.size());
        int n = c.size();
        V l = lo, r = hi, x(n);
        Result best;
        auto search = [&](auto &&self) -> void {
            W obj = 0;
            for (int i = 0; i < n; i++) {
                x[i] = ((c[i] >= 0) == maximize ? r[i] : l[i]);
                obj += W(c[i]) * x[i];
            }
            if (best.ok && (maximize ? obj <= best.value : obj >= best.value))
                return;
            int j = -1;
            for (const auto &row : rows) {
                W low = -W(row.sign) * row.rhs, cur = low;
                int k = -1;
                for (int i = 0; i < n; i++) {
                    W a = W(row.sign) * row.a[i];
                    T y = a >= 0 ? l[i] : r[i];
                    low += a * y;
                    cur += a * x[i];
                    if (a && x[i] != y && (k < 0 || W(r[i]) - l[i] > W(r[k]) - l[k]))
                        k = i;
                }
                if (low > 0)
                    return;
                if (cur > 0)
                    j = k;
            }
            if (j < 0) {
                best = {true, obj, x};
                return;
            }
            T a = l[j], b = r[j], m = std::midpoint(a, b);
            bool right = x[j] == b;
            for (bool high : {right, !right}) {
                if (high)
                    l[j] = m + 1;
                else
                    r[j] = m;
                self(self);
                l[j] = a;
                r[j] = b;
            }
        };
        search(search);
        return best;
    }
};
} // namespace cp
