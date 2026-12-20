#include "dynamic.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <string>
using namespace std;
int main() {
    using Mint = cp::ModInt<1000000007>;
    using Sum = cp::LinearSum2<Mint>;
    using Flip = cp::FlipProduct2<Mint>;
    using M = cp::MinPlus<3, int>;
    mt19937 gen(1609);
    auto rnd = [&](int n) { return int(gen() % n); };
    auto leaf = [](char c) {
        return cp::deletion_step<3>([&](int i) {
            int j = i + (c == "abc"[i]);
            return j == 3 ? -1 : j;
        });
    };
    for (int test = 0; test < 500; ++test) {
        int n = 1 + rnd(10);
        vector<Sum::S> points(n);
        vector<Flip::S> matrices;
        vector<M::S> edits;
        string ab, abc;
        for (auto &p : points) {
            p = {rnd(100), rnd(100)};
            ab += "AB"[rnd(2)];
            abc += "abc"[rnd(3)];
            matrices.push_back({1, ab.back() == 'A', ab.back() == 'B', 1});
            edits.push_back(leaf(abc.back()));
        }
        cp::LazySegTree<Sum> sums(points);
        cp::LazySegTree<Flip> flips(matrices);
        cp::SegTree<M> machine(edits);
        for (int t = 0; t < 40; ++t) {
            int l = rnd(n), r = l + 1 + rnd(n - l);
            if (t % 2 == 0) {
                Sum::F f{rnd(5), rnd(5), rnd(5), rnd(5)};
                sums.apply(l, r, f);
                flips.apply(l, r, true);
                for (int i = l; i < r; ++i) {
                    points[i] = f(points[i]);
                    ab[i] = ab[i] == 'A' ? 'B' : 'A';
                }
                abc[l] = "abc"[rnd(3)];
                machine.set(l, leaf(abc[l]));
            } else {
                Sum::S total{}, point = {7, 3};
                for (int i = l; i < r; ++i) {
                    total.first += points[i].first;
                    total.second += points[i].second;
                    if (ab[i] == 'A')
                        point.first += point.second;
                    else
                        point.second += point.first;
                }
                assert(sums.prod(l, r) == total);
                assert(flips.prod(l, r)({7, 3}) == point);
                auto cost = machine.prod(l, r)[0];
                int best = r - l;
                for (int s = 0; s < (1 << (r - l)); ++s) {
                    int j = 0;
                    for (int i = l; i < r && j < 3; ++i)
                        if ((s >> (i - l) & 1) && abc[i] == "abc"[j])
                            ++j;
                    if (j < 3)
                        best = min(best, r - l - __builtin_popcount(s));
                }
                assert(*min_element(cost.begin(), cost.end()) == best);
            }
        }
    }
    cout << "500 dynamic transition rounds passed\n";
}
