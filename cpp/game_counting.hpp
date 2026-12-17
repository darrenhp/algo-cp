#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

namespace cpgame {

// Fast Walsh-Hadamard Transform (XOR Convolution) for Game Counting:
// Counts number of ways to pick independent subgames achieving each total SG value.
template <long long MOD = 998244353LL>
inline void fwt_xor(std::vector<long long> &a, bool invert) {
    int n = static_cast<int>(a.size());
    assert((n & (n - 1)) == 0);
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; ++j) {
                long long u = a[i + j];
                long long v = a[i + j + len];
                a[i + j] = (u + v) % MOD;
                a[i + j + len] = (u - v + MOD) % MOD;
            }
        }
    }
    if (invert) {
        // Modular inverse of n
        auto mod_pow = [](long long base, long long exp) {
            long long res = 1;
            base %= MOD;
            while (exp > 0) {
                if (exp & 1) res = res * base % MOD;
                base = base * base % MOD;
                exp >>= 1;
            }
            return res;
        };
        long long inv_n = mod_pow(n, MOD - 2);
        for (auto &x : a) x = x * inv_n % MOD;
    }
}

// Detect eventual periodicity (preperiod, period) of an SG sequence using KMP / reverse matching.
// Returns {mu, lambda} such that for all i >= mu, seq[i] == seq[i + lambda].
// Assumes periodic behavior has settled within the second half of `seq`.
inline std::pair<int, int> detect_sg_period(const std::vector<int> &seq) {
    int n = static_cast<int>(seq.size());
    int check_len = std::max(8, n / 4);
    for (int period = 1; period <= n / 2; ++period) {
        bool ok = true;
        for (int i = n - 1; i >= n - check_len - period && i - period >= 0; --i) {
            if (seq[i] != seq[i - period]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            int mu = n - period;
            while (mu > 0 && seq[mu - 1] == seq[mu - 1 + period]) --mu;
            return {mu, period};
        }
    }
    return {n, 0};
}

} // namespace cpgame
