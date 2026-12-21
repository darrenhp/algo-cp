#include "snippets/optimization/maximum_independent_set.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <iostream>
#include <vector>

// Exhaust all labelled simple graphs with at most seven vertices.
// induced[s] encodes the complete graph on s in the same edge order as graph.
int main() {
    for (int n = 0; n <= 7; ++n) {
        unsigned graphs = 1u << (n * (n - 1) / 2);
        std::vector<unsigned> induced(1u << n);
        for (unsigned s = 0; s < induced.size(); ++s) {
            int id = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j, ++id)
                    if ((s >> i & 1) && (s >> j & 1)) induced[s] |= 1u << id;
        }
        for (unsigned graph = 0; graph < graphs; ++graph) {
            cp::MaximumIndependentSet<> g(n);
            int id = 0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j, ++id)
                    if (graph >> id & 1) g.add(i, j);
            int best = 0;
            for (unsigned s = 0; s < induced.size(); ++s)
                if (!(induced[s] & graph)) best = std::max(best, std::popcount(s));
            assert(g.work() == best && int(g.ret.count()) == best);
            assert(!(induced.at(g.ret.to_ulong()) & graph));
        }
        std::cout << n << " vertices: " << graphs << " passed\n";
    }
}
