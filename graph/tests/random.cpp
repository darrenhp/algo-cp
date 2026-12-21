#include "seed.hpp"
#include <random>
#include <climits>
#include "snippets/core/graph.hpp"
#include "snippets/dynamic/dynamic_mwis.hpp"
#include "snippets/dynamic/link_cut.hpp"
#include "snippets/dynamic/offline_connectivity.hpp"
#include "snippets/flow/global_cut.hpp"
#include "snippets/flow/gomory_hu.hpp"
#include "snippets/flow/mincostflow_nonegativeloop.hpp"
#include "snippets/matching/blossom.hpp"
#include "snippets/optimization/kruskal_tree.hpp"
#include "snippets/optimization/matrix_tree.hpp"
#include "snippets/paths/difference_constraints.hpp"
#include "snippets/paths/k_shortest_walk.hpp"
#include "snippets/structure/dominator.hpp"
#include "snippets/structure/functional_graph.hpp"
#include "snippets/structure/triangles.hpp"
#include "snippets/tree/dsu_on_tree.hpp"
#include "snippets/tree/hld.hpp"
#include "snippets/tree/nearest_marked.hpp"
#include "snippets/tree/reroot.hpp"
using namespace std;
using namespace cp;

mt19937 rng(test_seed(21003000));
int pick(int n) {
    return rng() % n;
}

