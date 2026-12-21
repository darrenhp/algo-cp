#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <optional>
#include <random>
#include <vector>

namespace cp {
// 约瑟夫环，返回从 0 开始的幸存者下标。
inline int josephus(int n, long long k) {
    assert(n > 0 && k > 0);
    long long r = 0;
    for (long long i = 2; i <= n; ++i) r = (r + k%i)%i;
    return r;
}

// 严格超过一半的元素。空数组和不存在时返回空。
template <class T> std::optional<T> majority(const std::vector<T> &a) {
    int balance = 0;
    const T *candidate = nullptr;
    for (const auto &x : a) {
        if (balance == 0) candidate = &x;
        balance += x == *candidate ? 1 : -1;
    }
    if (!balance || std::count(a.begin(),a.end(),*candidate) <= int(a.size()/2))
        return std::nullopt;
    return *candidate;
}

// 全 1 最大矩形面积。逐行更新直方图，每列入栈一次。
inline long long max_rectangle(const std::vector<std::vector<int>> &grid) {
    if (grid.empty()) return 0;
    int m = grid[0].size();
    std::vector<int> h(m+1);
    long long best = 0;
    for (const auto &row : grid) {
        assert(int(row.size()) == m);
        std::vector<int> stack;
        for (int i = 0; i <= m; ++i) {
            if (i < m) h[i] = row[i] ? h[i]+1 : 0;
            while (!stack.empty() && h[stack.back()] >= h[i]) {
                int height = h[stack.back()];
                stack.pop_back();
                int l = stack.empty() ? 0 : stack.back()+1;
                best = std::max(best,1LL*height*(i-l));
            }
            stack.push_back(i);
        }
    }
    return best;
}

// 模拟退火求最小值。next(x,temperature,rng) 生成可行邻居。
template <class State, class Cost, class Next, class RNG>
State anneal(State x, Cost cost, Next next, RNG &rng, int steps, double t, double decay) {
    assert(t > 0 && decay > 0 && decay <= 1);
    State best = x;
    double now = cost(x), low = now;
    std::uniform_real_distribution<double> uniform(0,1);
    for (int i = 0; i < steps && t > 0; ++i, t *= decay) {
        State y = next(x,t,rng);
        double v = cost(y);
        if (v <= now || uniform(rng) < std::exp((now-v)/t)) {
            x = y;
            now = v;
            if (v < low) { low = v; best = x; }
        }
    }
    return best;
}
}
