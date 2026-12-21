#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// Stern–Brocot 树与有理逼近 · 按连续方向压缩路径
// 用相邻分数的中介数逐步夹逼，连续同向移动合并为一步。
// 逼近同时限制分子和分母，1/0 表示正无穷。路径编码输入正有理数。
// 参考并致谢 hitonanode/cplib-cpp/number/rational_approximation.hpp
// 参考并致谢 hitonanode/cplib-cpp/number/stern_brocot_tree.hpp
namespace cp {
template <class Int>
std::pair<std::pair<Int, Int>, std::pair<Int, Int>> rational_approximation(Int N, Int num, Int den) {
    assert(N >= 1);
    assert(num >= 0);
    assert(den >= 0);
    assert(num > 0 or den > 0);

    if (num == Int(0))
        return {{Int(0), Int(1)}, {Int(0), Int(1)}};
    if (den == Int(0))
        return {{Int(1), Int(0)}, {Int(1), Int(0)}};

    Int p = 0, q = 1, r = 1, s = 0;

    bool is_left = false;
    while (true) {
        Int max_steps = num / den;

        if (is_left) {

            if (p > Int(0))
                max_steps = std::min(max_steps, (N - r) / p);
            max_steps = std::min(max_steps, (N - s) / q);

            r += max_steps * p;
            s += max_steps * q;
        } else {

            max_steps = std::min(max_steps, (N - p) / r);
            if (s > Int(0))
                max_steps = std::min(max_steps, (N - q) / s);

            p += max_steps * r;
            q += max_steps * s;
        }

        if (is_left and !max_steps)
            break;

        num -= max_steps * den;

        if (num == Int(0)) {
            if (is_left) {
                return {{r, s}, {r, s}};
            } else {
                return {{p, q}, {p, q}};
            }
        }

        std::swap(num, den);
        is_left = !is_left;
    }

    return {{p, q}, {r, s}};
}

namespace SternBrocotTree {

using T = long long;

struct Node {

    T p = 0, q = 1, r = 1, s = 0;

    T num() const { return p + r; }
    T den() const { return q + s; }
};

enum class Direction { Left, Right };

struct Move {
    Direction dir;
    T steps;
};

inline Node apply(Node node, const Move &mv) {
    if (mv.dir == Direction::Left) {
        node.r += node.p * mv.steps;
        node.s += node.q * mv.steps;
    } else {
        node.p += node.r * mv.steps;
        node.q += node.s * mv.steps;
    }
    return node;
}

inline std::vector<Move> encode_path(T num, T den) {
    std::vector<Move> ret;
    bool left = false;

    while (num != den) {
        T steps = num / den;
        if (den * steps == num)
            --steps;
        num -= steps * den;
        if (steps)
            ret.push_back({left ? Direction::Left : Direction::Right, steps});

        std::swap(num, den);
        left = !left;
    }

    return ret;
}

inline Node decode_path(const std::vector<Move> &path) {
    Node ret{0, 1, 1, 0};
    for (const Move &mv : path)
        ret = apply(ret, mv);

    return ret;
}

inline std::vector<Move> lca_path(const std::vector<Move> &path1, const std::vector<Move> &path2) {
    std::vector<Move> ret_path;

    int i1 = 0, i2 = 0;
    T step1 = path1.empty() ? 0 : path1.front().steps;
    T step2 = path2.empty() ? 0 : path2.front().steps;

    while (i1 < (int)path1.size() and i2 < (int)path2.size()) {
        if (!step1) {
            ++i1;
            if (i1 < (int)path1.size())
                step1 = path1.at(i1).steps;
        } else if (!step2) {
            ++i2;
            if (i2 < (int)path2.size())
                step2 = path2.at(i2).steps;
        } else {
            if (path1.at(i1).dir != path2.at(i2).dir)
                break;
            T steps = std::min(step1, step2);
            step1 -= steps;
            step2 -= steps;

            if (ret_path.empty() or ret_path.back().dir != path1.at(i1).dir) {
                Move move{path1.at(i1).dir, steps};
                ret_path.push_back(move);
            } else {
                ret_path.back().steps += steps;
            }
        }
    }

    return ret_path;
}

} // namespace SternBrocotTree
} // namespace cp
