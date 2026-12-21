# cp_geometry

面向算法竞赛的二维与三维 C++17 头文件库，使用支持 `__int128` 的 GCC 或 Clang。
接口参考 [hitonanode 的 Point2d](https://github.com/hitonanode/cplib-cpp/blob/master/geometry/geometry.hpp)，
保留点的成员运算，把涉及多个对象的算法写成 `geo` 命名空间下的自由函数。
可包含 `geometry/geometry.hpp` 或只包含需要的模块。

**[完整模块速查与组合示例](MODULES.md)** · [公开题目验证](verify/) · [本地测试](tests/) · [开发计划](ROADMAP.md)

| 题型 | 推荐入口 |
| --- | --- |
| 直线、射线、三角形、精确交点 | [linear](../../include/geometry/linear.hpp)、[triangle_centers](../../include/geometry/triangle_centers.hpp)、[exact](../../include/geometry/exact.hpp) |
| 凸包、旋转卡壳、半平面交 | [calipers](../../include/geometry/calipers.hpp)、[convex_polygon](../../include/geometry/convex_polygon.hpp)、[halfplane](../../include/geometry/halfplane.hpp) |
| 圆、多边形、面积并 | [circle_union](../../include/geometry/circle_union.hpp)、[simple_polygon](../../include/geometry/simple_polygon.hpp)、[polygon_union](../../include/geometry/polygon_union.hpp) |
| 扫描线、矩形、平面图 | [sweep](../../include/geometry/sweep.hpp)、[rectangle_union](../../include/geometry/rectangle_union.hpp)、[arrangement](../../include/geometry/arrangement.hpp) |
| 动态凸包、最近邻、曼哈顿 MST | [dynamic_hull](../../include/geometry/dynamic_hull.hpp)、[kd_tree](../../include/geometry/kd_tree.hpp)、[manhattan](../../include/geometry/manhattan.hpp) |
| Delaunay、Voronoi、几何优化 | [delaunay](../../include/geometry/delaunay.hpp)、[optimization](../../include/geometry/optimization.hpp) |
| 空间直线、球、三维凸包 | [space](../../include/geometry/space.hpp)、[polyhedron](../../include/geometry/polyhedron.hpp) |

## 开发计划

下一阶段优先用 Codeforces 历史题验证已有模块，补充退化输入测试，再优化大规模点集算法和动态查询。当前动态凸包在删除后首次查询时重建，欧氏最小生成树采用 O(n²) 的 Prim 算法。更快的实现、几何与 DP 的组合、精确计算等任务已列入[开发路线图](ROADMAP.md)。

路线图中的 CF 分段用于选题和安排验证顺序。[首批 5 道 CF 题的验证记录](verify/codeforces/README.md)包含公开样例和小规模对拍，目前尚未系统统计各分段的题目覆盖率。现有接口、复杂度和适用条件请查阅[模块速查](MODULES.md)。

## 成员方法与自由函数

只包含所需头文件即可使用对应成员方法。成员调用转发到同一份实现，原有函数名和聚合初始化方式保留。

```cpp
#include "geometry/circle.hpp"

int main() {
    const geo::Circle c{{0, 0}, 2};
    const geo::Segment<geo::Real> s{{-3, 0}, {3, 0}};
    auto hits = c.intersection(s);   // 同 geo::intersection(c, s)
    std::cout << hits.size() << ' ' << s.contains(c.center) << '\n';
}
```

[成员方法速查](MODULES.md)列出各类可调用的方法。跨模块算法继续按需包含，如求圆与多边形交面积时包含 `circle_union.hpp` 并调用 `geo::overlap_area(c,p)`。

## 旋转卡壳

[可运行示例](examples/calipers.cpp) 演示从散点生成凸包，求对踵点对、最小外接平行四边形和最大面积内接四边形，再把答案还原为输入编号。

- [通用卡壳](../../include/geometry/rotating_calipers.hpp) 支持逐边回调、多个方向的支撑点和对踵点对枚举。
- [内接多边形](../../include/geometry/inscribed_polygon.hpp) 支持最大面积三角形、四边形和指定顶点数的内接多边形。
- [支撑线](../../include/geometry/support_lines.hpp) 支持严格分离的两凸包公切线和最小面积外接平行四边形。

## 从点集到覆盖圆

下面求整数点集的凸包，保留直线左侧区域，再求该区域的最小覆盖圆。圆盘是凸集，覆盖所有顶点就覆盖整个区域。

```cpp
#include "geometry/convex_hull.hpp"
#include "geometry/minimum_enclosing_circle.hpp"
using namespace geo;

int main() {
    Polygon<long long> p{{0,0}, {4,0}, {4,4}, {0,4}, {1,2}};
    auto h = convex_hull(p);
    auto region = convex_cut(h, Line<long long>{{0,0}, {4,4}});
    if (auto disk = minimum_enclosing_circle(region))
        std::cout << area(region) << ' ' << disk->center << ' ' << disk->r << '\n';
    // 8 2 2 2.82843
}
```

[完整输入输出示例](examples/cut_circle.cpp) 读取 n、n 个点、直线起点和终点。
[凸包示例](examples/convex_hull.cpp) 使用 Library Checker 的多组输入格式。

## 二维基础模块

以下路径均相对于 [geometry/](../../include/geometry/)。n、m 为输入点数。未标复杂度的单次基础运算为 O(1)。

| 头文件 | 主要接口 | 复杂度 |
| --- | --- | --- |
| point2d.hpp | `dot`、`det`、`norm2`、`norm`、`rot90`、`rotate`、`normalized`、`orient`、`sort_by_argument` | 极角排序 O(n log n) |
| line.hpp | `contains`、`intersects`、`intersection`、`projection`、`reflection`、`distance` | O(1) |
| polygon.hpp | `area2`、`area`、`centroid`、`locate`、`convex_cut`、`convex_intersection` | 前五项 O(n)，凸多边形交逐边裁剪 O(m(n+m)) |
| convex_hull.hpp | `convex_hull`、`locate_convex`、`diameter2` | 依次 O(n log n)、O(log n)、O(n) |
| minkowski_sum.hpp | `minkowski_sum` | 两个非退化凸包 O(n+m)，点或线段参与时 O((n+m) log(n+m)) |
| closest_pair.hpp | `closest_pair` 返回一对原始点 | O(n log n) |
| circle.hpp | `contains`、圆线及圆圆 `intersection`、`tangent_points`、`overlap_area` | O(1) |
| triangle.hpp | `circumcircle`、`incircle` | O(1) |
| minimum_enclosing_circle.hpp | `minimum_enclosing_circle`，可传随机种子 | 随机打乱后期望 O(n) |

## 组合约定

- `IPoint = Point2d<long long>`，`Point = Point2d<Real>`，`Real = long double`。同一次模板调用使用相同坐标类型。用 `Point(p)` 转换单点，用 `Polygon<Real> f(h.begin(), h.end());` 转换整个凸包。圆、三角形构造、凸多边形交和最小覆盖圆使用浮点输入。
- `Polygon<T>` 就是 `std::vector<Point2d<T>>`，不重复首点。正向为逆时针。`orient(a,b,c)` 左转返回 1，右转返回 -1，共线返回 0。`area2` 为有符号二倍面积，`area` 非负。零面积时重心为空。两种点定位都返回 `Location::Outside`、`Boundary` 或 `Inside`。
- `convex_hull(p)` 从字典序最小点开始，去重且去掉共线中间点。全共线时只留端点。传入第二参数 `true` 保留边上各点，全共线时按字典序返回。凸包定位、直径平方、闵可夫斯基和都要求默认形式的凸包，支持空集、单点和线段。少于两点时直径平方为 0，最近点对为空。
- `Line<T>{a,b}` 要求两点不同。`Segment<T>{a,b}` 允许退化为点。直线无唯一交点返回空 optional。线段求交依次用 0、1、2 个浮点点表示无交、单点、重合段两端。整数判断相交优先用 `intersects`。投影、反射及点到线的距离均把线放在第一个参数。
- `convex_cut` 保留有向直线左侧及边界。`convex_intersection(region, clip)` 要求两个输入均凸，第二个是正面积的逆时针多边形。裁剪结果可能为空、点或线段，也可能保留共线点，传给严格凸包算法前可再调用 `convex_hull`。
- `Circle{center,r}` 要求半径非负。`contains` 包含圆周。圆圆求交返回 `optional<Polygon<Real>>`，空 optional 表示无穷多交点，有值但容器为空表示无交。共线三点无外接圆和内切圆，空集无最小覆盖圆。
- 旋转使用弧度，正角逆时针。极角排序原地进行，范围为 (−π, π]，原点视为角度 0，同方向按长度递增。零向量不能单位化。

## 数值边界

整数点积、叉积、距离平方和二倍面积用有符号 128 位累加。点的加减、数乘、旋转 90 度仍在原坐标类型内完成。请确保坐标差、闵可夫斯基和及中间结果均能容纳。输出宽整数时需自行转十进制或确认范围后转为 long long。

浮点 `sign` 使用绝对容差 `geo::eps`，默认 1e-12，可按数据尺度调整。排序和点相等使用精确比较，近似相等用 `near`。长度与叉积的量纲不同，近共线、大坐标或极小尺度下可能误判。外接圆直接检查行列式是否为零，近共线时圆心可能很不稳定。整数输入尽量在构造交点前完成方向判断。

## 编译、提交和测试

在仓库根目录执行以下命令。展开工具递归合并本库使用的双引号本地头文件，保留标准库引用，每个本地文件只展开一次。

```sh
python3 tools/expand.py examples/cut_circle.cpp > main.cpp
c++ -std=c++17 -O2 main.cpp -o main
sh tests/check.sh
```

测试脚本逐个编译头文件，运行边界用例和固定种子的随机对拍，检查展开后的验题代码，再编译示例并核对输出。可通过环境变量 CXX 指定编译器。使用 `SANITIZE=1 sh tests/check.sh` 对本地测试启用 AddressSanitizer 和 UndefinedBehaviorSanitizer。

| 测试文件 | 主要检查 |
| --- | --- |
| [test.cpp](tests/test.cpp) | 基本运算、凸包、点对、闵可夫斯基和、最小覆盖圆 |
| [calipers.cpp](tests/calipers.cpp) | 枚举子集核对最大面积内接多边形，检查对踵点、支撑方向、公切线和外接平行四边形 |
| [advanced.cpp](tests/advanced.cpp) | 卡壳、切线、半平面交、面积并、KD 树、曼哈顿最近邻和 MST |
| [contracts.cpp](tests/contracts.cpp) | 边界语义、精确运算、三角形、射线、凸包分层 |
| [spatial.cpp](tests/spatial.cpp) | 三维凸包、覆盖球、Delaunay、平面图、动态凸包、扫描线 |
| [coverage.cpp](tests/coverage.cpp) | 对照格子枚举检查面积、周长及覆盖次数，校验圆的各重覆盖面积之和 |

### 使用公开测试数据

[verify/aoj](verify/aoj) 包含投影、凸包直径、圆与多边形交面积。
[verify/yosupo](verify/yosupo) 包含极角排序、静态凸包、最近与最远点对、曼哈顿最小生成树、矩形面积并。

```sh
python3 -m venv /tmp/cp-geometry-venv
. /tmp/cp-geometry-venv/bin/activate
python -m pip install 'setuptools<81' online-judge-verify-helper==5.6.0
oj-verify run verify/*/*.test.cpp
```

需要网络及 Git。工具在本机下载或生成公开数据并运行 checker，不向 OJ 账号提交代码。
要单独验证某题，可将最后一行的通配符换成对应的 .test.cpp 路径。
