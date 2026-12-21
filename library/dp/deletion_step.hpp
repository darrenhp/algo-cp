#ifndef CP_DP_DELETION_STEP_HPP
#define CP_DP_DELETION_STEP_HPP
#include <array>
#include <cassert>
#include <limits>

namespace cp {
// A single symbol of a deterministic automaton, with optional deletion.
// Rows are source states. next(s) returns -1 to forbid keeping the symbol.
// Use cp_ds MinPlus<N,T>::op to concatenate the returned matrices.
template <int N, class T = int, class Next> auto deletion_step(Next next, T price = T(1)) {
    static_assert(N > 0);
    assert(price >= T{} && price < std::numeric_limits<T>::max());
    std::array<std::array<T, N>, N> m;
    for (int i = 0; i < N; ++i) {
        m[i].fill(std::numeric_limits<T>::max());
        m[i][i] = price;
        int j = next(i);
        assert(-1 <= j && j < N);
        if (j >= 0) m[i][j] = T{};
    }
    return m;
}
} // namespace cp
#endif
