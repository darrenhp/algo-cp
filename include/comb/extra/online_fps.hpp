#pragma once
#include <cassert>
#include "../online.hpp"

// 在线形式幂级数运算 · 前 n 项 O(n log² n)，依赖卷积
// 下标从 0 开始，同一对象只做一种运算。分母常数项可逆，exp 输入常数为 0，log 和 pow 为 1。阶数小于模数。
namespace cp {
template <class M = mint> class OnlineFPS {
    Online<M> a, b;
    int n = 0;
    M prev{}, initial{};

  public:
    M div(M x, M y) {
        if (n++ == 0) {
            assert(y != M{});
            initial = y;
            return prev = x / y;
        }
        return prev = (x - a.push(y, prev)) / initial;
    }
    M inv(M x) { return div(M(n == 0), x); }
    M exp(M x) {
        int i = n++;
        if (!i) {
            assert(x == M{});
            return prev = 1;
        }
        return prev = a.push(x * M(i), prev) / M(i);
    }
    M log(M x) {
        int i = n++;
        if (!i) {
            assert(x == M(1));
            return prev = 0;
        }
        M rem = a.push(x, prev);
        prev = M(i) * x - rem;
        return prev / M(i);
    }
    M pow(M x, M k) {
        int i = n++;
        if (!i) {
            assert(x == M(1));
            initial = k;
            return prev = 1;
        }
        assert(k == initial);
        M v = a.push(M(i) * x, prev);
        M w = b.push(x, M(i - 1) * prev);
        return prev = (k * v - w) / M(i);
    }
    M square(M x) { return a.push(x, x); }
};
} // namespace cp
