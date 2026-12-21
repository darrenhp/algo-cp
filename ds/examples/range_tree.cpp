#include "snippets/range_tree.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    struct Event {
        int type, x, y, r, u;
    };
    std::vector<Event> events(n + q);
    cp::RangeTree<long long> t;
    for (int i = 0; i < n + q; ++i) {
        auto &[type, x, y, r, u] = events[i];
        if (i >= n) std::cin >> type;
        std::cin >> x >> y >> r;
        if (type)
            std::cin >> u;
        else
            t.add_point(x, y);
    }
    t.build();
    for (auto [type, x, y, r, u] : events) {
        if (type)
            std::cout << t.sum(x, r, y, u) << '\n';
        else
            t.add(x, y, r);
    }
}
