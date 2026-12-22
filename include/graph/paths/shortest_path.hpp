#ifndef CPG_GRAPH_SHORTEST_PATH_HPP
#define CPG_GRAPH_SHORTEST_PATH_HPP
// 参考并致谢 hitonanode/cplib-cpp/graph/shortest_path.hpp
#include <array>
#include "../detail/arc_input.hpp"
#include "../detail/dijkstra.hpp"
#include <algorithm>
#include <cassert>
#include <deque>
#include <fstream>
#include <functional>
#include <limits>
#include <queue>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

// 多策略最短路 · 依算法而定
// 根据边权范围和稠密度切换单源最短路算法。
// 顶点从 0 开始编号。读入函数默认按 1 编号，传 base = 0 可读入从 0 开始的数据。
namespace cp {
template <typename T = long long, T INF = std::numeric_limits<T>::max() / 2, int INVALID = -1>
struct ShortestPath {
    int V, E;
    bool single_positive_weight;
    T wmin, wmax;

    struct Arc {
        int to, id;
        T w;
    };
    std::vector<Arc> tos;
    std::vector<int> ids;
    int next_id = 0;
    std::vector<int> head;
    std::vector<std::tuple<int, int, T>> edges;

    void build_() {
        if (int(tos.size()) == E and int(head.size()) == V + 1) return;
        tos.resize(E);
        head.assign(V + 1, 0);
        for (const auto &e : edges) ++head[std::get<0>(e) + 1];
        for (int i = 0; i < V; ++i) head[i + 1] += head[i];
        auto cur = head;
        for (int i = 0; i < E; ++i) {
            auto [u, v, w] = edges[i];
            tos[cur[u]++] = {v, ids[i], w};
        }
    }

    void reset(int vertices) { *this = ShortestPath(vertices); }
    ShortestPath(int V = 0) : V(V), E(0), single_positive_weight(true), wmin(0), wmax(0) {}
    void read_arcs(int m, bool weighted = true, int base = 1, std::istream &in = std::cin) {
        cp::detail::read_arcs<T>(*this, m, weighted, base, in);
    }
    int arc(int u, int v, T w = 1) { return add_edge(u, v, w); }
    int add(int u, int v, T w = 1) { return add_bi_edge(u, v, w); }
    // 非负边权。源为 (顶点, 初始距离, 类别)，每点返回不同类别的前两名 (距离, 类别)。
    // 顶点和类别从 0 开始，缺项为 (INF,-1)，同距按类别升序。不会覆盖单源结果。
    using Nearest = std::array<std::pair<T, int>, 2>;
    std::vector<Nearest> nearest_two(const std::vector<std::tuple<int, T, int>> &sources) {
        assert(wmin >= 0);
        build_();
        using State = std::tuple<T, int, int>;
        std::priority_queue<State, std::vector<State>, std::greater<>> pq;
        for (auto [v, d, c] : sources) {
            assert(0 <= v && v < V && 0 <= d && d < INF && c >= 0);
            pq.emplace(d, c, v);
        }
        std::vector<Nearest> ans(V, Nearest{{{INF, -1}, {INF, -1}}});
        while (!pq.empty()) {
            auto [d, c, u] = pq.top();
            pq.pop();
            auto &a = ans[u];
            if (a[1].second != -1 || a[0].second == c)
                continue;
            a[a[0].second != -1] = {d, c};
            // 第三种来源沿同一后缀延伸，仍无法超过已确定的两种来源。
            for (int i = head[u]; i < head[u + 1]; ++i) {
                const auto &e = tos[i];
                if (e.w < INF - d)
                    pq.emplace(d + e.w, c, e.to);
            }
        }
        return ans;
    }

    bool work(int s, int t = INVALID) {
        if (wmin < 0) return bellman_ford(s, V);
        solve(s, t);
        return true;
    }
    bool reachable(int v) const { return dist[v] != INF; }
    std::vector<int> path(int v) const { return retrieve_path(v); }
    std::vector<int> edge_path(int v) const {
        auto vertices = path(v);
        std::vector<int> result;
        for (int i = 1; i < (int)vertices.size(); ++i) result.push_back(pe[vertices[i]]);
        return result;
    }
    int add_edge(int s, int t, T w) {
        append(s, t, w, next_id);
        return next_id++;
    }
    int add_bi_edge(int u, int v, T w) {
        append(u, v, w, next_id);
        append(v, u, w, next_id);
        return next_id++;
    }

