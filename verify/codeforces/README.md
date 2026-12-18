# Codeforces 几何题验证记录

2026-12-18 从 [Codeforces 题库 API](https://codeforces.com/api/problemset.problems?tags=geometry) 读取评分。按[路线图](../../ROADMAP.md)的四个分段，选择有明确数值或判定输出、可写独立参考解的题目。以下是定向选样，无法据此估算题库覆盖率。

| 分段 | 题目与代码 | 输入上限 | 接口与题目推导 |
| --- | --- | --- | --- |
| <2400，1 题 | [600D](https://codeforces.com/problemset/problem/600/D) 2000 · [代码](600D.cpp) | 坐标绝对值和半径 ≤ 10⁹ | 直接调用 `overlap_area`，两圆交面积 |
| 2400–2799，2 题 | [1036E](https://codeforces.com/problemset/problem/1036/E) 2400 · [代码](1036E.cpp) | 1000 条不共线线段，坐标绝对值 ≤ 10⁶ | 组合调用 `lattice_points`、`intersects` 和 `exact_intersection`。逐段扣掉此前出现过的格点，按坐标去重 |
| 同上 | [87E](https://codeforces.com/problemset/problem/87/E) 2600 · [代码](87E.cpp) | 三个凸多边形各 5 万点，10 万次查询 | 组合调用 `minkowski_sum` 和 `locate_convex`。三倍重心落在三个集合之和内，包含边界 |
| 2800–3199，1 题 | [598F](https://codeforces.com/problemset/problem/598/F) 2900 · [代码](598F.cpp) | 1000 个顶点，100 条直线，坐标至多两位小数 | 补充算法后直接调用。将坐标放大 100 倍，使用新增的整数版 `intersection_length`，最后恢复长度单位 |
| ≥3200，1 题 | [744D](https://codeforces.com/problemset/problem/744/D) 3200 · [代码](744D.cpp) | 红蓝各 1000 点，坐标 1 到 10⁴ | 组合调用凸包定位、垂直平分线、半平面交和裁剪。固定最近蓝点，将包含红点的条件化为一个半平面 |

## 如何复验

仓库根目录运行 `sh tests/check.sh`。脚本将每份题解展开为单文件，编译后执行 [tests/codeforces.py](../../tests/codeforces.py)。本地无需联网。题目程序采用普通 .cpp 文件，独立于 AOJ 和 Library Checker 的 oj-verify 流程。

| 题号 | 公开样例来源与数量 | 随机参考解，每题 40 组 |
| --- | --- | --- |
| 600D | [洛谷镜像](https://www.luogu.com.cn/problem/CF600D) 2 组 | 等半径圆用圆心角公式，另测内切、外切 |
| 1036E | [洛谷镜像](https://www.luogu.com.cn/problem/CF1036E) 2 组 | 枚举线段上全部格点取并，另测三段共点 |
| 87E | [洛谷镜像](https://www.luogu.com.cn/problem/CF87E) 1 组 | 矩形城市按横、纵坐标独立求重心范围 |
| 598F | [洛谷镜像](https://www.luogu.com.cn/problem/CF598F) 1 组 | 将凹多边形拆为三个矩形，按轴裁剪后合并参数区间 |
| 744D | [洛谷镜像](https://www.luogu.com.cn/problem/CF744D) 3 组 | 小规模有界输入枚举三点外接圆，用整数检验约束，另测共圆和无界 |

本地通过 9 组[公开样例](samples.json)、200 组固定种子对拍和 5 组边界用例。未取得完整评测数据，也未向 Codeforces 提交。数值题按题面容差比较，整数和判定题按输出记号逐个比较。

## 发现与限制

- 598F 原浮点截长法对相邻交点逐一判内，每次 O(n²)。[整数重载](../../geometry/line_section.hpp)以跨线事件配对，另合并与直线重合的边，每次 O(n log n)。[对照测试](../../tests/line_section.cpp)用 1000 组简单多边形核对两版结果。
- 744D 若红点在蓝点凸包外或边界上，就能沿分离方向作任意大的圆。有限时，枚举最近蓝点 b 及红点 r，圆心位于 b 的 Voronoi 单元且到 r 不比到 b 远。凸区域上到 b 的最大距离取于顶点。单元逐个用半平面交构造，代码中的窗口大小依赖本题整数坐标范围。
- 在 Apple Clang 21、C++17、-O2 下做过单次规模检查。598F 的 1000 点锯齿形与 100 条水平线核对了截长。744D 的 1000 红点和 1000 蓝点随机输入仅检查可运行性，未对大规模答案做穷举验证。
