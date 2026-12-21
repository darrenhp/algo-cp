#include "snippets/parallel_first_true.hpp"
#include "snippets/unionfind.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, q;
    std::cin >> n >> m;
    std::vector<std::pair<int, int>> edges(m);
    for (auto &[a, b] : edges)
        std::cin >> a >> b;
    std::cin >> q;
    struct Query {
        int x, y, z;
    };
    std::vector<Query> queries(q);
    for (auto &[x, y, z] : queries)
        std::cin >> x >> y >> z;
    cp::UnionFind d;
    auto ans = cp::parallel_first_true(
        m, q, [&] { d = cp::UnionFind(n + 1); },
        [&](int i) {
            auto [a, b] = edges[i];
            d.unite(a, b);
        },
        [&](int i) {
            auto [x, y, z] = queries[i];
            return d.count(x) + (d.same(x, y) ? 0 : d.count(y)) >= z;
        });
    for (int t : ans)
        std::cout << t << '\n';
}
