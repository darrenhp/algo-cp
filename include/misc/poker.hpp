#pragma once
#include <array>
#include <algorithm>
#include <string_view>
#include <cassert>
#include <utility>
#include <functional>

// 五张扑克牌型与大小比较 · O(1)
// 输入五张不同的牌，两字符表示，点数 23456789TJQKA，花色 CDHS。分数越大越强。首项从 0 到 8 对应高牌、对子、两对、三条、顺子、同花、葫芦、四条、同花顺。
namespace cp {
inline std::array<int, 6> poker_score(std::array<std::string_view, 5> cards) {
    using namespace std::literals;
    std::array<int, 15> cnt{};
    bool flush = true;
    for (auto s : cards) {
        assert(s.size() == 2 && "23456789TJQKA"sv.contains(s[0]) && "CDHS"sv.contains(s[1]));
        ++cnt["23456789TJQKA"sv.find(s[0]) + 2];
        flush &= s[1] == cards[0][1];
    }
    std::array<std::pair<int, int>, 5> g{};
    int n = 0;
    for (int i = 2; i <= 14; ++i)
        if (cnt[i])
            g[n++] = {cnt[i], i};
    std::ranges::sort(g, std::greater<>{});
    int high = 0;
    if (n == 5) {
        if (g[0].second - g[4].second == 4)
            high = g[0].second;
        else if (g[0].second == 14 && g[1].second == 5)
            high = 5;
    }
    if (high)
        return {flush ? 8 : 4, high};
    int a = g[0].first, b = g[1].first;
    int kind = a == 4             ? 7
               : a == 3 && b == 2 ? 6
               : flush            ? 5
               : a == 3           ? 3
               : a == 2 && b == 2 ? 2
               : a == 2           ? 1
                                  : 0;
    std::array<int, 6> score{kind};
    for (int i = 0; i < n; ++i)
        score[i + 1] = g[i].second;
    return score;
}
} // namespace cp
