#ifndef CPG_PLANAR_DUAL
#define CPG_PLANAR_DUAL
#ifndef CPG_DIJKSTRA
#define CPG_DIJKSTRA
#include <cassert>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
namespace cp::detail {
template <class W>
using MinHeap = std::priority_queue<std::pair<W, int>, std::vector<std::pair<W, int>>,
                                    std::greater<std::pair<W, int>>>;

// d starts at infinity. Each settled vertex is scanned once. Updating parents
// only on strict improvements prevents cycles even along zero-cost arcs.
template <class W, class Heap = MinHeap<W>, class Scan>
void heap_dijkstra(std::vector<W> &d, const std::vector<int> &sources, Scan scan, int target = -1) {
    Heap q;
    for (int s : sources) {
        assert(0 <= s && s < (int)d.size());
        if (d[s] == 0) continue;
        d[s] = 0;
        q.emplace(0, s);
    }
    while (!q.empty()) {
        auto [du, u] = q.top();
        q.pop();
        if (d[u] != du) continue;
        if (u == target) break;
        scan(u, [&](int v, W w) {
            assert(w >= 0);
            if (d[v] <= du || w >= d[v] - du) return false;
            d[v] = du + w;
            q.emplace(d[v], v);
            return true;
        });
    }
}
} // namespace cp::detail
#endif
#include <algorithm>
#include <climits>
#include <optional>
#include <span>
namespace cp {
// Connected loopless undirected embedding. Half-edge 2*i follows the input direction.
struct PlanarDual {
    using W = long long;
    using Point = std::pair<int, int>;
    struct Cut {
        W cost;
        std::vector<int> ids;
    };
    explicit PlanarDual(int n) : n(n) {}
    void reset(int n) { *this = PlanarDual(n); }
    int add(int u, int v, W capacity = 1) {
        assert(0 <= u && u < n && 0 <= v && v < n && capacity >= 0);
        ready = false;
        from.push_back(u);
        from.push_back(v);
        cap.push_back(capacity);
        return int(cap.size()) - 1;
    }
    // Cyclic incident edge ids in counterclockwise order at each vertex.
    bool work(const std::vector<std::vector<int>> &order) {
        ready = false;
        if (!n || (int)order.size() != n) return false;
        return build([&](int u) { return std::span(order[u]); });
    }
    // Requires a crossing-free straight-line drawing with distinct incident rays.
    bool embed(const std::vector<Point> &p) {
        ready = false;
        if (!n || (int)p.size() != n) return false;
        std::vector<int> start(n + 1), ids(from.size());
        for (int u : from) ++start[u];
        for (int u = 1; u <= n; u++) start[u] += start[u - 1];
        for (int h = 0; h < (int)from.size(); h++) ids[--start[from[h]]] = h / 2;
        auto row = [&](int u) { return std::span(ids).subspan(start[u], start[u + 1] - start[u]); };
        for (int u = 0; u < n; u++) {
            auto ray = [&](int id) {
                auto [x, y] = p[from[2 * id] ^ from[2 * id + 1] ^ u];
                return std::pair<W, W>{W(x) - p[u].first, W(y) - p[u].second};
            };
            auto half = [](W x, W y) { return y < 0 || (y == 0 && x < 0); };
            auto less = [&](int i, int j) {
                auto [x, y] = ray(i);
                auto [a, b] = ray(j);
                if (half(x, y) != half(a, b)) return half(x, y) < half(a, b);
                return Wide(x) * b > Wide(y) * a;
            };
            auto a = row(u);
            for (int i : a) if (ray(i) == std::pair<W, W>{0, 0}) return false;
            std::sort(a.begin(), a.end(), less);
            for (int i = 1; i < (int)a.size(); i++) if (!less(a[i - 1], a[i])) return false;
        }
        return build(row);
    }
    int faces() const {
        assert(ready);
        return begin.size();
    }
    std::pair<int, int> sides(int id) const {
        assert(ready);
        return {face[2 * id], face[2 * id + 1]};
    }
    std::vector<int> boundary(int f) const {
        assert(ready);
        std::vector<int> a;
        int h = begin.at(f);
        if (h >= 0) do {
                a.push_back(h / 2);
                h = next[h];
            } while (h != begin[f]);
        return a;
    }
    // Split a shared face between two corners. A dual path crosses a primal cut.
    std::optional<Cut> min_cut(int s, int t) const {
        assert(ready && 0 <= s && s < n && 0 <= t && t < n && s != t);
        int a = -1, b = -1, extra = faces();
        for (int h : begin) {
            int j = h;
            do {
                if (from[j] == s) a = j;
                if (from[j] == t) b = j;
                j = next[j];
            } while (j != h);
            if (a >= 0 && b >= 0) break;
            a = b = -1;
        }
        if (a < 0) return std::nullopt;
        int f = face[a];
        std::vector<bool> split(from.size());
        for (int h = b; h != a; h = next[h]) split[h] = true;
        auto side = [&](int h) { return split[h] ? extra : face[h]; };
        std::vector<int> via(extra + 1, -1);
        std::vector<Wide> d(extra + 1, Wide(1) << 120);
        detail::heap_dijkstra(
            d, {f},
            [&](int u, auto relax) {
                int start = u == f ? a : begin[u];
                int stop = u == f ? b : start;
                int h = start;
                do {
                    int v = side(h ^ 1);
                    if (relax(v, Wide(cap[h / 2]))) via[v] = h;
                    h = next[h];
                } while (h != stop);
            },
            extra);
        assert(d[extra] <= LLONG_MAX);
        Cut ans{W(d[extra]), {}};
        for (int v = extra; v != f; v = side(via[v])) ans.ids.push_back(via[v] / 2);
        return ans;
    }

  private:
    template <class Row> bool build(Row row) {
        int m = cap.size();
        next.assign(2 * m, -1);
        for (int u = 0; u < n; u++) {
            int first = -1, prev = -1;
            for (int id : row(u)) {
                if (id < 0 || id >= m) return false;
                int h = 2 * id + (from[2 * id] != u);
                if (from[h] != u || from[h ^ 1] == u || next[h ^ 1] != -1) return false;
                if (first < 0) first = h;
                // Turn clockwise from the incoming twin to keep the face on the left.
                next[h ^ 1] = prev < 0 ? h : prev;
                prev = h;
            }
            if (first < 0 && n > 1) return false;
            if (first >= 0) next[first ^ 1] = prev;
        }
        if (std::find(next.begin(), next.end(), -1) != next.end()) return false;
        std::vector<bool> seen(n);
        std::vector<int> stack;
        if (m) {
            stack.push_back(0);
            seen[from[0]] = true;
        }
        int reached = 0;
        while (!stack.empty()) {
            int h = stack.back();
            stack.pop_back();
            ++reached;
            int j = h;
            do {
                int v = from[j ^ 1];
                if (!seen[v]) {
                    seen[v] = true;
                    stack.push_back(j ^ 1);
                }
                j = next[j ^ 1];
            } while (j != h);
        }
        if (n > 1 && reached != n) return false;
        face.assign(2 * m, -1);
        begin.clear();
        if (!m) begin.push_back(-1);
        for (int h = 0; h < 2 * m; h++) if (face[h] < 0) {
            int f = begin.size();
            begin.push_back(h);
            for (int j = h; face[j] < 0; j = next[j]) face[j] = f;
        }
        ready = n - m + (int)begin.size() == 2;
        return ready;
    }
    using Wide = __int128;
    int n;
    bool ready = false;
    std::vector<W> cap;
    std::vector<int> from, next, face, begin;
};
} // namespace cp
#endif
