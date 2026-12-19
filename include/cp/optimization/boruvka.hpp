#include "../detail/union_find.hpp"
#include <cassert>
#ifndef CPG_EI_GRAPH_MST_BORUVKA_HPP
#define CPG_EI_GRAPH_MST_BORUVKA_HPP
// Adapted from ei1333/library/graph/mst/boruvka.hpp (Unlicense)
#include <algorithm>
#include <cstddef>
#include <limits>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Boruvka(最小全域木)
 *
 */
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
        while (uf.size(0) < (int)V) {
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
} // namespace cp
#endif
