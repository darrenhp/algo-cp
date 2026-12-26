#pragma once
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>

// 尼姆数运算。加法为按位异或，乘法使用尼姆积。
namespace cp {

struct Nimber64 {
    using ull = unsigned long long;
    ull v;

    // 从无符号整数编码构造尼姆数，默认是零。
    constexpr Nimber64(ull val = 0) noexcept : v(val) {}
    // 取出尼姆数的整数编码，便于作为 SG 值使用。
    constexpr ull val() const noexcept { return v; }
    // 判断尼姆数是否非零，正常玩法的无偏游戏中对应先手必胜。
    explicit constexpr operator bool() const noexcept { return v != 0; }

    // 求两个独立子局面的尼姆和，即 SG 值的异或。
    constexpr Nimber64 operator+(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    // 从总局面扣除一个子局面，尼姆减法与加法相同。
    constexpr Nimber64 operator-(const Nimber64 &rhs) const noexcept { return Nimber64(v ^ rhs.v); }
    // 返回加法逆元，任一尼姆数与自身相加均为零。
    constexpr Nimber64 operator-() const noexcept { return *this; }
    // 原地合并另一个子局面的 SG 值。
    constexpr Nimber64 &operator+=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }
    // 原地移除一个已计入的子局面。
    constexpr Nimber64 &operator-=(const Nimber64 &rhs) noexcept { return v ^= rhs.v, *this; }

    // 判断两个局面的尼姆值是否相同。
    friend constexpr bool operator==(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v == b.v; }
    // 判断两个尼姆值是否不同。
    friend constexpr bool operator!=(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v != b.v; }
    // 按整数编码排序，便于在有序容器中存储尼姆数。
    friend constexpr bool operator<(const Nimber64 &a, const Nimber64 &b) noexcept { return a.v < b.v; }

    // 读入表示尼姆数的无符号整数。
    friend std::istream &operator>>(std::istream &is, Nimber64 &x) { return is >> x.v; }
    // 将尼姆数按整数编码输出。
    friend std::ostream &operator<<(std::ostream &os, const Nimber64 &x) { return os << x.v; }

    // 求两个尼姆数的尼姆积，适用于按乘积规则组合的游戏。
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

    // 用当前值与 rhs 的尼姆积更新当前值。
    Nimber64 &operator*=(const Nimber64 &rhs) noexcept { return *this = *this * rhs; }

    // 求非负整数次尼姆幂，指数为零时返回乘法单位元 1。
    Nimber64 pow(ull e) const noexcept {
        Nimber64 res(1), base(*this);
        while (e > 0) {
            if (e & 1) res *= base;
            base *= base;
            e >>= 1;
        }
        return res;
    }

    // 求非零尼姆数的乘法逆元，零没有逆元。
    Nimber64 inv() const noexcept { return pow(~0ULL - 1); }

    // 求尼姆商，除数 rhs 必须非零。
    Nimber64 operator/(const Nimber64 &rhs) const noexcept { return *this * rhs.inv(); }
    // 原地除以非零尼姆数 rhs。
    Nimber64 &operator/=(const Nimber64 &rhs) noexcept { return *this = *this / rhs; }

    // 求平方后等于当前值的唯一尼姆数。
    Nimber64 sqrt() const noexcept { return pow(1ULL << 63); }

    // 求 64 位尼姆数域中 x²+x=a 的两个根，无解时返回空向量。
    static std::vector<Nimber64> solve_quadratic_monic(Nimber64 a) {
        if ((a.v >> 63) & 1) return {};
        const auto &q = quad_table();
        ull x = q[0][a.v & 65535] ^ q[1][(a.v >> 16) & 65535] ^
                q[2][(a.v >> 32) & 65535] ^ q[3][(a.v >> 48) & 65535];
        return {Nimber64(x), Nimber64(x ^ 1)};
    }

    // 解 x²+a·x=b，返回所有不同的根。a 非零时令 y=x/a，复用 y²+y=b/a²。
    // 参考并致谢 maspypy/library 的 nt/nimber/solve_quadratic.hpp。
    static std::vector<Nimber64> solve_quadratic(Nimber64 a, Nimber64 b) {
        if (!a) return {b.sqrt()};
        auto roots = solve_quadratic_monic(b / (a * a));
        for (auto &x : roots) x *= a;
        return roots;
    }

  private:
    struct Tables {
        std::array<std::array<unsigned, 256>, 256> small_table{};
        std::array<std::array<std::array<ull, 256>, 8>, 8> precalc{};
    };

    // 按位块递归计算尼姆积，供首次建表使用。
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

    // 取得尼姆乘法共享表，后续乘法直接复用。
    static const Tables &tables() {
        // 首次调用时预计算单字节乘积及不同字节位置对结果的贡献。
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

    // 取得求解 x²+x=a 所需的分块查找表。
    static const std::array<std::array<ull, 65536>, 4> &quad_table() {
        // 首次求解时为可解的右端项建立从位块到一个根的映射。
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

}