void forests(int n) {
    LinkCut t(n);
    vector<int> val(n);
    vector<vector<int>> a(n, vector<int>(n));
    for (int it = 0; it < 400; it++) {
        int u = pick(n), v = pick(n);
        vector<int> q{u}, p(n, -1);
        p[u] = u;
        for (int i = 0; i < (int)q.size(); i++)
            for (int j = 0; j < n; j++)
                if (a[q[i]][j] && p[j] < 0)
                    p[j] = q[i], q.push_back(j);
        assert(t.connected(u, v) == (p[v] >= 0));
        if (p[v] >= 0) {
            int s = val[u];
            for (int x = v; x != u; x = p[x])
                s += val[x];
            assert(t.prod_path(u, v) == s);
            vector<int> path;
            for(int x=v;;x=p[x]){
                path.push_back(x);
                if(x==u)break;
            }
            int k=pick(path.size());
            assert(t.dist(v,u)==int(path.size())-1 && t.jump(v,u,k)==path[k]);
            int delta=pick(21)-10;
            t.apply_path(u,v,delta);
            for(int x:path) val[x]+=delta;
            assert(as_const(t).get(path[k])==val[path[k]]);
        }
        switch (pick(3)) {
        case 0:
            assert(t.link(u, v) == (p[v] < 0));
            if (p[v] < 0)
                a[u][v] = a[v][u] = 1;
            break;
        case 1:
            assert(t.cut(u, v) == a[u][v]);
            a[u][v] = a[v][u] = 0;
            break;
        default:
            t.set(u, val[u] = pick(100) - 50);
        }
    }
}
void trees(int n) {
    TreeSum h(n);
    TreeDist d(n);
    NearestMarked c(n);
    Graph g(n);
    vector<int> val(n), on(n);
    for (int i = 1; i < n; i++) {
        int j = pick(i), w = pick(10);
        h.add(i, j);
        d.add(i, j, w);
        c.add(i, j, w);
        g.add(i, j, w);
    }
    for (int i = 0; i < n; i++)
        d.setWeight(i, pick(11) - 5);
    h.work(pick(n));
    d.work(pick(n));
    c.work();
    for (int i = 0; i < n; i++) {
        auto p = g.dijkstra(i);
        long long s = 0;
        for (int j = 0; j < n; j++)
            s += d.weight[j] * p.dist[j];
        assert(s == d.ans[i]);
    }
    for (int it = 0; it < 100; it++) {
        int u = pick(n), v = pick(n);
        auto p = g.dijkstra(u);
        auto a = p.path(v);
        vector<int> b;
        h.path(u, v, [&](int l, int r, bool rev) {
            while (l < r)
                b.push_back(h.rev[rev ? --r : l++]);
        });
        assert(a == b);
        int sum = 0;
        for (int i = 0; i < (int)a.size(); i++) {
            assert(h.jump(u, v, i) == a[i]);
            sum += val[a[i]];
        }
        assert(h.prod_path(u, v) == sum);
        h.apply_path(u, v, 2);
        for (int i : a)
            val[i] += 2;
        c.set(v, on[v] ^= 1);
        long long best = LLONG_MAX;
        for (int i = 0; i < n; i++)
            if (on[i])
                best = min(best, p.dist[i]);
        assert(c.query(u) == (best == LLONG_MAX ? -1 : best));
    }
}
void graphs(int n) {
    Graph g(n);
    GomoryHu gh(n);
    GlobalCut cut(n);
    Blossom b(n);
    Dominator dom(n);
    Triangles tri(n);
    KruskalTree kt(n);
    OfflineConnectivity off(n, 6);
    vector<int> mask(n), dir(n);
    vector<vector<int>> w(n, vector<int>(n, -1));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (!pick(3))
                dom.add(i, j), dir[i] |= 1 << j;
            if (i >= j || pick(2))
                continue;
            int z = pick(5);
            w[i][j] = w[j][i] = z;
            mask[i] |= 1 << j;
            mask[j] |= 1 << i;
            gh.add(i, j, z);
            cut.add(i, j, z);
            b.add(i, j);
            tri.add(i, j);
            g.add(i, j, z % 2);
            kt.add(i, j, z);
            off.add(z, 6, i, j);
        }
    kt.work();
    off.work([&](int t, const auto &d) {
        for (int i = 0; i < n; i++) {
            int u = kt.component(i, t);
            assert(kt.size[u] == d.size(i));
            for (int j = 0; j < n; j++)
                assert((u == kt.component(j, t)) == d.same(i, j));
        }
    });
    vector<int> dp(1 << n);
    auto tree = gh.work();
    vector<vector<int>> mincut(n, vector<int>(n, INT_MAX));
    int best = INT_MAX;
    for (int s = 1; s < (1 << n); s++) {
        int u = __builtin_ctz(s), r = s ^ (1 << u), cost = 0;
        dp[s] = dp[r];
        for (int i = 0; i < n; i++) {
            if (r >> i & 1 && w[u][i] >= 0)
                dp[s] = max(dp[s], 1 + dp[r ^ (1 << i)]);
            if (s >> i & 1)
                for (int j = 0; j < n; j++)
                    if (!(s >> j & 1))
                        cost += max(w[i][j], 0);
        }
        if (s + 1 < (1 << n))
            best = min(best, cost);
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (((s >> u) ^ (s >> v)) & 1)
                    mincut[u][v] = min(mincut[u][v], cost);
    }
    for (int u = 0; u < n; u++) {
        vector<int> d(n, -1);
        d[u] = INT_MAX;
        for (int k = 0; k < n; k++)
            for (auto [i, j, w] : tree) {
                if (d[i] < 0)
                    swap(i, j);
                if (d[j] < 0)
                    d[j] = min(d[i], (int)w);
            }
        assert(d == mincut[u]);
    }
    assert(b.work() == dp.back());
    assert(cut.work().first == best);
    int cnt = 0;
    tri.work([&](int, int, int) { ++cnt; });
    for (int i = 0; i < n; i++) {
        assert(g.bfs01(i).dist == g.dijkstra(i).dist);
        for (int j = 0; j < i; j++)
            for (int k = 0; k < j; k++)
                if (w[i][j] >= 0 && w[j][k] >= 0 && w[k][i] >= 0)
                    --cnt;
    }
    assert(!cnt);
    auto reach = [&](int banned) {
        int s = 1 & ~banned;
        for (int k = 0; k < n; k++)
            for (int u = 0; u < n; u++)
                if (s >> u & 1)
                    s |= dir[u] & ~banned;
        return s;
    };
    auto p = dom.work(0);
    for (int v = 0; v < n; v++) {
        if (!(reach(0) >> v & 1)) {
            assert(p[v] == -1);
            continue;
        }
        int chain = 0;
        for (int u = v;; u = p[u]) {
            assert(u >= 0 && !(chain >> u & 1));
            chain |= 1 << u;
            if (!u)
                break;
        }
        for (int i = 0; i < n; i++)
            assert((chain >> i & 1) == !(reach(1 << i) >> v & 1));
    }
}
void dynamic_dp(int n) {
    DynamicMWIS t(n);
    for (int i = 1; i < n; i++)
        t.add(i, pick(i));
    t.work(pick(n));
    for (int k = 0; k < 100; k++) {
        auto answer = t.set(pick(n), pick(100) - 50);
        vector<long long> a(n), b = t.weight;
        for (int i = n - 1; i > 0; i--) {
            int u = t.rev[i], p = t.par[u];
            a[p] += max(a[u], b[u]);
            b[p] += a[u];
        }
        assert(answer == max(a[t.root], b[t.root]));
    }
}
void extensions(int n) {
    int s = pick(n), t = pick(n), k = 1 + pick(20);
    KShortestWalk walks(n);
    DifferenceConstraints dc(n);
    vector<vector<int>> dist(n, vector<int>(n, 1000000));
    for (int i = 0; i < n; i++)
        dist[i][i] = 0;
    int m = pick(n * n + 1);
    for (int i = 0; i < m; i++) {
        int u = pick(n), v = pick(n), w = pick(6);
        walks.add(u, v, w);
        dc.add(u, v, w - 2);
        dist[u][v] = min(dist[u][v], w - 2);
    }
    // Slow k-pop Dijkstra, including empty walks, zero cycles and ties.
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> q;
    q.emplace(0, s);
    vector<int> cnt(n);
    vector<long long> want;
    while (!q.empty() && (int)want.size() < k) {
        auto [d, u] = q.top();
        q.pop();
        if (cnt[u]++ >= k)
            continue;
        if (u == t)
            want.push_back(d);
        for (int i : walks.out[u])
            q.emplace(d + walks.edges[i].w, walks.edges[i].v);
    }
    assert(walks.work(s, t, k) == want);
    for (int z = 0; z < n; z++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                dist[i][j] = min(dist[i][j], dist[i][z] + dist[z][j]);
    bool feasible = true;
    for (int i = 0; i < n; i++)
        if (dist[i][i] < 0)
            feasible = false;
    assert(dc.work() == feasible);
    if (feasible) {
        for (auto [u, v, w] : dc.edges)
            assert(dc.x[v] <= dc.x[u] + w);
    } else {
        int sum = 0, prev = dc.edges[dc.cycle.back()].v;
        for (int i : dc.cycle) {
            auto [u, v, w] = dc.edges[i];
            assert(u == prev);
            sum += w;
            prev = v;
        }
        assert(sum < 0);
    }
    vector<int> nxt(n);
    for (int &x : nxt)
        x = pick(n);
    FunctionalGraph f(nxt);
    for (int i = 0; i < n; i++) {
        vector<int> first(n, -1);
        int v = i;
        for (int j = 0; j < 4 * n; j++) {
            if (first[v] < 0)
                first[v] = j;
            assert(f.jump(i, j) == v);
            v = nxt[v];
        }
        for (int j = 0; j < n; j++)
            assert(f.distance(i, j) == first[j]);
    }
    DSUOnTree a(n);
    vector<int> subtree(n);
    for (int i = n - 1; i > 0; i--) {
        int parent = pick(i);
        a.add(i, parent);
        subtree[parent] |= subtree[i] | (1 << i);
    }
    int mask = 0, seen = 0;
    a.work(
        [&](int u, int d) {
            assert(((mask >> u) & 1) == (d == -1));
            mask ^= 1 << u;
        },
        [&](int u) {
            assert(mask == (subtree[u] | (1 << u)));
            seen |= 1 << u;
        });
    assert(!mask && seen == (1 << n) - 1);
}

int main() {
    for (int i = 0; i < 1500; i++)
        extensions(1 + pick(9));
    MinCostFlow<int, long long> f(3);
    f.add_edge(0, 1, 1, -4);
    f.add_edge(1, 0, 1, 6);
    f.add_edge(1, 2, 1, 1);
    assert(f.flow(0, 2).second == -3);
    for (int i = 0; i < 100; i++)
        dynamic_dp(1 + pick(50));
    for (int i = 0; i < 200; i++) {
        forests(1 + pick(20));
        trees(1 + pick(20));
        graphs(2 + pick(8));
    }
    for (int n = 2; n <= 9; n++) {
        MatrixTree<> t(n);
        int want = 1;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < i; j++)
                t.add(i, j);
        for (int i = 2; i < n; i++)
            want *= n;
        assert(t.work() == want);
    }
}
