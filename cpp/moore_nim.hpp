#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

namespace cpgame {

// Moore's Nim_k: players may take stones from at most K piles in one turn.
// Losing iff for every bit position b, (# of piles with bit b set) % (K + 1) == 0.
inline bool is_moore_nim_k_losing(const std::vector<unsigned long long> &piles, int k) {
    assert(k >= 1);
    for (int bit = 0; bit < 64; ++bit) {
        int cnt = 0;
        for (auto x : piles) {
            if ((x >> bit) & 1ULL) ++cnt;
        }
        if (cnt % (k + 1) != 0) return false;
    }
    return true;
}

// Welter's Game (distinct coins on 0..MAX, move one coin left to any unoccupied square, jumping allowed).
// Conway's Mating Theorem (ONAG Ch. 13): repeatedly pair (a, b) maximizing ctz(a ^ b),
// accumulate ((a ^ b) - 1), and XOR any leftover single coin.
inline unsigned long long welter_grundy(const std::vector<unsigned long long> &pos) {
    int n = static_cast<int>(pos.size());
    std::vector<bool> used(n, false);
    unsigned long long res = 0;
    while (true) {
        int best_i = -1, best_j = -1, best_tz = -1;
        for (int i = 0; i < n; ++i) {
            if (used[i]) continue;
            for (int j = i + 1; j < n; ++j) {
                if (used[j]) continue;
                unsigned long long diff = pos[i] ^ pos[j];
                if (diff == 0) continue;
                int tz = __builtin_ctzll(diff);
                if (tz > best_tz) {
                    best_tz = tz;
                    best_i = i;
                    best_j = j;
                }
            }
        }
        if (best_i == -1) break;
        used[best_i] = used[best_j] = true;
        res ^= ((pos[best_i] ^ pos[best_j]) - 1ULL);
    }
    for (int i = 0; i < n; ++i) {
        if (!used[i]) res ^= pos[i];
    }
    return res;
}

// Silver Dollar Game (coins on a strip moving left WITHOUT jumping over neighbors):
// Exact reduction to Staircase Nim on gaps, paired from the rightmost coin.
inline unsigned long long silver_dollar_grundy(std::vector<unsigned long long> pos) {
    std::sort(pos.begin(), pos.end());
    int n = static_cast<int>(pos.size());
    unsigned long long ans = 0;
    for (int i = n - 1; i >= 0; i -= 2) {
        unsigned long long left_bound = (i == 0) ? 0ULL : (pos[i - 1] + 1ULL);
        ans ^= (pos[i] - left_bound);
    }
    return ans;
}

} // namespace cpgame
