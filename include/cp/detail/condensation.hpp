#ifndef CPG_CONDENSATION
#define CPG_CONDENSATION
#include "reachability.hpp"
#include "scc_index.hpp"
#include <algorithm>
#include <numeric>
namespace cp {
// Owns the partition and a simple DAG, independent of later input mutations.
struct Condensation {
    using Rows = std::vector<std::vector<int>>;
    int operator[](int u) const { return id[u]; }
    int count() const { return out.size(); }
    bool same(int u, int v) const { return id[u] == id[v]; }
    const Rows &groups() const & { return members; }
    Rows groups() && { return std::move(members); }
    const Rows &dag() const & { return out; }
    Rows dag() && { return std::move(out); }
    std::vector<int> sources() const {
        std::vector<bool> incoming(count());
        for (auto &row : out)
            for (int v : row) incoming[v] = true;
        std::vector<int> ans;
        for (int u = 0; u < count(); u++) if (!incoming[u]) ans.push_back(u);
        return ans;
    }
    std::vector<int> sinks() const {
        std::vector<int> ans;
        for (int u = 0; u < count(); u++) if (out[u].empty()) ans.push_back(u);
        return ans;
    }
    template <class T = long long, class V> std::vector<T> sum(const std::vector<V> &a) const {
        assert(a.size() == id.size());
        std::vector<T> ans(count());
        for (int u = 0; u < (int)id.size(); u++) ans[id[u]] += a[u];
        return ans;
    }
    std::vector<int> reachable(detail::ReachQueries qs) const {
        for (auto &[u, v] : qs) {
            u = id[u];
            v = id[v];
        }
        std::vector<int> order(count());
        std::ranges::iota(order, 0);
        return detail::dag_batch(out, order, qs);
    }
    template <class Adj> static Condensation solve(const Adj &adj) {
        std::vector<int> cmp;
        int n = adj.size(), k;
        {
            Rows from(n);
            for (int u = 0; u < n; u++)
                for (const auto &e : adj[u]) from[detail::endpoint(e)].push_back(u);
            std::vector<int> vs, used;
            k = detail::scc_ids(adj, from, cmp, vs, used);
        }
        return Condensation(adj, k, std::move(cmp));
    }
    template <class Adj>
    Condensation(const Adj &adj, int k, std::vector<int> ids)
        : id(std::move(ids)), members(k), out(k) {
        for (int u = 0; u < (int)id.size(); u++) members[id[u]].push_back(u);
        std::vector<int> stamp(k, -1);
        for (int i = 0; i < k; i++)
            for (int u : members[i])
                for (const auto &e : adj[u]) {
                    int j = id[detail::endpoint(e)];
                    if (i == j || stamp[j] == i) continue;
                    stamp[j] = i;
                    out[i].push_back(j);
                }
    }

  private:
    std::vector<int> id;
    Rows members, out;
};
} // namespace cp
#endif
