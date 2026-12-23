#pragma once
#include <vector>
#include <algorithm>
#include <cmath>
#include <utility>
#include <cassert>
// 区间线性加与最小值 · 修改与查询 O(√n log n)
// 下标 0 基，操作区间 [l,r)，查询非空。返回最小纵坐标及任一对应下标。允许负斜率，坐标和累积标记绝对值不超过 10¹⁸。
namespace cp {
class RangeLinearMin {
    using T = long long;
    using W = __int128;
    using Point = std::pair<T, T>;
    struct Block {
        int l, r;
        T a = 0, b = 0;
        std::vector<int> h;
    };
    std::vector<Point> p;
    std::vector<Block> blocks;
    int width;
    T value(const Block &d, int i) const { return W(d.a) * p[i].first + d.b + p[i].second; }
    void push(Block &d) {
        for (int i = d.l; i < d.r; i++)
            p[i].second = value(d, i);
        d.a = d.b = 0;
    }
    void build(Block &d) {
        auto &h = d.h;
        h.clear();
        for (int i = d.l; i < d.r; i++)
            h.push_back(i);
        std::ranges::sort(h, [&](int i, int j) { return p[i] < p[j]; });
        int k = 0;
        for (int i : h) {
            auto [x, y] = p[i];
            if (k && p[h[k - 1]].first == x)
                continue;
            while (k >= 2) {
                auto [u, v] = p[h[k - 2]];
                auto [s, t] = p[h[k - 1]];
                if (W(s - u) * (y - v) > W(t - v) * (x - u))
                    break;
                k--;
            }
            h[k++] = i;
        }
        h.resize(k);
    }

  public:
    explicit RangeLinearMin(std::vector<Point> points)
        : p(std::move(points)), width(1 + int(std::sqrt(p.size()))) {
        for (int i = 0; i < int(p.size()); i += width) {
            blocks.push_back({i, std::min(i + width, int(p.size())), 0, 0, {}});
            build(blocks.back());
        }
    }
    Point get(int i) const { return {p[i].first, value(blocks[i / width], i)}; }
    void set(int i, T x, T y) {
        auto &d = blocks[i / width];
        push(d);
        p[i] = {x, y};
        build(d);
    }
    void add(int l, int r, T a, T b) {
        for (auto &d : blocks) {
            if (d.l >= r || d.r <= l)
                continue;
            if (l <= d.l && d.r <= r) {
                d.a += a;
                d.b += b;
                continue;
            }
            push(d);
            for (int i = std::max(l, d.l); i < std::min(r, d.r); i++)
                p[i].second = W(a) * p[i].first + p[i].second + b;
            build(d);
        }
    }
    std::pair<T, int> minimum(int l, int r) const {
        assert(0 <= l && l < r && r <= int(p.size()));
        std::pair<T, int> ans{get(l).second, l};
        for (const auto &d : blocks) {
            if (d.l >= r || d.r <= l)
                continue;
            auto take = [&](int i) { ans = std::min(ans, std::pair{value(d, i), i}); };
            if (l <= d.l && d.r <= r) {
                int a = 0, b = int(d.h.size()) - 1;
                while (a < b) {
                    int m = (a + b) / 2;
                    if (value(d, d.h[m]) <= value(d, d.h[m + 1]))
                        b = m;
                    else
                        a = m + 1;
                }
                take(d.h[a]);
            } else
                for (int i = std::max(l, d.l); i < std::min(r, d.r); i++)
                    take(i);
        }
        return ans;
    }
};
} // namespace cp
