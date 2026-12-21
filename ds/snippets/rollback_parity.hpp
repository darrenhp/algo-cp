#pragma once
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 可撤销异或约束 color[x] ^ color[y] = bit。默认 bit=1。
// cp::RollbackParity d(3);
// d.merge(0, 1);
// d.merge(1, 2);
// int s = d.snapshot();
// d.merge(2, 0);
// assert(!d.valid());
// d.rollback(s);
// assert(d.valid());
class RollbackParity {
    struct Change {
        int child, old_size;
    };
    std::vector<int> parent, parity;
    std::vector<Change> history;
    int conflicts = 0;

  public:
    explicit RollbackParity(int n) : parent(n, -1), parity(n) {}
    std::pair<int, int> find(int x) const {
        assert(0 <= x && x < int(parent.size()));
        int p = 0;
        while (parent[x] >= 0) {
            p ^= parity[x];
            x = parent[x];
        }
        return {x, p};
    }
    int snapshot() const { return history.size(); }
    bool valid() const { return conflicts == 0; }
    void merge(int x, int y, int bit = 1) {
        assert(bit == 0 || bit == 1);
        auto [a, u] = find(x);
        auto [b, v] = find(y);
        if (a == b) {
            if ((u ^ v) != bit) {
                ++conflicts;
                history.push_back({-1, 0});
            }
            return;
        }
        if (parent[a] > parent[b]) std::swap(a, b);
        history.push_back({b, parent[b]});
        parent[a] += parent[b];
        parent[b] = a;
        parity[b] = u ^ v ^ bit;
    }
    void rollback(int snap) {
        assert(0 <= snap && snap <= snapshot());
        while (snapshot() > snap) {
            auto [b, size] = history.back();
            history.pop_back();
            if (b < 0) {
                --conflicts;
                continue;
            }
            parent[parent[b]] -= size;
            parent[b] = size;
            parity[b] = 0;
        }
    }
};

} // namespace cp
