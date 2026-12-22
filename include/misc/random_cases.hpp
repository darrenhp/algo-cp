#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "contest_random.hpp"

// 随机图、矩阵、括号与简单多边形 · 图 O(m log(n+m))，其余与输出规模线性相关
// 顶点、行列从 0 开始，数值区间两端均含。图为无向简单图，括号、多边形与树不保证均匀。矩阵元素与中间结果需在 long long 范围内。
namespace cp {
struct RandomCases : Sampler {
    using Sampler::Sampler;
    using Edges = std::vector<std::pair<int, int>>;
    using Grid = std::vector<std::vector<long long>>;
    long long integer(long long from, long long to) {
        assert(from <= to);
        return std::uniform_int_distribution<long long>(from, to)(rng);
    }
    std::string brackets(int n) {
        assert(n >= 0);
        std::string s;
        int open = 0;
        while (n || open) {
            if (n && (!open || integer(0, 1))) {
                --n;
                ++open;
                s += '(';
            } else {
                --open;
                s += ')';
            }
        }
        return s;
    }
    Edges tree(int n) {
        assert(n > 0);
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        std::shuffle(p.begin(), p.end(), rng);
        Edges e;
        for (int i = 1; i < n; ++i)
            e.emplace_back(p[i], p[integer(0, i - 1)]);
        return e;
    }
    Edges graph(int n, int m) {
        auto start = [](long long v) { return v * (v - 1) / 2; };
        assert(n >= 0 && m >= 0 && m <= start(n));
        std::set<long long> id;
        for (long long i = start(n) - m; i < start(n); ++i)
            if (!id.insert(integer(0, i)).second)
                id.insert(i);
        Edges e;
        for (auto x : id) {
            int l = 1, r = n;
            while (l + 1 < r) {
                int v = std::midpoint(l, r);
                if (start(v) <= x)
                    l = v;
                else
                    r = v;
            }
            e.emplace_back(x - start(l), l);
        }
        std::shuffle(e.begin(), e.end(), rng);
        return e;
    }
    Grid matrix(int n, int m, long long from, long long to) {
        assert(n >= 0 && m >= 0);
        Grid a(n, std::vector<long long>(m));
        for (auto &r : a)
            for (auto &x : r)
                x = integer(from, to);
        return a;
    }
    Grid monge(int n, int m, long long bound = 100) {
        assert(bound >= 0);
        auto a = matrix(n, m, 0, bound);
        for (int i = 1; i < n; ++i)
            for (int j = 1; j < m; ++j)
                a[i][j] = a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1] - a[i][j];
        return a;
    }
    // 逆时针，可有连续共线点，不重复起点。
    Edges polygon(int n, int height = 100) {
        assert(n >= 3 && height > 0);
        Edges a{{0, 0}}, b;
        for (int i = 1; i < n - 1; ++i) {
            int h = integer(1, height);
            if (integer(0, 1))
                a.emplace_back(i, -h);
            else
                b.emplace_back(i, h);
        }
        a.emplace_back(n - 1, 0);
        a.insert(a.end(), b.rbegin(), b.rend());
        return a;
    }
};
} // namespace cp
