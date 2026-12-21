# 竞赛几何速查

下表的文件名省略 `geometry/` 和 `.hpp`。所有公开接口都在 `geo` 下。使用 C++23，点和下标均按输入顺序计，下标从 0 开始。点集和多边形共用 `Polygon<T>`。二维角度以弧度表示，逆时针为正。

## 成员方法

下列方法都可在 const 对象上调用。类内声明，类外在同一头文件中转调 `geo::` 自由函数。只依赖基础模块的代码无需包含总入口。

| 头文件 | 类型 | 常用成员 |
| --- | --- | --- |
| point2d | Point2d | `a.distance(b)`、`a.angle(b)`、`a.directed_angle(b)`、`a.orient(b,c)`、`a.ccw(b,c)` |
| line | Line | projection、reflection、distance、parallel、perpendicular、intersects、intersection |
| line | Segment | length、contains、distance、intersects、intersection |
| linear | Ray | contains、distance、intersects、intersection |
| circle | Circle | contains、relation、intersection、overlap_area、tangent_points |
| triangle_centers | Triangle | locate、incircle、circumcircle、centroid、orthocenter、fermat_point。中心构造统一转为 Real |
| convex_polygon | ConvexPolygon | area、area2、diameter2、centroid 为 O(n)，locate、support、intersect、tangents 为 O(log n) |
| space | Line3d、Plane、Triangle3d、Sphere | 投影、距离、交点、三角形面积、射线求交、球体积等，按对象选择 |

`Polygon<T>` 仍是 vector 别名，可直接调用 `geo::area(p)` 等函数。不同返回类型的交点重载建议传入明确类型，例如 `c.intersection(geo::Line<geo::Real>{a,b})`，避免花括号参数产生歧义。

## 三种常用组合

```cpp
#include "geometry/geometry.hpp"
using namespace geo;

void solve(const Polygon<long long>& p, IPoint q) {
    auto h = convex_hull(p);
    if (h.size() < 3) return;
    ConvexPolygon<long long> poly(h);
    int i = poly.support({1, 2});     // h[i] 最大化 x + 2y
    auto ids = convex_hull_indices(p);
    std::cout << ids[i] << '\n';      // 原始点编号
    if (poly.locate(q) == Location::Outside) {
        auto [a, b] = poly.tangents(q);
        std::cout << h[a] << ' ' << h[b] << '\n';
    }

    auto constraints = polygon_to_halfplanes(h);
    constraints.push_back(line_abc(1, 0, -3)); // x >= 3
    auto region = halfplane_region(constraints);
    if (region.type == RegionType::Bounded) {
        auto disk = minimum_enclosing_circle(region.vertices);
        if (disk) std::cout << disk->r << '\n';
    }

    Polygon<Real> f(h.begin(), h.end());
    auto circle = maximum_incircle(f);
    std::cout << overlap_area(circle, f) << '\n';
}
```

## 基础、精确计算与线性对象

| 模块 | 接口和约定 |
| --- | --- |
| point2d | `ccw(a,b,c)` 左右为 +1/−1，在线段上为 0，在 a 后方为 +2，越过 b 为 −2。另有 `angle`、`directed_angle`、`argument_less`、`almost_equal`、复数乘除 |
| linear | `parallel`、`perpendicular`、`collinear`、`line_abc`、`angle_bisector(a,o,b)`、`perpendicular_bisector`。直线和射线都用两个不同的点表示。射线的 a 是起点，b 指示方向。射线与射线用 `intersects` 判断，射线与线段可取交集 |
| exact | `exact_orient`、`exact_intersection`、`incircle_sign` 接收整数坐标，内、外、共圆分别返回 +1、−1、0，前三点须不共线。交点坐标为约分后的 `Rational{num,den}`。使用带溢出检查的有符号 128 位整数，超限抛出 `std::overflow_error`。仅这些专用接口和有理数运算有检查。中间值也可能超限 |
| exact | `Measured(value,error)` 传播四则运算的绝对误差估计，`certain_sign()` 不确定时返回空。假设使用有限的正规浮点值，不提供任意精度或严格区间证明 |

## 凸包、半平面与点集

除显式接收散点的接口以外，凸多边形算法使用去重、无共线中间点的逆时针凸包。方向由 `sign(area2(p))` 判断。

