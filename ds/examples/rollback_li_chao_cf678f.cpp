#include "snippets/rollback_li_chao.hpp"
#include "snippets/time_segment_tree.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    using I = long long;
    using Line = std::pair<I, I>;
    cp::TimeSegmentTree<Line> time(n);
    std::vector<Line> line(n);
    std::vector<int> type(n), end(n, n);
    std::vector<I> x(n), xs;
    for (int i = 0; i < n; ++i) {
        std::cin >> type[i];
        if (type[i] == 1) std::cin >> line[i].first >> line[i].second;
        if (type[i] == 2) {
            int j;
            std::cin >> j;
            end[j - 1] = i;
        }
        if (type[i] == 3) {
            std::cin >> x[i];
            xs.push_back(x[i]);
        }
    }
    for (int i = 0; i < n; i++) {
        if (type[i] == 1) time.add(i, end[i], line[i]);
    }
    cp::RollbackLiChao<true> hull(std::move(xs));
    time.run(
        hull, [](auto &t, Line f) { t.add_line(f.first, f.second); },
        [&](const auto &t, int i) {
            if (type[i] != 3) return;
            if (auto ans = t.get(x[i]))
                std::cout << static_cast<I>(*ans) << '\n';
            else
                std::cout << "EMPTY SET\n";
        });
}
