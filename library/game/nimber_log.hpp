

#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

namespace cp {

// Nimber (GF(2^64)) in AtCoder Library / hitonanode style
// Addition: bitwise XOR
// Multiplication: Nim product over F_{2^64}
struct Nimber64 {
    using ull = unsigned long long;
    ull v;

    constexpr Nimber64(ull val = 0) noexcept : v(val) {}
    constexpr ull val() const noexcept { return v; }
    explicit constexpr operator bool() const noexcept { return v != 0; }

    constexpr Nimber64 operator+(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    constexpr Nimber64 operator-(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    constexpr Nimber64 operator-() const noexcept { return *this; }
    constexpr Nimber64 &operator+=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }
    constexpr Nimber64 &operator-=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }

    friend constexpr bool operator==(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v == b.v; }
    friend constexpr bool operator!=(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v != b.v; }
    friend constexpr bool operator<(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v < b.v; }

    friend std::istream &operator>>(std::istream &is, Nimber64 &x) { return is >> x.v; }
    friend std::ostream &operator<<(std::ostream &os, const Nimber64 &x) { return os << x.v; }

    Nimber64 operator*(const Nimber64 &rhs) const noexcept {
        ull ret = 0;
        const auto &tbl = tables();
        for (int d = 0; d < 8; ++d) {
            const unsigned a = (v >> (d * 8)) & 255;
            if (!a) continue;
            for (int e = 0; e < 8; ++e) {
                const unsigned b = (rhs.v >> (e * 8)) & 255;
                if (!b) continue;
                ret ^= tbl.precalc[d][e][tbl.small_table[a][b]];
            }
        }
        return Nimber64(ret);
    }

    Nimber64 &operator*=(const Nimber64 &rhs) noexcept { return *this = *this * rhs; }

    Nimber64 pow(ull e) const noexcept {
        Nimber64 res(1), base(*this);
        while (e > 0) {
            if (e & 1) res *= base;
            base *= base;
            e >>= 1;
        }
        return res;
    }

    // In GF(2^64), multiplicative group order is 2^64 - 1, so x^{-1} = x^{2^64 - 2}
    Nimber64 inv() const noexcept { return pow(~0ULL - 1); }

    Nimber64 operator/(const Nimber64 &rhs) const noexcept { return *this * rhs.inv(); }
    Nimber64 &operator/=(const Nimber64 &rhs) noexcept { return *this = *this / rhs; }

    // In characteristic 2, Frobenius automorphism x -> x^2 has inverse x^{2^63}
    Nimber64 sqrt() const noexcept { return pow(1ULL << 63); }

    // Solve x^2 + x = a over GF(2^64). Exists iff trace(a) == 0 (top bit of a is 0).
    // Returns both solutions {x, x ^ 1}, or empty vector if no solution.
    static std::vector<Nimber64> solve_quadratic_monic(Nimber64 a) {
        if ((a.v >> 63) & 1) return {};
        const auto &q = quad_table();
        ull x = q[0][a.v & 65535] ^ q[1][(a.v >> 16) & 65535] ^
                q[2][(a.v >> 32) & 65535] ^ q[3][(a.v >> 48) & 65535];
        return {Nimber64(x), Nimber64(x ^ 1)};
    }

  private:
    struct Tables {
        std::array<std::array<unsigned, 256>, 256> small_table{};
        std::array<std::array<std::array<ull, 256>, 8>, 8> precalc{};
    };

    static ull rec_mul(ull x, ull y) noexcept {
        if (x == 0 || y == 0) return 0;
        if (x < y) std::swap(x, y);
        if (y == 1) return x;
        for (int shift = 32;; shift >>= 1) {
            ull mask = (1ULL << shift) - 1;
            if (y >> shift) {
                ull v00 = rec_mul(x & mask, y & mask);
                ull v01 = rec_mul(x & mask, y >> shift);
                ull v10 = rec_mul(x >> shift, y & mask);
                ull v11 = rec_mul(x >> shift, y >> shift);
                return v00 ^ ((v01 ^ v10 ^ v11) << shift) ^ rec_mul(v11, 1ULL << (shift - 1));
            } else if (x >> shift) return (rec_mul(x >> shift, y) << shift) ^ rec_mul(x & mask, y);
        }
    }

    static const Tables &tables() {
        static const Tables tbl = []() {
            Tables t;
            for (int i = 0; i < 256; ++i) {
                for (int j = 0; j < 256; ++j) t.small_table[i][j] = static_cast<unsigned>(rec_mul(i, j));
            }
            for (int d = 0; d < 8; ++d) {
                for (int e = 0; e < 8; ++e) {
                    ull p = rec_mul(1ULL << (8 * d), 1ULL << (8 * e));
                    for (int i = 0; i < 256; ++i) t.precalc[d][e][i] = rec_mul(p, i);
                }
            }
            return t;
        }();
        return tbl;
    }

