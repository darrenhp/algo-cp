#pragma once
#include <algorithm>
#include <cassert>
#include <functional>
#include <numeric>
#include <queue>
#include <utility>
#include <vector>
#include "../../graph/matching/dulmage_mendelsohn_decomposition.hpp"

// 横截拟阵与带权拟阵交 · 每次增广需构造交换图和一次最短路
// 左侧子集可同时匹配时独立。维护势能反复增广，得到各基数的最大权公共独立集。两棵边不交生成森林可使用专用接口。
// 元素从 0 开始。保留上一轮的选择和势能，权值计算需要避免溢出。
// 参考并致谢 hitonanode/cplib-cpp/combinatorial_opt/edge_disjoint_min_spanning_forests.hpp
// 参考并致谢 hitonanode/cplib-cpp/combinatorial_opt/matroid_intersection_dijkstra.hpp
// 参考并致谢 hitonanode/cplib-cpp/combinatorial_opt/matroids/transversal_matroid.hpp
namespace cp {
struct TransversalMatroid {
    int M, W;
    std::vector<std::vector<int>> to;
    TransversalMatroid(int M_, int Mopp, const std::vector<std::pair<int, int>> &edges_)
        : M(M_), W(Mopp), to(M_) {
        for (auto p : edges_)
            to[p.first].push_back(p.second);
    }

    int size() const { return M; }

    std::vector<int> is_opp_fixed;
    std::vector<std::vector<int>> _to_dfs;
    template <class State = std::vector<bool>> void set(State I) {
        std::vector<std::pair<int, int>> edges;

        for (int e = 0; e < M; ++e) {
            if (I[e]) {
                for (int w : to[e])
                    edges.emplace_back(e, w);
            }
        }
        auto dm = dulmage_mendelsohn(M, W, edges);
        is_opp_fixed.assign(W, 1);
        for (auto w : dm.front().second)
            is_opp_fixed[w] = 0;

        _to_dfs.assign(M + W, {});
        for (int e = 0; e < int(to.size()); ++e) {
            for (int w : to[e])
                _to_dfs[e].push_back(M + w);
        }
        for (const auto &p : dm) {
            const auto &es = p.first, &ws = p.second;
            for (int i = 0; i < std::min<int>(es.size(), ws.size()); ++i) {
                _to_dfs[M + ws[i]].push_back(es[i]);
            }
        }
    }

