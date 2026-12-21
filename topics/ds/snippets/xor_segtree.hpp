#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {
// prod(l,r,mask) 按 i 递增聚合 a[i xor mask]，set 改原数组。n 与块长均为二次幂。
// cp::XorSegTree<cp::SumMonoid<int>> t({1, 2, 3, 4});
// assert(t.prod(0, 2, 2) == 7);
template <class M> class XorSegTree {
    using S = typename M::S;
    int n, h;
    std::vector<std::vector<S>> table;
    // table[d][base+mask] 是长 2^d 的对齐块按低 d 位掩码重排后的积。
    void pull(int d, int base) {
        int half = 1 << (d - 1);
        for (int k = base; k < base + half; k++) {
            const auto &a = table[d - 1][k], &b = table[d - 1][k + half];
            table[d][k] = M::op(a, b);
            table[d][k + half] = M::op(b, a);
        }
    }

  public:
    explicit XorSegTree(const std::vector<S> &a, int block = 0) : n(a.size()) {
        assert(std::has_single_bit(unsigned(n)));
        if (!block) block = 1 << (std::countr_zero(unsigned(n)) / 2);
        assert(block > 0 && block <= n && std::has_single_bit(unsigned(block)));
        h = std::countr_zero(unsigned(block));
        table.push_back(a);
        for (int d = 1; d <= h; d++) {
            table.emplace_back(n, M::e());
            for (int i = 0; i < n; i += 1 << d)
                pull(d, i);
        }
    }
    void set(int i, S x) {
        assert(0 <= i && i < n);
        table[0][i] = x;
        for (int d = 1; d <= h; d++)
            pull(d, i >> d << d);
    }
    S prod(int l, int r, int mask = 0) const {
        assert(0 <= l && l <= r && r <= n && 0 <= mask && mask < n);
        S ans = M::e();
        while (l < r) {
            int d = std::min(
                {h, std::countr_zero(unsigned(l)), int(std::bit_width(unsigned(r - l))) - 1});
            ans = M::op(ans, table[d][l ^ mask]);
            l += 1 << d;
        }
        return ans;
    }
    S all_prod(int mask = 0) const { return prod(0, n, mask); }
};
} // namespace cp
