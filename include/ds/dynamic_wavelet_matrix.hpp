#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
// 动态序列。下标与 k 从 0 开始，区间 [l,r)。支持有符号整数的完整值域。
// cp::DynamicWaveletMatrix<int> w({3, -1, 3});
// w.insert(1, 7);
// w.erase(0);
// assert(w.kth_smallest(0, 3, 1).second == 3 && w.range_freq(0, 3, 4) == 2);
template <class T = int> class DynamicWaveletMatrix {
    using U = std::make_unsigned_t<T>;
    static constexpr int B = std::numeric_limits<U>::digits;
    static constexpr U sign = std::is_signed_v<T> ? U(1) << (B - 1) : 0;
    static U encode(T x) { return U(x) ^ sign; }
    static T decode(U x) { return T(x ^ sign); }
    // AVL 叶子低位在前，内部节点只存长度与 1 的个数。
    class Bits {
        using W = std::uint64_t;
        struct Node {
            W bits = 0;
            int l = 0, r = 0, n = 0, ones = 0, h = 0;
        };
        std::vector<Node> t{{}};
        std::vector<int> free;
        int root = 0;
        static W mask(int n) { return n == 64 ? ~W(0) : (W(1) << n) - 1; }
        int alloc() {
            if (free.empty()) {
                t.emplace_back();
                return int(t.size()) - 1;
            }
            int p = free.back();
            free.pop_back();
            return p;
        }
        int leaf(int p, W v, int n) {
            t[p] = {v, 0, 0, n, std::popcount(v), 1};
            return p;
        }
        int pull(int p, int a, int b) {
            assert(t[a].h <= t[b].h + 1 && t[b].h <= t[a].h + 1);
            t[p] = {0, a, b, t[a].n + t[b].n, t[a].ones + t[b].ones, 1 + std::max(t[a].h, t[b].h)};
            return p;
        }
        int balance(int p, int a, int b) {
            if (t[a].h > t[b].h + 1) {
                int x = t[a].l, y = t[a].r;
                if (t[x].h >= t[y].h) return pull(a, x, pull(p, y, b));
                return pull(y, pull(a, x, t[y].l), pull(p, t[y].r, b));
            }
            if (t[b].h > t[a].h + 1) {
                int x = t[b].l, y = t[b].r;
                if (t[y].h >= t[x].h) return pull(b, pull(p, a, x), y);
                return pull(x, pull(p, a, t[x].l), pull(b, t[x].r, y));
            }
            return pull(p, a, b);
        }
        int build(const std::vector<unsigned char> &v, int l, int r) {
            int p = alloc();
            if (r - l <= 64) {
                W w = 0;
                for (int i = l; i < r; i++)
                    w |= W(v[i]) << (i - l);
                return leaf(p, w, r - l);
            }
            int m = l + (r - l) / 2;
            return pull(p, build(v, l, m), build(v, m, r));
        }
        int edit(int p, int i, int bit) {
            int a = t[p].l, b = t[p].r, n = t[p].n;
            if (!a) {
                W w = t[p].bits, low = w & mask(i);
                if (bit < 0) {
                    if (n == 1) {
                        free.push_back(p);
                        return 0;
                    }
                    return leaf(p, low | ((w >> 1) & ~mask(i)), n - 1);
                }
                if (n < 64) return leaf(p, low | (W(bit) << i) | ((w & ~mask(i)) << 1), n + 1);
                a = leaf(alloc(), w & mask(32), 32);
                b = leaf(alloc(), w >> 32, 32);
            }
            int k = t[a].n;
            if (i < k)
                a = edit(a, i, bit);
            else
                b = edit(b, i - k, bit);
            if (!a || !b) {
                free.push_back(p);
                return a ? a : b;
            }
            if (bit < 0 && n <= 65 && t[p].h == 2) {
                free.push_back(a);
                free.push_back(b);
                return leaf(p, t[a].bits | (t[b].bits << t[a].n), n - 1);
            }
            return balance(p, a, b);
        }

      public:
        void build(const std::vector<unsigned char> &v) {
            if (!v.empty()) root = build(v, 0, v.size());
        }
        int zeros() const { return t[root].n - t[root].ones; }
        // 返回 [0,i) 中 1 的个数和位置 i 的位。i==size 时第二项无意义。
        std::pair<int, int> rank(int i) const {
            if (i == t[root].n) return {t[root].ones, 0};
            int p = root, s = 0;
            while (t[p].l) {
                int a = t[p].l;
                if (i < t[a].n)
                    p = a;
                else {
                    s += t[a].ones;
                    i -= t[a].n;
                    p = t[p].r;
                }
            }
            return {s + std::popcount(t[p].bits & mask(i)), int((t[p].bits >> i) & 1)};
        }
        void insert(int i, int bit) { root = root ? edit(root, i, bit) : leaf(alloc(), bit, 1); }
        void erase(int i) { root = edit(root, i, -1); }
    };
    Bits levels[B];
    int n = 0;
    template <bool remove, class Self> static T read(Self &self, int i) {
        assert(0 <= i && i < self.n);
        U x = 0;
        for (auto &v : self.levels) {
            auto [s, b] = v.rank(i);
            int j = b ? v.zeros() + s : i - s;
            x = U((x << 1) | b);
            if constexpr (remove) v.erase(i);
            i = j;
        }
        if constexpr (remove) --self.n;
        return decode(x);
    }

  public:
    DynamicWaveletMatrix() = default;
    explicit DynamicWaveletMatrix(const std::vector<T> &a) : n(a.size()) {
        std::vector<U> v(a.begin(), a.end()), next(n);
        for (auto &x : v)
            x ^= sign;
        std::vector<unsigned char> bits(n);
        for (int d = 0; d < B; d++) {
            for (int i = 0; i < n; i++)
                bits[i] = (v[i] >> (B - 1 - d)) & 1;
            levels[d].build(bits);
            int pos[2] = {0, levels[d].zeros()};
            for (int i = 0; i < n; i++)
                next[pos[bits[i]]++] = v[i];
            v.swap(next);
        }
    }
    int size() const { return n; }
    void insert(int i, T value) {
        assert(0 <= i && i <= n);
        U x = encode(value);
        for (int d = 0; d < B; d++) {
            auto &v = levels[d];
            int b = (x >> (B - 1 - d)) & 1, s = v.rank(i).first;
            int j = b ? v.zeros() + s : i - s;
            v.insert(i, b);
            i = j;
        }
        ++n;
    }
    T erase(int i) { return read<true>(*this, i); }
    T access(int i) const { return read<false>(*this, i); }
    void set(int i, T x) {
        erase(i);
        insert(i, x);
    }
    // [l,r) 和 k 从 0 开始，重复值分别计数，第 k 小和第 k 大都返回 {是否存在, 值}。
    std::pair<bool, T> kth_smallest(int l, int r, int k) const {
        assert(0 <= l && l <= r && r <= n);
        if (k < 0 || k >= r - l) return {false, 0};
        U x = 0;
        for (const auto &v : levels) {
            int a = v.rank(l).first, b = v.rank(r).first, z = r - l - (b - a);
            x = U((x << 1) | (k >= z));
            if (k < z) {
                l -= a;
                r -= b;
            } else {
                k -= z;
                l = v.zeros() + a;
                r = v.zeros() + b;
            }
        }
        return {true, decode(x)};
    }
    std::pair<bool, T> kth_largest(int l, int r, int k) const {
        assert(0 <= l && l <= r && r <= n);
        if (k < 0 || k >= r - l) return {false, 0};
        return kth_smallest(l, r, r - l - 1 - k);
    }
    int range_freq(int l, int r, T lower, T upper) const {
        assert(lower <= upper);
        return range_freq(l, r, upper) - range_freq(l, r, lower);
    }
    int range_freq(int l, int r, T upper) const {
        assert(0 <= l && l <= r && r <= n);
        U x = encode(upper);
        int ans = 0;
        for (int d = 0; d < B && l < r; d++) {
            const auto &v = levels[d];
            int a = v.rank(l).first, b = v.rank(r).first;
            if ((x >> (B - 1 - d)) & 1) {
                ans += r - l - (b - a);
                l = v.zeros() + a;
                r = v.zeros() + b;
            } else {
                l -= a;
                r -= b;
            }
        }
        return ans;
    }
};
}
