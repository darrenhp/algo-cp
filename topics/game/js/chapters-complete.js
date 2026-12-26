import { DIAGRAMS } from "./diagrams.js";

export const COMPLETE_CHAPTERS = [
  {
    id: "thermography-canonical",
    num: "13",
    title: "局面化简、降温与温度图",
    summary: "两块棋盘都能抢先走时，先抢哪一块更值？把每一步的代价逐渐调高，观察双方愿意争夺到什么时候，就能比较抢先的价值。",
    keywords: ["Thermography", "Cooling", "Heating", "Thermostrat", "Atomic Weight", "All-Small", "Domineering", "Toads-and-Frogs", "可逆步"],
    html: example => String.raw`
      <h2>先比较局面，再删走法</h2>
      <p>这里沿用<a href="#surreal-partizan">左右走法的记号</a>。比较 $G\le H$，意思是从左方的角度，$H$ 至少和 $G$ 一样好。可以用两个游戏的差判定，也可以递归检查两种反例。</p>
      <ul>
        <li>若 $G$ 有一个左选项 $G^L\ge H$，左方在 $G$ 先走就能达到或超过 $H$，原比较不成立。</li>
        <li>若 $H$ 有一个右选项 $H^R\le G$，右方在 $H$ 先走就能压到或低于 $G$，原比较也不成立。</li>
      </ul>
      <p>两种反例都不存在时，<code>leq(G,H)</code> 才返回真。部分局面不可比，不能用“比较失败”推出严格大于。</p>
      <p><code>make_canonical</code> 会反复做两种化简。第一种是去掉受支配的选项。例如 $\{0,1\mid3\}$ 中，左方有 1 就不必保留 0，化成 $\{1\mid3\}=2$。右方则保留较小的选择。</p>
      <details class="derivation"><summary>第二种化简怎样绕过可逆步？</summary>
        <p>若左方走到 $G^L$ 后，右方可以立刻应到 $G^{LR}\le G$，这步就可逆。用 $G^{LR}$ 的所有左选项替换原来的 $G^L$。例如 $\{*\mid\}$ 的唯一左步走到星号，右方可以应到 0。原局面是后手胜，等价于 0，所以可以绕过该步。0 没有左选项，最后得到 $\{\mid\}$。</p>
        <p>对右步则反过来，检查左方能否应到不小于原局面的状态。每次替换后都要重新检查支配关系。</p>
      </details>
      <h2>两条线交在哪里</h2>
      <p>设有开关 $S=\{2\mid-1\}$。左方先走可得到 2，右方先走会把结果压到 −1。对走一步的人收取 $t$ 的代价，按左方收益计，两条线是 $2-t$ 和 $-1+t$。在 $t=3/2$ 时它们相遇于 $1/2$。横坐标给出均值，纵坐标给出温度。</p>
      <p>若选项本身也有走法，就要沿它的另一面读数。设 $L_G(t)$、$R_G(t)$ 分别是局面的左、右边界。还没冻结时，左方行动之后轮到右方，因此有</p>
      $$\begin{aligned}
      L_G(t)&amp;=\max_{X\in G^L}\bigl(R_X(t)-t\bigr),\\
      R_G(t)&amp;=\min_{Y\in G^R}\bigl(L_Y(t)+t\bigr).
      \end{aligned}$$
      <p>两墙相遇后，图中沿均值画竖线。<code>cool</code> 在严格超过温度后直接取均值，临界点还可能留有星号之类的无穷小项。<code>heat</code> 则给每步补贴。模板对纯数值局面的温度统一记为 −1。</p>

      <h2>手算一次嵌套开关</h2>
      <p>令 $R=\{1\mid-1\}$，再构造 $G=\{2\mid R\}$。在 $0\le t\le1$ 时，$R$ 的左墙为 $1-t$。因此 $G$ 的右墙一直是 $(1-t)+t=1$。左墙是 $2-t$，两者在 $t=1$ 相遇。均值和温度都是 1。</p>
      ${example("求局面的均值和温度", {partizan_thermograph: "规范形与温度图"}, `
cp::PartizanArena a;
// 先构造 {1 | -1}，把它作为右方的选择。
int right = a.make_canonical({a.integer(1)}, {a.integer(-1)});
int game = a.make_canonical({a.integer(2)}, {right});
auto t = a.thermograph(game);
assert(t.mean == cp::Rational(1));
assert(t.temperature == cp::Rational(1));`)}
      <details class="checkpoint"><summary>给整个局面加上一个纯数 3，会改变温度吗？</summary>
        <p>不会。两条墙同时平移 3，相遇的高度不变。新的均值是 4，温度仍为 1。</p>
      </details>
      ${DIAGRAMS.coolingAndAtomic()}

      <h2>温度图能告诉我们多少</h2>
      <p>有多个分量时，<code>thermostrat_move</code> 按温度图宽度建议一步，返回 0 基分量下标和标准形中的后继编号。找不到候选时返回 $(-1,-1)$。它可以帮助决定先搜索哪里，不能作为最优性的证明。</p>
      <p>全小博弈要求每个可达局面要么双方都有走法，要么双方都没有。它们的均值同为 0，但 $*$ 和 $\uparrow=\{0\mid *\}$ 的胜负不同。原子权用来进一步比较这类微小优势。递推时左选项的原子权减 2，右选项的加 2，若结果是整数还需要与远程星比较。</p>
      <aside class="lesson-note"><code>atomic_weight</code> 返回代表原子权的局面编号，整数修正只检查初值附近各 64 个整数。<code>domineering</code> 的棋盘至多 64 格，搜索仍可能随格数指数增长。<code>toads_and_frogs</code> 也适合先拿小局面核对。</aside>
      <p class="lesson-ref">延伸阅读　Conway《On Numbers and Games》与 Berlekamp、Conway、Guy《Winning Ways》中的正则形式和温度图。</p>
    `
  },

  {
    id: "smith-octal-nimstring",
    num: "14",
    title: "有环游戏求和、八进制规则与反常商",
    summary: "两个局面单独玩都能赢，放在一起却可能只能保平。要合并游戏，先弄清楚它能不能无限走、一步能拆出几堆、最后一步由谁获胜。",
    keywords: ["Octal", "Arithmetic Period", "Smith", "Loopy", "Misere Quotient", "Nimstring", "Dots and Boxes", "Dawson", "Kayles"],
    html: example => String.raw`
      <h2>有环的胜态也可能没有有限 SG 值</h2>
      <p>设终点 2 无路可走。0 可以走到 1 或 2，1 也可以走到 0 或 2。从任一点都能直接走到 2，所以 0 和 1 都是先手必胜。可若给它们各填一个普通 SG 值，就会发现先给谁算都会依赖另一个。</p>
      <p>单局只求胜负时，直接用<a href="#cat-and-mouse">三色逆推</a>即可。若要求几个独立有环游戏的和，Smith 的广义 SG 还要保存哪些有限值可以一步到达。上例中 0 和 1 都记作 $\infty(\{0\})$，因为一步可到的有限值只有终点的 0。</p>
      <p>先把所有有限分量异或为 $k$，约定无限移动算平局。每回合只能走一个分量。</p>
      <ul>
        <li>没有无穷型分量时，$k=0$ 则负，否则胜。</li>
        <li>只剩一个 $\infty(S)$ 时，若 $k\in S$，可以直接走到有限值 $k$，让总值归零。若 $k\notin S$，双方最优时和棋。</li>
        <li>至少有两个无穷型分量时，双方都能保平。</li>
      </ul>
      <details class="checkpoint"><summary>在上面的 0 号局面旁加一堆只有 1 颗的 Nim，为什么赢不了？</summary>
        <p>直接走到终点，另一堆就给对方留下最后一颗。先取走这一颗，对方又能把有环分量直接走到终点。双方都能在 0 和 1 之间继续走，于是最优结果是平局。</p>
      </details>
      ${DIAGRAMS.smithLoopyAndQuotient()}

      <h2>把取石和拆分写成八进制规则</h2>
      <p>规则串小数点后的第 $k$ 位描述取走 $k$ 颗之后，剩余石子可以分成几堆。最低三位的权值分别是 1、2、4，依次表示允许留下 0、1、2 个非空堆。把允许的情况相加，就得到这一位的数字。</p>
      <p>例如 Kayles 规则 <code>0.77</code> 可以取走 1 或 2 颗，两种取量都允许取空、留一堆或拆成两堆。大小为 3 时，取 1 颗可以留一堆 2 或两堆 1，取 2 颗则留一堆 1。分别得到 $2$、$1\oplus1=0$ 和 $1$，所以 $g(3)=3$。</p>
      <p><code>compute_sg</code> 只枚举至少取一颗的操作。标准八进制数字最多表示留下两堆，模板额外允许用十六进制字符表示留下三堆。允许取 0 颗的纯拆分要自己列出转移。</p>
      ${example("比较有限局面和有环局面", {misere_loopy_octal: "有环博弈与周期"}, `
auto sg = cp::OctalGameSolver::compute_sg("0.77", 140);
assert(cp::OctalGameSolver::detect_arithmetic_period(sg).period == 12);

// 0 和 1 既可互达，也可直接终止。-1 表示没有有限 SG 值。
cp::SmithLoopySG g(3);
g.add_edge(0, 1);
g.add_edge(1, 0);
g.add_edge(0, 2);
g.add_edge(1, 2);
g.solve();
assert(g.sg[2] == 0 && g.sg[0] == -1);`)}
      <p>算术周期满足 $g(n+p)=g(n)+d$，其中 $d=0$ 就是普通周期。示例中的 12 是从样本检出的周期。要外推到任意更大下标，还需要递推结构或相应的周期定理。</p>

      <h2>反常规则为何要换等价关系</h2>
      <p>在最后一步输的规则下，对某个固定游戏族，若任取允许的额外局面 $Z$，$X+Z$ 和 $Y+Z$ 的胜负总相同，就可以把 $X$ 与 $Y$ 归为一类。这些类按游戏相加形成反常商，另标记其中哪些类为必败。</p>
      <p>例如只允许单石堆时，每次都要消去一个分量，游戏只分奇偶两类。合并两份奇数类得到偶数类，而必败的是奇数类。换成更丰富的规则，商未必有限。</p>
      <aside class="lesson-note"><code>MisereQuotientSolver</code> 只测试有限范围的附加局面。得到不同胜负就能证明确实不同，有限测试全部相同只说明目前还没有反例。<code>closed</code> 也只反映当前代表元的检查结果。</aside>

      <h2>点格棋要区分一手和一回合</h2>
      <p>把每个格子看作一枚硬币，每条未画的边看作绳子。两格共用的边连接两枚硬币，外边界则连接到外界。剪掉最后一条绳子会释放硬币，得分者继续行动。因此一整个回合可能包括连续多次剪绳。</p>
      <p><code>NimstringSolver</code> 至多处理 22 根绳子，分别返回最优分差和按整回合计算的 Nimstring SG 值。问谁得分更多时读第一项，比较<a href="#moore-welter-misere">长链控制权</a>时还需看具体终局规则。</p>
      <p class="lesson-ref">延伸阅读　<a href="https://arxiv.org/abs/math/0609825">Plambeck 与 Siegel 关于反常商的论文</a>，以及 Ferguson《Game Theory》第一部分的有环游戏。</p>
    `
  },

  {
    id: "ferguson-zero-sum-complete",
    num: "15",
    title: "零和博弈的策略、误差与重复收益",
    summary: "求出了博弈值，还需要知道双方该怎样随机选择。用一张小矩阵反推概率，再用上下界检验结果，最后把一次决策推广到可能重复的游戏。",
    keywords: ["Simplex", "Mixed Strategy", "2xn Envelope", "Fictitious Play", "Kuhn Tree", "Behavioral Strategy", "Shapley Stochastic", "Concave-Convex"],
    html: example => String.raw`
      <h2>有收益值，还要有策略</h2>
      <p>考虑下表。行方要让收益尽可能高，列方希望它尽可能低。只有选到相同编号才有收益，但第一格比第二格多一倍。</p>
      <div class="table-wrap"><table class="numeric">
        <thead><tr><th>行方收益</th><th>第一列</th><th>第二列</th></tr></thead>
        <tbody><tr><td>第一行</td><td>2</td><td>0</td></tr><tr><td>第二行</td><td>0</td><td>1</td></tr></tbody>
      </table></div>
      <p>设行方以概率 $p$ 选第一行，对手能把收益压到 $\min(2p,1-p)$。两条线一升一降，交点是 $p=1/3$，保证收益 $2/3$。列方也以 $1/3$ 的概率选第一列，就能让两行的收益都不超过 $2/3$。这对概率给出了双方都不能单独改进的解。</p>
      <p><code>solve_matrix_game_full</code> 返回 <code>value</code>、行概率 <code>p</code> 和列概率 <code>q</code>，顺序对应输入的原始行列。只有两行时也可以用 <code>solve_2xn_envelope</code>，原理见<a href="#zero-sum-lp">混合策略的下包络</a>。</p>

      <h2>怎样检验浮点答案</h2>
      <p>先检查概率非负且各自总和约为 1。固定行策略逐列求期望，最小值是它能保证的下界。固定列策略逐行求期望，最大值是对手能限制的上界。</p>
      $$\min_j\sum_i p_iA_{ij}\le V\le\max_i\sum_j A_{ij}q_j.$$
      <details class="checkpoint"><summary>两方都按一半概率选择，得到的平均分能代表最优值吗？</summary>
        <p>两方都均匀时平均收益是 $3/4$，但列方改选第二列就能把它压到 $1/2$，行方改选第一行又能得到 1。上下界相差 $1/2$，策略还可以被利用。</p>
      </details>
      <p><code>fictitious_play</code> 每一轮都对对方过去的行动频率做最佳应答，最后返回经验分布及两种分布下的期望。它适合近似计算，迭代次数本身不能当作误差保证。若双方的选择来自连续闭区间，收益连续且对行方变量凹、对列方变量凸，可用 <code>solve_concave_convex_game</code> 做内外两层数值搜索。</p>

      <h2>可能继续下一轮时，分数如何相加</h2>
      <p>如果每次得 1 分，之后以一半概率继续，总期望满足 $v=1+v/2$，解为 2。从 0 开始反复代入，得到 1、1.5、1.75、1.875，离 2 越来越近。</p>
      ${example("比较一次收益与重复收益", {zero_sum_complete: "随机零和博弈"}, `
// 只有一个状态和一对行动，每次得 1 分，以 1/2 的概率继续。
cp::ShapleyStochasticGame g(1);
g.set_state(0, {{1}}, {{{0.5}}});
auto [value, strategy] = g.solve();
assert(std::abs(value[0] - 2.0) < 1e-7);

// 对照一次性的零和博弈。
auto once = cp::solve_matrix_game_full({{1}});
assert(std::abs(once.value - 1) < 1e-9);`)}
      <p>一般情况下，状态 $s$ 下的每个动作对 $(i,j)$ 对应一笔即时收益及一组转移概率。把后续状态的收益加回来，形成新的局部收益矩阵，再求它的零和博弈值。</p>
      $$M_{ij}=r_{ij}+\sum_t P_{ij}(t)v_t.$$
      <p><code>set_state</code> 的转移概率总和可以小于 1，缺少的部分是本轮结束后停机的概率。如果每个动作对继续的概率都不超过某个 $\rho&lt;1$，下一轮的最大误差至多缩至上一轮的 $\rho$ 倍，因而值函数唯一。<strong>数值唯一不代表最优策略唯一</strong>，例如两行完全相同就可能有多种分配。</p>
      ${DIAGRAMS.fergusonShapleyBehavioral()}
      <aside class="lesson-note">求解器在相邻两轮变化足够小或迭代次数达到上限时停止。如果可能永远继续，上面的收敛证明不再适用。即使保证收敛，继续概率很接近 1 时也要检查残差。</aside>

      <h2>看不到对方手牌时怎样定义行动</h2>
      <p>图中信息集里的两个节点对第二位玩家看起来完全一样，所以同属一个信息集。不能在一个节点选择跟注，另一个节点选择弃牌，除非玩家实际上能分辨两者。</p>
      <p><code>ExtensiveZeroSumTree</code> 为每个信息集预选一个动作，枚举完整计划后得到策略矩阵。树再大一些，可利用完美回忆条件改用<a href="#sequence-lemke-everett">序列式线性规划</a>，直接记录到达各行动序列的概率贡献。</p>
      <p class="lesson-ref">延伸阅读　Thomas S. Ferguson，《Game Theory》第二部分第 4 至 7 节。</p>
    `
  },

  {
    id: "nash-coalitional-solitaire",
    num: "16",
    title: "纳什均衡、联盟分配与棋盘搜索",
    summary: "给定一份方案，怎样判断有人想单独改选，或者有几个人想离开团队另起炉灶？前一个问题看最佳应答，后一个问题看每个联盟分到了多少。",
    keywords: ["Nash Equilibrium", "IESDS", "Cournot", "Stackelberg", "Core", "Shapley Value", "Nucleolus", "Shannon Switching", "Peg Solitaire", "DLX", "Game of Life"],
    html: example => String.raw`
      <h2>在双矩阵中找最佳应答</h2>
      <p>两人约好见面，但没说好去哪。每格的第一个数是行方的收益，第二个数是列方的收益。约在同一处双方都有收益，但两人的偏好不同。</p>
      <div class="table-wrap"><table class="numeric">
        <thead><tr><th>行方选择</th><th>列方去甲</th><th>列方去乙</th></tr></thead>
        <tbody><tr><td>去甲</td><td>(2, 1)</td><td>(0, 0)</td></tr>
        <tr><td>去乙</td><td>(0, 0)</td><td>(1, 2)</td></tr></tbody>
      </table></div>
      <p>固定一列，在第一项中选最大值。固定一行，在第二项中选最大值。两种标记重合的格子就是纯策略纳什均衡。这里两人都去甲、都去乙都成立。把两张收益表按相同行列顺序交给 <code>bimatrix_all_pse</code>，行列编号从 0 开始。</p>
      <details class="checkpoint"><summary>如果两人都要在甲、乙之间随机选择，概率分别是多少？</summary>
        <p>设行方去甲的概率为 $p$，列方去甲的概率为 $q$。让行方的两种选择收益相同，得到 $2q=1-q$，即 $q=1/3$。让列方无差异，得到 $p=2(1-p)$，即 $p=2/3$。求自己的混合概率，要看对手的收益表。</p>
      </details>
      <p><code>bimatrix_iesds</code> 反复删除被另一纯策略严格支配的动作。<code>bimatrix_safety_levels</code> 分别算双方能保证的最低收益，它和均衡收益回答的问题不同。</p>
      <aside class="lesson-note"><code>bimatrix_mixed_nash</code> 枚举等大支持集，解无差异方程，再检查未选动作能否改善收益。两边各至多 12 种动作。遇到奇异方程组会跳过，退化情形可能漏解或重解。</aside>

      <h2>行动次序怎样影响结果</h2>
      <p>同时定产时，两家企业都把对方的产量当作给定量，解两条最佳应答曲线的交点，这就是 Cournot 模型。若一家先定产、另一家观察后回应，先走的一家就要把对手的回应函数代回自身收益，得到 Stackelberg 模型。若双方报价格，则要改用对应的需求函数。</p>
      <p>模板中的三种双寡头公式都对模型和内点有要求。算出负产量时，要回到约束边界重新求最优应答。若两人可以协商并有各自的分歧收益，另见<a href="#ferguson-duels-bargaining-penney">议价模型</a>。</p>

      <h2>分配一份三人合作收益</h2>
      <p>假设三个人缺一不可。只有三人齐聚才能获得 1，所有更小的联盟价值都是 0。<code>v[mask]</code> 的第 $i$ 位表示编号 $i$ 的玩家是否参加，所以只要设置 <code>v[7] = 1</code>。</p>
      <ol>
        <li><strong>夏普利值。</strong>随机排列三人，只有最后一个加入的人让总价值从 0 增到 1。每个人有三分之一的概率最后到，所以每人分 $1/3$。一般情形按子集汇总边际贡献，时间 $O(n2^n)$。</li>
        <li><strong>核心。</strong>分配总和必须等于全体价值，并对每个联盟 $S$ 满足 $x(S)\ge v(S)$。这里任何非负且和为 1 的分配都在核心中。若改成任意两人就能得到 1，三个两人联盟的要求相加会得到 $2\ge3$ 的矛盾，核心就空了。</li>
        <li><strong>核仁。</strong>把各联盟的不满 $v(S)-x(S)$ 从大到小排序，优先压低最大的不满，再压低第二大的不满，依此类推。模板的 <code>nucleolus</code> 用局部转移近似，不能保证得到全局最优解。</li>
      </ol>
      ${DIAGRAMS.nashCoalitionShapley()}
      <p><code>CoalitionalGame</code> 用位掩码记录 1 至 20 名玩家。若只需核对一份分配，直接用 <code>is_in_core</code>。求解候选分配后也可以用它复核。</p>

      <h2>从抢边到单人可达性</h2>
      <p>图中的 Shannon 开关博弈中，一方接通边，另一方切断边。两棵边不相交的生成树提供了冗余。<code>ShannonSwitchingGame</code> 通过两片森林之间的换边检查指定端点的连通条件，先区分接通方先手还是后手。</p>
      <p>若棋盘只由一个人操作，目标就变成能否到达。比如三格跳棋中，0 号棋子跳过 1 号棋子到空的 2 号格，中间那枚被拿走。掩码由 011 变成 100。只要每种跳法都满足 $w_a+w_b\ge w_c$，棋盘总权重就不会增加。目标权重更大可以排除可达性，通过检查仍需搜索。</p>
      ${example("检查联盟分配与独立跳棋", {general_sum_coalitional: "合作博弈", puzzles_solitaire: "单人谜题"}, `
// 掩码的第 i 位表示编号从 0 开始的玩家 i。只有三人合作时才能获得 1。
cp::CoalitionalGame g(3);
g.v[7] = 1;
auto share = g.shapley_value();
assert(std::abs(share[0] - 1.0 / 3) < 1e-9);

// 棋盘有三个位置，0 号位置的棋子跳过 1 号位置，最后只有位置 2 有棋子。
cp::PegSolitaireSolver board({{0, 0}, {0, 1}, {0, 2}});
assert(board.solve(0b011, 0b100).size() == 1);`)}
      <p><code>PegSolitaireSolver</code> 至多使用 35 个格子。起终点相同和不可达都会返回空路径，先比较两个掩码。同一份谜题模板还提供 Chomp 胜步搜索、用 DLX 做拼块精确覆盖和生命游戏的有限棋盘模拟。</p>
    `
  },

  {
    id: "cp-contest-advanced",
    num: "17",
    title: "多轮博弈、异或字典树与区间 DP",
    summary: "一道题里同时出现多局游戏，先弄清这一轮要动几个局面，以及谁来开启下一轮。两句话的差别会决定状态里该保存异或、步数，还是两种胜负。",
    keywords: ["Every-SG", "01Trie", "P6665", "AGC048D", "P3210", "P4363", "Mousetrap", "CF1404B", "CF455B", "AGC045A", "AGC014D", "AGC002E", "P1290", "P2490"],
    html: example => String.raw`
      <h2>所有子局一起走，还是一局接一局</h2>
      <p>普通 SG 求和每步只选一个分量。Every-SG 要求每轮在所有尚未结束的分量上各走一步，最后一局结束时整个游戏才停。若两个子局都只剩一步，普通规则下要走两轮，先手输。同步规则只走一轮，先手赢。</p>
      <p>对无环局面图，<code>EverySG::analyze_dag</code> 同时记录单局胜负和持续步数。终点为 0 步。若有必败后继，从中取最长步数再加 1。若所有后继都必胜，就取最短步数再加 1。在这个模型里，能赢的分量希望把自己的胜利拖到最后，输掉的分量则想尽早退出。最后看所有分量步数最大值的奇偶性。</p>
      <p>CF 455B 的规则又不同。每局败者在下一局先走，只看第 $K$ 局的赢家。把单词建成 Trie，分别记录能否强制自己赢（<code>can_force_win</code>）和能否强制自己输（<code>can_force_lose</code>）。终点的两项为假、真。每个标志都独立地检查有无对应标志为假的后继。</p>
      <div class="table-wrap"><table>
        <thead><tr><th>首局先手的能力</th><th>最后一局的结果</th></tr></thead>
        <tbody><tr><td>无法强制获胜</td><td>对方每次都能让原先手输，原先手仍须先走。</td></tr>
        <tr><td>能赢，也能主动输</td><td>前 $K-1$ 局都让自己输，保持先手，最后一局赢。</td></tr>
        <tr><td>能赢，不能主动输</td><td>先后手的优势逐局交替，原先手在 $K$ 为奇数时赢。</td></tr></tbody>
      </table></div>
      <details class="checkpoint"><summary>只有单词 a 和 bc，为什么两个标志可以同时为真？</summary>
        <p>走 a 立即结束，对方不能再走。走 b 时，对方只能接 c，接完轮到你无路可走。开局者可以自行决定本局的胜负。两项标志描述的是不同策略，不能互相取反。</p>
      </details>

      ${example("两局比赛，最后一局取胜", {cp_advanced_games: "竞赛博弈"}, `
// 0 是空前缀，1、2、3 分别表示 a、b、bc。
using Game = cp::WinLoseDAGGame;
auto st = Game::analyze_dag(4, {{1, 2}, {}, {3}, {}});
assert(st[0].can_force_win && st[0].can_force_lose);
assert(Game::first_wins_k_rounds(st[0], 2));

// 从前缀 b 开始只剩一步。不能主动输，打两局后原先手输。
assert(!Game::first_wins_k_rounds(st[2], 2));`)}

      <h2>把一整组后继一起异或</h2>
      <p>在树形游戏里，假设各子树互相独立，当前总值为 $X$。只改变第 $i$ 棵子树，把它的原值 $g_i$ 变为 $v$，总值就变为 $X\oplus g_i\oplus v$。对同一棵子树的所有后继，前两项完全相同。</p>
      <p>因此可以先给第 $i$ 棵子树的后继集合整体异或 $X\oplus g_i$，再将所有集合合并，最后求 mex。以 $\{0,1,3\}$ 为例，整体异或 2 后得到 $\{2,3,1\}$，mex 从 2 变成 0。</p>
      ${DIAGRAMS.cpAdvancedVisuals()}
      <p><code>XorTrieSG</code> 的每个节点保存不同叶子的数量。若当前位以下还能放 $2^b$ 个值，左子树未满就向左找，已满则让答案的这一位为 1，再向右找。翻转一位相当于交换对应的左右儿子，可以把异或标记延迟下传。</p>
      ${example("整体异或后查询最小缺失值", {cp_advanced_games: "竞赛博弈"}, `
cp::XorTrieSG<4> trie;
int root = -1;
for (int x : {0, 1, 3}) root = trie.insert(root, x);
assert(trie.global_mex(root) == 2);
trie.apply_xor(root, 2); // 变成 {2, 3, 1}。
assert(trie.global_mex(root) == 0);

// 两堆等高时，后手可以对称应对。
assert(!cp::pocky_game_first_wins({2, 2}));`)}
      <aside class="lesson-note">空树用 −1。插入和求 mex 的时间与位数成正比。位宽要能放下答案，例如集合含 0 到 15 的所有值时，mex 是 16，4 位就不够了。合并会复用节点，合并后不要再独立修改原树。</aside>

      <h2>区间很短，但单个数很大</h2>
      <dl class="model-guide">
        <dt><a href="https://atcoder.jp/contests/agc048/tasks/agc048_d">AGC048 D · Pocky Game</a></dt>
        <dd>先手只能取最左非空堆，后手只能取最右非空堆。固定剩余闭区间 $[l,r]$ 和内部数量，用两个方向的获胜阈值替代逐颗枚举。两堆等高时后手照取即可。若双方都能选任一端，则需换用 P2599 的规则。</dd>
        <dt>洛谷 P3210 · 取石头游戏</dt>
        <dd>0 表示空位，决定一个连续段从哪一端可以开始取。遇到局部峰 $x\le y\ge z$ 时，按本题得分和取法把三项折成 $x+z-y$，但还要保留两端是否开放的信息。</dd>
        <dt>洛谷 P4363 · 一双木棋</dt>
        <dd>棋盘已经占用的部分是阶梯形，用 $h+w$ 位表示边界，一次落子只交换相邻的横步和竖步。可达轮廓至多 $\binom{h+w}{h}$ 种。模板要求行列和不超过 22。</dd>
      </dl>

      <h2>树上、数位与多人模型速查</h2>
      <ul>
        <li><strong>树上追逃。</strong>CF 1404B 先检查首步能否抓到，再比较树直径、逃跑半径与追捕半径的两倍。CEOI 2017 Mousetrap 允许封走廊，需另用树形 DP 与二分。</li>
        <li><strong>树上染色。</strong><a href="https://atcoder.jp/contests/agc014/tasks/agc014_d">AGC014 D</a> 有完美匹配时，后手沿每条匹配边回应，使每个白点旁都有黑点。<code>tree_has_perfect_matching</code> 检查的是树的匹配性质。</li>
        <li><strong>先后决定是否异或。</strong><a href="https://atcoder.jp/contests/agc045/tasks/agc045_a">AGC045 A</a> 从后往前维护希望归零的一方能消掉的向量空间。遇到破坏方能选而空间无法表示的数，就无法保证归零。</li>
        <li><strong>数值很大。</strong>欧几里得博弈先看较大数能减几个整倍数。AGC002 E 则把排序后的堆画成阶梯，比较主对角线附近的剩余长度。统计 <a href="#moore-welter-misere">Moore Nim</a> 的必败配置时，可按位枚举 1 的个数，再用组合数选择有编号的堆。</li>
        <li><strong>多人决策。</strong><code>MultiPlayerDAGGame</code> 保存每位玩家的收益，当前玩家只最大化自己的那一项。对照<a href="#stochastic-nonzerosum">非零和树形逆推</a>检查并列时的选择。</li>
      </ul>
    `
  }
];
