#ifndef CP_DP_HU_TUCKER_HPP
#define CP_DP_HU_TUCKER_HPP
#include <algorithm>
#include <cassert>
#include <functional>
#include <queue>
#include <tuple>
#include <vector>

namespace cp {
// Minimum cost to merge adjacent nonnegative weights, paying each merged sum.
// Cost only: the compatible pairs need not form a legal adjacent merge order.
template <class T> T hu_tucker(const std::vector<T> &a) {
    int n = a.size();
    if (n < 2) return T{};
    for (T x : a) assert(x >= T{});
    // Gaps between surviving leaves store compatible internal weights.
    struct Node {
        T w;
        int l, r, rank;
    };
    std::vector<Node> h{{T{}, 0, 0, 0}};
    auto meld = [&](auto &self, int x, int y) -> int {
        if (!x || !y) return x + y;
        if (h[y].w < h[x].w) std::swap(x, y);
        auto &v = h[x];
        v.r = self(self, v.r, y);
        if (h[v.l].rank < h[v.r].rank) std::swap(v.l, v.r);
        v.rank = h[v.r].rank + 1;
        return x;
    };
    std::vector<int> left(n + 2), right(n + 2), root(n + 2), version(n + 2);
    // Candidates: (cost, gap, version, consumed leaf mask).
    using Candidate = std::tuple<T, int, int, int>;
    std::priority_queue<Candidate, std::vector<Candidate>, std::greater<>> q;
    auto refresh = [&](int i) {
        int j = right[i], u = root[i];
        ++version[i];
        T x{}, y{};
        int first = -1, second = -1;
        auto offer = [&](T w, int leaf) {
            if (first < 0 || w < x) {
                second = first;
                y = x;
                first = leaf;
                x = w;
            } else if (second < 0 || w < y)
                second = leaf, y = w;
        };
        if (i) offer(a[i - 1], 1);
        if (u) {
            offer(h[u].w, 0);
            for (int v : {h[u].l, h[u].r})
                if (v) offer(h[v].w, 0);
        }
        if (j <= n) offer(a[j - 1], 2);
        if (second >= 0) q.emplace(x + y, i, version[i], first | second);
    };
    for (int i = 0; i <= n; ++i) {
        right[i] = i + 1;
        left[i + 1] = i;
        refresh(i);
    }
    auto erase = [&](int i) {
        int l = left[i], r = right[i];
        root[l] = meld(meld, root[l], root[i]);
        right[l] = r;
        left[r] = l;
        ++version[i];
    };
    T ans{};
    for (int step = 1; step < n;) {
        auto [cost, i, v, mask] = q.top();
        q.pop();
        if (version[i] != v) continue;
        ++step;
        ans += cost;
        for (int k = __builtin_popcount(mask); k < 2; ++k) {
            int u = root[i];
            root[i] = meld(meld, h[u].l, h[u].r);
        }
        h.push_back({cost, 0, 0, 1});
        root[i] = meld(meld, root[i], int(h.size()) - 1);
        if (mask & 2) erase(right[i]);
        if (mask & 1) {
            erase(i);
            i = left[i];
        }
        refresh(i);
    }
    return ans;
}
} // namespace cp
#endif
