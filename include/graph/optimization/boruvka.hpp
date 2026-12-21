#ifndef CPG_EI_GRAPH_MST_BORUVKA_HPP
#define CPG_EI_GRAPH_MST_BORUVKA_HPP
#include "../../ds/unionfind.hpp"
#include <cassert>
// 参考并致谢 ei1333/library/graph/mst/boruvka.hpp
#include <algorithm>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>
// 隐式图最小生成树 · O(log n) 轮
// 每轮为各连通块批量寻找最便宜的出边。
// 顶点从 0 开始编号。
namespace cp {

template <typename T> struct Boruvka {
  private:
    std::size_t V;
    UnionFind uf;
    const T INF;

  public:
    explicit Boruvka(std::size_t V, T INF = std::numeric_limits<T>::max())
        : V(V), uf(V), INF(INF) {}

    void reset(int n) {
        V = n;
        uf = UnionFind(n);
    }
    inline int find(int k) { return uf.find(k); }

    template <typename F> T work(const F &update) { return build(update); }
    template <typename F> T build(const F &update) {
        T ret = T();
        while (uf.count(0) < (int)V) {
            std::vector<std::pair<T, int>> v(V, std::make_pair(INF, -1));
            update(v);
            bool con = false;
            for (int i = 0; i < (int)V; i++) {
                if (v[i].second >= 0 && uf.unite(i, v[i].second)) {
                    ret += v[i].first;
                    con = true;
                }
            }
            if (!con) return INF;
        }
        return ret;
    }
};
}
#endif
