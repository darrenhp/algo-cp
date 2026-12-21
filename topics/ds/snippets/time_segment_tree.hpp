#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 离线删除。每个事件在 [l,r) 内有效，状态支持 snapshot() 和 rollback(s)。
// cp::TimeSegmentTree<int> t(4);
// t.add(1, 3, 7);
// run(state, apply, query) 两个回调的参数分别为 (state,event) 和 (const state,time)。
template <class Event> class TimeSegmentTree {
    int n, base = 1;
    std::vector<std::vector<Event>> bucket;

  public:
    explicit TimeSegmentTree(int n) : n(n) {
        assert(n >= 0);
        while (base < n)
            base *= 2;
        bucket.resize(2 * base);
    }
    void add(int l, int r, const Event &e) {
        assert(0 <= l && l <= r && r <= n);
        for (l += base, r += base; l < r; l >>= 1, r >>= 1) {
            if (l & 1) bucket[l++].push_back(e);
            if (r & 1) bucket[--r].push_back(e);
        }
    }
    template <class State, class Apply, class Query>
    void run(State &state, Apply apply, Query query) const {
        auto dfs = [&](auto &&self, int p, int l, int r) -> void {
            if (l >= n) return;
            auto snap = state.snapshot();
            for (const auto &e : bucket[p])
                apply(state, e);
            if (r - l == 1)
                query(static_cast<const State &>(state), l);
            else {
                int m = (l + r) / 2;
                self(self, p * 2, l, m);
                self(self, p * 2 + 1, m, r);
            }
            state.rollback(snap);
        };
        dfs(dfs, 1, 0, base);
    }
};

} // namespace cp