    std::vector<int> circuit(int e) const {
        for (int w : to[e]) {
            if (!is_opp_fixed[w])
                return {};
        }
        std::vector<int> vis(M + W);
        std::vector<int> st{e};
        vis[e] = 1;
        while (st.size()) {
            int now = st.back();
            st.pop_back();
            for (auto nxt : _to_dfs[now]) {
                if (vis[nxt] == 0) {
                    vis[nxt] = 1;
                    st.push_back(nxt);
                }
            }
        }
        std::vector<int> ret;
        for (int e = 0; e < M; ++e) {
            if (vis[e])
                ret.push_back(e);
        }
        return ret;
    }
};

template <class Matroid1, class Matroid2, class T = int>
bool augment_matroid_intersection_dijkstra(Matroid1 &m1, Matroid2 &m2, std::vector<bool> &I,
                                           const std::vector<T> &weight, std::vector<T> &potential) {
    const int n = I.size();

    assert((int)m1.size() == n);
    assert((int)m2.size() == n);
    assert((int)weight.size() == n);
    assert(potential.empty() or ((int)potential.size() == n) or ((int)potential.size() == n + 2));

    m1.set(I);
    m2.set(I);

    potential.resize(n + 2);

    auto l = [&](int e) -> T { return e < n ? (I.at(e) ? weight.at(e) : -weight.at(e)) : T(); };
    auto edge_len = [&](int s, int t) -> T { return l(t) - potential.at(t) + potential.at(s); };

    if (true) {
        int max_elem = -1;
        for (int e = 0; e < n; ++e) {
            if (!I.at(e) and (max_elem < 0 or weight.at(max_elem) < weight.at(e)))
                max_elem = e;
        }
        if (max_elem < 0)
            return false;
        for (int e = 0; e < n; ++e) {
            if (!I.at(e) and weight.at(e) == weight.at(max_elem) and m1.circuit(e).empty() and
                m2.circuit(e).empty()) {
                potential.at(e) -= l(e);
                I.at(e) = true;
                return true;
            }
        }
    }

    const int gs = n, gt = n + 1;
    std::vector<std::vector<int>> to(gt + 1);

    bool has_gs_edge = false, has_gt_edge = false;

    for (int e = 0; e < n; ++e) {
        if (I.at(e))
            continue;

        const auto c1 = m1.circuit(e), c2 = m2.circuit(e);

        if (c1.empty()) {
            to.at(e).push_back(gt);
            if (!has_gt_edge) {
                has_gt_edge = true;
                potential.at(gt) = potential.at(e);
            }
            if (T el = edge_len(e, gt); el < T())
                potential.at(gt) += el;
        }
        for (int f : c1) {
            if (f != e)
                to.at(e).push_back(f);
        }

        if (c2.empty()) {
            to.at(gs).push_back(e);
            if (!has_gs_edge) {
                has_gs_edge = true;
                potential.at(gs) = potential.at(e) - l(e);
            }
            if (T el = edge_len(gs, e); el < T())
                potential.at(gs) -= el;
        }
        for (int f : c2) {
            if (f != e)
                to.at(f).push_back(e);
        }
    }

    if (const T e0 = potential.at(gs); e0 != T()) {
        for (auto &p : potential)
            p -= e0;
    }

    if (!has_gs_edge or !has_gt_edge)
        return false;

    std::vector<bool> potential_fixed(gt + 1);

    T potential_add_unfixed_es = T();

    auto fix_potential = [&](int e) -> void {
        assert(!potential_fixed.at(e));
        potential_fixed.at(e) = true;
        potential.at(e) += potential_add_unfixed_es;
    };

    std::priority_queue<std::pair<T, int>, std::vector<std::pair<T, int>>, std::greater<>> pq;
    std::vector<T> dijkstra(gt + 1);
    std::vector<int> prv(gt + 1, -1);

    pq.emplace(T(), gs);

    while (!pq.empty()) {
        const int e = pq.top().second;
        pq.pop();
        if (potential_fixed.at(e))
            continue;
        if (e != gs)
            potential_add_unfixed_es = edge_len(prv.at(e), e);

        std::vector<std::pair<int, int>> push_cands;

        auto rec = [&](auto &&self, int cur) -> bool {
            if (cur == gt)
                return true;
            fix_potential(cur);

            for (int nxt : to.at(cur)) {
                if (potential_fixed.at(nxt))
                    continue;

                const T len = edge_len(cur, nxt) - potential_add_unfixed_es;

                assert(len >= T());

                if (len == T()) {
                    prv.at(nxt) = cur;
                    if (self(self, nxt))
                        return true;
                } else {
                    if (prv.at(nxt) == -1 or potential_add_unfixed_es + len < dijkstra.at(nxt)) {
                        dijkstra.at(nxt) = potential_add_unfixed_es + len;
                        prv.at(nxt) = cur;
                        push_cands.emplace_back(nxt, cur);
                    }
                }
            }
            return false;
        };
        if (rec(rec, e))
            break;

        for (auto [nxt, now] : push_cands) {
            if (prv.at(nxt) == now)
                pq.emplace(dijkstra.at(nxt), nxt);
        }
    }

    for (int e = 0; e < gt + 1; ++e) {
        if (!potential_fixed.at(e))
            fix_potential(e);
    }

    if (prv.at(gt) < 0)
        return false;

    prv.assign(gt + 1, -1);
    std::queue<int> q;
    q.push(gs);

    for (int now = q.front(); now != gt; now = q.front()) {
        q.pop();
        for (int nxt : to.at(now)) {
            if (prv.at(nxt) == -1 and edge_len(now, nxt) == T()) {
                prv.at(nxt) = now;
                q.push(nxt);
            }
        }
    }

    for (int e = prv.at(gt); e != gs; e = prv.at(e)) {
        potential.at(e) -= l(e);
        I.at(e) = !I.at(e);
    }

    return true;
}

template <class Label, class W = int>
std::pair<std::vector<bool>, std::vector<bool>>
edge_disjoint_min_spanning_forests(const std::vector<std::pair<Label, Label>> &edges,
                                   const std::vector<W> &ws = {}) {
    assert(ws.empty() or ws.size() == edges.size());
    const int M = edges.size();
    std::vector<Label> lbl(M * 2);
    for (int e = 0; e < M; e++)
        lbl[e * 2] = edges[e].first, lbl[e * 2 + 1] = edges[e].second;
    std::sort(lbl.begin(), lbl.end());
    lbl.erase(std::unique(lbl.begin(), lbl.end()), lbl.end());
    const int N = lbl.size();

    std::vector<std::pair<int, int>> uvs(M);
    for (int e = 0; e < M; e++) {
        int u = std::lower_bound(lbl.begin(), lbl.end(), edges[e].first) - lbl.begin();
        int v = std::lower_bound(lbl.begin(), lbl.end(), edges[e].second) - lbl.begin();
        uvs[e] = {u, v};
    }

    std::vector<int> es(M);
    std::iota(es.begin(), es.end(), 0);
    if (!ws.empty())
        std::sort(es.begin(), es.end(), [&](int i, int j) { return ws[i] < ws[j]; });

    std::vector<std::vector<bool>> I(2, std::vector<bool>(M));
    std::vector<std::vector<std::pair<int, int>>> to(N);

    int nb_accepted_edges = 0;
    auto accept_edge = [&](int e) {
        nb_accepted_edges++;
        int u = uvs[e].first, v = uvs[e].second;
        to[u].emplace_back(v, e);
        to[v].emplace_back(u, e);
    };

    auto dfs = [&](int head, const std::vector<bool> &I) -> std::vector<std::pair<int, int>> {
        std::vector<int> st{head};
        std::vector<std::pair<int, int>> prv(N, {-1, -1});
        prv[head] = {head, -1};
        while (!st.empty()) {
            int now = st.back();
            st.pop_back();
            for (auto p : to[now]) {
                int nxt = p.first, e = p.second;
                if (!I[e] or prv[nxt].first >= 0)
                    continue;
                prv[nxt] = {now, e}, st.push_back(nxt);
            }
        }
        return prv;
    };

    std::vector<int> prveid(M, -1);
    std::vector<std::vector<int>> L(2), visited(2, std::vector<int>(N));
    std::vector<std::vector<std::pair<int, int>>> prv(2);
    for (const int e : es) {
        if (nb_accepted_edges >= 2 * (N - 1))
            break;
        const int u = uvs[e].first, v = uvs[e].second;

        bool found = false;

        for (int d = 0; d < 2; d++) {
            prv[d] = dfs(u, I[d]);
            if (prv[d][v].first < 0) {
                accept_edge(e);
                I[d][e] = 1;
                found = true;
                break;
            }
        }
        if (found)
            continue;

        visited[0].assign(N, 0);
        visited[1].assign(N, 0);
        visited[0][u] = visited[1][u] = 1;
        L[0] = {e}, L[1] = {};

        int ehead = -1;
        prveid[e] = -1;
        for (int i = 0;; i ^= 1) {
            if (L[i].empty())
                break;
            L[i ^ 1].clear();
            while (!L[i].empty()) {
                const int exy = L[i].back();
                L[i].pop_back();
                int x = uvs[exy].first, y = uvs[exy].second;
                if (prv[i][x].first < 0 or prv[i][y].first < 0) {
                    ehead = exy;
                    break;
                }
                if (!visited[i][x])
                    std::swap(x, y);
                while (!visited[i][y]) {
                    int nxty = prv[i][y].first, nxte = prv[i][y].second;
                    L[i ^ 1].push_back(nxte);
                    visited[i][y] = 1;
                    y = nxty;
                    prveid[nxte] = exy;
                }
            }
            if (ehead >= 0) {
                accept_edge(e);
                int c = I[0][ehead];
                for (; ehead >= 0; ehead = prveid[ehead], c ^= 1) {
                    I[c][ehead] = 1, I[c ^ 1][ehead] = 0;
                }
                break;
            }
        }
    }
    return {I[0], I[1]};
}
} // namespace cp
