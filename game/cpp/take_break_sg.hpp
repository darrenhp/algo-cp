#pragma once
#include <algorithm>
#include <functional>
#include <map>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

namespace cp {

// Compute SG values for general 1-pile Take-and-Break games (e.g. Lasker's Nim / Grundy's Game)
// split_rule(n) returns pairs (a, b) reachable in one split; take_rule(n) returns single heaps.
template <class TakeRule, class SplitRule>
std::vector<int> compute_take_break_sg(int max_n, TakeRule take_rule, SplitRule split_rule) {
    std::vector<int> sg(max_n + 1, 0);
    std::vector<int> seen(max_n * 2 + 16, -1);
    for (int n : std::views::iota(1, max_n + 1)) {
        for (int nxt : take_rule(n)) if (sg[nxt] < static_cast<int>(seen.size())) seen[sg[nxt]] = n;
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
    int xor_sum = std::ranges::fold_left(g, 0, std::bit_xor<>{});
    bool has_gt1 = std::ranges::any_of(g, [](int v) { return v > 1; });
    return has_gt1 ? (xor_sum != 0) : (xor_sum == 0);
}

// CF1194D 1-2-K Game: period 3 when 3 !| k, else period k + 1.
inline bool cf1194d_first_wins(long long n, long long k) {
    if (k % 3 != 0) return n % 3 != 0;
    long long r = n % (k + 1);
    return r == k || r % 3 != 0;
}

// ARC091F Strange Nim: O(sqrt(A)) quotient-jump SG recurrence for taking 1..floor(a/k).
inline long long arc091f_sg(long long a, long long k) {
    while (a >= k) {
        if (a % k == 0) return a / k;
        long long q = a / k, r = a % k, step = q + 1;
        a -= std::max(1LL, r / step) * step;
    }
    return 0;
}

// ABC255G Constrained Nim: O((N+M) log M) bijection-offset SG with forbidden transitions (X, Y_dest).
inline bool abc255g_first_wins(const std::vector<long long> &a,
                               std::vector<std::pair<long long, long long>> forb) {
    std::ranges::sort(forb);
    std::vector<long long> dup_x;
    std::map<long long, long long> special, extra;
    auto query = [&](long long x) {
        if (auto it = special.find(x); it != special.end()) return it->second;
        return x - static_cast<long long>(std::ranges::lower_bound(dup_x, x) - dup_x.begin());
    };
    for (int i = 0; i < static_cast<int>(forb.size());) {
        long long X = forb[i].first, def_v = X - static_cast<long long>(dup_x.size());
        std::map<long long, long long> blk;
        int j = i;
        while (j < static_cast<int>(forb.size()) && forb[j].first == X) {
            if (j == i || forb[j].second != forb[j - 1].second) ++blk[query(forb[j].second)];
            ++j;
        }
        long long gx = def_v;
        for (auto [v, c] : blk) if (v < def_v && c == 1 + extra[v]) { gx = v; break; }
        if (gx < def_v) { ++extra[gx]; dup_x.push_back(X); special[X] = gx; }
        i = j;
    }
    long long xsum = std::ranges::fold_left(a | std::views::transform(query), 0LL, std::bit_xor<>{});
    return xsum != 0;
}

// CF768E Game of Stones: no repeated step size on same pile -> largest k with k(k+1)/2 <= s.
inline int cf768e_sg(long long s) {
    long long k = 0;
    while ((k + 1) * (k + 2) / 2 <= s) ++k;
    return static_cast<int>(k);
}

} // namespace cp