    // Precompute linear bijection f: {a : topbit(a)==0} -> {2k} with f(x)^2 + f(x) = a
    static const std::array<std::array<ull, 65536>, 4> &quad_table() {
        static const std::array<std::array<ull, 65536>, 4> q = []() {
            std::array<std::array<ull, 65536>, 4> res{};
            std::array<ull, 63> basis_x{}, basis_way{};
            for (int i = 0; i < 63; ++i) {
                Nimber64 z(1ULL << (i + 1));
                ull val = (z * z + z).v;
                ull way = 1ULL << (i + 1);
                for (int b = 62; b >= 0; --b) if ((val >> b) & 1) {
                    if (basis_x[b]) {
                        val ^= basis_x[b];
                        way ^= basis_way[b];
                    } else {
                        basis_x[b] = val;
                        basis_way[b] = way;
                        break;
                    }
                }
            }
            // Eliminate upper bits so basis_x[b] has only bit b
            for (int b = 0; b < 63; ++b) {
                for (int c = b + 1; c < 63; ++c) if ((basis_x[c] >> b) & 1) {
                    basis_x[c] ^= basis_x[b];
                    basis_way[c] ^= basis_way[b];
                }
            }
            for (int k = 0; k < 63; ++k) {
                int t = k / 16, bit = k % 16;
                ull w = basis_way[k];
                for (int s = 0; s < (1 << bit); ++s) res[t][s | (1 << bit)] = res[t][s] ^ w;
            }
            return res;
        }();
        return q;
    }
};

} // namespace cp

#include <array>
#include <cassert>
#include <cstdint>
#include <unordered_map>

namespace cp {

// Discrete Logarithm over GF(2^64)^x (Nimber64 multiplicative group)
// Adapted from maspypy/library nt/nimber/nimber_log.hpp in ACL / hitonanode style.
// Uses Pohlig-Hellman decomposition on 2^64 - 1 = 3 * 5 * 17 * 257 * 641 * 65537 * 6700417
// paired with Baby-Step Giant-Step (BSGS) and CRT.
struct NimberLog {
    using ull = unsigned long long;

    static constexpr ull ROOT_64 = (1ULL << 32) | 6ULL;
    static constexpr uint32_t ROOT_32 = 2147483651U;
    static constexpr uint16_t ROOT_16 = 41899U;

    // 16-bit Nimber discrete log base ROOT_16 (order 65535)
    static uint64_t log16(uint16_t x) {
        assert(x != 0);
        const auto &tbl = tables16();
        return tbl.log_root16[x];
    }

    // 32-bit Nimber discrete log base ROOT_32 (order 2^32 - 1 = 65535 * 65537)
    static uint64_t log32(uint32_t x) {
        assert(x != 0);
        static constexpr ull MOD1 = 65535ULL;
        static constexpr ull MOD2 = 65537ULL;
        const auto &tbl = tables32();

        Nimber64 nx(x);
        Nimber64 x1 = nx.pow(MOD1);
        ull a = 0;
        bool found = false;
        for (ull i = 0; i < 200; ++i) {
            auto it = tbl.bsgs.find(static_cast<uint32_t>(x1.v));
            if (it != tbl.bsgs.end()) {
                a = (MOD2 + 200ULL * it->second - i) % MOD2;
                found = true;
                break;
            }
            x1 *= tbl.g;
        }
        assert(found);
        ull b = log16(static_cast<uint16_t>(nx.pow(MOD2).v));
        return crt2(b, MOD1, a, MOD2);
    }

    // 64-bit Nimber discrete log base ROOT_64 (order 2^64 - 1)
    static ull log64(Nimber64 x) {
        assert(x.v != 0);
        static constexpr ull MOD1 = 4294967295ULL; // 2^32 - 1
        static constexpr ull MOD2 = 4294967297ULL; // 2^32 + 1 = 641 * 6700417
        static constexpr ull P1 = 641ULL;
        static constexpr ull P2 = 6700417ULL;
        const auto &tbl = tables64();

        Nimber64 x_m1 = x.pow(MOD1);
        Nimber64 x_p1 = x_m1.pow(P1);
        ull a1 = 0;
        bool found = false;
        for (ull i = 0; i < 2000; ++i) {
            auto it = tbl.bsgs_p2.find(x_p1.v);
            if (it != tbl.bsgs_p2.end()) {
                a1 = (P2 + 2000ULL * it->second - i) % P2;
                found = true;
                break;
            }
            x_p1 *= tbl.g1;
        }
        assert(found);

        auto it2 = tbl.mp_p1.find(x_m1.pow(P2).v);
        assert(it2 != tbl.mp_p1.end());
        ull a2 = it2->second;

        ull a = crt2(a2, P1, a1, P2);
        ull b = log32(static_cast<uint32_t>(x.pow(MOD2).v));

        // Combine b (mod MOD1) and a (mod MOD2) where gcd(MOD1, MOD2) = 1.
        // Since MOD2 - MOD1 = 2, inv(MOD2, MOD1) = (MOD1 + 1)/2 and inv(MOD1, MOD2) = (MOD2 - 1)/2.
        unsigned __int128 c1 = static_cast<unsigned __int128>(b) * MOD2 * ((MOD1 + 1) / 2);
        unsigned __int128 c2 = static_cast<unsigned __int128>(a) * MOD1 * ((MOD2 - 1) / 2);
        unsigned __int128 mod64 = static_cast<unsigned __int128>(MOD1) * MOD2;
        return static_cast<ull>((c1 + c2) % mod64);
    }

