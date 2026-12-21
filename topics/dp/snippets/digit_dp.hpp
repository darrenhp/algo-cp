#ifndef CP_DP_DIGIT_DP_HPP
#define CP_DP_DIGIT_DP_HPP
#include <array>
#include <cassert>
#include <string>
#include <vector>

namespace cp {
// Count decimal integers in [lo,hi] by final state. No leading zeros.
// step(state,digit) -> next state or -1 to reject. Zero consumes one digit 0.
// WithSum=true additionally computes the sum of the numbers in each state.
template <class T, bool WithSum = false, class Step>
auto digit_dp(std::string lo, const std::string &hi, int states, int start, Step step) {
    assert(!lo.empty() && lo.size() <= hi.size() && 0 <= start && start < states);
    lo.insert(0, hi.size() - lo.size(), '0');
    assert(lo <= hi);
    struct Cell {
        T count{}, sum{};
    };
    using Row = std::vector<std::array<Cell, 4>>;
    Row f(states + 1), g;
    f[states][3].count = 1; // state 'states' means no significant digit yet
    for (int i = 0; i < int(hi.size()); ++i) {
        g.assign(states + 1, {});
        int a = lo[i] - '0', b = hi[i] - '0';
        for (int s = 0; s <= states; ++s)
            for (int mask = 0; mask < 4; ++mask) {
                const auto &v = f[s][mask];
                if (v.count == T{} && (!WithSum || v.sum == T{})) continue;
                int l = mask & 1 ? a : 0, r = mask & 2 ? b : 9;
                for (int d = l; d <= r; ++d) {
                    int t = s == states && !d && i + 1 < int(hi.size())
                                ? states
                                : step(s == states ? start : s, d);
                    if (t < 0) continue;
                    assert(t < states || (t == states && s == states && !d));
                    auto &u = g[t][mask & ((d == a) | ((d == b) << 1))];
                    u.count += v.count;
                    if constexpr (WithSum) u.sum += v.sum * 10 + v.count * d;
                }
            }
        f.swap(g);
    }
    std::vector<Cell> out(states);
    for (int s = 0; s < states; ++s)
        for (auto v : f[s]) {
            out[s].count += v.count;
            if constexpr (WithSum) out[s].sum += v.sum;
        }
    return out;
}
} // namespace cp
#endif
