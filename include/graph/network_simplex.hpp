#pragma once
#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <utility>
#include <vector>

// 网络单纯形与有上下界的费用流 · 每次换基 O(n+m)，最坏指数次换基
// 添加人工根，用树边确定势。找负约化费用方向，沿基本环调整流量并替换饱和边。先最小化人工流量，再优化实际费用。
// 顶点、边从 0 开始。balance 正数为供应，负数为需求，先设置净供应再加边。容量和与流量用 long
// long，费用累计用 128 位。
namespace cp {
// 整数容量和费用，顶点与边从 0 编号。正 balance 表示净流出，负数表示净流入。
// 以人工根构造初始基。字典序先最小化人工流量，再最小化原费用，无需大常数。
struct NetworkSimplex {
    using I = long long;
    using W = __int128;
    using Cost = std::pair<W, W>;
    struct Edge {
        int u, v;
        I cap, flow;
        Cost cost;
        bool tree;
    };
    struct Result {
        bool feasible;
        W cost;
        std::vector<I> flow;
    };
    int n;
    std::vector<Edge> edges;
    std::vector<I> balance, lower;
    explicit NetworkSimplex(int n) : n(n), balance(n) {}
    int add_edge(int u, int v, I cap, I cost, I lo = 0) {
        assert(0 <= lo && lo <= cap);
        balance.at(u) -= lo;
        balance.at(v) += lo;
        lower.push_back(lo);
        edges.push_back({u, v, cap - lo, 0, {0, cost}, false});
        return edges.size() - 1;
    }
    Result solve() const {
        auto e = edges;
        int m = e.size();
        I sum = 0;
        for (I x : balance)
            if (x > 0)
                sum += x;
        for (int i = 0; i < n; ++i) {
            I b = balance[i];
            e.push_back(
                {b >= 0 ? i : n, b >= 0 ? n : i, std::max(sum, std::abs(b)), std::abs(b), {1, 0}, true});
        }
        // 每次换基重建父指针与势。采用最小编号规则处理退化换基。
        for (;;) {
            std::vector<std::vector<int>> adj(n + 1);
            for (int i = 0; i < int(e.size()); ++i)
                if (e[i].tree) {
                    adj[e[i].u].push_back(i);
                    adj[e[i].v].push_back(i);
                }
            std::vector<int> parent(n + 1, -1), depth(n + 1), q{n};
            std::vector<Cost> p(n + 1);
            for (int j = 0; j < int(q.size()); ++j) {
                int u = q[j];
                for (int id : adj[u])
                    if (id != parent[u]) {
                        auto &a = e[id];
                        int v = a.u ^ a.v ^ u, d = u == a.u ? 1 : -1;
                        parent[v] = id;
                        depth[v] = depth[u] + 1;
                        q.push_back(v);
                        p[v] = {p[u].first + d * a.cost.first, p[u].second + d * a.cost.second};
                    }
            }
            int enter = -1, dir = 0;
            for (int i = 0; i < int(e.size()); ++i) {
                auto &a = e[i];
                if (a.tree || !a.cap)
                    continue;
                auto [x, y] = a.cost;
                Cost rc{x + p[a.u].first - p[a.v].first, y + p[a.u].second - p[a.v].second};
                if (!a.flow && rc < Cost{})
                    dir = 1;
                else if (a.flow == a.cap && rc > Cost{})
                    dir = -1;
                else
                    continue;
                enter = i;
                break;
            }
            if (enter < 0)
                break;
            int u = e[enter].u, v = e[enter].v;
            if (dir < 0)
                std::swap(u, v);
            std::vector<std::pair<int, int>> cycle{{enter, dir}};
            while (u != v) {
                bool up = depth[v] >= depth[u];
                int &x = up ? v : u;
                int i = parent[x];
                auto &a = e[i];
                cycle.emplace_back(i, (x == a.u) == up ? 1 : -1);
                x ^= a.u ^ a.v;
            }
            std::pair<I, int> best{LLONG_MAX, INT_MAX};
            for (auto [i, d] : cycle)
                best = std::min(best, std::pair{d > 0 ? e[i].cap - e[i].flow : e[i].flow, i});
            for (auto [i, d] : cycle)
                e[i].flow += d * best.first;
            e[enter].tree = true;
            e[best.second].tree = false;
        }
        for (int i = m; i < int(e.size()); ++i)
            if (e[i].flow)
                return {false, 0, {}};
        Result r{true, 0, {}};
        for (int i = 0; i < m; ++i) {
            I f = e[i].flow + lower[i];
            r.flow.push_back(f);
            r.cost += W(f) * e[i].cost.second;
        }
        return r;
    }
};
} // namespace cp
