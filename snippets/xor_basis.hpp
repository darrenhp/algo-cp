#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <optional>

// CUT begin
namespace cp {

// 异或线性基 · O(B) · CP DS
// B 取 1 到 64。k 从 0 开始，包含空集产生的 0。越界返回空 optional。合并两个基耗时 O(B²)。
// cp::XorBasis<8> b;
// b.insert(3);
// b.insert(5);
// assert(b.contains(6) && b.rank() == 2);
// assert(b.max_xor() == 6 && b.kth(1) == 3);
template <int B = 64> class XorBasis {
    using U = std::uint64_t;
    static_assert(1 <= B && B <= 64);
    std::array<U, B> a{};
    int dim = 0;

  public:
    int rank() const { return dim; }
    bool insert(U x) {
        if constexpr (B < 64) assert((x >> B) == 0);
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
        return false;
    }
    void merge(const XorBasis &b) {
        for (U v : b.a) {
            if (v) insert(v);
        }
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
    // 从高到低指定主元位，按不同结果排序，包含空集
    std::optional<U> kth(U k) const {
        if (dim < 64 && (k >> dim)) return {};
        U x = 0;
        int j = dim;
        for (int i = B; i-- > 0;) {
            if (a[i]) {
                --j;
                if (((x >> i) ^ (k >> j)) & 1) x ^= a[i];
            }
        }
        return x;
    }
};

} // namespace cp
