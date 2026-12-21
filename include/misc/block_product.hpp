#pragma once
#include <bit>
#include <cassert>
#include <tuple>
#include <vector>

// 预计算块积、覆盖节点与等差更新 · 块积 O(B+n/B)，差分还原 O(n+q)
// 按顺序合并完整块，边缘逐项处理。线段树覆盖节点同样保持左到右顺序。等差更新分别差分截距和斜率。
// 下标从 0 开始，区间 [l,r)。cover_nodes 接受二次幂叶子容量，根编号为 1。
namespace cp {
// 按顺序聚合 [l,r)。可把预先算好的完整块摘要传给构造函数，尾部不足一块的部分直接求值。
template <class M, int B> struct BlockProduct {
    using S = typename M::S;
    static_assert(B > 0);
    std::vector<S> blocks;
    static BlockProduct build(long long n, auto get) {
        BlockProduct ans;
        for (long long i = 0; i < n / B; ++i) {
            S x = M::e();
            for (int j = 0; j < B; ++j)
                x = M::op(x, get(i * B + j));
            ans.blocks.push_back(x);
        }
        return ans;
    }
    S prod(long long l, long long r, auto get) const {
        assert(0 <= l && l <= r);
        S x = M::e();
        while (l < r) {
            if (l % B == 0 && r - l >= B && l / B < (long long)blocks.size()) {
                x = M::op(x, blocks[l / B]);
                l += B;
            } else {
                x = M::op(x, get(l));
                ++l;
            }
        }
        return x;
    }
};
// n 是线段树的叶子容量，必须是二次幂。根为 1，返回 [l,r) 从左到右的覆盖节点。
inline std::vector<int> cover_nodes(int n, int l, int r) {
    assert(std::has_single_bit(unsigned(n)) && 0 <= l && l <= r && r <= n);
    std::vector<int> a, b;
    for (l += n, r += n; l < r; l /= 2, r /= 2) {
        if (l & 1)
            a.push_back(l++);
        if (r & 1)
            b.push_back(--r);
    }
    a.insert(a.end(), b.rbegin(), b.rend());
    return a;
}
// 差分维护等差数列的区间加。下标从 0 开始。
template <class T> struct LinearUpdates {
    std::vector<T> a, b;
    explicit LinearUpdates(int n) : a(n + 1), b(n + 1) {}
    void add(int l, int r, T first, T step) {
        assert(0 <= l && l <= r && r < int(a.size()));
        T x = first - step * l;
        a[l] += x;
        a[r] -= x;
        b[l] += step;
        b[r] -= step;
    }
    std::vector<T> values() const {
        T x{}, y{};
        std::vector<T> out(a.size() - 1);
        for (int i = 0; i < int(out.size()); ++i) {
            x += a[i];
            y += b[i];
            out[i] = x + y * i;
        }
        return out;
    }
};
} // namespace cp
