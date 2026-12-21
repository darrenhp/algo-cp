#ifndef CPG_TWO_SAT
#define CPG_TWO_SAT
// Adapted from hitonanode/cplib-cpp/graph/strongly_connected_components.hpp.
#include "../detail/scc_solver.hpp"
namespace cp {
struct SATSolver : DirectedGraphSCC {
    int nb_sat_vars, conflict = -1;
    std::vector<int> solution;
    SATSolver(int n = 0) : DirectedGraphSCC(2 * n), nb_sat_vars(n), solution(n) {}
    void reset(int n) { *this = SATSolver(n); }
    // (x == a) or (y == b)
    void clause(int x, bool a, int y, bool b) { imply(x, !a, y, b); }
    void add_x_or_y_constraint(bool a, int x, bool b, int y) { clause(x, a, y, b); }
    void imply(int x, bool a, int y, bool b) { implication(literal(x, a), literal(y, b)); }
    void force(int x, bool a = true) { clause(x, a, x, a); }
    void equal(int x, int y) {
        imply(x, true, y, true);
        imply(y, true, x, true);
    }
    void different(int x, int y) {
        clause(x, true, y, true);
        clause(x, false, y, false);
    }
    // A prefix flag means some preceding variable is true. Only forward implications
    // are needed; a satisfying assignment can always choose the exact prefix OR.
    void at_most_one(const std::vector<int> &vars) {
        int k = vars.size();
        if (k < 2) return;
        int prev = literal(vars[0], true);
        for (int i = 1; i < k; i++) {
            int x = literal(vars[i], true);
            implication(prev, neg(x));
            if (i + 1 == k) break;
            int next = V;
            V += 2;
            to.resize(V);
            from.resize(V);
            implication(prev, next);
            implication(x, next);
            prev = next;
        }
    }
    bool work() { return run(); }
    bool run() {
        FindStronglyConnectedComponents();
        conflict = -1;
        solution.resize(nb_sat_vars);
        for (int i = 0; i < nb_sat_vars; i++) {
            if (cmp[i] == cmp[i + nb_sat_vars]) {
                conflict = i;
                solution.clear();
                return false;
            }
            solution[i] = cmp[i] > cmp[i + nb_sat_vars];
        }
        return true;
    }

  private:
    int literal(int x, bool a) const {
        assert(0 <= x && x < nb_sat_vars);
        return a ? x : x + nb_sat_vars;
    }
    int neg(int x) const {
        if (x >= 2 * nb_sat_vars) return x ^ 1;
        return x < nb_sat_vars ? x + nb_sat_vars : x - nb_sat_vars;
    }
    void implication(int a, int b) {
        add_edge(a, b);
        if (neg(b) != a) add_edge(neg(b), neg(a));
    }
};
using TwoSat = SATSolver;
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
