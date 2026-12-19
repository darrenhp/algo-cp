#include "trees.hpp"
using namespace comb;

int main() {
    int n, m, r;
    std::cin >> n >> m >> r;
    std::vector<int> roots(r); for (int &v : roots) std::cin >> v;
    RootedForests<> graph(n);
    for (int i = 0, u, v; i < m; ++i) {
        std::cin >> u >> v;
        graph.edge(u,v);
    }
    std::cout << graph.fixed(roots) << '\n';
    auto dist = graph.distribution();
    for (int i = 1; i <= n; ++i) std::cout << dist[i] << (i == n ? '\n' : ' ');
}