| 模块 | 接口 | 复杂度与限制 |
| --- | --- | --- |
| calipers | `hull_chain(p,upper)`、`convex_hull_indices(p,keep)`、`closest_pair_indices`、`furthest_pair_indices` | 散点 O(n log n)，重合点的凸包编号取首次出现。点对接口要求至少两个输入点 |
| calipers | `furthest_pair(h)`、`bounding_boxes(h)` | 非空凸包 O(n)。分别返回最远点对、最小宽度和面积或周长最小的两个矩形顶点序列 |
| calipers | `convex_distances(a,b)` | 两非空凸包的最小、最大距离。通过闵可夫斯基差计算，非退化时 O(n+m) |
| rotating_calipers | `rotating_calipers(h,visit)`、`antipodal_pairs(h)` | O(n)。前者逐边提供一个最远顶点，后者返回去重的无序对，含平行支撑边的端点组合 |
| rotating_calipers | `multi_calipers(h,dirs,visit)` | m 个相对方向，O(mn) 时间、O(m) 空间。两个回调接口都要求至少三点才触发 |
| inscribed_polygon | `maximum_area_triangle(h)`、`maximum_area_quadrilateral(h)` | O(n²)，返回可空结果。indices 为凸包下标，area2 为二倍面积 |
| inscribed_polygon | `maximum_area_polygon(h,k)` | k 为 3 或 4 时使用专用算法，其他有效 k 用扇形 DP 加卡壳，O(kn³) 时间和 O(kn) 空间。k 不在 [3,n] 时返回空 |
| support_lines | `minimum_area_parallelogram(h)` | O(n²) 枚举支撑带方向对，输出四个浮点顶点。空集返回空，点或线段重复端点 |
| support_lines | `common_tangents(a,b)` | 两个各至少三点且严格分离的凸包，O(m+n log m)。t.first、t.second 分别为两凸包上的接触点下标，t.inner 表示内公切线 |
| convex_polygon | `ConvexPolygon<T>` 的 `locate`、`support`、`intersect`、`tangents` | 至少三个顶点，构造 O(n)，查询 O(log n)。外点切线返回凸包内下标，直线重叠边返回两端点 |
| halfplane | `halfplane_intersection(v,ordered)` | 有向直线左侧含边界。默认 O(n log n)。已按 `plane_less` 从正 x 轴排序可传 true，O(n)。空集和无界区域均返回空序列 |
| halfplane | `halfplane_region`、`feasible_point` | 前者区分 Empty、Unbounded、Bounded，后者求可行点。随机增量求可行点最坏 O(n²)。无界时仅提供可行点 |
| halfplane | `polygon_kernel`、`convex_intersection_linear`、`maximum_incircle` | 逆时针简单多边形的核 O(n log n)，两个正面积凸多边形交 O(n+m)，凸多边形最大内切圆 O(n × 迭代次数) |
| dynamic_hull | `IncrementalHull<T>`、`DynamicHull<T>` | 插入均摊 O(log n)，输出 O(h)。后者支持重复点和删除，删除后首次取凸包 O(n log n) 重建 |
| dynamic_hull | `convex_layers`、`convex_triangulation_dp` | 逐层剥离含共线边界，层号从 1 开始，最坏 O(n² log n)。凸多边形最小三角剖分代价 DP 为 O(n³)，传入三点代价函数 |
| manhattan | `manhattan`、`chebyshev`、`manhattan_transform`、`manhattan_diameter`、`manhattan_nearest`、`manhattan_mst` | 使用 long long，保证变换、差和总和不溢出。直径 O(n)，批量最近邻和 MST 均 O(n log n)，边为 (距离,i,j) |
| kd_tree | `KDTree<T>(p).nearest(q,exclude)` | 静态，返回原始下标，无候选返回 −1。平均构建 O(n log n)，最坏单次查询 O(n) |

### 用多指针卡壳求投影范围

每条边的方向记作 e，传入的 (x,y) 表示 x·e + y·rot90(e)。例如用两个相反方向找投影区间两端的顶点。方向系数与点积的乘积需要能放入 Wide<T>。

```cpp
#include "geometry/rotating_calipers.hpp"

void print_extremes(const geo::Polygon<long long>& p) {
    auto h = geo::convex_hull(p);
    geo::multi_calipers(h, {{-1,0},{1,0}}, [&](int i, const auto& ids) {
        // 第 i 条边的方向上，最小投影在 h[ids[0]]，最大投影在 h[ids[1]]。
        std::cout << i << ' ' << ids[0] << ' ' << ids[1] << '\n';
    });
}
```

## 圆与三角形