    // Minimal non-negative n such that x^n == y in GF(2^64). Returns -1ULL if no solution.
    static ull discrete_log(Nimber64 x, Nimber64 y) {
        if (y.v == 1) return 0;
        if (x.v == 0) return (y.v == 0) ? 1 : ~0ULL;
        if (y.v == 0) return ~0ULL;
        ull lx = log64(x), ly = log64(y);
        // Solve lx * n == ly (mod 2^64 - 1)
        ull mod = ~0ULL; // 2^64 - 1
        ull g = gcd_ull(lx, mod);
        if (ly % g != 0) return ~0ULL;
        ull m = mod / g;
        ull a = (lx / g) % m;
        ull b = (ly / g) % m;
        ull inv_a = mod_inv(a, m);
        return static_cast<ull>((static_cast<unsigned __int128>(b) * inv_a) % m);
    }

  private:
    struct Tables16 {
        std::array<uint16_t, 65536> log_root16{};
    };
    struct Tables32 {
        Nimber64 g;
        std::unordered_map<uint32_t, uint32_t> bsgs;
    };
    struct Tables64 {
        Nimber64 g1;
        std::unordered_map<ull, uint32_t> bsgs_p2;
        std::unordered_map<ull, uint32_t> mp_p1;
    };

    static ull gcd_ull(ull a, ull b) {
        while (b) { ull t = a % b; a = b; b = t; }
        return a;
    }

    static ull mod_inv(ull a, ull m) {
        __int128 t = 0, new_t = 1, r = m, new_r = a;
        while (new_r != 0) {
            __int128 q = r / new_r;
            __int128 tmp_t = t - q * new_t; t = new_t; new_t = tmp_t;
            __int128 tmp_r = r - q * new_r; r = new_r; new_r = tmp_r;
        }
        if (t < 0) t += m;
        return static_cast<ull>(t);
    }

    static ull crt2(ull r1, ull m1, ull r2, ull m2) {
        ull inv = mod_inv(m1 % m2, m2);
        ull k = static_cast<ull>((static_cast<unsigned __int128>((r2 + m2 - r1 % m2) % m2) * inv) % m2);
        return r1 + m1 * k;
    }

    static const Tables16 &tables16() {
        static const Tables16 tbl = []() {
            Tables16 t;
            Nimber64 cur(1), r(ROOT_16);
            for (uint32_t i = 0; i < 65535; ++i) {
                t.log_root16[static_cast<uint16_t>(cur.v)] = static_cast<uint16_t>(i);
                cur *= r;
            }
            return t;
        }();
        return tbl;
    }

    static const Tables32 &tables32() {
        static const Tables32 tbl = []() {
            Tables32 t;
            t.g = Nimber64(ROOT_32).pow(65535ULL);
            Nimber64 gg = t.g.pow(200ULL);
            Nimber64 p(1);
            for (uint32_t i = 0; i < 330; ++i) {
                t.bsgs[static_cast<uint32_t>(p.v)] = i;
                p *= gg;
            }
            return t;
        }();
        return tbl;
    }

    static const Tables64 &tables64() {
        static const Tables64 tbl = []() {
            Tables64 t;
            constexpr ull MOD1 = 4294967295ULL;
            constexpr ull P1 = 641ULL;
            constexpr ull P2 = 6700417ULL;
            t.g1 = Nimber64(ROOT_64).pow(MOD1 * P1);
            Nimber64 g2 = Nimber64(ROOT_64).pow(MOD1 * P2);
            Nimber64 gg = t.g1.pow(2000ULL);
            Nimber64 p(1);
            for (uint32_t i = 0; i < 3400; ++i) {
                t.bsgs_p2[p.v] = i;
                p *= gg;
            }
            p = Nimber64(1);
            for (uint32_t i = 0; i < 641; ++i) {
                t.mp_p1[p.v] = i;
                p *= g2;
            }
            return t;
        }();
        return tbl;
    }
};

} // namespace cp
