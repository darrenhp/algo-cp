#pragma once
#include <cassert>
#include <numeric>
#include <vector>
#include <utility>

// 连通块整体作用与单点查询 · 合并与修改 O(log n)，单点查询均摊 O(log n)
// 点从 0 开始。M::op(a,b) 先 a 后 b。合并树按合并时间建点，查询时压缩到当前根的孩子，不要求逆元。
namespace cp {
template <class M> class DualUnionFind {
    using S = typename M::S;
    std::vector<int> p, sz, head, next;
    std::vector<S> tag;

  public:
    explicit DualUnionFind(int n) : p(n), sz(n, 1), head(n), next(n, -1), tag(n, M::e()) {
        std::iota(p.begin(), p.end(), 0);
        head = p;
    }
    int leader(int v) const {
        while (v != p[v])
            v = p[v];
        return v;
    }
    bool same(int u, int v) const { return leader(u) == leader(v); }
    int count(int v) const { return sz[leader(v)]; }
    void apply(int v, S x) {
        auto r = leader(v);
        tag[head[r]] = M::op(tag[head[r]], x);
    }
    bool unite(int u, int v) {
        u = leader(u);
        v = leader(v);
        if (u == v)
            return false;
        if (sz[u] < sz[v])
            std::swap(u, v);
        // 大块已有的标记属于原成员，挂入新子树前必须隔离。
        int a = head[u], b = head[v];
        int t = tag.size();
        tag.push_back(M::e());
        next.push_back(-1);
        next[a] = next[b] = t;
        head[u] = t;
        p[v] = u;
        sz[u] += sz[v];
        return true;
    }
    S get(int v) {
        int u = v;
        std::vector<int> path;
        while (next[u] != -1) {
            path.push_back(u);
            u = next[u];
        }
        S suffix = M::e();
        while (!path.empty()) {
            int a = path.back();
            path.pop_back();
            suffix = M::op(tag[a], suffix);
            tag[a] = suffix;
            next[a] = u;
        }
        return M::op(suffix, tag[u]);
    }
};
} // namespace cp
