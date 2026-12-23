#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <numeric>
#include <utility>
#include <vector>
#include <type_traits>

// 一维整数区间束搜索 · 宽度 w，O(w log(r−l)) 次求值
// 搜索非空 [l,r)，返回 {值,下标}，相同值优先较小下标。默认求最小，可传 std::greater<> 求最大。宽度至少 1，启发式剪枝不保证全局最优。
namespace cp {
template <class F, class Compare = std::less<>>
auto beam_extremum(long long l, long long r, int width, F f, Compare cmp = {}) {
    assert(l < r && width > 0);
    using I = long long;
    using T = std::decay_t<decltype(f(l))>;
    struct Node {
        I lo, hi, x;
        T value;
    };
    auto make = [&](I a, I b) {
        I x = std::midpoint(a, b);
        return Node{a, b, x, f(x)};
    };
    auto better = [&](const Node &a, const Node &b) {
        return cmp(a.value, b.value) || (!cmp(b.value, a.value) && a.x < b.x);
    };
    auto best = make(l, r);
    std::vector<Node> q{best};
    while (!q.empty()) {
        std::vector<Node> v;
        for (auto &p : q) {
            if (better(p, best))
                best = p;
            if (p.lo < p.x)
                v.push_back(make(p.lo, p.x));
            if (p.x + 1 < p.hi)
                v.push_back(make(p.x + 1, p.hi));
        }
        if (int(v.size()) > width) {
            std::nth_element(v.begin(), v.begin() + width, v.end(), better);
            v.erase(v.begin() + width, v.end());
        }
        q.swap(v);
    }
    return std::pair{best.value, best.x};
}
} // namespace cp
