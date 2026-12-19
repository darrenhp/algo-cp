#pragma once
#include "recurrence.hpp"
#include <queue>
#include <string>

namespace cp {
// Aho-Corasick on a supplied alphabet. Each letter labels a distinct choice.
template <class M = mint> class AvoidWords {
    using F = FPS<M>;
    std::vector<std::vector<int>> go;
    std::vector<bool> bad;
    int add(int letters) {
        go.emplace_back(letters,-1); bad.push_back(false);
        return int(go.size())-1;
    }
public:
    AvoidWords(const std::string &alphabet, const std::vector<std::string> &forbidden) {
        int k = int(alphabet.size());
        std::vector<int> id(256,-1);
        for (int j = 0; j < k; ++j) {
            int c = (unsigned char)alphabet[j];
            if(id[c] >= 0) throw std::invalid_argument("duplicate letter");
            id[c] = j;
        }
        add(k);
        for (const auto &word : forbidden) {
            int u = 0;
            for (unsigned char c : word) {
                int j = id[c];
                if(j < 0) throw std::invalid_argument("letter outside alphabet");
                if(go[u][j] < 0) go[u][j] = add(k);
                u = go[u][j];
            }
            bad[u] = true;
        }
        std::queue<int> q;
        std::vector<int> fail(go.size());
        for (int &v : go[0]) {
            if(v < 0) v = 0;
            else q.push(v);
        }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            bad[u] = bad[u] || bad[fail[u]];
            for (int j = 0; j < k; ++j) {
                int &v = go[u][j], f = go[fail[u]][j];
                if(v < 0) v = f;
                else fail[v] = f, q.push(v);
            }
        }
    }
    int states() const { return int(go.size()); }
    F terms(int count) const {
        if(count < 0) throw std::invalid_argument("negative term count");
        F r(count), a(states()), b(states()); a[0] = !bad[0];
        for (M &x : r) {
            std::fill(b.begin(),b.end(),M(0));
            for (int i = 0; i < states(); ++i) if(a[i]) {
                x += a[i];
                for (int j : go[i]) if(!bad[j]) b[j] += a[i];
            }
            a.swap(b);
        }
        return r;
    }
    LinearRecurrence<M> recurrence() const { return LinearRecurrence<M>::infer(terms(2*states())); }
};
} // namespace cp
