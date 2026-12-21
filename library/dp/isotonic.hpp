#ifndef CP_DP_ISOTONIC_HPP
#define CP_DP_ISOTONIC_HPP
#include <cassert>
#include <vector>

namespace cp {
// Weighted least squares subject to x[i] <= x[i+1]. Empty weights mean unit weights.
inline std::vector<long double> isotonic_l2(const std::vector<long double> &a,
                                             const std::vector<long double> &weight = {}) {
    assert(weight.empty() || weight.size() == a.size());
    struct Block {
        long double sum, mass;
        int count;
    };
    std::vector<Block> st;
    for (int i = 0; i < int(a.size()); ++i) {
        long double w = weight.empty() ? 1 : weight[i];
        assert(w > 0);
        Block b{a[i] * w, w, 1};
        while (!st.empty()) {
            auto p = st.back();
            if (p.sum * b.mass <= b.sum * p.mass) break;
            st.pop_back();
            b = {p.sum + b.sum, p.mass + b.mass, p.count + b.count};
        }
        st.push_back(b);
    }
    std::vector<long double> x;
    x.reserve(a.size());
    for (auto b : st) x.insert(x.end(), b.count, b.sum / b.mass);
    return x;
}
} // namespace cp
#endif
