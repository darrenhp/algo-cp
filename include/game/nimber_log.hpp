#pragma once
#include "nimber.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <unordered_map>

namespace cp {

// 尼姆数乘法群。原始来源与许可状态见 THIRD_PARTY_NOTICES.md。
// 改编来源与致谢 maspypy/library/nt/nimber/nimber_log.hpp，风格参考 ACL 与 hitonanode。
struct NimberLog {
    using ull = unsigned long long;

    static constexpr ull ROOT_64 = (1ULL << 32) | 6ULL;
    static constexpr uint32_t ROOT_32 = 2147483651U;
    static constexpr uint16_t ROOT_16 = 41899U;

    // 查询非零的 16 位尼姆数在本模板约定下的指数表示。
    static uint64_t log16(uint16_t x) {
        assert(x != 0);
        const auto &tbl = tables16();
        return tbl.log_root16[x];
    }

    // 查询非零的 32 位尼姆数在本模板约定下的指数表示。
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

    // 查询非零的 64 位尼姆数在本模板约定下的指数表示。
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

        unsigned __int128 c1 = static_cast<unsigned __int128>(b) * MOD2 * ((MOD1 + 1) / 2);
        unsigned __int128 c2 = static_cast<unsigned __int128>(a) * MOD1 * ((MOD2 - 1) / 2);
        unsigned __int128 mod64 = static_cast<unsigned __int128>(MOD1) * MOD2;
        return static_cast<ull>((c1 + c2) % mod64);
    }

    // 查询以尼姆数 x 为底时，目标尼姆数 y 对应的指数。
    static ull discrete_log(Nimber64 x, Nimber64 y) {
        if (y.v == 1) return 0;
        if (x.v == 0) return (y.v == 0) ? 1 : ~0ULL;
        if (y.v == 0) return ~0ULL;
        ull lx = log64(x), ly = log64(y);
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

    // 求两个无符号整数的最大公约数。
    static ull gcd_ull(ull a, ull b) {
        while (b) { ull t = a % b; a = b; b = t; }
        return a;
    }

    // 计算互质整数 a 在模 m 意义下的乘法逆元。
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

    // 合并两组互质模数下的余数，返回同时满足两组约束的代表值。
    static ull crt2(ull r1, ull m1, ull r2, ull m2) {
        ull inv = mod_inv(m1 % m2, m2);
        ull k = static_cast<ull>((static_cast<unsigned __int128>((r2 + m2 - r1 % m2) % m2) * inv) % m2);
        return r1 + m1 * k;
    }

    // 访问 16 位尼姆数共用的只读查询表。
    static const Tables16 &tables16() {
        // 首次使用时初始化 16 位查询数据。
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

    // 访问 32 位尼姆数共用的只读查询表。
    static const Tables32 &tables32() {
        // 首次使用时初始化 32 位查询数据。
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

    // 访问 64 位尼姆数共用的只读查询表。
    static const Tables64 &tables64() {
        // 首次使用时初始化 64 位查询数据。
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

}
