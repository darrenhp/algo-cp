#define PROBLEM "https://judge.yosupo.jp/problem/manhattanmst"
// 生成八个方向的候选边并求最小生成树，先输出总权重再逐条输出端点。
#include "../../../../include/geometry/manhattan.hpp"
int main() {
    int n;
    std::cin >> n;
    geo::Polygon<long long> p(n);
    for (auto &q : p)
        std::cin >> q;
    auto edges = geo::manhattan_mst(p);
    long long sum = 0;
    for (auto e : edges)
        sum += std::get<0>(e);
    std::cout << sum << '\n';
    for (auto [w, i, j] : edges)
        std::cout << i << " " << j << '\n';
}
