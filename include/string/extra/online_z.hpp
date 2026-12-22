#pragma once
#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

// 在线 Z 函数 · 追加均摊 O(1)，查询 O(1)
// 位置从 0 开始，get(0) 等于当前长度。每次追加后旧位置的 Z 值可能增长。
namespace cp {
class OnlineZ {
    std::string s;
    std::vector<int> z;
    int first = 1;

  public:
    int size() const { return int(s.size()); }
    int get(int i) const {
        assert(0 <= i && i < size());
        int j = i % first;
        return j ? std::min(z[j], size() - i) : size() - i;
    }
    void push(char c) {
        int n = size(), period = first;
        s += c;
        z.push_back(0);
        while (first <= n) {
            int j = first % period, k = n - first;
            if (j && z[j] < k)
                z[first] = z[j];
            else if (s[k] == c)
                break;
            else
                z[first] = k;
            ++first;
        }
    }
};
} // namespace cp
