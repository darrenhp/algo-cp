#ifndef CP_DP_DEQUE_GAME_HPP
#define CP_DP_DEQUE_GAME_HPP
#include <algorithm>
#include <vector>

namespace cp {
// Optimal first player's score minus second player's score, taking one endpoint per turn.
template <class T> T deque_game(const std::vector<T> &a) {
    auto f = a;
    for (int r = 1; r < int(a.size()); ++r)
        for (int l = r - 1; l >= 0; --l) f[l] = std::max(a[l] - f[l + 1], a[r] - f[l]);
    return f.empty() ? T{} : f[0];
}
} // namespace cp
#endif
