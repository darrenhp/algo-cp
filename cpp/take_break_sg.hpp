#pragma once
#include <algorithm>
#include <vector>

namespace cpgame {

// Compute SG values for general 1-pile Take-and-Break games (e.g. Lasker's Nim / Grundy's Game)
// split_rule(n) returns pairs (a, b) reachable in one split; take_rule(n) returns single heaps.
template <class TakeRule, class SplitRule>
std::vector<int> compute_take_break_sg(int max_n, TakeRule take_rule, SplitRule split_rule) {
    std::vector<int> sg(max_n + 1, 0);
    std::vector<int> seen(max_n * 2 + 16, -1);
    for (int n = 1; n <= max_n; ++n) {
        for (int nxt : take_rule(n)) {
            if (sg[nxt] < static_cast<int>(seen.size())) seen[sg[nxt]] = n;
        }
        for (auto [a, b] : split_rule(n)) {
            int x = sg[a] ^ sg[b];
            if (x < static_cast<int>(seen.size())) seen[x] = n;
        }
        int mex = 0;
        while (mex < static_cast<int>(seen.size()) && seen[mex] == n) ++mex;
        sg[n] = mex;
    }
    return sg;
}

// SJ Theorem for Anti-ICG (Misere Play on independent subgames with SG values g)
inline bool anti_icg_first_wins(const std::vector<int> &g) {
    int xor_sum = 0;
    bool has_gt1 = false;
    for (int v : g) {
        xor_sum ^= v;
        if (v > 1) has_gt1 = true;
    }
    return has_gt1 ? (xor_sum != 0) : (xor_sum == 0);
}

} // namespace cpgame