| 模块 | 主要接口 | 说明 |
| --- | --- | --- |
| circle_geometry | `relation`、`intersection`、`sector_area`、`circular_segment_area` | 圆圆关系为枚举。点或直线在圆内或穿过圆为 −1，接触为 0，外离为 +1 |
| circle_geometry | `common_tangents`、`invert`、`apollonius_locus`、`apollonius` | 重合圆的公切线返回空 optional。反演基圆半径为正，点不能是反演中心。轨迹两定点相异，比例为正。三圆相切问题要求圆心不共线，返回有限正半径解 |
| circle_union | `overlap_area(c,p)`、`signed_disk_triangle(c,a,b)` | 简单多边形交面积 O(n)，以圆心为第三顶点的有向三角形交面积 O(1) |
| circle_union | `circle_coverage`、`circle_union_area`、`maximum_circle_cover` | O(n² log n)。覆盖数组下标 k 从 1 开始，表示至少 k 重覆盖的面积。固定半径覆盖计入边界点 |
| triangle_centers | `Triangle<Real>`、`from_sides`、`heron`、`cosine_angle`、`sine_side`、`similar`、`congruent` | a、b、c 分别为对应顶点的对边。构造失败返回空 optional |
| triangle_centers | `centroid`、`orthocenter`、`excircle`、`nine_point_circle`、`fermat_point`、`barycentric`、`locate` | 中心和重心坐标要求非退化三角形。`excircle(a,b,c)` 取 a 对面的旁切圆。内心、外心及半径取 `incircle`、`circumcircle` 的 center、r |

## 多边形、扫描线与平面图

| 模块 | 接口与复杂度 |
| --- | --- |
| simple_polygon | `perimeter`、`is_convex` 为 O(n)，凸性检查假设多边形简单。`is_simple`、耳切法 `triangulate` 和 `intersection_length` 为 O(n²)。三角剖分输出原顶点下标。`pick` 返回内部、边界格点数，`lattice_points` 包含两端 |
| line_section | 整数坐标的 `intersection_length(p,line)`，O(n log n) 时间、O(n) 空间，计入重合边。示例见 [CF598F](verify/codeforces/598F.cpp) |
| polygon_union | `polygon_union_area` 通过交点分条，E 条边最坏 O(E³ log E)。逆时针凸多边形可用 `convex_union_area`，O(E² log E)。`visibility_graph(p,a,b)` 和 `shortest_path(g)` 求简单多边形内部含边界的最短距离，建图最坏 O(n⁴) |
| rectangle_union | `rectangle_union(boxes,k)` 面积、周长、至少 1 到 k 重覆盖面积，O(kn log n) 时间、O(kn) 空间。按左下、右上输入坐标。整数使用 `Box<long long>`，差值和区间长度须能存入 long long |
| sweep | `any_intersection` 返回一对从 0 开始的相交线段下标，无交返回 {-1,-1}，整数输入 O(n log n)。`angular_order` 返回极角排序下标。`rotating_swaps` 要求各点不同，每次相邻交换前调用 visit(order,i,j)，O(n² log n)，同角度的一批交换完成后才是新的投影顺序 |
| arrangement | `arrangement(segments)` 两两求交、拆边并构造半边，提供 twin、next 和 walk。walk 是单条边界游走，非连通图未合并同一面的多个边界。`locate_face` 线性扫描取包含查询点的最小正向边界，外部为 −1。适合中小规模 |

## 三维、剖分与优化

| 模块 | 接口与限制 |
| --- | --- |
| point3d | `Vec3 = Point3d<Real>`，`dot`、`cross`、`triple`、Rodrigues 旋转 `rotate`、大圆距离 `great_circle`。三维整数运算保持原类型 |
| space | `Line3d{a,b}`、`Plane{point,normal}`、`Triangle3d`、`Sphere`。支持投影、镜像、最近点、面线交、面面交、`ray_triangle(origin,direction,t)`、球面交圆、球冠体积、球体交体积。无唯一交对象时返回空 |
| polyhedron | `convex_hull3d` 增量法，最坏 O(n² log n)，共面返回空，输出外向三角面下标。`polyhedron(p,faces)` 对闭合且方向一致的非零体积网格计算表面积、体积、重心。`minimum_enclosing_sphere` 随机增量，空集返回空 |
| delaunay | `delaunay` 抛物面提升，复杂度同三维凸包。输入去重，全共圆作扇形剖分，全共线返回空。`voronoi(p,window)` 在凸窗口内逐个裁剪，最坏 O(n²(n+m))。`euclidean_mst` 用稠密 Prim，O(n²) 时间、O(n) 辅助空间，返回下标对 |
| optimization | `geometric_median` 用修正 Weiszfeld 迭代，`enclosing_ellipse` 用 Khachiyan 迭代后外扩，均为近似算法。每轮 O(n)。椭圆要求点集不共线，evaluate(p) ≤ 1 表示覆盖 |

浮点几何共用绝对容差。接近共面、共圆或长宽比极大的输入可能导致拓扑判定与面积误差，尤其是抛物面提升和多次裁剪。应按题目缩放坐标，整数方向判断可先用精确接口。
