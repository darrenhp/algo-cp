#pragma once
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

namespace cpgame {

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
            } else if (x >> shift) {
                return (rec_mul(x >> shift, y) << shift) ^ rec_mul(x & mask, y);
            }
        }
    }

    static const Tables &tables() {
        static const Tables tbl = []() {
            Tables t;
            for (int i = 0; i < 256; ++i) {
                for (int j = 0; j < 256; ++j) {
                    t.small_table[i][j] = static_cast<unsigned>(rec_mul(i, j));
                }
            }
            for (int d = 0; d < 8; ++d) {
                for (int e = 0; e < 8; ++e) {
                    ull p = rec_mul(1ULL << (8 * d), 1ULL << (8 * e));
                    for (int i = 0; i < 256; ++i) {
                        t.precalc[d][e][i] = rec_mul(p, i);
                    }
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
                for (int b = 62; b >= 0; --b) {
                    if (!((val >> b) & 1)) continue;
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
                for (int c = b + 1; c < 63; ++c) {
                    if ((basis_x[c] >> b) & 1) {
                        basis_x[c] ^= basis_x[b];
                        basis_way[c] ^= basis_way[b];
                    }
                }
            }
            for (int k = 0; k < 63; ++k) {
                int t = k / 16, bit = k % 16;
                ull w = basis_way[k];
                for (int s = 0; s < (1 << bit); ++s) {
                    res[t][s | (1 << bit)] = res[t][s] ^ w;
                }
            }
            return res;
        }();
        return q;
    }
};

} // namespace cpgame
