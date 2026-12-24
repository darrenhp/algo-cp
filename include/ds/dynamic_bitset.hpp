#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>

// 下标从 0 开始，合法位置为 [0,n)，区间均为 [l,r)。左移向高下标移动，位数保持不变。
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

    static U mask(int len) { return len == 64 ? ~U{} : (U(1) << len) - 1; }
    void trim() {
        if (n % 64)
            w.back() &= mask(n % 64);
    }
    // 从 i 开始读至多 64 位，越过末尾的高位补零。
    U word(int i) const {
        int p = i / 64, k = i % 64;
        U x = w[p] >> k;
        if (k && p + 1 < int(w.size()))
            x |= w[p + 1] << (64 - k);
        return x;
    }
    void change(int l, int r, auto op) {
        assert(0 <= l && l <= r && r <= n);
        for (int i = l; i < r;) {
            int p = i / 64, k = i % 64, len = std::min(64 - k, r - i);
            U m = mask(len) << k;
            w[p] = (w[p] & ~m) | ((op(i - l, w[p] >> k) << k) & m);
            i += len;
        }
    }

  public:
    // 源段和目标段长度相等。自身重叠时先取快照，未覆盖的位不变。
    enum class Op { Assign, Or, And, Xor, Minus };
    void combine(int l, int r, const DynamicBitset &src, int from = 0, Op op = Op::Assign) {
        assert(0 <= l && l <= r && r <= n && 0 <= from && from <= src.n - (r - l));
        if (this == &src && l != from && from < r && l < from + (r - l)) {
            combine(l, r, src.slice(from, from + (r - l)), 0, op);
            return;
        }
        change(l, r, [&](int i, U x) {
            U y = src.word(from + i);
            switch (op) {
            case Op::Or:
                return x | y;
            case Op::And:
                return x & y;
            case Op::Xor:
                return x ^ y;
            case Op::Minus:
                return x & ~y;
            default:
                return y;
            }
        });
    }
    int size() const { return n; }
    bool empty() const { return !n; }
    void resize(int len, bool value = false) {
        assert(len >= 0);
        int old = n;
        n = len;
        w.resize((n + 63LL) / 64);
        trim();
        if (value && old < n)
            set_range(old, n);
    }
    void push_back(bool x) { resize(n + 1, x); }
    void pop_back() {
        assert(n);
        resize(n - 1);
    }
    bool operator[](int i) const { return test(i); }
    void set_range(int l, int r, bool value = true) {
        change(l, r, [&](int, U) { return value ? ~U{} : U{}; });
    }
    void flip_range(int l, int r) {
        change(l, r, [](int, U x) { return ~x; });
    }
    void flip(int i) { set(i, !test(i)); }
    void reset() { std::ranges::fill(w, 0); }
    int count(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        int ans = 0;
        while (l < r) {
            int len = std::min(64, r - l);
            ans += std::popcount(word(l) & mask(len));
            l += len;
        }
        return ans;
    }
    bool any() const { return next(0) != n; }
    bool none() const { return !any(); }
    bool all() const { return count() == n; }
    int dot(const DynamicBitset &b) const {
        assert(n == b.n);
        int ans = 0;
        for (int i = 0; i < int(w.size()); i++)
            ans += std::popcount(w[i] & b.w[i]);
        return ans;
    }
    bool intersects(const DynamicBitset &b) const {
        assert(n == b.n);
        for (int i = 0; i < int(w.size()); i++)
            if (w[i] & b.w[i])
                return true;
        return false;
    }
    template <class Visit> void each_intersection(const DynamicBitset &b, Visit visit) const {
        assert(n == b.n);
        for (int i = 0; i < int(w.size()); i++)
            for (U z = w[i] & b.w[i]; z; z &= z - 1)
                visit(64 * i + std::countr_zero(z));
    }
    // 返回不大于 i 的最后一个 1，无解返回 −1。
    int prev(int i) const {
        assert(-1 <= i && i < n);
        if (i < 0)
            return -1;
        int p = i / 64;
        U z = w[p] & mask(i % 64 + 1);
        while (!z) {
            if (!p)
                return -1;
            z = w[--p];
        }
        return 64 * p + 63 - std::countl_zero(z);
    }
    DynamicBitset slice(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        DynamicBitset b(r - l);
        b.combine(0, r - l, *this, l);
        return b;
    }
    bool operator==(const DynamicBitset &) const = default;
    DynamicBitset &operator&=(const DynamicBitset &b) {
        assert(n == b.n);
        combine(0, n, b, 0, Op::And);
        return *this;
    }
    DynamicBitset &operator|=(const DynamicBitset &b) {
        assert(n == b.n);
        combine(0, n, b, 0, Op::Or);
        return *this;
    }
    DynamicBitset &operator^=(const DynamicBitset &b) {
        assert(n == b.n);
        combine(0, n, b, 0, Op::Xor);
        return *this;
    }
    friend DynamicBitset operator&(DynamicBitset a, const DynamicBitset &b) {
        a &= b;
        return a;
    }
    friend DynamicBitset operator|(DynamicBitset a, const DynamicBitset &b) {
        a |= b;
        return a;
    }
    friend DynamicBitset operator^(DynamicBitset a, const DynamicBitset &b) {
        a ^= b;
        return a;
    }
    DynamicBitset operator~() const {
        auto b = *this;
        b.flip_range(0, n);
        return b;
    }
    DynamicBitset &operator<<=(int k) {
        assert(k >= 0);
        if (k >= n)
            reset();
        else if (k) {
            combine(k, n, *this);
            set_range(0, k, false);
        }
        return *this;
    }
    DynamicBitset &operator>>=(int k) {
        assert(k >= 0);
        if (k >= n)
            reset();
        else if (k) {
            combine(0, n - k, *this, k);
            set_range(n - k, n, false);
        }
        return *this;
    }
    friend DynamicBitset operator<<(DynamicBitset a, int k) {
        a <<= k;
        return a;
    }
    friend DynamicBitset operator>>(DynamicBitset a, int k) {
        a >>= k;
        return a;
    }
    DynamicBitset reversed() const {
        DynamicBitset b(n);
        for (int i = 0; i < int(w.size()); i++) {
            int len = std::min(n - 64 * i, 64);
            U x = std::byteswap(word(n - 64 * i - len));
            auto swap_bits = [&](U m, int k) { x = ((x & m) << k) | ((x >> k) & m); };
            swap_bits(0x0f0f0f0f0f0f0f0fULL, 4);
            swap_bits(0x3333333333333333ULL, 2);
            swap_bits(0x5555555555555555ULL, 1);
            b.w[i] = x >> (64 - len);
        }
        return b;
    }

    explicit DynamicBitset(int n = 0) : n(n), w((n + 63LL) / 64) { assert(n >= 0); }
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
        if (i == n)
            return n;
        int p = i / 64;
        U x = w[p] & (~U(0) << (i % 64));
        while (!x) {
            if (++p == int(w.size()))
                return n;
            x = w[p];
        }
        return p * 64 + std::countr_zero(x);
    }
    // 原地执行 bits |= bits << k，高位先写防止重复使用同一物品
    void shift_or(int k) {
        assert(k >= 0);
        if (!k || k >= n)
            return;
        int q = k / 64, r = k % 64;
        for (int i = int(w.size()) - 1; i >= q; i--) {
            U v = w[i - q] << r;
            if (r && i > q)
                v |= w[i - q - 1] >> (64 - r);
            w[i] |= v;
        }
        trim();
    }
};

} // namespace cp
