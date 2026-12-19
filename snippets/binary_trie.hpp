#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

// CUT begin
namespace cp {

// 01 字典树 · O(B) · hitonanode/cplib-cpp/data_structure/binary_trie.hpp
// B 默认取非负值的有效位数，键非负且小于 2^B。erase 删除该键全部副本。
// erase_one(x) 仅删一个副本，size() 包含重复键。
// cp::BinaryTrie<int> t(8);
// t.insert(5);
// t.insert(2);
// assert(t.xor_min(4) == 1 && t.count_less_xor(4, 3) == 1);
template <class Int, class Count = int> struct BinaryTrie {
    static constexpr int digits = std::numeric_limits<Int>::digits;
    int maxD;
    bool fits(Int x) const { return x >= 0 && (maxD == digits || (x >> maxD) == 0); }
    std::vector<Count> deg, subtree_sum;
    std::vector<int> ch0, ch1, par;

    int _new_node(int id_par) {
        deg.emplace_back(Count());
        subtree_sum.emplace_back(Count());
        ch0.emplace_back(-1);
        ch1.emplace_back(-1);
        par.emplace_back(id_par);
        return (int)ch0.size() - 1;
    }

    BinaryTrie(int bits = digits) : maxD(bits) {
        assert(0 <= bits && bits <= digits);
        _new_node(-1);
    }

    // Return index of x.
    // Create nodes to locate x if needed.
    int _get_create_index(Int x) {
        assert(fits(x));
        int now = 0;
        for (int d = maxD - 1; d >= 0; --d) {
            bool bit = (x >> d) & 1;
            int nxt = bit ? ch1[now] : ch0[now];
            if (nxt == -1) {
                nxt = _new_node(now);
                if (bit)
                    ch1[now] = nxt;
                else
                    ch0[now] = nxt;
            }
            now = nxt;
        }
        return now;
    }

    // Return node index of x.
    // Return -1 if x is not in trie.
    int _get_index(Int x) const {
        assert(fits(x));
        int now = 0;
        for (int d = maxD - 1; d >= 0; --d) {
            now = ((x >> d) & 1) ? ch1[now] : ch0[now];
            if (now == -1) return -1;
        }
        return now;
    }

    // insert x
    void insert(Int x, Count c = Count(1)) {
        int now = _get_create_index(x);
        deg[now] += c;
        while (now >= 0) {
            subtree_sum[now] += c;
            now = par[now];
        }
    }

    Count size() const { return subtree_sum[0]; }
    bool erase_one(Int x) {
        int p = _get_index(x);
        if (p < 0 || !deg[p]) return false;
        --deg[p];
        for (; p >= 0; p = par[p])
            --subtree_sum[p];
        return true;
    }
    // delete x if exists
    void erase(Int x) {
        int now = _get_index(x);
        if (now >= 0 and deg[now] != 0) {
            Count r = deg[now];
            deg[now] = 0;
            while (now >= 0) {
                subtree_sum[now] -= r;
                now = par[now];
            }
        }
    }

    Count count(Int x) const {
        int now = _get_index(x);
        return now == -1 ? Count() : deg[now];
    }

    bool contains(Int x) const { return count(x) > Count(); }

    // 按 x ^ y 从小到大排序，k 从 0 开始，返回异或值。
    Int kth_xor(Int x, Count k) const {
        assert(fits(x) && 0 <= k && k < size());
        int p = 0;
        Int result = 0;
        for (int d = maxD - 1; d >= 0; --d) {
            bool bit = (x >> d) & 1;
            int same = bit ? ch1[p] : ch0[p];
            Count cnt = same == -1 ? Count() : subtree_sum[same];
            if (k < cnt) {
                p = same;
            } else {
                k -= cnt;
                result |= Int(1) << d;
                p = bit ? ch0[p] : ch1[p];
            }
        }
        return result;
    }
    Int min_xor(Int x) const { return kth_xor(x, 0); }
    Int max_xor(Int x) const { return kth_xor(x, size() - 1); }
    // 兼容旧接口，空树时返回转换为 Int 的 -1。
    Int xor_min(Int x) const { return size() ? min_xor(x) : Int(-1); }

    // Count elements y such that x ^ y < thres
    template <class Limit> Count count_less_xor(Int x, Limit limit) const {
        assert(fits(x));
        if (limit <= 0) return Count();
        std::uintmax_t thres = limit;
        if (int(std::bit_width(thres)) > maxD) return size();
        Count ret = Count();
        int now = 0;

        for (int d = maxD - 1; d >= 0; d--) {
            if (now == -1) break;

            const bool bit_x = (x >> d) & 1;

            if ((thres >> d) & 1) {
                const int child = bit_x ? ch1[now] : ch0[now];
                if (child != -1) ret += subtree_sum[child];

                now = bit_x ? ch0[now] : ch1[now];
            } else {
                now = bit_x ? ch1[now] : ch0[now];
            }
        }

        return ret;
    }
};
/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

} // namespace cp
