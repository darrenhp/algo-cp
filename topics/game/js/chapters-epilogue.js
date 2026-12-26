import { DIAGRAMS } from "./diagrams.js";

export const EPILOGUE_CHAPTERS = [
  {
    id: "onag-ww-ferguson-epilogue",
    num: "24",
    title: "复合游戏的终局判定与棋盘模型",
    summary: "两个子局面分别还要走 1 步和 2 步。每轮都走两边，究竟是第一轮结束，还是第二轮结束？这取决于题面怎样定义“整局结束”。",
    keywords: [
      "ONAG",
      "Remoteness",
      "Suspense",
      "Conjunctive",
      "Selective",
      "Tiny",
      "Miny",
      "Mock Turtles",
      "Odious",
      "Acrostic Twins",
      "Fox and Geese",
      "Magic 15",
      "Lewthwaite",
      "Latin Square",
      "TU",
      "NTU",
      "Shapley Lambda Transfer",
      "All-In Endgame"
    ],
    html: example => String.raw`
      <h2>同样的两条链，四种不同规则</h2>
      <p>先用最容易检查的例子。子局 A 是一条长为 1 的链，B 是一条长为 2 的链，每步只能前进一格，走最后一步的人赢。两条链各自的 SG 值是 1 和 0，因为沿着链每前进一步胜负就翻转一次。</p>
      <div class="table-wrap"><table>
        <thead><tr><th>每轮怎样走</th><th>何时结束</th><th>例子结果</th></tr></thead>
        <tbody>
          <tr><td>只选一个分量</td><td>全部结束</td><td>共 3 步，先手赢</td></tr>
          <tr><td>所有分量各走一步</td><td>任一结束</td><td>第 1 轮停，先手赢</td></tr>
          <tr><td>所有未结束分量各走一步</td><td>全部结束</td><td>第 2 轮停，后手赢</td></tr>
          <tr><td>任选非空的一组分量各走一步</td><td>全部结束</td><td>首轮只走 A，先手赢</td></tr>
        </tbody>
      </table></div>
      <p>第一行是<a href="#sg-algebra">普通 SG 求和</a>。第四行是选择和。正常玩法下，只要有单独能赢的分量，就同时把所有能赢的分量走成败态。此后对方无论动哪几个分量，都会至少留下一处胜态，你就可以重复这套回应。</p>
      <details class="checkpoint"><summary>两条链都只有一步时，普通求和与选择和分别是谁赢？</summary>
        <p>普通求和要走两次，后手赢。选择和允许先手一次走完两个分量，先手赢。先问清楚一步能动几处，再考虑要不要异或。</p>
      </details>

      <h2>有分支时，怎样定义还要几步</h2>
      <p>有些分量既能走短路，也能走长路。对任一分量结束就停的规则，胜方希望尽快赢，败方希望尽量拖延，记所得距离为 Remoteness。对所有分量都结束才停的规则，胜方希望自己的胜利留到最后，败方则想尽早退出，记所得距离为 Suspense。</p>
      <ul>
        <li>先按逆拓扑序处理单局，终点距离为 0。正常玩法优先走向偶数步的后继，反常玩法优先走向奇数步的后继。</li>
        <li>存在能赢的选择时，只在这些选择中按上面的快慢偏好取最值。否则在所有败招里取相反的最值。最后加上本步。</li>
        <li>早停取各分量 Remoteness 的最小值。全部结束取各分量 Suspense 的最大值。正常玩法总步数奇数时先手赢，反常玩法偶数时先手赢。</li>
      </ul>
      <p>下面的 0 号点可以一步到 1，也可以两步到 3。正常玩法选择一步结束。反常玩法要让对方走最后一步，所以选择两步。</p>
      ${example("比较正常与反常规则的终局距离", {onag_ww_ferguson_epilogue: "复合博弈"}, `
cp::CompoundGameEngine g(4);
// 0 → 1 直接终止，0 → 2 → 3 则多走一步。
g.add_edge(0, 1);
g.add_edge(0, 2);
g.add_edge(2, 3);
g.build();
assert(g.rem_norm[0] == 1 && g.rem_mis[0] == 2);`)}
      <aside class="lesson-note"><code>CompoundGameEngine</code> 要求顶点从 0 编号，整张图无环。加完边后调用 <code>build()</code>。新增边后需要重新构建。若允许一直走下去，先确定<a href="#smith-octal-nimstring">有环规则</a>，不能把平局简单记成一个很大的步数。</aside>
      ${DIAGRAMS.epilogueCompoundAndBoards()}

      <h2>微小优势为什么不能用浮点数表示</h2>
      <p>不平等游戏里的 Tiny 和 Miny 互为负局面。对正参数 $x$，Tiny 的定义为</p>
      $$+_x=\{0\mid\{0\mid-x\}\}.$$
      <p>它是博弈偏序中的微小正优势。只比较这类项的有限和时，同一参数先把正负系数相加，再按参数从小到大，取第一个非零系数的符号判胜负。例如 $+_1$ 与 $-_1$ 先相消，若还剩一项 $-_2$，结果就偏向右方。</p>
      <p><code>make_tiny</code> 和 <code>make_miny</code> 接收同一 <code>PartizanArena</code> 中的局面编号。已有一组参数与净系数时，可直接用 <code>tiny_miny_sum_outcome</code>。一般局面的比较仍要回到<a href="#thermography-canonical">博弈偏序</a>。</p>

      <h2>棋盘题怎样选择状态</h2>
      <dl class="model-guide">
        <dt>Mock Turtles 与 Acrostic Twins</dt>
        <dd>前者从 0 编号，位置 $n$ 的值取 $2n$ 与 $2n+1$ 中二进制 1 的个数为奇数的那个。例如 $n=3$ 时取 7。多个正面按异或合并。后者单格贡献是行列编号的异或，注意与<a href="#nimber-field">矩形四角翻转</a>的尼姆积区分。</dd>
        <dt>凑十五与狐狸追鹅</dt>
        <dd>凑十五把数字 1 到 9 放进三阶幻方，三数和为 15 对应一条直线。<code>magic_fifteen_eval</code> 的第 $i$ 位代表数字 $i+1$，返回第一位玩家视角的结果和建议选数。<code>FoxAndGeeseSolver</code> 分别记录狐狸与鹅的位置，支持 4 × 4 或 6 × 6 棋盘。</dd>
        <dt>Lewthwaite 棋盘</dt>
        <dd>空格与相邻棋子交换，可转成网格图上的匹配问题。把保留整张网格和删去指定空格时的最大匹配数进行比较。空格的行列下标都从 0 开始，原理与<a href="#bipartite-path">路径博弈</a>相通。</dd>
      </dl>

      <h2>从游戏结果到收益分配</h2>
      <p>在零和矩阵中，如果每行、每列都是同一组收益的排列，双方各自均匀随机就可以保证这组数的平均值。例如两行分别为 $(1,3)$ 与 $(3,1)$ 时，博弈值是 2。<code>latin_square_zero_sum_solve</code> 会先检查这个条件。</p>
      <p>若双方可以合作并转移收益，先找最大总收益 $\sigma$，再算双方收益差的零和博弈值 $\delta$。两人的分配是 $(\sigma+\delta)/2$ 和 $(\sigma-\delta)/2$。若不能直接转移收益，<code>ntu_lambda_transfer_solution</code> 会调整收益尺度，再检查所得分配是否落在可行域。数值搜索失败时会回退，结果需要复核。</p>
      <p>例如底池 100、下注 10、强牌概率 0.1，诚实行动的基准收益为 10 与 90。<code>ferguson_all_in_endgame</code> 另外给出该模型下的诈唬比例上界和合作收益估计。分配问题可继续看<a href="#nash-coalitional-solitaire">核心与夏普利值</a>。</p>
      <p class="lesson-ref">延伸阅读　Conway《On Numbers and Games》第 14、15 章，<a href="https://cseweb.ucsd.edu/~dakane/conjunctivesums.pdf">合取游戏研究</a>与《Winning Ways》第三卷。</p>
    `
  }
];
