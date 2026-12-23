#pragma once
#include <cassert>
#include <cstdint>
#include <vector>
// 静态区间异或 MEX · 建表 O(nB)，查询 O(B)
// 下标从 0 开始，查询 [l,r)。值与掩码均为 B 位无符号数，1≤B≤32。全满返回 2 的 B 次方。
namespace cp {
template <int B = 30> class RangeXorMex {
    static_assert(B > 0 && B <= 32);
    struct Node {
        int son[2]{}, last = -1;
    };
    std::vector<Node> t{{}};
    std::vector<int> roots{0};
    int add(int u, int d, unsigned x, int i) {
        int v = t.size();
        t.push_back(t[u]);
        if (d < 0)
            t[v].last = i;
        else {
            int b = x >> d & 1;
            t[v].son[b] = add(t[u].son[b], d - 1, x, i);
            t[v].last = std::min(t[t[v].son[0]].last, t[t[v].son[1]].last);
        }
        return v;
    }

  public:
    explicit RangeXorMex(const std::vector<unsigned> &a) {
        t.reserve(1 + a.size() * (B + 1));
        for (unsigned x : a) {
            assert(x < (1ULL << B));
            roots.push_back(add(roots.back(), B - 1, x, roots.size() - 1));
        }
    }
    std::uint64_t mex(int l, int r, unsigned x = 0) const {
        assert(0 <= l && l <= r && r < int(roots.size()) && x < (1ULL << B));
        int u = roots[r];
        if (t[u].last >= l)
            return 1ULL << B;
        std::uint64_t ans = 0;
        for (int d = B - 1; d >= 0; --d) {
            int b = x >> d & 1;
            if (t[t[u].son[b]].last >= l) {
                ans |= 1ULL << d;
                b ^= 1;
            }
            u = t[u].son[b];
        }
        return ans;
    }
};
} // namespace cp
