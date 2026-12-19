#include "graph_count.hpp"
using namespace comb;

int main() {
    int n, m, s, t;
    std::cin >> n >> m >> s >> t;
    GraphCount<>::Edges edges(m); for (auto &[u,v] : edges) std::cin >> u >> v;
    std::cout << GraphCount<>::trails(n,edges,s,t) << '\n';
}
