#pragma once
#include <array>
#include <functional>
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <utility>

namespace cp {
// M::op(left,right) 按区间从左到右合并；M::e() 表示空段。
// using M = cp::AffineMonoid<>;
// assert(M::op({2, 1}, {3, 4})(5) == 37);
template <class T> struct SumMonoid {
    using S = T;
    static S op(S a, S b) { return a + b; }
    static S e() { return S{}; }
};
template <class T> struct XorMonoid {
    using S = T;
    static S e() { return T{}; }
    static S op(S a, S b) { return a ^ b; }
};
template <class T> struct MinMaxMonoid {
    using S = std::pair<T, T>;
    static S leaf(T x) { return {x, x}; }
    static S e() { return {std::numeric_limits<T>::max(), std::numeric_limits<T>::lowest()}; }
    static S op(S a, S b) { return {std::min(a.first, b.first), std::max(a.second, b.second)}; }
};
template <class T> struct MaxMonoid {
    using S = T;
    static S op(S a, S b) { return a < b ? b : a; }
    static S e() { return std::numeric_limits<S>::lowest(); }
};
template <class T> struct MinMonoid {
    using S = T;
    static S op(S a, S b) { return a < b ? a : b; }
    static S e() { return std::numeric_limits<S>::max(); }
};
// 非负整数，空段为 0。
template <class T> struct GcdMonoid {
    using S = T;
    static S e() { return 0; }
    static S op(S a, S b) { return std::gcd(a, b); }
};
// 非空最大子段和。空段只用作合并单位元。
template <class T = long long> struct MaxSubarrayMonoid {
    struct S {
        T sum, pref, suff, best;
        bool empty;
    };
    static S e() { return {0, 0, 0, 0, true}; }
    static S leaf(T x) { return {x, x, x, x, false}; }
    static S op(S a, S b) {
        if (a.empty) return b;
        if (b.empty) return a;
        return {a.sum + b.sum, std::max(a.pref, a.sum + b.pref), std::max(b.suff, b.sum + a.suff),
                std::max({a.best, b.best, a.suff + b.pref}), false};
    }
};
template <int Mod = 998244353> struct AffineMonoid {
    static_assert(Mod > 1);
    // 系数及输入均为 [0,Mod) 内的整数。
    struct S {
        int a = 1, b = 0;
        int operator()(int x) const { return (1LL * a * x + b) % Mod; }
        bool operator==(const S &) const = default;
    };
    static S e() { return {}; }
    static S op(S f, S g) { return {int(1LL * g.a * f.a % Mod), g(f.b)}; }
};
template <class M> struct ReverseMonoid {
    using S = typename M::S;
    static S e() { return M::e(); }
    static S op(S a, S b) { return M::op(b, a); }
};
template <class L, class R> struct ProductMonoid {
    using S = std::pair<typename L::S, typename R::S>;
    static S e() { return {L::e(), R::e()}; }
    static S op(S a, S b) { return {L::op(a.first, b.first), R::op(a.second, b.second)}; }
};
struct BracketMonoid {
    struct S {
        int open, close;
        bool balanced() const { return open == 0 && close == 0; }
    };
    static S e() { return {}; }
    static S leaf(char c) {
        assert(c == '(' || c == ')');
        return {c == '(', c == ')'};
    }
    static S op(S l, S r) {
        int pairs = std::min(l.open, r.close);
        return {l.open + r.open - pairs, l.close + r.close - pairs};
    }
};

// 只需要聚合的容器共用空标记。
namespace detail {
template <class M> struct PlainAction {
    using S = typename M::S;
    struct F {
        bool operator==(const F &) const = default;
    };
    static S e() { return M::e(); }
    static S op(S a, S b) { return M::op(a, b); }
    static S initial(long long, long long) { return M::e(); }
    static F id() { return {}; }
    static F composition(F, F) { return {}; }
    static S mapping(F, S x) { return x; }
};
}

// 取不同键的前两名，默认取小，改用 std::greater<T> 取大。同分按首次取得该分数的顺序。
// 参考并致谢 maspypy/library/ds/monoid/min2.hpp 与 max2.hpp。
template <class T, class Key = int, class Better = std::less<T>> struct TopTwoMonoid {
    struct S {
        std::array<std::pair<T, Key>, 2> best{};
        int size = 0;
    };
    static S e() { return {}; }
    static S leaf(T value, Key key) {
        S a;
        a.best[0] = {value, key};
        a.size = 1;
        return a;
    }
    static S op(S a, const S &b) {
        for (int j = 0; j < b.size; ++j) {
            auto x = b.best[j];
            int i = 0;
            while (i < a.size && a.best[i].second != x.second)
                ++i;
            if (i == 2)
                i = 1;
            if (i < a.size && !Better{}(x.first, a.best[i].first))
                continue;
            a.best[i] = x;
            if (i == a.size)
                ++a.size;
            if (i && Better{}(x.first, a.best[0].first))
                std::swap(a.best[0], a.best[1]);
        }
        return a;
    }
};
}
