#ifndef CP_DP_LCIS_HPP
#define CP_DP_LCIS_HPP
#include <algorithm>
#include <utility>
#include <vector>

namespace cp {
// Return matching index pairs of one longest common strictly increasing subsequence.
template <class T>
std::vector<std::pair<int, int>> lcis(const std::vector<T> &a, const std::vector<T> &b) {
    struct Link {
        int i, j, prev;
    };
    std::vector<Link> path;
    std::vector<int> len(b.size()), tail(b.size(), -1);
    int best = 0, end = -1;
    for (int i = 0; i < int(a.size()); ++i) {
        int k = 0, p = -1;
        for (int j = 0; j < int(b.size()); ++j) {
            if (b[j] < a[i]) {
                if (k < len[j]) k = len[j], p = tail[j];
            } else if (a[i] == b[j] && len[j] < k + 1) {
                tail[j] = path.size();
                path.push_back({i, j, p});
                len[j] = k + 1;
                if (best < k + 1) best = k + 1, end = tail[j];
            }
        }
    }
    std::vector<std::pair<int, int>> ans;
    for (; end >= 0; end = path[end].prev) ans.emplace_back(path[end].i, path[end].j);
    std::reverse(ans.begin(), ans.end());
    return ans;
}
} // namespace cp
#endif
