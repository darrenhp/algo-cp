#pragma once
#include <array>
#include <cassert>
#include <vector>
// 骰子滚动与全部朝向 · 单次滚动 O(1)
// 六面顺序为上、下、北、南、西、东。方向 N/S/W/E 表示向相应方向滚动，R 表示从上看顺时针转。重复标号可能产生相同结果。
namespace cp {
struct Dice {
    std::array<int, 6> face{0, 1, 2, 3, 4, 5};
    void roll(char dir) {
        auto turn = [&](int a, int b, int c, int d) {
            int x = face[d];
            face[d] = face[c];
            face[c] = face[b];
            face[b] = face[a];
            face[a] = x;
        };
        switch (dir) {
        case 'N':
            turn(0, 2, 1, 3);
            break;
        case 'S':
            turn(0, 3, 1, 2);
            break;
        case 'W':
            turn(0, 4, 1, 5);
            break;
        case 'E':
            turn(0, 5, 1, 4);
            break;
        case 'R':
            turn(2, 5, 3, 4);
            break;
        default:
            assert(false);
        }
    }
    std::vector<Dice> orientations() const {
        std::vector<Dice> ans;
        for (auto path : {"", "NN", "S", "N", "E", "W"}) {
            auto d = *this;
            while (*path)
                d.roll(*path++);
            for (int i = 0; i < 4; i++) {
                ans.push_back(d);
                d.roll('R');
            }
        }
        return ans;
    }
};
} // namespace cp
