#pragma once
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// 加入 value[y]-value[x]=w。冲突计入历史，若要拒绝该条约束，回退到加入前的快照。
// cp::RollbackWeightedDSU<> d(3);
// d.merge(0, 1, 4);
// int s = d.snapshot();
// d.merge(1, 2, -1);
// assert(d.diff(0, 2).second == 3);
// d.rollback(s);
template <class T = long long> class RollbackWeightedDSU {
    struct Change {
        int child, size;
    };
    std::vector<int> parent;
    std::vector<T> delta;
    std::vector<Change> history;
    int conflicts = 0;
    std::pair<int, T> locate(int x) const {
        assert(0 <= x && x < int(parent.size()));
        T val{};
        while (parent[x] >= 0) {
            val = val + delta[x];
            x = parent[x];
        }
        return {x, val};
    }

  public:
    explicit RollbackWeightedDSU(int n) : parent(n, -1), delta(n) {}
    int find(int x) const { return locate(x).first; }
    bool valid() const { return !conflicts; }
    int snapshot() const { return int(history.size()); }
    // 点从 0 开始，返回 {是否连通, 势能[y] - 势能[x]}。
    std::pair<bool, T> diff(int x, int y) const {
        auto [a, u] = locate(x);
        auto [b, v] = locate(y);
        if (a != b) return {false, T{}};
        return {true, v - u};
    }
    bool merge(int x, int y, T w) {
        auto [a, u] = locate(x);
        auto [b, v] = locate(y);
        if (a == b) {
            if (v - u == w) return true;
            ++conflicts;
            history.push_back({-1, 0});
            return false;
        }
        T gap = w + u - v;
        if (parent[a] > parent[b]) {
            std::swap(a, b);
            gap = T{} - gap;
        }
        history.push_back({b, parent[b]});
        parent[a] += parent[b];
        parent[b] = a;
        delta[b] = gap;
        return true;
    }
    void rollback(int s) {
        assert(0 <= s && s <= snapshot());
        while (snapshot() > s) {
            auto [b, size] = history.back();
            history.pop_back();
            if (b < 0) {
                --conflicts;
                continue;
            }
            parent[parent[b]] -= size;
            parent[b] = size;
            delta[b] = T{};
        }
    }
};
}
