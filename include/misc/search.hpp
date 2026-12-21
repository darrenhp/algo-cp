#pragma once
#include <algorithm>
#include <functional>
#include <cassert>
#include <limits>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>

namespace cp {
// 双向 BFS。反向邻接表为 rev，无向图传两次同一张图。
inline int bidirectional_bfs(const std::vector<std::vector<int>> &g,
                             const std::vector<std::vector<int>> &rev, int s, int t) {
    if (s == t) return 0;
    std::vector<int> a{s}, b{t}, ds(g.size(),-1), dt(g.size(),-1);
    ds[s] = dt[t] = 0;
    auto expand = [](auto &front, auto &dist, const auto &other, const auto &edges) {
        std::vector<int> next;
        for (int u : front) for (int v : edges[u]) if (dist[v] < 0) {
            dist[v] = dist[u]+1;
            if (other[v] >= 0) return dist[v]+other[v];
            next.push_back(v);
        }
        front.swap(next);
        return -1;
    };
    while (!a.empty() && !b.empty()) {
        int d = a.size() <= b.size() ? expand(a,ds,dt,g) : expand(b,dt,ds,rev);
        if (d >= 0) return d;
    }
    return -1;
}

// A*。非负边权，0 <= h(u) <= 到终点的距离，允许重新入队。
template <class Neighbors, class Estimate>
long long astar(int n, int s, int t, Neighbors edges, Estimate h) {
    using Entry = std::tuple<long long,long long,int>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> q;
    std::vector<long long> dist(n,std::numeric_limits<long long>::max());
    dist[s] = 0;
    q.emplace(h(s),0,s);
    while (!q.empty()) {
        auto [f,d,u] = q.top();
        q.pop();
        if (d != dist[u]) continue;
        if (u == t) return d;
        for (auto [v,w] : edges(u)) {
            assert(w >= 0);
            if (d+w < dist[v]) {
                dist[v] = d+w;
                q.emplace(dist[v]+h(v),dist[v],v);
            }
        }
    }
    return -1;
}

// 单位步长 IDA*。返回最短步数，超过上限返回 -1。
template <class State, class Next, class Estimate>
int ida_star(State start, State target, int limit, Next next, Estimate h) {
    std::vector<State> path{start};
    for (int bound = h(start); bound <= limit; ) {
        long long threshold = (long long)limit+1;
        auto visit = [&](auto &&self, State u, int depth) -> bool {
            long long f = (long long)depth+h(u);
            if (f > bound) { threshold = std::min(threshold,f); return false; }
            if (u == target) return true;
            for (auto v : next(u)) {
                if (std::find(path.begin(),path.end(),v) != path.end()) continue;
                path.push_back(v);
                if (self(self,v,depth+1)) return true;
                path.pop_back();
            }
            return false;
        };
        if (visit(visit,start,0)) return int(path.size())-1;
        if (threshold > limit) break;
        bound = threshold;
    }
    return -1;
}

// 轮流行动的零和博弈。评估值总是从当前行动方出发。
template <class State, class Next, class Score>
long long negamax(State u, int depth, Next next, Score evaluate) {
    constexpr long long inf = 1LL<<60;
    auto visit = [&](auto &&self, State v, int d, long long alpha, long long beta) -> long long {
        if (d == 0) return evaluate(v);
        long long best = -inf;
        for (auto child : next(v)) {
            best = std::max(best,-self(self,child,d-1,-beta,-alpha));
            alpha = std::max(alpha,best);
            if (alpha >= beta) break;
        }
        return best == -inf ? evaluate(v) : best;
    };
    return visit(visit,u,depth,-inf,inf);
}
}
