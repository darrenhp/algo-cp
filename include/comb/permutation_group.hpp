#pragma once
#include "permutation.hpp"
#include <algorithm>
#include <vector>
#include <numeric>
#include <cassert>
#include <utility>

// 置换群稳定子链与成员判断 · 成员查询 O(n²)，构造取决于各层生成元数量
// 置换用 [0,n) 的像数组。f∘g 先 g 后 f。order_factors 按层返回轨道大小，乘积为群阶。适合中小次数，不枚举整个群。
namespace cp {
class PermutationGroup {
    using P = std::vector<int>;
    int n;
    std::vector<std::vector<P>> back;
    bool valid(const P &p) const { return int(p.size()) == n && Permutation::valid(p); }

  public:
    PermutationGroup(int n, std::vector<P> gen) : n(n), back(n, std::vector<P>(n)) {
        P id = Permutation::identity(n);
        for (auto &f : gen)
            assert(valid(f));
        for (int i = 0; i < n; ++i) {
            std::vector<P> rep(n);
            rep[i] = id;
            auto &b = back[i];
            b[i] = id;
            P q{i};
            for (int j = 0; j < int(q.size()); ++j)
                for (auto &f : gen) {
                    int u = q[j], v = f[u];
                    if (!rep[v].empty())
                        continue;
                    rep[v] = Permutation::compose(f, rep[u]);
                    b[v] = Permutation::inverse(rep[v]);
                    q.push_back(v);
                }
            std::vector<P> next;
            std::vector<std::vector<P>> pivot(n, std::vector<P>(n));
            for (int u : q)
                for (auto &f : gen) {
                    auto h = Permutation::compose(b[f[u]], Permutation::compose(f, rep[u]));
                    for (int k = i + 1; k < n; ++k)
                        if (h[k] != k) {
                            auto &t = pivot[k][h[k]];
                            if (t.empty()) {
                                t = Permutation::inverse(h);
                                next.push_back(std::move(h));
                                break;
                            }
                            h = Permutation::compose(t, std::move(h));
                        }
                }
            gen.swap(next);
        }
    }
    bool contains(P p) const {
        if (!valid(p))
            return false;
        for (int i = 0; i < n; ++i) {
            auto &f = back[i][p[i]];
            if (f.empty())
                return false;
            p = Permutation::compose(f, std::move(p));
        }
        return true;
    }
    P order_factors() const {
        P a;
        for (auto &row : back)
            a.push_back(std::ranges::count_if(row, [](auto &x) { return !x.empty(); }));
        return a;
    }
};
} // namespace cp
