#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>

// CUT begin
namespace cp {

// 动态位集与子集和 · O(n / 64 + 1) · CP DS
// shift_or(k) 只接受非负位移。next(i) 包含 i，无解返回 n。set 和 test 为常数时间。
// cp::DynamicBitset b(130);
// b.set(0);
// b.shift_or(64);
// b.shift_or(3);
// assert(b.count() == 4 && b.next(4) == 64 && b.test(67));
class DynamicBitset {
    using U = std::uint64_t;
    int n;
    std::vector<U> w;

  public:
    explicit DynamicBitset(int n) : n(n), w((n + 63LL) / 64) { assert(n >= 0); }
    void set(int i, bool value = true) {
        assert(0 <= i && i < n);
        U mask = U(1) << (i % 64);
        if (value)
            w[i / 64] |= mask;
        else
            w[i / 64] &= ~mask;
    }
    bool test(int i) const {
        assert(0 <= i && i < n);
        return w[i / 64] >> (i % 64) & 1;
    }
    int count() const {
        int ans = 0;
        for (U x : w)
            ans += std::popcount(x);
        return ans;
    }
    int next(int i) const {
        assert(0 <= i && i <= n);
        if (i == n) return n;
        int p = i / 64;
        U x = w[p] & (~U(0) << (i % 64));
        while (!x) {
            if (++p == int(w.size())) return n;
            x = w[p];
        }
        return p * 64 + std::countr_zero(x);
    }
    // 原地执行 bits |= bits << k，高位先写防止重复使用同一物品
    void shift_or(int k) {
        assert(k >= 0);
        if (!k || k >= n) return;
        int q = k / 64, r = k % 64;
        for (int i = int(w.size()) - 1; i >= q; i--) {
            U v = w[i - q] << r;
            if (r && i > q) v |= w[i - q - 1] >> (64 - r);
            w[i] |= v;
        }
        if (n % 64) w.back() &= (U(1) << (n % 64)) - 1;
    }
};

} // namespace cp
