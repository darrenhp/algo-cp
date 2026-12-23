#pragma once
#include <algorithm>
#include <array>
#include <map>
#include <vector>
#include <cassert>

// 零压缩决策图与集合族运算 · 二元操作至多访问两图节点数乘积个状态，每次查表 O(log S)
// 层号为非负整数，节点编号只在本实例内有效。0 表示空族，1 表示只含空集。node 的两个孩子层号必须更小。count 的结果类型自行保证容量。
namespace cp {
class Zdd {
    struct Node {
        int level, lo, hi;
    };
    std::vector<Node> v{{-1, 0, 0}, {-1, 1, 0}};
    std::map<std::array<int, 3>, int> ids, memo;
    int merge(int op, int a, int b) {
        if (!a || !b) {
            if (op == 0 || op == 3)
                return a + b;
            if (op == 2)
                return a;
            return 0;
        }
        if (a == 1 && b == 1)
            return op != 2 && op != 3;
        std::array key{op, a, b};
        if (auto it = memo.find(key); it != memo.end())
            return it->second;
        int k = std::max(v[a].level, v[b].level);
        auto split = [&](int i) { return v[i].level == k ? v[i] : Node{k, i, 0}; };
        auto x = split(a), y = split(b);
        int l = x.lo, h = x.hi, r = y.lo, s = y.hi;
        if (op == 4)
            s = unite(r, s);
        if (op == 5)
            r = unite(r, s);
        int lo = merge(op, l, r), hi = merge(op, h, s);
        return memo[key] = node(k, lo, hi);
    }
    int edit(int a, int k, int mode) {
        Node x = v[a];
        if (x.level < k)
            return mode == 0 ? node(k, 0, a) : mode == 1 ? 0 : a;
        if (x.level == k)
            return mode == 0 ? node(k, x.hi, x.lo) : mode == 1 ? x.hi : x.lo;
        std::array key{6 + mode, a, k};
        if (auto it = memo.find(key); it != memo.end())
            return it->second;
        int l = edit(x.lo, k, mode), r = edit(x.hi, k, mode);
        return memo[key] = node(x.level, l, r);
    }

  public:
    int node(int k, int lo, int hi) {
        assert(k >= 0 && v.at(lo).level < k && v.at(hi).level < k);
        if (!hi)
            return lo;
        auto [it, fresh] = ids.try_emplace(std::array{k, lo, hi}, int(v.size()));
        if (fresh)
            v.push_back({k, lo, hi});
        return it->second;
    }
    int unite(int a, int b) { return merge(0, a, b); }
    int intersect(int a, int b) { return merge(1, a, b); }
    int difference(int a, int b) { return merge(2, a, b); }
    int symmetric_difference(int a, int b) { return merge(3, a, b); }
    // 保留 a 中包含 b 中某集合、或被 b 中某集合包含的成员。
    int supersets(int a, int b) { return merge(4, a, b); }
    int subsets(int a, int b) { return merge(5, a, b); }
    int toggle(int a, int k) { return edit(a, k, 0); }
    // 保留是否含 k 符合要求的成员，并从结果中去掉 k。
    int select(int a, int k, bool present) { return edit(a, k, present ? 1 : 2); }
    template <class T = long long> T count(int a) const {
        if (a < 2)
            return T(a);
        std::vector<T> dp(a + 1);
        dp[1] = 1;
        for (int i = 2; i <= a; ++i)
            dp[i] = dp[v[i].lo] + dp[v[i].hi];
        return dp[a];
    }
};
} // namespace cp
