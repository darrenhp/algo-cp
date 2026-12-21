#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <utility>

namespace cp {

// 异或线性基 · O(B) · CP DS
// B 取 1 到 64。k 从 0 开始，按不同值升序返回 {是否存在, 值}。kth 包含 0，kth_nonempty 排除空集，kth_positive 排除 0。
// cp::XorBasis<8> b;
// b.insert(3);
// b.insert(5);
// assert(b.contains(6) && b.rank() == 2);
// assert(b.max_xor() == 6 && b.kth(1).second == 3);
template <int B = 64> class XorBasis {
    using U = std::uint64_t;
    static_assert(1 <= B && B <= 64);
    std::array<U, B> a{};
    int dim = 0;
    bool dependent = false;

  public:
    int rank() const { return dim; }
    bool insert(U x) {
        if constexpr (B < 64)
            assert((x >> B) == 0);
        for (int i = B; i-- > 0;) {
            if (x >> i & 1) {
                if (!a[i]) {
                    a[i] = x;
                    ++dim;
                    return true;
                }
                x ^= a[i];
            }
        }
        dependent = true;
        return false;
    }
    void merge(const XorBasis &b) {
        dependent |= b.dependent;
        for (U v : b.a) {
            if (v)
                insert(v);
        }
    }
    // 交空间的一组独立基。只保留张成空间，不继承两边输入的重复向量或非空零表示。
    XorBasis intersection(const XorBasis &b) const {
        auto pivot = a, left = a;
        XorBasis common;
        for (U x : b.a) {
            if (!x)
                continue;
            U y = 0;
            for (int i = B; i-- > 0;) {
                if (!(x >> i & 1))
                    continue;
                if (!pivot[i]) {
                    pivot[i] = x;
                    left[i] = y;
                    break;
                }
                x ^= pivot[i];
                y ^= left[i];
            }
            if (!x && y)
                common.insert(y);
        }
        return common;
    }
    U max_xor(U x = 0) const {
        for (int i = B; i-- > 0;)
            x = std::max(x, x ^ a[i]);
        return x;
    }
    U min_xor(U x) const {
        for (int i = B; i-- > 0;)
            x = std::min(x, x ^ a[i]);
        return x;
    }
    bool contains(U x) const { return min_xor(x) == 0; }
    // 不同异或值升序，k 从 0 开始，kth(0) 恒为 0（允许空集），越界返回 {false,0}。
    std::pair<bool, U> kth(U k) const {
        if (dim < 64 && (k >> dim))
            return {false, 0};
        U x = 0;
        int j = dim;
        for (int i = B; i-- > 0;) {
            if (a[i]) {
                --j;
                if (((x >> i) ^ (k >> j)) & 1)
                    x ^= a[i];
            }
        }
        return {true, x};
    }
    // 仅正值，k 从 0 开始，满秩时也不能让 k + 1 回绕。
    std::pair<bool, U> kth_positive(U k) const {
        if (k == ~U{})
            return {false, 0};
        return kth(k + 1);
    }
    // 仅非空子集，k 从 0 开始，恰在线性相关时包含 0。
    std::pair<bool, U> kth_nonempty(U k) const { return dependent ? kth(k) : kth_positive(k); }
};

} // namespace cp
