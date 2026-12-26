import { DIAGRAMS } from "./diagrams.js";

export const ADVANCED_CHAPTERS = [
  {
    id: "surreal-partizan",
    num: "06",
    title: "走法不对称时怎样给局面赋值",
    summary: "一列两个空格，左方只能竖放骨牌，右方只能横放。这个局面谁先走都是左方赢。只给它贴上“先手必胜”或“先手必败”的标签，都会丢失信息。",
    keywords: ["超现实数", "Surreal", "不平等博弈", "Partizan", "DyadicRational", "NumberAndStar", "Switch", "温度", "Gift Horses", "杜瑜皓", "ABC229H"],
    html: example => String.raw`
      <h2>把两种先手分别算一遍</h2>
      <p>设不能行动的一方输。把左方可以走到的局面列在竖线左边，右方的列在右边，写成 $G=\{G^L\mid G^R\}$。双方都无路可走的局面是 $0=\{\mid\}$。开头那一列只有左方能走，走完变成 0，记作 $\{0\mid\}=1$。</p>
      <p><code>outcome()</code> 返回两个布尔值。第一个假设左方先走，问左方能否赢。第二个假设右方先走，问右方能否赢。</p>
      <div class="table-wrap"><table>
        <thead><tr><th>左先 / 右先</th><th>结局</th><th>例子</th></tr></thead>
        <tbody>
          <tr><td>是 / 否</td><td>左方赢（L）</td><td>$1=\{0\mid\}$</td></tr>
          <tr><td>否 / 是</td><td>右方赢（R）</td><td>$-1=\{\mid0\}$</td></tr>
          <tr><td>否 / 否</td><td>后手赢（P）</td><td>$0=\{\mid\}$</td></tr>
          <tr><td>是 / 是</td><td>先手赢（N）</td><td>$*=\{0\mid0\}$</td></tr>
        </tbody>
      </table></div>
      <p>把两个游戏相加，表示每回合选其中一个走一步。交换左右双方的权限得到负游戏 $-G$。比较 $G$ 和 $H$ 时，可以看 $G+(-H)$ 的结局。若左方总赢则 $G>H$，若后手赢则等价，若先手赢则两者不可比。</p>

      <h2>什么时候可以当作分数相加</h2>
      <p>假设每个后继已经是一个数，左方能选的最大数严格小于右方能选的最小数。此时可取两者之间最简单的二进有理数，即形如 $a/2^b$ 的数。这里考虑的都是有限步游戏。</p>
      <ol>
        <li>先在开区间里找整数。若有多个，取最接近 0 的一个。例如 $\{-3\mid2\}=0$。</li>
        <li>找不到整数，依次尝试分母 2、4、8 等等，直到碰到区间内的数。例如 $\{0\mid1\}=1/2$，而 $\{0\mid1/2\}=1/4$。</li>
      </ol>
      ${DIAGRAMS.surrealTree()}
      <p><code>DyadicRational::simplest(l,r)</code> 默认取开区间。它用整数和定长二进制小数表示数值，适合精度能装进类型的局面。使用更深的树时要先估计分母位数，不能把有限精度的哨兵当作真正的无穷大。</p>
      <details class="checkpoint"><summary>左边能走到 1/4，右边能走到 3/4，为什么取 1/2？</summary>
        <p>开区间里没有整数，分母为 2 时就能放下 1/2。取最简数也可能与取平均数不同，例如把右界改成 1，答案仍然是 1/2。</p>
      </details>

      <h2>星号和普通分数怎样混合</h2>
      <p>局面 $*=\{0\mid0\}$ 的左右边界相等，双方谁先走都能赢。两份 $*$ 放在一起，第一人走掉一份，第二人走掉另一份，所以 $*+*=0$。一般地，尼姆分量 $*b$ 按异或合并，数值部分按普通加法合并。</p>
      <p><code>NumberAndStar</code> 表示 $a+*b$。例如两份 $1/2+*$ 相加，分数得到 1，星号相消，所以无论谁先走都是左方赢。</p>
      ${example("合并两个非公平局面", {partizan_solver: "数值与星号", dyadic_rational: "二进有理数"}, `
// 两个相同的星号相消，数值部分为 1/2 + 1/2。
using D = cp::DyadicRational<long long>;
auto half = D::simplest(D(0), D(1));
cp::NumberAndStar g(half, 1);
auto sum = g + g;
assert(sum.a == D(1) && sum.b == 0);
auto [left, right] = sum.outcome();
assert(left && !right);`)}
      <aside class="lesson-note">遇到左右后继时，先检查 <code>from_options</code> 返回的成功标志。仅凭同一种结局不能断定两个局面等价，也不能把任意游戏强行写成一个数加星号。</aside>

      <h2>如果双方都想抢先走</h2>
      <p>在 $2\times2$ 的空棋盘上，左方只竖放，右方只横放。左方抢先放，就给自己再留一列，右方无处可放。右方抢先的情况对称。这正是开关 $\{1\mid-1\}$。它和星号都属于先手赢，却有不同的交换价值。</p>
      ${DIAGRAMS.thermographDiagram()}
      <p>对开关 $\{x\mid y\}$ 且 $x>y$，两端的平均值是均值，差的一半是温度。若想比较多个抢先机会，继续读<a href="#thermography-canonical">降温与正则化简</a>。更复杂的无穷小量如 $\uparrow=\{0\mid *\}$ 也超出了普通分数的范围。</p>
      <p class="lesson-ref">延伸阅读　杜瑜皓的组合博弈讲义与 John Conway《On Numbers and Games》。二进有理数的表示参考 hitonanode 与 maspypy。</p>
    `
  },

  {
    id: "cat-and-mouse",
    num: "07",
    title: "猫鼠追逐与有环图逆推",
    summary: "同样是鼠在 1、猫在 2，轮到鼠走可能一步进洞，轮到猫走可能一步抓住鼠。把行动方也记进状态，才能分清谁赢，以及什么时候会平局。",
    keywords: ["猫鼠追逐", "Cat and Mouse", "maspypy", "Graph_Game", "逆推", "Retrograde Analysis", "平局", "环", "ABC261", "ABC209", "Cops and Robbers", "end_turn"],
    html: example => String.raw`
      <h2>一个位置要拆成两个状态</h2>
      <p>看一条无向路径 $0$—$1$—$2$。0 是洞，猫不能进洞。用 $(m,c,t)$ 分别记录鼠的位置、猫的位置和轮到谁，$t=0$ 表示鼠走，$t=1$ 表示猫走。</p>
      <div class="table-wrap"><table>
        <thead><tr><th>起点</th><th>可以获胜的一步</th><th>赢家</th></tr></thead>
        <tbody><tr><td>$(1,2,0)$</td><td>鼠走到 0，抵达洞口</td><td>鼠</td></tr>
        <tr><td>$(1,2,1)$</td><td>猫走到 1，与鼠重合</td><td>猫</td></tr></tbody>
      </table></div>
      <p>建立局面图时，每条边代表一次合法操作，走完必须交换行动方。鼠进洞或两者相遇都要立即结束。<strong>逆推时的胜负永远相对于当前行动方。</strong>例如鼠刚进洞，虽然鼠已获胜，轮到猫的状态却要记作负。</p>

      <h2>有环时从终点反向推</h2>
      <p>直接递归遇到一个环，暂时只能说明找到了重复状态。只要有人能从环上走向一个对手必败的出口，就可能强制结束游戏。</p>
      <p>先把胜负已经确定的终局放进队列。对每个未定点记录还有多少条出边<strong>尚未证实会让对手赢</strong>，初值是出度。弹出一个点时，沿反向边更新它的每个未定前驱。</p>
      <ol>
        <li><strong>弹出负态。</strong>前驱可以一步把这个负态交给对方，立刻确定为胜，入队。</li>
        <li><strong>弹出胜态。</strong>前驱少了一种可行的选择，计数减 1。减到 0 才能确定它是负态，入队。</li>
      </ol>
      <p>试试下面的小图。A 与 B 可以互走，C 与 D 也可以互走，但只有 A 能直接走到终点 T。</p>
      <div class="game-demo" data-game-example="retrograde"></div>
      <details class="checkpoint"><summary>C 明明也有通向 A 的出口，为什么仍是平局？</summary>
        <p>A 是轮到的人能赢的点，走到 A 等于把胜利送给对方。C 可以选择 D，D 又可以回 C。队列清空时，每个未定点至少有一个未定后继，而且没有已知的负态后继。双方都能避免输，谁都不能强迫对方输。</p>
      </details>
      ${DIAGRAMS.catMouseRetrograde()}
      <p>若局面图有 $S$ 个点、$E$ 条边，每个点只会入队一次，每条反向边至多扫一次，时间和空间都是 $O(S+E)$。原图有 $n$ 个点、$m$ 条边时，猫鼠图分配 $2n^2$ 个状态，转移数为 $O(nm)$，总开销为 $O(n^2+nm)$。</p>

      <h2>读出赢家、步数和下一步</h2>
      <ul>
        <li><code>CatAndMouseGame::result</code> 返回固定身份的赢家。0 为平局，1 为鼠胜，2 为猫胜。先判胜负，再用 <code>turns_to_end</code> 查询还需几步。</li>
        <li><code>GraphGame::outcome</code> 记录当前玩家视角的胜、负、平。<code>solve(forced)</code> 的输入中，<code>Draw</code> 表示待判定，输出时才表示平局。</li>
        <li>胜方会尽快结束，败方会尽量拖延。队列按步数推进，因此胜态取最早确认的负后继，负态等到最后一个胜后继。<code>end_turn</code> 记录步数，<code>best_strategy</code> 记录后继编号，终局和平局的后继为 −1。</li>
      </ul>
      ${example("区分一步必胜和无限循环", {cat_mouse_game: "猫鼠追逐", graph_game: "一般图博弈"}, `
// 洞口是 0，鼠在 1，猫在 2，轮到鼠先走。
cp::CatAndMouseGame game(3, {{1}, {0, 2}, {1}});
assert(game.result(1, 2, 0) == 1);
assert(game.turns_to_end(1, 2, 0) == 1);

// 另一个局面图中，双方都只能绕圈，结果为平局。
cp::GraphGame cycle(2);
cycle.add_edge(0, 1);
cycle.add_edge(1, 0);
cycle.solve();
assert(cycle.outcome[0] == cp::GraphGame::Outcome::Draw);`)}
      <aside class="lesson-note">上面的逆推约定无限对弈算平局。若题目规定超过若干步就判某方赢，必须计入剩余步数，或证明比较最优结束步数已经足够。若允许原地不动，也要显式加一条交换行动方的边。</aside>

      <h2>带权边上的最小化与最大化</h2>
      <p>现在双方仍轮流选边，但都按同一笔总费用计分。最小化方想让总费用尽可能低，最大化方想抬高代价，无限行走按无穷大计。设边权非负，终点两种值均为 0。</p>
      $$\begin{aligned}
      L(u)&amp;=\min_{u\to v}\{w(u,v)+H(v)\},\\
      H(u)&amp;=\max_{u\to v}\{w(u,v)+L(v)\}.
      \end{aligned}$$
      <p>这里先发现的候选未必最小。比如一条边直达终点要花 100，另一条边花 2，后继还要花 3，正确答案是 5。用小根堆按代价确认最小化状态。最大化状态要等所有后继都有有限保证，才可以取最大值。</p>
      ${DIAGRAMS.weightedAndChordal()}
      <p>下面从 0 出发。最小化方先走时可以花 10 直接结束，主动绕圈只会增加费用。若最大化方先走，可以一直选 $0\to1$，迫使对方走 $1\to0$，因此返回 <code>INF</code>。</p>
      ${example("判断谁能迫使游戏结束", {weighted_graph_game: "带权图博弈"}, `
cp::WeightedGraphGame g(3);
g.add_edge(0, 1, 5);
g.add_edge(1, 0, 1);
g.add_edge(0, 2, 10);
auto dp = g.solve();
// 从 0 出发，最小化方能直达终点，最大化方则能让双方永远绕圈。
assert(g.min_val(dp, 0) == 10);
assert(g.max_val(dp, 0) == g.INF);`)}

      <h2>遇到相近题型怎样换状态</h2>
      <ul>
        <li><a href="https://leetcode.com/problems/cat-and-mouse/">LeetCode 913</a> 用位置对和行动方。网格版 1728 另有食物点、跳跃、停留和步数规则。</li>
        <li><a href="https://atcoder.jp/contests/abc209/tasks/abc209_e">ABC209 E</a> 把单词压成从前三个字符到后三个字符的一条边，查询写完单词后对方所处的局面。</li>
        <li><a href="https://atcoder.jp/contests/abc261/tasks/abc261_h">ABC261 Ex</a> 用带权逆推。CF 786A 把环上位置和行动方配对，CF 917B 还要记住上一步的字母下界。</li>
      </ul>
      <p>经典警察抓小偷允许等待，双方知道彼此位置，警察先选起点。在连通弦图上，可逐次消去闭邻域被另一点包含的点直到只剩一个点，所以一名警察就够了。这条结构结论依赖具体规则，不能直接移到带鼠洞的版本。</p>
      <p class="lesson-ref">延伸阅读　maspypy 的 Graph Game 模板与<a href="https://math.ryerson.ca/~abonato/papers/BonatoYangAugust28_final1.pdf#page=27">图上追逃综述</a>。还可以在<a href="#/lab/game">博弈实验室</a>切换猫鼠位置。</p>
    `
  },

  {
    id: "zero-sum-lp",
    num: "08",
    title: "零和矩阵博弈与混合策略",
    summary: "两人同时亮出正面或反面。一样时行玩家赢 1 分，不同则输 1 分。假如对方知道你偏爱正面，能利用这一点吗？",
    keywords: ["零和博弈", "Minimax", "混合策略", "Nash均衡", "线性规划", "Simplex", "Ferguson", "同时博弈"],
    html: example => String.raw`
      <h2>把规则写成一张收益表</h2>
      <p>表里只写行玩家的收益。列玩家得到相反数，因此行方想让表里的数尽量大，列方想让它尽量小。</p>
      <div class="table-wrap"><table class="numeric">
        <thead><tr><th>行方选择</th><th>列方正面</th><th>列方反面</th></tr></thead>
        <tbody><tr><td>正面</td><td>+1</td><td>−1</td></tr>
        <tr><td>反面</td><td>−1</td><td>+1</td></tr></tbody>
      </table></div>
      <p>若你每次都出正面，了解这个习惯的对手总能选反面。于是先问一个更有用的问题。<strong>怎样分配出正面的概率，才能让最坏情况下的期望收益尽可能高？</strong>对方知道你的概率，但在自己决定前看不到你这一次的选择。</p>

      <h2>哪一种概率最难被利用</h2>
      <p>设选第一行的概率为 $p$。如果对手固定选第一列，行方期望收益为 $p-(1-p)=2p-1$。如果对手选第二列，则为 $1-2p$。对手能挑其中较小的一个，试着拖动滑块观察变化。</p>
      <div class="game-demo" data-game-example="matrix"></div>
      ${DIAGRAMS.zeroSumEnvelope()}
      <p>取 $p=0.75$ 时，两列分别给出 $0.5$ 和 $-0.5$，行方只能保证 $-0.5$。取 $p=0.5$ 时，两列都给出 0。对手将两列等概率混合也能把行方的收益压到 0，所以 0 就是博弈值。</p>
      <details class="checkpoint"><summary>为什么只检查对手的纯策略就够了？</summary>
        <p>固定行方概率后，对手按任一概率混合，行方的收益都是各列收益的加权平均。平均数不可能小于其中的最小值，而选最差的那一列就能达到这个下界。</p>
      </details>
      <p>图中的虚线表示额外加一列，无论行方怎么选，都得到 0.5 分。这条线在每个概率下都高于最低的那条线，所以不会降低行方的保证收益。对 $2\times n$ 矩阵，每列都是一条直线，逐点取最小值得到下包络。最大值可能在交点，也可能在端点，不能只解任意两条直线的交点。</p>

      <h2>从两条直线推广到线性规划</h2>
      <p>设 $A_{ij}$ 是第 $i$ 行、第 $j$ 列的收益，$p_i$ 为行方选择第 $i$ 行的概率。为保证至少得到 $v$，对每一列都要有一条约束。</p>
      $$\begin{aligned}
      &amp;\max v\\
      &amp;\sum_i p_i A_{ij}\ge v \quad(\text{每一列 }j)\\
      &amp;\sum_i p_i=1,\qquad p_i\ge0.
      \end{aligned}$$
      <p>列方的对偶问题是让每行收益的共同上界尽量低。有限零和博弈的极小极大定理保证二者最优值相同。只求值时，可以先删掉在每一列都不比另一行好的行，列方的比较方向相反。若要枚举所有最优策略，要小心弱支配或重复策略。</p>

      <h2>把不等式对到模板参数</h2>
      <p>下面先直接求值，再用通用求解器重建同一个问题。求解器要求变量非负，所以把所有收益加 1。令 $u=v+1$，两条限制就变成 $u-2p\le0$ 和 $u+2p\le2$。变量顺序为 $(u,p)$，最大化目标的系数为 $(1,0)$。最后记得把平移的 1 减回去。</p>
      ${example("求零和矩阵的博弈值", {matrix_game_simplex: "矩阵博弈", lp_simplex: "线性规划"}, `
// 行方选一行，列方选一列，匹配时行方获胜。最优策略是各以一半概率选择。
assert(std::abs(cp::solve_zero_sum_matrix_game({{1, -1}, {-1, 1}})) < 1e-9);

// 用线性规划直接求行方的保证收益。为满足非负变量约束，把收益平移 1。
using LP = cp::LinearProgram;
LP lp(2);
lp.add_constraint({1, -2}, LP::Sense::LE, 0);
lp.add_constraint({1, 2}, LP::Sense::LE, 2);
auto ans = lp.solve({1, 0}, true);
assert(ans.feasible && std::abs(ans.x[1] - 0.5) < 1e-9);`)}
      <p>需要两位玩家各自的概率向量时，继续看<a href="#ferguson-zero-sum-complete">最优策略与误差检验</a>。如果两人都有各自的收益表，则要用<a href="#nash-coalitional-solitaire">双矩阵均衡</a>。</p>
      <p class="lesson-ref">延伸阅读　Thomas S. Ferguson，《Game Theory》第二部分，矩阵博弈与线性规划。</p>
    `
  }
];
