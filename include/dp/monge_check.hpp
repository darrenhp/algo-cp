#ifndef CP_DP_MONGE_CHECK_HPP
#define CP_DP_MONGE_CHECK_HPP
#include <utility>

// 四边形不等式反例定位 · n²
// 想用 Monge 优化，先对小实例找出第一处违反不等式的四个区间。
namespace cp {
// cost(l,r) 使用从 0 开始的 [l,r)，返回首个违规位置 {j,i}，无反例返回 {-1,-1}。
template <class Cost>
std::pair<int,int> monge_violation(int n, Cost &&cost) {
    for (int j = 0; j+2 < n; ++j)
        for (int i = j+2; i < n; ++i)
            if (cost(j,i+1) + cost(j+1,i) < cost(j,i) + cost(j+1,i+1))
                return std::pair<int,int>{j,i};
    return {-1,-1};
}
}
#endif
