#ifndef CP_DP_MONGE_CHECK_HPP
#define CP_DP_MONGE_CHECK_HPP
#include <optional>
#include <utility>

namespace cp {
// Check the complete DAG on 0..n. Return the top-left corner of a violating
// adjacent square, or nullopt. Only evaluates cost(j,i) for j < i.
template <class Cost>
std::optional<std::pair<int,int>> monge_violation(int n, Cost &&cost) {
    for (int j = 0; j+2 < n; ++j)
        for (int i = j+2; i < n; ++i)
            if (cost(j,i+1) + cost(j+1,i) < cost(j,i) + cost(j+1,i+1))
                return std::pair<int,int>{j,i};
    return std::nullopt;
}
} // namespace cp
#endif