  private:
    void append(int s, int t, T w, int id) {
        ids.push_back(id);
        assert(0 <= s and s < V);
        assert(0 <= t and t < V);
        edges.emplace_back(s, t, w);
        ++E;
        if (w > 0 and wmax > 0 and wmax != w) single_positive_weight = false;
        wmin = std::min(wmin, w);
        wmax = std::max(wmax, w);
    }

    void init() {
        build_();
        dist.assign(V, INF);
        prev.assign(V, INVALID);
        pe.assign(V, -1);
    }
    void record(int u, const Arc &e) {
        prev[e.to] = u;
        pe[e.to] = e.id;
    }
    bool relax(int u, const Arc &e) {
        if (dist[u] == INF) return false;
        if (e.w >= 0 && dist[u] >= 0 && e.w >= INF - dist[u]) return false;
        T d = dist[u] + e.w;
        if (d >= dist[e.to]) return false;
        dist[e.to] = d;
        record(u, e);
        return true;
    }

  public:
    std::vector<T> dist;
    std::vector<int> prev, pe;

    // 复杂度 O(E log E)
    using Pque = cp::detail::MinHeap<T>;
    template <class Heap = Pque> void dijkstra(int s, int t = INVALID) {
        init();
        cp::detail::heap_dijkstra<T, Heap>(
            dist, {s},
            [&](int u, auto relax) {
                for (int i = head[u]; i < head[u + 1]; i++) {
                    auto &e = tos[i];
                    if (relax(e.to, e.w)) record(u, e);
                }
            },
            t);
    }

    // 复杂度 O(V^2 + E)
    void dijkstra_vquad(int s, int t = INVALID) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::vector<char> fixed(V, false);
        while (true) {
            int r = INVALID;
            T dr = INF;
            for (int i = 0; i < V; i++) {
                if (!fixed[i] and dist[i] < dr) {
                    r = i;
                    dr = dist[i];
                }
            }
            if (r == INVALID or r == t) break;
            fixed[r] = true;
            for (int e = head[r]; e < head[r + 1]; ++e) relax(r, tos[e]);
        }
    }

