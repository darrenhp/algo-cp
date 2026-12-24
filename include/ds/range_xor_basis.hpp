#pragma once
#include "xor_basis.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

// 带位置区间线性基 · O(B) 每次 · CP DS
// max_xor(l,r,x) 在 [l,r) 中选子集与 x 异或，允许空集。每次追加复制一整份基，总空间 O(nB)。
// cp::RangeXorBasis<8> b;
// b.push(7);
// b.push(2);
// b.push(3);
// assert(b.max_xor(1, 3) == 3 && b.max_xor(0, 3) == 7);
template <int B = 64> class RangeXorBasis {
    using U = std::uint64_t;
    static_assert(1 <= B && B <= 64);
    struct Basis {
        std::array<U, B> row{};
        std::array<int, B> pos{};
    };
    std::vector<Basis> pref = {{}};

  public:
    void reserve(int n) {
        assert(n >= 0);
        pref.reserve(std::size_t(n) + 1);
    }
    void push(U x) {
        if constexpr (B < 64) assert((x >> B) == 0);
        int p = pref.size();
        pref.push_back(pref.back());
        auto &b = pref.back();
        for (int i = B; i-- > 0;) {
            if (x >> i & 1) {
                if (b.pos[i] < p) {
                    std::swap(x, b.row[i]);
                    std::swap(p, b.pos[i]);
                }
                if (!x) break;
                x ^= b.row[i];
            }
        }
    }
    // 提取 [l,r) 的线性基，O(B²)。保留非空子集能否异或为 0 的信息。
    // kth 从 0 开始并包含空集产生的 0。限定非空子集时用 kth_nonempty。
    XorBasis<B> basis(int l, int r) const {
        assert(0 <= l && l <= r && r < int(pref.size()));
        XorBasis<B> ans;
        const auto &b = pref[r];
        for (int i = 0; i < B; ++i)
            if (b.pos[i] > l) ans.insert(b.row[i]);
        if (ans.rank() < r-l) ans.insert(0);
        return ans;
    }
    U max_xor(int l, int r, U x = 0) const {
        assert(0 <= l && l <= r && r < int(pref.size()));
        const auto &b = pref[r];
        for (int i = B; i-- > 0;) {
            if (b.pos[i] > l) x = std::max(x, x ^ b.row[i]);
        }
        return x;
    }
};

}
