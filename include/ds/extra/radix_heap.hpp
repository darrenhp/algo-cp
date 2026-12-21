#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <concepts>
#include <limits>
#include <ranges>
#include <utility>
#include <vector>

// 单调基数堆与按编号减键 · 每个键均摊 O(位宽)
// 按键与最后出队键的最高不同位分桶，取出最低非空桶的最小元素后重新分配该桶。
// 只接收无符号键。新键不小于已经弹出的键。编号从 0 开始。
namespace cp {
// 无符号键。新增键不能小于最近弹出的键。相同键不保证稳定。
template <std::unsigned_integral K, class V = int> struct RadixHeap {
    using P = std::pair<K, V>;
    std::array<std::vector<P>, std::numeric_limits<K>::digits + 1> b;
    K last = 0;
    int n = 0;
    bool empty() const { return !n; }
    int size() const { return n; }
    void push(K k, V v) {
        assert(k >= last);
        b[std::bit_width(K(k ^ last))].emplace_back(k, std::move(v));
        ++n;
    }
    P pop() {
        assert(n);
        if (b[0].empty()) {
            int i = 1;
            while (b[i].empty())
                ++i;
            last = std::ranges::min_element(b[i], {}, &P::first)->first;
            for (auto &p : b[i])
                b[std::bit_width(K(p.first ^ last))].push_back(std::move(p));
            b[i].clear();
        }
        auto p = std::move(b[0].back());
        b[0].pop_back();
        --n;
        return p;
    }
};
// 下标从 0 开始，按编号减小键。每个编号在堆中至多出现一次。
template <std::unsigned_integral K> class IndexedRadixHeap {
    std::array<std::vector<int>, std::numeric_limits<K>::digits + 1> b;
    std::vector<int> pos;
    std::vector<K> key;
    K last = 0;
    int n = 0;
    auto &bucket(K k) { return b[std::bit_width(K(last ^ k))]; }
    void insert(int i) {
        auto &a = bucket(key[i]);
        pos[i] = a.size();
        a.push_back(i);
    }

  public:
    explicit IndexedRadixHeap(int size) : pos(size, -1), key(size) {}
    bool empty() const { return !n; }
    int size() const { return n; }
    bool contains(int i) const { return pos.at(i) >= 0; }
    // 编号 i 从 0 开始。不存在则插入，已有更小或相等的键则忽略。
    void decrease(int i, K k) {
        assert(k >= last);
        if (contains(i)) {
            if (key[i] <= k)
                return;
            auto &a = bucket(key[i]);
            a[pos[i]] = a.back();
            pos[a.back()] = pos[i];
            a.pop_back();
        } else
            ++n;
        key[i] = k;
        insert(i);
    }
    std::pair<K, int> pop() {
        assert(n);
        if (b[0].empty()) {
            int j = 1;
            while (b[j].empty())
                ++j;
            last = key[*std::ranges::min_element(b[j], {}, [&](int i) { return key[i]; })];
            for (int i : b[j])
                insert(i);
            b[j].clear();
        }
        int i = b[0].back();
        b[0].pop_back();
        pos[i] = -1;
        --n;
        return {last, i};
    }
};
} // namespace cp
