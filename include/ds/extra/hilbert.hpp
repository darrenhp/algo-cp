#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <ranges>
#include <vector>

// 二维与三维 Hilbert 序莫队 · 排序 O(q log q + q log n)
// 把询问坐标按空间曲线排序，再按返回的编号依次移动左右端点和修改时间。
// 下标从 0 开始。查询区间 [l,r) 左闭右开。普通莫队按 (l,r) 排序，带修时加上修改次数 t。坐标非负，二维每轴最多 32 位，三维最多 21 位。
namespace cp {
// 从 0 开始，各维坐标在 [0,2^bits) 内。按 Skilling 的转置算法生成曲线序号。
template <size_t D> std::uint64_t hilbert_order(std::array<unsigned, D> x, int bits) {
    static_assert(D > 0);
    assert(bits >= 0 && bits <= 32 && bits * D <= 64);
    if (!bits)
        return 0;
    unsigned top = 1u << (bits - 1);
    for (auto v : x)
        assert(bits == 32 || v < (1u << bits));
    for (unsigned q = top; q > 1; q >>= 1)
        for (size_t i = 0; i < D; ++i) {
            if (x[i] & q)
                x[0] ^= q - 1;
            else {
                unsigned mask = (x[i] ^ x[0]) & (q - 1);
                x[i] ^= mask;
                x[0] ^= mask;
            }
        }
    for (size_t i = 1; i < D; ++i)
        x[i] ^= x[i - 1];
    unsigned mask = 0;
    for (unsigned q = top; q > 1; q >>= 1)
        if (x.back() & q)
            mask ^= q - 1;
    std::uint64_t res = 0;
    for (unsigned q = top; q; q >>= 1)
        for (auto v : x)
            res = (res << 1) | bool((v ^ mask) & q);
    return res;
}
// 返回原询问编号，普通莫队传 {l,r}，带修传 {l,r,t}。r 为开端点，也要能编码。
template <size_t D> std::vector<int> hilbert_sort(const std::vector<std::array<unsigned, D>> &a) {
    unsigned hi = 0;
    for (auto &p : a)
        for (auto x : p)
            hi |= x;
    std::vector<std::uint64_t> key;
    for (auto p : a)
        key.push_back(hilbert_order(p, std::bit_width(hi)));
    std::vector<int> ids(a.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::ranges::sort(ids, {}, [&](int i) { return key[i]; });
    return ids;
}
} // namespace cp
