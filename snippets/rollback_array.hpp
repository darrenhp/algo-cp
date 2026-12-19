#pragma once
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 可撤销数组 · 单改 O(1) 均摊 · CP DS
// 快照是当前分支的栈高度。rollback 逐项撤销，不能重访已经弹出的分支。
// cp::RollbackArray<int> a(3, 0);
// int s = a.snapshot();
// a.set(2, 7);
// a.set(2, 9);
// a.rollback(s);
// assert(a.get(2) == 0);
template <class T> class RollbackArray {
    std::vector<T> a;
    std::vector<std::pair<int, T>> history;

  public:
    explicit RollbackArray(const std::vector<T> &v) : a(v) {}
    RollbackArray(int n, T value) : a(n, value) {}
    int snapshot() const { return history.size(); }
    T get(int i) const { return a.at(i); }
    void set(int i, T value) {
        history.emplace_back(i, a.at(i));
        a[i] = value;
    }
    void rollback(int s) {
        assert(0 <= s && s <= snapshot());
        while (snapshot() > s) {
            auto &[i, v] = history.back();
            a[i] = v;
            history.pop_back();
        }
    }
};

} // namespace cp
