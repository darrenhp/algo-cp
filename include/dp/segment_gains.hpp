#ifndef CP_DP_SEGMENT_GAINS_HPP
#define CP_DP_SEGMENT_GAINS_HPP
#include <functional>
#include <queue>
#include <utility>
#include <vector>

// 不交子段和与最小损失合并 · n log n
// 对所有 k 同时求至多 k 个互不相交子段的最大和。
namespace cp {
template <class T>
std::vector<T> segment_gains(const std::vector<T> &a) {
    std::vector<T> v{T{}};
    for (T x : a) {
        if (!x) continue;
        if (v.size() == 1 && x < 0) continue;
        if ((v.back() > 0) == (x > 0)) v.back() += x;
        else v.push_back(x);
    }
    if (v.back() < 0) v.pop_back();
    int n = int(v.size())-1;
    v.push_back(T{});
    std::vector<int> l(n+2), r(n+2);
    using Item = std::pair<T,int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    auto push = [&](int i) { q.emplace(v[i] > 0 ? v[i] : -v[i], i); };
    T sum{};
    for (int i = 1; i <= n; ++i) {
        l[i] = i-1;
        r[i] = i+1;
        if (v[i] > 0) sum += v[i];
        push(i);
    }
    std::vector<T> ans(a.size()+1, sum);
    for (int k = (n+1)/2; k; ) {
        auto [loss,i] = q.top();
        q.pop();
        if (l[i] < 0) continue;
        ans[--k] = sum -= loss;
        int x = l[i], y = r[i];
        if (x) l[i] = l[x], l[x] = -1;
        if (y <= n) r[i] = r[y], l[y] = -1;
        int u = l[i], w = r[i];
        if (!x || y > n) {
            r[u] = w;
            l[w] = u;
        } else {
            v[i] = (v[i] + v[x]) + v[y];
            r[u] = l[w] = i;
            push(i);
        }
    }
    return ans;
}
}
#endif
