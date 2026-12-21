#pragma once
#include <cassert>
#include <stack>
#include <vector>

// 一般图最大权独立集 · 指数时间
// 位掩码记录剩余点。选择一个点会同时删除邻点，分支搜索时维护当前最优权值。
// 顶点从 0 开始，最多 63 个，允许空集。solution_set 是答案掩码。
// 参考并致谢 hitonanode/cplib-cpp/graph/max_weight_independent_set.hpp
namespace cp {
template <class Weight> struct WeightedIndependentSet {
    int V;
    std::vector<long long> conn;
    std::vector<Weight> ws;

    long long solution_set;
    Weight eval_solution;

  private:
    long long state;
    Weight eval_state;
    long long avail;
    void mis_dfs() {
        std::stack<int, std::vector<int>> st;
        for (bool retry = true; retry;) {
            retry = false;
            for (int i = 0; i < V; i++) {
                if (avail & (1LL << i)) {
                    int nb = __builtin_popcountll(avail & conn[i]);
                    if (nb == 0) {
                        st.emplace(i), avail -= 1LL << i, state |= 1LL << i;
                        eval_state += ws[i];
                        retry = true;
                    }
                    if (nb == 1) {
                        int j = __builtin_ctzll(avail & conn[i]);
                        if (ws[i] >= ws[j]) {
                            st.emplace(i), avail -= 1LL << i, state |= 1LL << i;
                            eval_state += ws[i];
                            retry = true;
                            st.emplace(j), avail &= ~(1LL << j);
                        }
                    }
                }
            }
        }

        if (eval_state > eval_solution)
            eval_solution = eval_state, solution_set = state;

        int d = -1, n = -1;
        for (int i = 0; i < V; i++) {
            if (avail & (1LL << i)) {
                int c = __builtin_popcountll(avail & conn[i]);
                if (c > d)
                    d = c, n = i;
            }
        }

        if (d >= 0) {
            long long nxt = avail & conn[n];
            avail -= 1LL << n;
            mis_dfs();
            state |= 1LL << n;
            eval_state += ws[n];
            avail &= ~nxt;
            mis_dfs();
            avail |= nxt;
            avail |= 1LL << n;
            state &= ~(1LL << n);
            eval_state -= ws[n];
        }

        for (; st.size(); st.pop()) {
            int i = st.top();
            avail |= 1LL << i;
            if ((state >> i) & 1LL)
                state -= 1LL << i, eval_state -= ws[i];
        }
    }

  public:
    WeightedIndependentSet(const int V)
        : V(V), conn(V), ws(V, Weight(1)), solution_set(0), eval_solution(Weight()), state(0),
          eval_state(Weight()), avail(0) {
        assert(0 <= V && V <= 63);
    }
    WeightedIndependentSet(const std::vector<Weight> &ws_) : WeightedIndependentSet(ws_.size()) {
        ws = ws_;
    }

    void add_edge(int u, int v) {
        assert(u != v);
        assert(0 <= u and u < V);
        assert(0 <= v and v < V);
        conn[u] |= 1LL << v;
        conn[v] |= 1LL << u;
    }

    Weight solve() {
        state = 0, eval_state = Weight(), avail = static_cast<long long>((1ULL << V) - 1);
        for (int i = 0; i < V; i++)
            if (ws[i] <= 0)
                avail &= ~(1LL << i);
        solution_set = 0, eval_solution = Weight();
        mis_dfs();
        return eval_solution;
    }
};
} // namespace cp
