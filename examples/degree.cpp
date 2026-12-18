#include "trees.hpp"
using namespace comb;

int main() {
    int n, m, k;
    std::cin >> n >> m >> k;
    std::vector<std::pair<int, int>> edges(m);
    for (auto &[u, v] : edges) std::cin >> u >> v;
    auto by_degree = Trees<>::degree_distribution(n, edges);
    std::cout << by_degree[k] << std::endl;
}
