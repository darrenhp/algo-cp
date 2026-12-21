#include "strict_chain_2d.hpp"
#include <cassert>
#include <iostream>
#include <random>

struct Point { int x, y; };

int main() {
    using namespace std;
    mt19937 gen(4);
    for (int trial = 0; trial < 3000; ++trial) {
        vector<Point> p(gen() % 30);
        for (auto &[x, y] : p) x = gen() % 9, y = gen() % 9;
        auto before = [](Point a, Point b) { return a.x < b.x && a.y < b.y; };
        auto check = [&](auto &&r) {
            auto ids = cp::strict_chain_2d(r, &Point::x, &Point::y);
            for (int i = 1; i < int(ids.size()); ++i) assert(before(r[ids[i-1]], r[ids[i]]));
            auto sorted = p;
            ranges::sort(sorted, {}, &Point::x);
            vector<int> dp(p.size(), 1);
            int best = 0;
            for (int i = 0; i < int(p.size()); ++i) {
                for (int j = 0; j < i; ++j)
                    if (before(sorted[j], sorted[i])) dp[i] = max(dp[i], dp[j] + 1);
                best = max(best, dp[i]);
            }
            assert(int(ids.size()) == best);
        };
        check(p);
        check(p | views::reverse);
        check(p | views::transform([](Point v) { return v; }));
    }
    vector<int> a{2, 1, 2, 4}, b{5, 1, 3, 4};
    auto ids = cp::strict_chain_2d(views::zip(a, b), [](auto v) { return get<0>(v); },
                                  [](auto v) { return get<1>(v); });
    assert((ids == vector<int>{1, 2, 3}));
    cout << "C++23 ranges passed\n";
}
