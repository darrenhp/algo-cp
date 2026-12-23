#ifndef CPG_EI_GRAPH_OTHERS_BIPARTITE_GRAPH_EDGE_COLORING_HPP
#define CPG_EI_GRAPH_OTHERS_BIPARTITE_GRAPH_EDGE_COLORING_HPP
// 参考并致谢 ei1333/library/graph/others/bipartite-graph-edge-coloring.hpp
#include "../detail/hopcroft_karp.hpp"
#include "../../ds/unionfind.hpp"
#include "../structure/eulerian_trail.hpp"
#include <algorithm>
#include <functional>
#include <iterator>
#include <numeric>
#include <queue>
#include <utility>
#include <valarray>
#include <vector>
// 二分图边染色 · 正则化与递归拆分
// 用最大度种颜色为二分多重图的边染色。
// 左右两侧分别从 0 开始编号。
namespace cp {
// 参考并致谢 https://ei1333.hateblo.jp/entry/2020/08/25/015955
struct BipartiteEdgeColoring {
  private:
    std::vector<std::vector<int>> ans;
    std::vector<int> A, B;
    int L, R;

    struct RegularGraph {
        int k{}, n{};
        std::vector<int> A, B;
    };
    RegularGraph g;

    static UnionFind contract(std::valarray<int> &deg, int k) {
        using pi = std::pair<int, int>;
        std::priority_queue<pi, std::vector<pi>, std::greater<>> que;
        for (int i = 0; i < (int)deg.size(); i++) {
            que.emplace(deg[i], i);
        }
        UnionFind uf(deg.size());
        while (que.size() > 1) {
            auto p = que.top();
            que.pop();
            auto q = que.top();
            que.pop();
            if (p.first + q.first > k) break;
            p.first += q.first;
            uf.unite(p.second, q.second);
            que.emplace(p);
        }
        return uf;
    }

    RegularGraph build_k_regular_graph() {
        std::valarray<int> deg[2];
        deg[0] = std::valarray<int>(L);
        deg[1] = std::valarray<int>(R);
        for (auto &p : A) deg[0][p]++;
        for (auto &p : B) deg[1][p]++;

        int k = std::max(deg[0].max(), deg[1].max());

        /* 第 1 步 */
        UnionFind uf[2];
        uf[0] = contract(deg[0], k);
        uf[1] = contract(deg[1], k);

        std::vector<int> id[2];
        int ptr[] = {0, 0};
        id[0] = std::vector<int>(L);
        id[1] = std::vector<int>(R);
        for (int i = 0; i < L; i++) if (uf[0].find(i) == i) id[0][i] = ptr[0]++;
        for (int i = 0; i < R; i++) if (uf[1].find(i) == i) id[1][i] = ptr[1]++;

        /* 第 2 步 */
        int N = std::max(ptr[0], ptr[1]);
        deg[0] = std::valarray<int>(N);
        deg[1] = std::valarray<int>(N);

        /* 第 3 步 */
        std::vector<int> C, D;
        C.reserve(N * k);
        D.reserve(N * k);
        for (int i = 0; i < (int)A.size(); i++) {
            int u = id[0][uf[0].find(A[i])];
            int v = id[1][uf[1].find(B[i])];
            C.emplace_back(u);
            D.emplace_back(v);
            deg[0][u]++;
            deg[1][v]++;
        }
        int j = 0;
        for (int i = 0; i < N; i++) {
            while (deg[0][i] < k) {
                while (deg[1][j] == k) ++j;
                C.emplace_back(i);
                D.emplace_back(j);
                ++deg[0][i];
                ++deg[1][j];
            }
        }

        return {k, N, C, D};
    }

    void rec(const std::vector<int> &ord, int k) {
        if (k == 0) {
            return;
        } else if (k == 1) {
            ans.emplace_back(ord);
            return;
        } else if ((k & 1) == 0) {
            EulerianTrail<false> trail(2 * g.n);
            for (int id : ord) trail.add(g.A[id], g.n + g.B[id]);
            std::vector<int> half[2];
            for (const auto &cycle : trail.work())
                for (int i = 0; i < (int)cycle.size(); i++) half[i & 1].push_back(ord[cycle[i]]);
            rec(half[0], k / 2);
            rec(half[1], k / 2);
        } else {
            std::vector<std::vector<int>> adj(g.n);
            for (int id : ord) adj[g.A[id]].push_back(g.B[id]);
            std::vector<int> left(g.n, -1), right(g.n, -1), dist, rest;
            detail::hopcroft_karp(adj, left, right, dist);
            ans.emplace_back();
            for (int id : ord) {
                int u = g.A[id];
                if (left[u] == g.B[id]) {
                    left[u] = -1;
                    ans.back().push_back(id);
                } else
                    rest.push_back(id);
            }
            rec(rest, k - 1);
        }
    }

  public:
    void reset() { *this = BipartiteEdgeColoring(); }
    explicit BipartiteEdgeColoring() : L(0), R(0) {}

    int add(int u, int v) {
        add_edge(u, v);
        return int(A.size()) - 1;
    }
    void add_edge(int a, int b) {
        A.emplace_back(a);
        B.emplace_back(b);
        L = std::max(L, a + 1);
        R = std::max(R, b + 1);
    }

    // k>0，按输入边号返回 [0,k) 颜色。每个点的任意两种颜色出现次数相差至多 1。
    std::vector<int> balanced(int k) const {
        assert(k>0);
        BipartiteEdgeColoring g;
        std::vector<int> x(L),y(R),lc(L),rc(R);
        int l=0,r=0;
        for(int i=0;i<int(A.size());++i) {
            int a=A[i],b=B[i];
            if(lc[a]++%k==0) x[a]=l++;
            if(rc[b]++%k==0) y[b]=r++;
            g.add(x[a],y[b]);
        }
        return g.colors();
    }
    auto work() { return build(); }
    std::vector<int> colors() {
        auto groups = work();
        std::vector<int> result(A.size());
        for (int i = 0; i < (int)groups.size(); i++)
            for (int id : groups[i]) result[id] = i;
        return result;
    }
    std::vector<std::vector<int>> build() {
        ans.clear();
        if (A.empty()) return {};
        g = build_k_regular_graph();
        std::vector<int> ord(g.A.size());
        std::ranges::iota(ord, 0);
        rec(ord, g.k);
        std::vector<std::vector<int>> res;
        for (int i = 0; i < (int)ans.size(); i++) {
            res.emplace_back();
            for (auto &j : ans[i]) if (j < (int)A.size()) res.back().emplace_back(j);
        }
        return res;
    }
};
}
#endif