    // 复杂度 O(VE)
    bool bellman_ford(int s, int nb_loop) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        for (int l = 0; l < nb_loop; l++) {
            bool upd = false;
            for (int v = 0; v < V; v++) {
                if (dist[v] == INF) continue;
                for (int e = head[v]; e < head[v + 1]; ++e) upd |= relax(v, tos[e]);
            }
            if (!upd) return true;
        }
        return false;
    }

    // 复杂度 O(VE)
    void spfa(int s) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::deque<int> q;
        std::vector<char> in_queue(V);
        q.push_back(s);
        in_queue[s] = 1;
        while (!q.empty()) {
            int now = q.front();
            q.pop_front();
            in_queue[now] = 0;
            for (int e = head[now]; e < head[now + 1]; ++e) {
                const auto &nx = tos[e];
                int nxt = nx.to;
                if (relax(now, nx)) {
                    T dnx = dist[nxt];
                    if (!in_queue[nxt]) {
                        if (q.size() and dnx < dist[q.front()]) {
                            q.push_front(nxt);
                        } else {
                            q.push_back(nxt);
                        }
                        in_queue[nxt] = 1;
                    }
                }
            }
        }
    }

    // 复杂度 O(V + E)
    void zero_one_bfs(int s, int t = INVALID) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::vector<int> q(V * 4);
        int ql = V * 2, qr = V * 2;
        q[qr++] = s;
        while (ql < qr) {
            int v = q[ql++];
            if (v == t) return;
            for (int e = head[v]; e < head[v + 1]; ++e) {
                const auto &nx = tos[e];
                if (relax(v, nx)) {
                    if (nx.w) {
                        q[qr++] = nx.to;
                    } else {
                        q[--ql] = nx.to;
                    }
                }
            }
        }
    }

    void dial(int s, int t = INVALID) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::vector<std::vector<std::pair<int, T>>> q(wmax + 1);
        q[0].emplace_back(s, dist[s]);
        int ninq = 1;

        int cur = 0;
        T dcur = 0;
        for (; ninq; ++cur, ++dcur) {
            if (cur == wmax + 1) cur = 0;
            while (!q[cur].empty()) {
                int v = q[cur].back().first;
                T dnow = q[cur].back().second;
                q[cur].pop_back();
                --ninq;
                if (v == t) return;
                if (dist[v] < dnow) continue;

                for (int e = head[v]; e < head[v + 1]; ++e) {
                    const auto &nx = tos[e];
                    if (relax(v, nx)) {
                        T dnx = dist[nx.to];
                        int nxtcur = cur + int(nx.w);
                        if (nxtcur >= int(q.size())) nxtcur -= q.size();
                        q[nxtcur].emplace_back(nx.to, dnx);
                        ++ninq;
                    }
                }
            }
        }
    }

    // 复杂度 O(V + E)
    bool dag_solver(int s) {
        assert(0 <= s and s < V);
        init();
        dist[s] = 0;
        std::vector<int> indeg(V), q{s};
        std::vector<bool> seen(V);
        seen[s] = true;
        for (int i = 0; i < (int)q.size(); ++i) {
            int u = q[i];
            for (int j = head[u]; j < head[u + 1]; ++j) {
                int v = tos[j].to;
                ++indeg[v];
                if (!seen[v]) {
                    seen[v] = true;
                    q.push_back(v);
                }
            }
        }
        if (indeg[s]) return false;
        int count = q.size();
        q.resize(1);
        for (int i = 0; i < (int)q.size(); ++i) {
            int u = q[i];
            for (int j = head[u]; j < head[u + 1]; ++j) {
                relax(u, tos[j]);
                int v = tos[j].to;
                if (--indeg[v] == 0) q.push_back(v);
            }
        }
        return (int)q.size() == count;
    }

    std::vector<int> retrieve_path(int goal) const {
        assert(int(prev.size()) == V);
        assert(0 <= goal and goal < V);
        if (dist[goal] == INF) return {};
        std::vector<int> ret{goal};
        while (prev[goal] != INVALID) {
            if ((int)ret.size() >= V) return {};
            goal = prev[goal];
            ret.push_back(goal);
        }
        std::ranges::reverse(ret);
        return ret;
    }

    void solve(int s, int t = INVALID) {
        if (wmin >= 0) {
            if (single_positive_weight) {
                zero_one_bfs(s, t);
            } else if (wmax <= 10) {
                dial(s, t);
            } else {
                if ((long long)V * V < 16LL * E) {
                    dijkstra_vquad(s, t);
                } else {
                    dijkstra(s, t);
                }
            }
        } else {
            bellman_ford(s, V);
        }
    }

    // 复杂度 O(E + V^3)
    std::vector<std::vector<T>> floyd_warshall() {
        build_();
        std::vector<std::vector<T>> dist2d(V, std::vector<T>(V, INF));
        for (int i = 0; i < V; ++i) dist2d[i][i] = 0;
        for (auto [u, v, w] : edges) dist2d[u][v] = std::min(dist2d[u][v], w);
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                if (dist2d[i][k] == INF) continue;
                for (int j = 0; j < V; j++) {
                    if (dist2d[k][j] == INF) continue;
                    dist2d[i][j] = std::min(dist2d[i][j], dist2d[i][k] + dist2d[k][j]);
                }
            }
        }
        return dist2d;
    }

    void to_dot(std::string filename = "ShortestPath") const {
        std::ofstream ss(filename + ".DOT");
        ss << "digraph{\n";
        for (const auto &[u, v, w] : edges) ss << u << "->" << v << " [label=" << w << "];\n";
        ss << "}\n";
        ss.close();
        return;
    }
};
}
#endif
