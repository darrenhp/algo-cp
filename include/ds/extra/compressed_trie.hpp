#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <concepts>
#include <cstdint>
#include <limits>
#include <utility>
#include <vector>

// 压缩 01 Trie · 单次 O(B)，空间 O(累计插入次数)
// 无符号整数，重复值分别计数。k 从 0 开始，kth_xor 返回异或结果。删除不回收节点。
namespace cp {
template <std::unsigned_integral U = std::uint64_t> class CompressedTrie {
    struct Node {
        U key;
        int bit = -1, n = 1, c[2]{};
    };
    std::vector<Node> t{{0, -1, 0}};
    int root = 0;
    int side(int x, U v) const { return v >> t[x].bit & 1; }
    int leaf(U v) const {
        int x = root;
        while (t[x].bit >= 0)
            x = t[x].c[side(x, v)];
        return x;
    }

  public:
    int size() const { return t[root].n; }
    int count(U v) const {
        int x = leaf(v);
        return t[x].key == v ? t[x].n : 0;
    }
    void insert(U v) {
        if (!root) {
            root = t.size();
            t.push_back({v});
            return;
        }
        int bit = int(std::bit_width(U(v ^ t[leaf(v)].key))) - 1;
        int x = root, p = 0, d = 0;
        while (t[x].bit > bit) {
            ++t[x].n;
            p = x;
            d = side(x, v);
            x = t[x].c[d];
        }
        if (bit < 0) {
            ++t[x].n;
            return;
        }
        int y = t.size();
        t.push_back({v});
        Node a{v, bit, t[x].n + 1};
        int b = v >> bit & 1;
        a.c[b] = y;
        a.c[1 - b] = x;
        t.push_back(a);
        if (p)
            t[p].c[d] = y + 1;
        else
            root = y + 1;
    }
    bool erase_one(U v) {
        if (!count(v))
            return false;
        int *p = &root;
        while (t[*p].bit >= 0) {
            auto &u = t[*p];
            int d = side(*p, v);
            if (t[u.c[d]].n == 1) {
                *p = u.c[1 - d];
                return true;
            }
            --u.n;
            p = &u.c[d];
        }
        if (!--t[*p].n)
            *p = 0;
        return true;
    }
    U kth_xor(U v, int k) const {
        assert(0 <= k && k < size());
        int x = root;
        while (t[x].bit >= 0) {
            int b = side(x, v), n = t[t[x].c[b]].n;
            if (k >= n) {
                k -= n;
                b ^= 1;
            }
            x = t[x].c[b];
        }
        return t[x].key ^ v;
    }
    // 统计 (key xor v) < limit 的元素个数，重数计入。跳过的高位由创建分支时的代表值补齐。
    int count_less_xor(U v, __uint128_t limit) const {
        if (limit > std::numeric_limits<U>::max()) return size();
        int x = root, count = 0;
        while (x) {
            const auto &a = t[x];
            U value = a.key ^ v;
            if (a.bit < 0 || int(std::bit_width(U(value ^ U(limit)))) > a.bit+1)
                return count + (value < limit ? a.n : 0);
            int first = side(x, v), bit = side(x, U(limit));
            if (bit) count += t[a.c[first]].n;
            x = a.c[first ^ bit];
        }
        return count;
    }
    // 返回 {是否存在,异或后的值}，允许值域上端点。不存在时第二项为 0。
    std::pair<bool,U> lower_bound_xor(U v, U from) const {
        int k = count_less_xor(v, from);
        return {k < size(), k < size() ? kth_xor(v,k) : U{}};
    }
    std::pair<bool,U> floor_xor(U v, U to) const {
        int k = count_less_xor(v, __uint128_t(to)+1);
        return {k > 0, k ? kth_xor(v,k-1) : U{}};
    }
    // 按键升序枚举不同值及其重数。遍历期间不修改树。
    void each(auto visit) const {
        auto walk = [&](auto &&self, int x) -> void {
            if (!x) return;
            if (t[x].bit < 0) visit(t[x].key,t[x].n);
            else {
                self(self,t[x].c[0]);
                self(self,t[x].c[1]);
            }
        };
        walk(walk,root);
    }
    U min_xor(U v) const { return kth_xor(v, 0); }
    U max_xor(U v) const { return kth_xor(v, size() - 1); }
};
} // namespace cp
