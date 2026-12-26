// 每幅图独立命名箭头，避免同一篇讲解中的多幅图引用到其他图的标记。
let figureNumber = 0;

// 把博弈图示、图注和放大入口组合成一个可独立阅读的插图。
function wrapFigure(svgContent, caption, ariaLabel, viewBox = "0 0 680 250") {
  // 同一幅图只生成一份文字和箭头。窄栏里按原顺序纵向排版，放大窗口保持横排。
  const panels = svgContent.split("<!-- 分栏 -->");
  const count = panels.length;
  const graphic = count === 1 ? svgContent : panels.map((panel, i) => {
    const line = i === 0 ? "" : `
      <path class="divider-vertical" d="M${680*i/count} 15 v220" stroke="var(--border-subtle)"/>
      <path class="divider-horizontal" d="M32 ${250*i*count} h616" stroke="var(--border-subtle)" stroke-width="2"/>`;
    return `${line}<g class="drawing-panel">${panel}</g>`;
  }).join("");
  return `
    <figure class="diagram-figure">
      <div class="diagram-scroll">
        <svg class="diagram-svg" data-panels="${count}" preserveAspectRatio="xMinYMin meet" viewBox="${viewBox}" role="img" aria-label="${ariaLabel}">
          <defs>
            <marker id="arrow-muted" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
              <path d="M 0 1 L 10 5 L 0 9 z" fill="var(--text-secondary)" />
            </marker>
            <marker id="arrow-accent" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
              <path d="M 0 1 L 10 5 L 0 9 z" fill="var(--accent)" />
            </marker>
            <marker id="arrow-win" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
              <path d="M 0 1 L 10 5 L 0 9 z" fill="var(--win)" />
            </marker>
            <marker id="arrow-draw" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
              <path d="M 0 1 L 10 5 L 0 9 z" fill="var(--draw)" />
            </marker>
            <marker id="arrow-lose" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
              <path d="M 0 1 L 10 5 L 0 9 z" fill="var(--lose)" />
            </marker>
          </defs>
          ${graphic}
        </svg>
      </div>
      <figcaption><span>${caption}</span><button type="button" data-zoom aria-haspopup="dialog">放大图示</button></figcaption>
    </figure>
  `.replaceAll("arrow-", "arrow-" + (++figureNumber) + "-");
}

export const DIAGRAMS = {
  // 用奇偶层抵消与策略窃取解释两类先手策略。
  staircaseAndChomp: () => wrapFigure(`
    <!-- 树上阶梯尼姆的奇偶层 -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">阶梯 Nim 只异或奇数层</text>
    <line x1="20" y1="62" x2="310" y2="62" stroke="var(--border-subtle)" stroke-dasharray="4 4"/>
    <line x1="20" y1="125" x2="310" y2="125" stroke="var(--border-subtle)" stroke-dasharray="4 4"/>
    <line x1="20" y1="190" x2="310" y2="190" stroke="var(--border-subtle)" stroke-dasharray="4 4"/>
    <text x="16" y="56" font-size="10" fill="var(--text-secondary)">根，深度 0</text>
    <text x="16" y="119" font-size="10" font-weight="700" fill="var(--accent)">奇数层，参与异或</text>
    <text x="16" y="184" font-size="10" fill="var(--text-secondary)">偶数层，不计入</text>

    <line x1="195" y1="62" x2="155" y2="125" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="195" y1="62" x2="255" y2="125" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="155" y1="125" x2="132" y2="190" stroke="var(--draw)" stroke-width="2" stroke-dasharray="4 2"/>
    <line x1="155" y1="125" x2="188" y2="190" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="255" y1="125" x2="255" y2="190" stroke="var(--text-secondary)" stroke-width="2"/>

    <!-- 相邻两层的抵消操作 -->
    <path d="M 118 182 Q 108 152 136 131" fill="none" stroke="var(--draw)" stroke-width="2" marker-end="url(#arrow-draw)"/>
    <path d="M 160 112 Q 162 86 182 70" fill="none" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <text x="72" y="158" font-size="10" fill="var(--draw)" font-weight="700">对方移 k 颗</text>
    <text x="225" y="70" font-size="10" fill="var(--win)" font-weight="700">再移 k 颗</text>

    <circle cx="195" cy="62" r="14" fill="var(--bg-elevated)" stroke="var(--text-secondary)" stroke-width="2"/>
    <text x="195" y="66" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">0</text>
    <circle cx="155" cy="125" r="15" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2.2"/>
    <text x="155" y="129" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">a₁</text>
    <circle cx="255" cy="125" r="15" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2.2"/>
    <text x="255" y="129" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">a₂</text>
    <circle cx="132" cy="190" r="13" fill="var(--bg-surface)" stroke="var(--border-subtle)" stroke-width="2"/>
    <text x="132" y="194" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">b₁</text>
    <circle cx="188" cy="190" r="13" fill="var(--bg-surface)" stroke="var(--border-subtle)" stroke-width="2"/>
    <text x="188" y="194" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">b₂</text>
    <circle cx="255" cy="190" r="13" fill="var(--bg-surface)" stroke="var(--border-subtle)" stroke-width="2"/>
    <text x="255" y="194" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">b₃</text>

    <!-- 分栏 -->

    <!-- 巧克力棋盘上的策略窃取 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Chomp 可以直接走对方的回应</text>
    <g transform="translate(385, 45)">
      <!-- 五列四行的棋盘 -->
      <rect x="0" y="0" width="240" height="144" rx="4" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.5"/>
      <!-- 左上角 (1,1) 是毒格 -->
      <rect x="0" y="0" width="48" height="36" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="1.5"/>
      <text x="24" y="22" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">☠(1,1)</text>
      <!-- 从给定位置起吃掉右下方矩形 -->
      <rect x="96" y="36" width="144" height="108" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8" opacity="0.85"/>
      <text x="168" y="88" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">直接选 (x₀,y₀)</text>
      <text x="168" y="105" text-anchor="middle" font-size="10" fill="var(--accent)">留下相同的棋盘</text>
      <!-- 右下角 (n,m) -->
      <rect x="192" y="108" width="48" height="36" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
      <text x="216" y="130" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">(n,m)</text>
    </g>
    <text x="510" y="213" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">假设先吃右下角，对方选 (x₀,y₀) 能赢。</text>
    <text x="510" y="230" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">从原局面直接选这一格，也会吃掉右下角。</text>
  `, "图 1.1　阶梯 Nim 让奇数层复原，Chomp 直接走对方的回应。", "树上阶梯 Nim 与 Chomp 策略窃取图解"),

  // 对比威佐夫必败点和斐波那契取石的分解。
  wythoffAndFib: () => wrapFigure(`
    <!-- 平面上的威佐夫必败点 -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Wythoff 的必败点与两条参考线</text>
    <line x1="45" y1="205" x2="295" y2="205" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="45" y1="205" x2="45" y2="38" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <text x="300" y="209" font-size="11" fill="var(--text-secondary)">a</text>
    <text x="41" y="34" font-size="11" fill="var(--text-secondary)">b</text>

    <!-- 表示两个斜率的射线 -->
    <line x1="45" y1="205" x2="145" y2="43.2" stroke="var(--accent)" stroke-width="1.5" stroke-dasharray="5 3"/>
    <line x1="45" y1="205" x2="280" y2="59.76" stroke="var(--accent)" stroke-width="1.5" stroke-dasharray="5 3"/>
    <text x="156" y="48" font-size="10.5" fill="var(--accent)" font-weight="700">b = φa</text>
    <text x="234" y="104" font-size="10.5" fill="var(--accent)" font-weight="700">b = a/φ</text>

    <!-- 必败点及其关于对角线的对称点 -->
    <circle cx="45" cy="205" r="4.5" fill="var(--lose)"/>
    <circle cx="65" cy="165" r="4.5" fill="var(--lose)"/><text x="53" y="158" font-size="9.5" fill="var(--lose)">(1,2)</text>
    <circle cx="105" cy="105" r="4.5" fill="var(--lose)"/><text x="86" y="96" font-size="9.5" fill="var(--lose)">(3,5)</text>
    <circle cx="125" cy="65" r="4.5" fill="var(--lose)"/><text x="108" y="57" font-size="9.5" fill="var(--lose)">(4,7)</text>
    <circle cx="85" cy="185" r="4.5" fill="var(--lose)"/><text x="88" y="196" font-size="9.5" fill="var(--lose)">(2,1)</text>
    <circle cx="145" cy="145" r="4.5" fill="var(--lose)"/><text x="148" y="156" font-size="9.5" fill="var(--lose)">(5,3)</text>
    <circle cx="185" cy="125" r="4.5" fill="var(--lose)"/><text x="188" y="136" font-size="9.5" fill="var(--lose)">(7,4)</text>

    <!-- 从胜态 (4,5) 走向败态 -->
    <circle cx="125" cy="105" r="5" fill="var(--win)"/>
    <text x="134" y="102" font-size="10" font-weight="700" fill="var(--win)">(4,5)</text>
    <line x1="125" y1="105" x2="108" y2="105" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>

    <!-- 分栏 -->

    <!-- 斐波那契数的不相邻分解 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Fibonacci Nim 取最小项</text>
    <text x="510" y="48" text-anchor="middle" font-size="11" fill="var(--text-secondary)">12 = 8 + 3 + 1</text>

    <rect x="370" y="70" width="160" height="38" rx="6" fill="var(--bg-elevated)" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <text x="450" y="94" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">F₅ = 8 颗</text>

    <rect x="536" y="70" width="76" height="38" rx="6" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.5"/>
    <text x="574" y="94" text-anchor="middle" font-size="12" font-weight="700" fill="var(--accent)">F₃ = 3 颗</text>

    <rect x="618" y="70" width="42" height="38" rx="6" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="639" y="94" text-anchor="middle" font-size="12" font-weight="700" fill="var(--win)">1</text>

    <path d="M 639 114 L 639 144" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <text x="615" y="160" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">先取 1 颗</text>

    <rect x="380" y="175" width="265" height="46" rx="8" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
    <text x="512" y="195" text-anchor="middle" font-size="11" fill="var(--text-primary)">余下 11 = 8 + 3，最小项为 3</text>
    <text x="512" y="212" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">对手最多取 2 颗，够不到 3 颗。</text>
  `, "图 2.1　两堆等量取可以走到必败点。斐波那契取石看分解的最小项。", "Wythoff 平面与 Fibonacci Zeckendorf 分解图解"),

  // 用交错路和残量网络判断必经点。
  bipartiteMaxFlow: () => wrapFigure(`
    <!-- 二分图上的交错路 -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">每个最大匹配都覆盖起点 s</text>
    <circle cx="80" cy="75" r="16" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2.2"/>
    <text x="80" y="79" text-anchor="middle" font-size="12" font-weight="700" fill="var(--win)">s</text>
    <circle cx="80" cy="145" r="15" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="80" y="149" text-anchor="middle" font-size="11" fill="var(--text-primary)">u₂</text>
    <circle cx="80" cy="208" r="15" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="80" y="212" text-anchor="middle" font-size="11" fill="var(--text-primary)">u₃</text>

    <circle cx="240" cy="75" r="15" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
    <text x="240" y="79" text-anchor="middle" font-size="11" fill="var(--accent)">v₁</text>
    <circle cx="240" cy="145" r="15" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
    <text x="240" y="149" text-anchor="middle" font-size="11" fill="var(--accent)">v₂</text>
    <circle cx="240" cy="208" r="15" fill="var(--bg-surface)" stroke="var(--border-subtle)" stroke-width="1.8"/>
    <text x="240" y="212" text-anchor="middle" font-size="11" fill="var(--text-secondary)">v₃</text>

    <!-- 粗实线表示匹配边，虚线表示非匹配边 -->
    <line x1="96" y1="75" x2="225" y2="75" stroke="var(--win)" stroke-width="3.2"/>
    <line x1="225" y1="84" x2="95" y2="138" stroke="var(--text-secondary)" stroke-width="1.6" stroke-dasharray="5 3"/>
    <line x1="95" y1="145" x2="225" y2="145" stroke="var(--win)" stroke-width="3.2"/>
    <line x1="95" y1="208" x2="225" y2="208" stroke="var(--win)" stroke-width="3.2"/>
    <line x1="225" y1="154" x2="95" y2="200" stroke="var(--text-secondary)" stroke-width="1.6" stroke-dasharray="5 3"/>

    <text x="160" y="66" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">先手走匹配边 M</text>
    <text x="165" y="238" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">沿实线回应，走过的边不能再走</text>

    <!-- 分栏 -->

    <!-- 路径游戏流网络的残量图 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">有容量时检查残量网络</text>
    <circle cx="385" cy="130" r="17" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="385" y="134" text-anchor="middle" font-size="12" font-weight="700" fill="var(--accent)">S</text>

    <circle cx="475" cy="82" r="15" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="475" y="86" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">L₁</text>
    <circle cx="475" cy="175" r="15" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="475" y="179" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">L₂</text>

    <circle cx="565" cy="82" r="15" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="565" y="86" text-anchor="middle" font-size="11" fill="var(--text-primary)">R₁</text>
    <circle cx="565" cy="175" r="15" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="565" y="179" text-anchor="middle" font-size="11" fill="var(--text-primary)">R₂</text>

    <circle cx="645" cy="130" r="17" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="645" y="134" text-anchor="middle" font-size="12" font-weight="700" fill="var(--accent)">T</text>

    <line x1="400" y1="120" x2="460" y2="88" stroke="var(--lose)" stroke-width="2" stroke-dasharray="4 3" marker-end="url(#arrow-lose)"/>
    <text x="405" y="81" font-size="9.5" fill="var(--lose)">余量&gt;0</text>
    <line x1="400" y1="140" x2="460" y2="168" stroke="var(--win)" stroke-width="2.4" marker-end="url(#arrow-win)"/>
    <text x="404" y="184" font-size="9.5" fill="var(--win)">已满流</text>

    <line x1="490" y1="82" x2="550" y2="82" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <line x1="490" y1="175" x2="550" y2="175" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <line x1="580" y1="88" x2="630" y2="120" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <line x1="580" y1="168" x2="630" y2="140" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>

    <text x="515" y="218" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">从 S 可达 L₁，有最大流未用满它的容量</text>
    <text x="515" y="234" text-anchor="middle" font-size="10.5" fill="var(--win)">从 S 到不了 L₂，所有最大流都用满它的容量</text>
  `, "图 3.1　判断起点能否被绕过，分别看最大匹配和残量网络。", "二分图博弈与最大流残余网络图解"),

  // 说明翻转棋盘四角与尼姆数乘积的关系。
  turningCorners: () => wrapFigure(`
    <!-- 翻转矩形四角 -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">选定右下角，翻转矩形的四个角</text>
    <g transform="translate(55, 42)">
      <!-- 五列四行的网格 -->
      <rect x="0" y="0" width="220" height="160" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
      <line x1="44" y1="0" x2="44" y2="160" stroke="var(--border-subtle)"/>
      <line x1="88" y1="0" x2="88" y2="160" stroke="var(--border-subtle)"/>
      <line x1="132" y1="0" x2="132" y2="160" stroke="var(--border-subtle)"/>
      <line x1="176" y1="0" x2="176" y2="160" stroke="var(--border-subtle)"/>
      <line x1="0" y1="40" x2="220" y2="40" stroke="var(--border-subtle)"/>
      <line x1="0" y1="80" x2="220" y2="80" stroke="var(--border-subtle)"/>
      <line x1="0" y1="120" x2="220" y2="120" stroke="var(--border-subtle)"/>

      <!-- 选择两个对角点确定矩形 -->
      <rect x="66" y="60" width="132" height="80" fill="none" stroke="var(--accent)" stroke-width="2.5" stroke-dasharray="5 3"/>

      <!-- 标记四个角点 -->
      <circle cx="66" cy="60" r="13" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
      <text x="66" y="64" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">(a,b)</text>
      <circle cx="198" cy="60" r="13" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
      <text x="198" y="64" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">(x,b)</text>
      <circle cx="66" cy="140" r="13" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
      <text x="66" y="144" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">(a,y)</text>
      <circle cx="198" cy="140" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2.2"/>
      <text x="198" y="144" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">H(x,y)</text>
    </g>
    <text x="165" y="226" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">右下角必须正面朝上，单枚贡献为 x ⊗ y</text>

    <!-- 分栏 -->

    <!-- 按字节拆分的尼姆乘法表 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">把两个 64 位数按字节拆开</text>
    <rect x="355" y="48" width="312" height="32" rx="5" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="511" y="68" text-anchor="middle" font-size="9.8" font-family="var(--font-mono)" fill="var(--accent)">x = x₇|x₆|x₅|x₄|x₃|x₂|x₁|x₀ (8×8 bit)</text>

    <line x1="510" y1="80" x2="510" y2="112" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <text x="598" y="100" font-size="10" fill="var(--text-secondary)">分配律展开</text>

    <rect x="366" y="116" width="288" height="54" rx="8" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="510" y="138" text-anchor="middle" font-size="10" font-weight="700" fill="var(--text-primary)">x ⊗ y = ⨁_{d,e &lt; 8} precalc[d][e][ small[x_d][y_e] ]</text>
    <text x="510" y="157" text-anchor="middle" font-size="10" fill="var(--text-secondary)">首次使用时建立字节乘积表与各位置的贡献表</text>

    <rect x="385" y="185" width="250" height="40" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="203" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">利用 2 的幂分块，令 Fₙ = 2^(2ⁿ)</text>
    <text x="510" y="218" text-anchor="middle" font-size="10" fill="var(--text-secondary)">x &lt; Fₙ 时 x⊗Fₙ = x·Fₙ，且 Fₙ⊗Fₙ = 3Fₙ/2</text>
  `, "图 4.1　翻转一次贡献四个角的异或。尼姆乘法可以分块查表。", "Turning Corners 与 Nimber 乘法图解"),

  // 演示有环绿色砍枝图怎样化简为独立石堆。
  hackenbushFusion: () => wrapFigure(`
    <!-- 含奇环和偶环的有根图 -->
    <text x="115" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">① 底部两点都接地</text>
    <line x1="35" y1="205" x2="195" y2="205" stroke="var(--text-secondary)" stroke-width="3.5" stroke-dasharray="6 3"/>
    <text x="115" y="225" text-anchor="middle" font-size="10" fill="var(--text-secondary)">同一地面</text>
    <!-- 地面上的四边形 -->
    <line x1="75" y1="205" x2="75" y2="145" stroke="var(--win)" stroke-width="3"/>
    <line x1="155" y1="205" x2="155" y2="145" stroke="var(--win)" stroke-width="3"/>
    <line x1="75" y1="145" x2="155" y2="145" stroke="var(--win)" stroke-width="3"/>
    <!-- 顶部的三角形 -->
    <line x1="75" y1="145" x2="115" y2="85" stroke="var(--win)" stroke-width="3"/>
    <line x1="155" y1="145" x2="115" y2="85" stroke="var(--win)" stroke-width="3"/>
    <line x1="115" y1="85" x2="115" y2="48" stroke="var(--win)" stroke-width="3"/>
    <!-- 顶点 -->
    <circle cx="75" cy="205" r="5" fill="var(--text-primary)"/>
    <circle cx="155" cy="205" r="5" fill="var(--text-primary)"/>
    <circle cx="75" cy="145" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <circle cx="155" cy="145" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <circle cx="115" cy="85" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <circle cx="115" cy="48" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>

    <!-- 分栏 -->
    <!-- 融合边双连通分量 -->
    <text x="345" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">② 把环缩成一个点，保留桥</text>
    <line x1="265" y1="205" x2="425" y2="205" stroke="var(--text-secondary)" stroke-width="3.5" stroke-dasharray="6 3"/>
    <circle cx="345" cy="205" r="8" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="345" y="225" text-anchor="middle" font-size="10" fill="var(--accent)">1 个自环和 1 条桥</text>
    <!-- 分量内部五条边化为一个自环 -->
    <path d="M 339 199 C 288 155 342 150 344 197" fill="none" stroke="var(--win)" stroke-width="2.5"/>
    <line x1="345" y1="197" x2="345" y2="120" stroke="var(--win)" stroke-width="3"/>
    <circle cx="345" cy="120" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <text x="345" y="80" text-anchor="middle" font-size="11" fill="var(--win)" font-weight="700">5 条内部边变成 5 个自环，抵消 2 对</text>

    <!-- 分栏 -->
    <!-- 独立石堆的异或和 -->
    <text x="575" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">③ 两根树枝做异或</text>
    <text x="575" y="78" text-anchor="middle" font-size="11" fill="var(--text-primary)">自环相当于一条可单独砍的边。</text>
    <text x="575" y="97" text-anchor="middle" font-size="11" fill="var(--text-primary)">砍掉其中一条，对手就砍另一条。</text>
    <line x1="495" y1="205" x2="655" y2="205" stroke="var(--text-secondary)" stroke-width="3.5" stroke-dasharray="6 3"/>
    <line x1="545" y1="205" x2="545" y2="155" stroke="var(--win)" stroke-width="3.5"/>
    <text x="545" y="142" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">1</text>
    <line x1="605" y1="205" x2="605" y2="155" stroke="var(--win)" stroke-width="3.5"/>
    <text x="605" y="142" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">1</text>
    <circle cx="545" cy="205" r="5" fill="var(--text-primary)"/>
    <circle cx="605" cy="205" r="5" fill="var(--text-primary)"/>
    <text x="575" y="225" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">SG = 1 ⊕ 1 = 0</text>
  `, "图 5.1　同一地面上的五条非桥边贡献 1，再与顶端的桥抵消。", "Green Hackenbush Fusion 缩环图解"),

  // 根据左右选项构造超现实数，并标出热博弈的均值和温度。
  surrealTree: () => wrapFigure(`
    <!-- 超现实数的生成树 -->
    <text x="175" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">在开区间里找最早出现的数</text>
    <!-- 父子连线 -->
    <line x1="175" y1="52" x2="95" y2="105" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <line x1="175" y1="52" x2="255" y2="105" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <line x1="95" y1="105" x2="55" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="95" y1="105" x2="135" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="255" y1="105" x2="215" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="255" y1="105" x2="295" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <!-- 出生日期 -->
    <text x="14" y="56" font-size="9.5" fill="var(--text-secondary)">第 0 层</text>
    <text x="14" y="109" font-size="9.5" fill="var(--text-secondary)">第 1 层</text>
    <text x="14" y="164" font-size="9.5" fill="var(--text-secondary)">第 2 层</text>

    <!-- 标注各点数值 -->
    <circle cx="175" cy="52" r="16" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="175" y="56" text-anchor="middle" font-size="12" font-weight="700" fill="var(--accent)">0</text>

    <circle cx="95" cy="105" r="15" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="1.8"/>
    <text x="95" y="109" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">-1</text>
    <circle cx="255" cy="105" r="15" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.8"/>
    <text x="255" y="109" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">1</text>

    <circle cx="55" cy="160" r="15" fill="var(--bg-surface)" stroke="var(--lose)"/>
    <text x="55" y="164" text-anchor="middle" font-size="10.5" fill="var(--lose)">-2</text>
    <circle cx="135" cy="160" r="15" fill="var(--bg-surface)" stroke="var(--lose)"/>
    <text x="135" y="164" text-anchor="middle" font-size="10.5" fill="var(--lose)">-½</text>
    <circle cx="215" cy="160" r="15" fill="var(--bg-surface)" stroke="var(--win)"/>
    <text x="215" y="164" text-anchor="middle" font-size="10.5" fill="var(--win)">½</text>
    <circle cx="295" cy="160" r="15" fill="var(--bg-surface)" stroke="var(--win)"/>
    <text x="295" y="164" text-anchor="middle" font-size="10.5" fill="var(--win)">2</text>

    <text x="175" y="205" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">左界严格小于右界时，从浅到深选中间的数</text>
    <text x="175" y="222" text-anchor="middle" font-size="10.5" fill="var(--accent)">{0 | 1} = ½，{-1 | 1} = 0</text>

    <!-- 分栏 -->

    <!-- 热博弈的左右选择 -->
    <text x="515" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">开关 {x | y} 的均值和温度（x ≥ y）</text>
    <!-- 数轴 -->
    <line x1="380" y1="130" x2="650" y2="130" stroke="var(--text-secondary)" stroke-width="2"/>
    <circle cx="435" cy="130" r="5" fill="var(--lose)"/>
    <text x="435" y="152" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">y（右方走）</text>
    <circle cx="595" cy="130" r="5" fill="var(--win)"/>
    <text x="595" y="152" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">x（左方走）</text>
    <circle cx="515" cy="130" r="5" fill="var(--draw)"/>
    <text x="515" y="152" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">均值 u=(x+y)/2</text>

    <!-- 温度区间 -->
    <line x1="515" y1="90" x2="595" y2="90" stroke="var(--draw)" stroke-width="2.5"/>
    <line x1="515" y1="84" x2="515" y2="96" stroke="var(--draw)" stroke-width="2"/>
    <line x1="595" y1="84" x2="595" y2="96" stroke="var(--draw)" stroke-width="2"/>
    <text x="555" y="78" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">温度 v = (x-y)/2</text>

    <rect x="380" y="176" width="270" height="46" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="515" y="196" text-anchor="middle" font-size="10.5" fill="var(--text-primary)">左方先走和右方先走，结果相差 2v。</text>
    <text x="515" y="213" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">多个独立的数值开关可按温度从高到低抢。</text>
  `, "图 6.1　分数看两界之间的最简值，开关看两种先手的结果差。", "超现实数生日树与开关温度图解"),

  // 把鼠、猫和回合组合成状态，展示胜、负、平三种逆推规则。
  catMouseRetrograde: () => wrapFigure(`
    <!-- 按轮到谁行动分层 -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">状态为（鼠的位置，猫的位置，行动方）</text>

    <rect x="30" y="42" width="115" height="175" rx="8" fill="var(--accent-soft)" stroke="var(--accent)" stroke-dasharray="4 3"/>
    <text x="87" y="60" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">t = 0　鼠走</text>
    <rect x="185" y="42" width="115" height="175" rx="8" fill="var(--draw-bg)" stroke="var(--draw)" stroke-dasharray="4 3"/>
    <text x="242" y="60" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">t = 1　猫走</text>

    <!-- 各层中的代表状态 -->
    <circle cx="87" cy="95" r="19" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="87" y="99" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--win)">(0,c,0)</text>
    <circle cx="87" cy="148" r="19" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="87" y="152" text-anchor="middle" font-size="9.5" fill="var(--text-primary)">(m,c,0)</text>
    <circle cx="87" cy="196" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="87" y="200" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">(m′,m′,0)</text>

    <circle cx="242" cy="95" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="242" y="99" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">(0,c,1)</text>
    <circle cx="242" cy="148" r="19" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="242" y="152" text-anchor="middle" font-size="9.5" fill="var(--text-primary)">(m′,c,1)</text>
    <circle cx="242" cy="196" r="19" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="242" y="200" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--win)">(c,c,1)</text>

    <line x1="106" y1="142" x2="222" y2="100" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <line x1="106" y1="150" x2="222" y2="150" stroke="var(--text-secondary)" stroke-width="1.6" marker-end="url(#arrow-muted)"/>
    <line x1="222" y1="156" x2="106" y2="190" stroke="var(--lose)" stroke-width="1.8" marker-end="url(#arrow-lose)"/>

    <text x="165" y="236" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">每步切换行动方。绿色表示当前方赢，红色表示输。</text>

    <!-- 分栏 -->

    <!-- 按胜负平三类逆推 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">从已知胜负的局面反推前驱</text>

    <!-- 存在一个败态后继即可获胜 -->
    <circle cx="400" cy="76" r="19" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="400" y="80" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">p 胜</text>
    <circle cx="495" cy="76" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="495" y="80" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">v 负</text>
    <line x1="419" y1="76" x2="473" y2="76" stroke="var(--text-secondary)" stroke-width="1.6" marker-end="url(#arrow-muted)"/>
    <path d="M 477 59 Q 448 42 419 59" fill="none" stroke="var(--win)" stroke-width="2" stroke-dasharray="4 2" marker-end="url(#arrow-win)"/>
    <text x="595" y="73" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">有一个后继为负</text>
    <text x="595" y="88" text-anchor="middle" font-size="10" fill="var(--text-secondary)">当前局面就赢</text>

    <!-- 全部后继皆为胜态时当前局面必败 -->
    <circle cx="400" cy="145" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="400" y="149" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">p 负</text>
    <circle cx="495" cy="126" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.8"/>
    <text x="495" y="130" text-anchor="middle" font-size="9.5" fill="var(--win)">胜</text>
    <circle cx="495" cy="164" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.8"/>
    <text x="495" y="168" text-anchor="middle" font-size="9.5" fill="var(--win)">胜</text>
    <line x1="419" y1="139" x2="479" y2="128" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="419" y1="151" x2="479" y2="162" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <text x="595" y="141" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--lose)">所有后继都为胜</text>
    <text x="595" y="156" text-anchor="middle" font-size="10" fill="var(--text-secondary)">剩余计数归零，判负</text>

    <!-- 未能确定胜负的局面为平局 -->
    <circle cx="410" cy="206" r="15" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="410" y="210" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">D₁</text>
    <circle cx="485" cy="206" r="15" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="485" y="210" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">D₂</text>
    <path d="M 425 198 Q 447 186 470 198" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-draw)"/>
    <path d="M 470 214 Q 447 226 425 214" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-draw)"/>
    <text x="595" y="203" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">队列已空</text>
    <text x="595" y="218" text-anchor="middle" font-size="10" fill="var(--text-secondary)">仍能互相走回，判平</text>
  `, "图 7.1　猫鼠位置相同，轮到谁走仍影响胜负标记。逆推时沿边的反方向传播。", "猫鼠追逐乘积图与三色逆推图解"),

  // 在两行矩阵博弈中找出下包络最高点。
  zeroSumEnvelope: () => wrapFigure(`
    <!-- p 为选择第一行的概率，纵轴是行方在指定列下的期望收益。 -->
    <g font-size="13" font-weight="650" text-anchor="middle">
      <text x="72" y="20" fill="var(--accent)">第一列　2p − 1</text>
      <text x="201" y="20" fill="var(--lose)">第二列　1 − 2p</text>
      <text x="319" y="20" fill="var(--text-secondary)">虚线　0.5</text>
    </g>
    <path d="M40 36 V166 M340 36 V166 M40 98 H340" stroke="var(--border-subtle)" fill="none"/>
    <g font-size="13" fill="var(--text-secondary)" text-anchor="end">
      <text x="30" y="41">+1</text>
      <text x="30" y="103">0</text>
      <text x="30" y="165">−1</text>
    </g>
    <g font-size="13" text-anchor="middle">
      <text x="40" y="184" fill="var(--text-secondary)">p = 0</text>
      <text x="190" y="184" font-weight="700" fill="var(--win)">p = ½</text>
      <text x="340" y="184" fill="var(--text-secondary)">p = 1</text>
    </g>
    <line x1="40" y1="36" x2="340" y2="160" stroke="var(--lose)" stroke-width="2"/>
    <line x1="40" y1="160" x2="340" y2="36" stroke="var(--accent)" stroke-width="2"/>
    <line x1="40" y1="67" x2="340" y2="67" stroke="var(--text-secondary)" stroke-width="1.5" stroke-dasharray="5 4"/>
    <line x1="190" y1="98" x2="190" y2="166" stroke="var(--win)" stroke-dasharray="4 3"/>
    <polyline points="40,160 190,98 340,160" fill="none" stroke="var(--win)" stroke-width="4"/>
    <circle data-payoff cx="265" cy="129" r="6" fill="white" stroke="var(--win)" stroke-width="3"/>
  `, "图 8.1　圆点是当前概率下的保证收益。粗线的最高点在 p = ½，此时收益为 0。", "行方的保证收益取各列期望收益的最小值", "0 0 380 196"),

  // 用温度图解释冷却和避免先走数值局面的原则。
  thermographDiagram: () => wrapFigure(`
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">开关降温时，两边的值逐渐靠拢</text>
    <!-- 温度图的价值轴和温度轴 -->
    <line x1="45" y1="205" x2="295" y2="205" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="170" y1="215" x2="170" y2="54" stroke="var(--text-secondary)" stroke-width="1.3" stroke-dasharray="3 3"/>
    <text x="300" y="209" font-size="10.5" fill="var(--text-secondary)">值</text>
    <text x="170" y="47" text-anchor="middle" font-size="10" fill="var(--text-secondary)">温度 t ↑</text>
    <text x="170" y="221" text-anchor="middle" font-size="10" fill="var(--text-secondary)">u=(x+y)/2</text>

    <!-- 冻结后的竖直线 -->
    <line x1="170" y1="100" x2="170" y2="56" stroke="var(--draw)" stroke-width="3"/>
    <circle cx="170" cy="100" r="4.5" fill="var(--draw)"/>
    <text x="228" y="96" font-size="10" font-weight="700" fill="var(--draw)">相遇时 t = (x−y)/2</text>

    <!-- 随温度变化的左右边界 -->
    <line x1="170" y1="100" x2="255" y2="205" stroke="var(--win)" stroke-width="2.5"/>
    <line x1="170" y1="100" x2="85" y2="205" stroke="var(--lose)" stroke-width="2.5"/>
    <text x="255" y="221" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">x (Left)</text>
    <text x="85" y="221" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--lose)">y (Right)</text>
    <text x="234" y="148" font-size="9.5" fill="var(--win)">x - t</text>
    <text x="104" y="148" font-size="9.5" fill="var(--lose)">y + t</text>

    <!-- 分栏 -->

    <!-- 避数原则和正则化简 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">非数分量与纯数分量相加</text>
    <rect x="365" y="48" width="135" height="68" rx="8" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
    <text x="432" y="74" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--draw)">非数分量 G</text>
    <text x="432" y="92" text-anchor="middle" font-size="10" fill="var(--text-secondary)">如 Switch {2 | -1}</text>
    <text x="432" y="106" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">可先考虑这里</text>

    <text x="513" y="86" text-anchor="middle" font-size="16" font-weight="700" fill="var(--text-primary)">+</text>

    <rect x="526" y="48" width="135" height="68" rx="8" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.5"/>
    <text x="593" y="74" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--text-primary)">纯数字 x</text>
    <text x="593" y="92" text-anchor="middle" font-size="10" fill="var(--text-secondary)">如 ½ 或 2</text>
    <text x="593" y="106" text-anchor="middle" font-size="10" fill="var(--lose)">可以暂缓</text>

    <rect x="365" y="136" width="296" height="86" rx="8" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
    <text x="513" y="158" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">正则形式的两类化简</text>
    <text x="513" y="179" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">删支配项。左方有 A ≤ B 两个选项，保留 B。</text>
    <text x="513" y="198" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">绕过可逆步。若右方能回到 H ≤ G，改列 H 的左选项。</text>
  `, "图 6.2　降温帮助比较抢先走的价值，删支配项和绕过可逆步可缩小局面。", "Thermograph 与避数定理图解"),

  // 说明带权局面逆推和弦图的角点消去。
  weightedAndChordal: () => wrapFigure(`
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">带权图按代价从小到大确定状态</text>
    <circle cx="70" cy="85" r="18" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="70" y="89" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">Min u</text>
    <circle cx="220" cy="65" r="17" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="220" y="69" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">终点 0</text>
    <circle cx="220" cy="145" r="17" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="220" y="149" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">v</text>

    <line x1="88" y1="80" x2="201" y2="67" stroke="var(--lose)" stroke-width="2" marker-end="url(#arrow-lose)"/>
    <text x="145" y="60" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">w = 100</text>
    <line x1="88" y1="92" x2="202" y2="140" stroke="var(--win)" stroke-width="2.2" marker-end="url(#arrow-win)"/>
    <text x="132" y="138" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">w=2, dp[v]=3</text>

    <rect x="28" y="182" width="275" height="44" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="165" y="201" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">首先发现直达终点的边，总代价为 100。</text>
    <text x="165" y="217" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--win)">再确定 v 的值为 3，经 v 只要 2 + 3 = 5。</text>

    <!-- 分栏 -->

    <!-- 弦图的角点消去 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">连通弦图上一名警察就能抓到小偷</text>
    <!-- 三角形及其角点 -->
    <line x1="415" y1="130" x2="495" y2="75" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="415" y1="130" x2="495" y2="165" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="495" y1="75" x2="495" y2="165" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="495" y1="75" x2="585" y2="120" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="495" y1="165" x2="585" y2="120" stroke="var(--text-secondary)" stroke-width="2"/>

    <circle cx="415" cy="130" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="415" y="134" text-anchor="middle" font-size="9.8" font-weight="700" fill="var(--lose)">角落 vᵢ</text>
    <circle cx="495" cy="75" r="19" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2.2"/>
    <text x="495" y="79" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">Cop u</text>
    <circle cx="495" cy="165" r="15" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="495" y="169" text-anchor="middle" font-size="10" fill="var(--text-primary)">w</text>
    <circle cx="585" cy="120" r="15" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="585" y="124" text-anchor="middle" font-size="10" fill="var(--text-primary)">z</text>

    <rect x="365" y="190" width="290" height="38" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="510" y="207" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">N[vᵢ] ⊆ N[u]，可以先删去角点 vᵢ</text>
    <text x="510" y="222" text-anchor="middle" font-size="10" fill="var(--text-secondary)">小偷若在 vᵢ，就暂时把他看成在 u。</text>
  `, "图 7.2　带权逆推要比较路径代价。追逃问题可以利用闭邻域包含关系。", "带权 Dijkstra 逆推与弦图退缩图解"),

  // 对比多堆取石、棋子越过规则与连点成框的控制权。
  mooreWelterDots: () => wrapFigure(`
    <!-- 逐位统计各堆的二进制数 -->
    <text x="115" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">① Moore Nim，k = 2</text>
    <rect x="26" y="42" width="180" height="145" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="116" y="64" text-anchor="middle" font-size="11" font-family="var(--font-mono)" fill="var(--text-primary)">第 1 堆　5 = 1 0 1</text>
    <text x="116" y="86" text-anchor="middle" font-size="11" font-family="var(--font-mono)" fill="var(--text-primary)">第 2 堆　5 = 1 0 1</text>
    <text x="116" y="108" text-anchor="middle" font-size="11" font-family="var(--font-mono)" fill="var(--text-primary)">第 3 堆　5 = 1 0 1</text>
    <line x1="42" y1="120" x2="190" y2="120" stroke="var(--border-subtle)"/>
    <text x="116" y="140" text-anchor="middle" font-size="11" font-family="var(--font-mono)" font-weight="700" fill="var(--win)">各列之和　3 0 3</text>
    <text x="116" y="162" text-anchor="middle" font-size="10.5" fill="var(--win)">各列都是 3 的倍数</text>
    <text x="116" y="178" text-anchor="middle" font-size="10" fill="var(--text-secondary)">动 1 或 2 堆必破坏平衡</text>
    <text x="115" y="212" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">看变化的最高位即可</text>

    <!-- 分栏 -->

    <!-- 银元游戏与威尔特游戏 -->
    <text x="340" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">② 能否越过别的棋子</text>
    <g transform="translate(245, 52)">
      <rect x="0" y="0" width="38" height="34" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
      <rect x="38" y="0" width="38" height="34" fill="var(--accent-soft)" stroke="var(--accent)"/>
      <rect x="76" y="0" width="38" height="34" fill="var(--win-bg)" stroke="var(--win)"/>
      <rect x="114" y="0" width="38" height="34" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
      <rect x="152" y="0" width="38" height="34" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
      <text x="19" y="22" text-anchor="middle" font-size="10" fill="var(--text-secondary)">0</text>
      <circle cx="57" cy="17" r="10" fill="var(--accent)"/>
      <text x="57" y="21" text-anchor="middle" font-size="10" font-weight="700" fill="#fff">1</text>
      <circle cx="95" cy="17" r="10" fill="var(--win)"/>
      <text x="95" y="21" text-anchor="middle" font-size="10" font-weight="700" fill="#fff">2</text>
      <text x="133" y="22" text-anchor="middle" font-size="10" fill="var(--text-secondary)">3</text>
      <text x="171" y="22" text-anchor="middle" font-size="10" fill="var(--text-secondary)">4</text>
    </g>
    <text x="340" y="114" text-anchor="middle" font-size="10.2" fill="var(--accent)">不能越过，两个棋子间没有空格，值为 0</text>
    <text x="340" y="132" text-anchor="middle" font-size="10.2" fill="var(--win)">能越过，值为 (1⊕2) − 1 = 2</text>
    <rect x="242" y="150" width="196" height="58" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="340" y="170" text-anchor="middle" font-size="10" font-weight="700" fill="var(--text-primary)">Welter 的配对次序</text>
    <text x="340" y="187" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">每次选末尾相同位数最多的一对，</text>
    <text x="340" y="201" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">落单的一枚直接用坐标。</text>

    <!-- 分栏 -->

    <!-- 连点成框的让格策略 -->
    <text x="568" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">③ 点格棋让出最后两格</text>
    <g transform="translate(476, 52)">
      <!-- 相连的三个方格 -->
      <rect x="0" y="0" width="180" height="54" fill="var(--bg-elevated)" stroke="var(--text-secondary)" stroke-width="2"/>
      <line x1="60" y1="0" x2="60" y2="54" stroke="var(--text-secondary)" stroke-width="2"/>
      <line x1="120" y1="0" x2="120" y2="54" stroke="var(--border-subtle)" stroke-dasharray="4 3" stroke-width="2"/>
      <line x1="180" y1="0" x2="180" y2="54" stroke="var(--lose)" stroke-width="4"/>
      <text x="30" y="32" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">已拿到</text>
      <text x="90" y="32" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">留给对方</text>
      <text x="150" y="32" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">留给对方</text>
    </g>
    <text x="568" y="135" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--lose)">画右侧红边，留下中间的虚线</text>
    <text x="568" y="158" text-anchor="middle" font-size="10" fill="var(--text-secondary)">对方若补虚线就会同时拿两格，</text>
    <text x="568" y="175" text-anchor="middle" font-size="10" fill="var(--text-secondary)">还得先打开下一条链。</text>
  `, "图 9.1　限制动几堆、允许越子、得分后连走，三种规则需要分别判断。", "Moore Nim_k、Welter 与点格棋图解"),

  // 对比尼姆数运算和独立游戏的异或计数。
  nimberLogAndFwt: () => wrapFigure(`
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">𝔽₂₆₄× 乘法群 Pohlig–Hellman + CRT</text>
    <rect x="42" y="42" width="246" height="32" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="165" y="63" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">群阶 2⁶⁴ - 1 = (2³² - 1) × (2³² + 1)</text>

    <line x1="115" y1="74" x2="88" y2="106" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="215" y1="74" x2="242" y2="106" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>

    <rect x="20" y="110" width="136" height="44" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="88" y="129" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--text-primary)">2³²-1 = 65535×65537</text>
    <text x="88" y="145" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">递归 log16 + BSGS(200)</text>

    <rect x="172" y="110" width="144" height="44" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="244" y="129" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--text-primary)">2³²+1 = 641×6700417</text>
    <text x="244" y="145" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">查表(641) + BSGS(2000)</text>

    <line x1="88" y1="154" x2="142" y2="182" stroke="var(--win)" stroke-width="1.6" marker-end="url(#arrow-win)"/>
    <line x1="244" y1="154" x2="188" y2="182" stroke="var(--win)" stroke-width="1.6" marker-end="url(#arrow-win)"/>

    <rect x="42" y="185" width="246" height="36" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="165" y="207" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">CRT 合并 ⇒ 解 xⁿ = y mod (2⁶⁴-1)</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- 用异或卷积统计组合游戏 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">FWT 异或卷积统计 SG=0 / SG&gt;0 方案</text>
    <rect x="362" y="46" width="136" height="44" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="430" y="65" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--text-primary)">子游戏 G₁ SG 分布</text>
    <text x="430" y="81" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">FWT(A) 转点值</text>

    <rect x="522" y="46" width="136" height="44" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="590" y="65" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--text-primary)">子游戏 G₂ SG 分布</text>
    <text x="590" y="81" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">FWT(B) 转点值</text>

    <line x1="430" y1="90" x2="495" y2="122" stroke="var(--accent)" stroke-width="1.8" marker-end="url(#arrow-accent)"/>
    <line x1="590" y1="90" x2="525" y2="122" stroke="var(--accent)" stroke-width="1.8" marker-end="url(#arrow-accent)"/>

    <rect x="385" y="126" width="250" height="36" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="148" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">点乘后 IFWT ⇒ 复合分布 C[sg]</text>

    <rect x="365" y="180" width="138" height="40" rx="6" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="434" y="204" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--lose)">后手胜方案 = C[0]</text>
    <rect x="516" y="180" width="142" height="40" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="587" y="204" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">先手胜 = ∑_{x&gt;0} C[x]</text>
  `, "图 10.1：左为 64-bit Nimber 乘法群的 Pohlig–Hellman 离散对数分解；右为 FWT 异或卷积博弈方案计数", "Nimber 离散对数与 FWT 计数图解"),

  // 展示随机转移的方程与非零和博弈的逆向归纳。
  stochasticKuhn: () => wrapFigure(`
    <!-- 有环随机游戏的状态方程 -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">把循环转移写成胜率方程</text>
    <circle cx="90" cy="118" r="22" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="90" y="122" text-anchor="middle" font-size="12" font-weight="700" fill="var(--accent)">p₀</text>
    <circle cx="220" cy="118" r="22" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="220" y="122" text-anchor="middle" font-size="12" font-weight="700" fill="var(--draw)">p₁</text>

    <path d="M 110 104 Q 155 78 198 104" fill="none" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <text x="155" y="84" text-anchor="middle" font-size="10" fill="var(--text-secondary)">0.5</text>
    <path d="M 198 132 Q 155 158 110 132" fill="none" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <text x="155" y="156" text-anchor="middle" font-size="10" fill="var(--text-secondary)">0.5</text>

    <line x1="90" y1="96" x2="90" y2="62" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <text x="90" y="54" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">0.5 → WIN(1)</text>
    <line x1="220" y1="140" x2="220" y2="174" stroke="var(--lose)" stroke-width="2" marker-end="url(#arrow-lose)"/>
    <text x="220" y="188" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">0.5 → LOSE(0)</text>

    <text x="165" y="220" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">p₀ = 0.5 + 0.5p₁，p₁ = 0.5p₀，解得 p₀ = ⅔</text>

    <!-- 分栏 -->

    <!-- 非零和游戏的逆向归纳 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">非零和博弈树从叶子向上选</text>
    <circle cx="510" cy="54" r="16" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="510" y="58" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">A选</text>

    <line x1="497" y1="67" x2="430" y2="112" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <line x1="523" y1="67" x2="590" y2="112" stroke="var(--win)" stroke-width="2.4"/>

    <circle cx="430" cy="122" r="15" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
    <text x="430" y="126" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">B选</text>
    <circle cx="590" cy="122" r="15" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
    <text x="590" y="126" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">B选</text>

    <line x1="420" y1="136" x2="385" y2="182" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="440" y1="136" x2="475" y2="182" stroke="var(--draw)" stroke-width="2.2"/>
    <line x1="580" y1="136" x2="545" y2="182" stroke="var(--draw)" stroke-width="2.2"/>
    <line x1="600" y1="136" x2="635" y2="182" stroke="var(--text-secondary)" stroke-width="1.5"/>

    <text x="385" y="198" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">(9, 1)</text>
    <text x="475" y="198" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">(1, 5)</text>
    <text x="545" y="198" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">(4, 3)</text>
    <text x="635" y="198" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">(2, 0)</text>

    <text x="510" y="226" text-anchor="middle" font-size="10.2" fill="var(--text-secondary)">B 看第二项，留下 (1,5) 和 (4,3)。A 看第一项，选后者。</text>
  `, "图 11.1　随机转移要按概率加权，轮流决策要看行动者自己的收益。", "随机博弈与非零和博弈树图解"),

  // 展示对称应对与自适应对手如何影响可行集合。
  mirrorAndAdversary: () => wrapFigure(`
    <!-- 对称模仿 -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">先占中心，再按中心对称回应</text>
    <rect x="75" y="48" width="180" height="140" rx="10" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.6"/>
    <line x1="120" y1="88" x2="210" y2="148" stroke="var(--accent)" stroke-width="1.6" stroke-dasharray="4 3"/>
    <circle cx="165" cy="118" r="18" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2.2"/>
    <text x="165" y="122" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">先手</text>
    <circle cx="110" cy="82" r="13" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="1.8"/>
    <text x="110" y="86" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">B</text>
    <circle cx="220" cy="154" r="13" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="220" y="158" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">A</text>
    <text x="165" y="212" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">先取唯一的不动点。对方取 B 时，回应 A。</text>
    <text x="165" y="229" text-anchor="middle" font-size="10" fill="var(--win)">要证明对称点仍空着，且回应始终合法。</text>

    <!-- 分栏 -->

    <!-- 自适应对手的分支选择 -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">选择问题时看最大的剩余分支</text>
    <rect x="368" y="48" width="284" height="36" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="510" y="70" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">当前候选数 |S|</text>

    <line x1="465" y1="84" x2="430" y2="118" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <line x1="555" y1="84" x2="590" y2="118" stroke="var(--lose)" stroke-width="2" marker-end="url(#arrow-lose)"/>

    <rect x="362" y="122" width="136" height="44" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="430" y="141" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">答是，剩 |S₁| 个</text>
    <text x="430" y="157" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">较小分支</text>

    <rect x="522" y="122" width="136" height="44" rx="6" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="590" y="141" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--lose)">答否，剩 |S₂| 个</text>
    <text x="590" y="157" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">较大分支</text>

    <rect x="368" y="182" width="284" height="42" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="200" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">在可问的问题中，最小化 max(|S₁|, |S₂|)</text>
    <text x="510" y="216" text-anchor="middle" font-size="10" fill="var(--text-secondary)">若每步都能平分，候选数就能逐步减半。</text>
  `, "图 12.1　对称回应要检查合法性，交互询问要看最坏的回答。", "对称模仿与自适应交互对抗图解"),

  // 从多分量温度图选择着法，区分温度和原子权重。
  coolingAndAtomic: () => wrapFigure(`
    <!-- 多分量的温度图 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">从温度图读出两个分量还在争什么</text>
    <line x1="40" y1="192" x2="305" y2="192" stroke="var(--text-secondary)" stroke-width="1.4"/>
    <line x1="170" y1="45" x2="170" y2="198" stroke="var(--border-subtle)" stroke-width="1.2" stroke-dasharray="3 3"/>
    <!-- 热博弈的三角形区域 -->
    <polygon points="88,192 252,192 170,74" fill="var(--accent-soft)" fill-opacity="0.55" stroke="var(--accent)" stroke-width="2"/>
    <line x1="170" y1="74" x2="170" y2="46" stroke="var(--accent)" stroke-width="2.4"/>
    <!-- 较陡的内侧边界 -->
    <path d="M 118 192 L 155 128 L 155 46" fill="none" stroke="var(--win)" stroke-width="2"/>
    <!-- 环境温度所在的水平线 -->
    <line x1="56" y1="128" x2="288" y2="128" stroke="var(--lose)" stroke-width="1.8" stroke-dasharray="5 3"/>
    <text x="285" y="122" text-anchor="end" font-size="10" font-weight="700" fill="var(--lose)">温度 T</text>
    <text x="170" y="210" text-anchor="middle" font-size="10" fill="var(--text-secondary)">在同一高度观察每对左右墙的间距。</text>
    <text x="170" y="228" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">先考虑间距较大的分量，仍要验证走法。</text>

    <!-- 分栏 -->

    <!-- 原子权重 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">全小博弈的原子权</text>
    <rect x="366" y="46" width="288" height="44" rx="7" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.5"/>
    <text x="510" y="65" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">aw(↑) = 1，aw(*) = 0，aw(↓) = −1</text>
    <text x="510" y="81" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">先把左选项的权减 2，右选项的权加 2。</text>

    <line x1="510" y1="90" x2="510" y2="120" stroke="var(--text-secondary)" stroke-width="1.6" marker-end="url(#arrow-muted)"/>

    <rect x="366" y="122" width="288" height="46" rx="7" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.5"/>
    <text x="510" y="142" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">遇到整数时还要与远程星比较</text>
    <text x="510" y="158" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">远程星取足够大的单堆 Nim。</text>

    <rect x="366" y="182" width="288" height="42" rx="7" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="200" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">均值同为 0，胜负仍有区别</text>
    <text x="510" y="216" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">星号 * 是先手胜，↑ 是左方胜。</text>
  `, "图 13.1　温度图比较先走的价值，原子权帮助区分均值相同的全小博弈。", "Thermostrat 与原子权图解"),

  // 展示有环局面的广义 SG 值与反常商的构造。
  smithLoopyAndQuotient: () => wrapFigure(`
    <!-- 有环游戏的广义 SG 值 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Smith 广义 SG 中的无限值</text>
    <circle cx="95" cy="95" r="20" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="95" y="99" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">∞({0})</text>
    <circle cx="220" cy="95" r="20" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="220" y="99" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">∞({0})</text>
    <path d="M 113 82 Q 158 58 202 82" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-draw)"/>
    <path d="M 202 108 Q 158 132 113 108" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-draw)"/>

    <circle cx="158" cy="175" r="18" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="158" y="179" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">g=0</text>
    <line x1="108" y1="112" x2="146" y2="160" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <line x1="208" y1="112" x2="170" y2="160" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>

    <text x="165" y="213" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">∞(S) 与 *k 求和，k ∈ S 时先手胜，否则平局</text>
    <text x="165" y="230" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">两个无限值相加是平局，双方都能避免失败。</text>

    <!-- 分栏 -->

    <!-- 八进制规则与反常商 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">从八进制规则到反常商</text>
    <rect x="366" y="46" width="288" height="58" rx="7" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="510" y="65" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">规则 d₀ . d₁ d₂ d₃ …</text>
    <text x="510" y="83" text-anchor="middle" font-size="10" fill="var(--text-secondary)">dₖ 的第 j 位表示取 k 颗后可留下 j 个非空堆。</text>
    <text x="510" y="97" text-anchor="middle" font-size="9.5" fill="var(--win)">例　0.77 表示 Kayles，允许取 1 或 2 颗。</text>

    <rect x="366" y="120" width="288" height="104" rx="7" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.4"/>
    <text x="510" y="140" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">在同一类游戏中定义等价关系</text>
    <text x="510" y="160" text-anchor="middle" font-size="10" fill="var(--text-primary)">X ≡ Y  ⟺  ∀ 上下文 Z，o⁻(X + Z) = o⁻(Y + Z)</text>
    <text x="510" y="180" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">把等价的局面归为一类，记录哪些类必败。</text>
    <text x="510" y="200" text-anchor="middle" font-size="9.8" fill="var(--lose)">只有类数有限时，才能用有限表表示整个商。</text>
  `, "图 14.1　无限对局和反常终局是两种规则，局面求和的方法也不同。", "Smith 广义 SG 与 Misere 商图解"),

  // 对比随机零和博弈的价值迭代和扑克的信息集。
  fergusonShapleyBehavioral: () => wrapFigure(`
    <!-- 随机博弈的压缩映射 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">逐状态求解零和矩阵博弈</text>
    <rect x="42" y="48" width="246" height="44" rx="7" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.5"/>
    <text x="165" y="67" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">状态 k 的收益矩阵 Mₖ(v)</text>
    <text x="165" y="83" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">m_ij = r_ij^(k) + ∑ P_ij^(k)(ℓ) · v_ℓ</text>

    <line x1="165" y1="92" x2="165" y2="120" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>

    <rect x="42" y="122" width="246" height="44" rx="7" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.5"/>
    <text x="165" y="141" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">用各矩阵的博弈值更新每个状态的值</text>
    <text x="165" y="157" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">若停机概率至少为 s &gt; 0，压缩系数至多为 1 − s。</text>

    <text x="165" y="192" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">迭代收敛到唯一的价值向量。</text>
    <text x="165" y="212" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">达到该价值的策略可能有多组。</text>

    <!-- 分栏 -->

    <!-- 扑克中的信息集 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">同一个信息集只能用一份行为策略</text>
    <circle cx="510" cy="48" r="14" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
    <text x="510" y="52" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">自然</text>
    <line x1="498" y1="59" x2="430" y2="96" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <text x="425" y="67" font-size="9.5" fill="var(--win)">1/4 好牌</text>
    <line x1="522" y1="59" x2="590" y2="96" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <text x="558" y="67" font-size="9.5" fill="var(--lose)">3/4 差牌</text>

    <circle cx="430" cy="108" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="430" y="112" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">P1</text>
    <circle cx="590" cy="108" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="590" y="112" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">P1</text>

    <line x1="430" y1="122" x2="430" y2="152" stroke="var(--accent)" stroke-width="1.8"/>
    <line x1="590" y1="122" x2="590" y2="152" stroke="var(--accent)" stroke-width="1.8"/>

    <!-- 虚线框中的节点属于同一信息集 -->
    <rect x="394" y="146" width="232" height="36" rx="18" fill="var(--bg-elevated)" stroke="var(--lose)" stroke-width="1.8" stroke-dasharray="5 3"/>
    <circle cx="430" cy="164" r="12" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="430" y="168" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">P2</text>
    <circle cx="590" cy="164" r="12" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="590" y="168" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">P2</text>
    <text x="510" y="168" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">P2 看不到 P1 的牌</text>

    <text x="510" y="206" text-anchor="middle" font-size="10" fill="var(--text-secondary)">P2 必须在两个节点按相同概率跟注。</text>
    <text x="510" y="224" text-anchor="middle" font-size="9.8" fill="var(--accent)">完美记忆下，行为策略与混合策略可实现相同结果分布。</text>
  `, "图 15.1　正的停机概率下界保证价值收敛，信息集限制玩家能依据什么行动。", "随机博弈与信息集行为策略图解"),

  // 用收益三角形说明联盟核心，并展示两棵边不交生成树。
  nashCoalitionShapley: () => wrapFigure(`
    <!-- 联盟核心与核仁 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">三人分配中，哪些方案属于核心</text>
    <polygon points="165,48 68,188 262,188" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.8"/>
    <!-- 分配单纯形内的核心 -->
    <polygon points="165,92 118,162 212,162" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <circle cx="165" cy="138" r="5.5" fill="var(--accent)"/>
    <text x="165" y="127" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">核仁</text>
    <text x="165" y="156" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--win)">核心</text>
    <text x="165" y="42" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">v({1})</text>
    <text x="64" y="202" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">v({2})</text>
    <text x="266" y="202" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">v({3})</text>
    <text x="165" y="224" text-anchor="middle" font-size="10" fill="var(--text-primary)">核心中的分配对每个联盟 S 都满足 x(S) ≥ v(S)。</text>

    <!-- 分栏 -->

    <!-- 香农开关游戏 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">K₄ 上的两棵边不相交的生成树</text>
    <!-- 完全图中的两棵生成树 -->
    <circle cx="430" cy="76" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="430" y="80" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">s</text>
    <circle cx="590" cy="76" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="590" y="80" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">t</text>
    <circle cx="430" cy="166" r="13" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.8"/>
    <text x="430" y="170" text-anchor="middle" font-size="10.5" fill="var(--text-primary)">u</text>
    <circle cx="590" cy="166" r="13" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.8"/>
    <text x="590" y="170" text-anchor="middle" font-size="10.5" fill="var(--text-primary)">v</text>

    <!-- 第一棵树用实线连接 -->
    <line x1="430" y1="90" x2="430" y2="153" stroke="var(--accent)" stroke-width="2.5"/>
    <line x1="443" y1="166" x2="577" y2="166" stroke="var(--accent)" stroke-width="2.5"/>
    <line x1="590" y1="153" x2="590" y2="90" stroke="var(--accent)" stroke-width="2.5"/>
    <!-- 第二棵树用虚线连接 -->
    <line x1="444" y1="76" x2="576" y2="76" stroke="var(--win)" stroke-width="2.2" stroke-dasharray="5 3"/>
    <line x1="441" y1="86" x2="579" y2="158" stroke="var(--win)" stroke-width="2.2" stroke-dasharray="5 3"/>
    <line x1="441" y1="158" x2="579" y2="86" stroke="var(--win)" stroke-width="2.2" stroke-dasharray="5 3"/>

    <text x="510" y="204" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">两棵树不共用边，有利于后走的接通方。</text>
    <text x="510" y="224" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">删去一条边，总有一棵树保持连通。</text>
  `, "图 16.1　核心要求没有联盟愿意单独离开。开关博弈可以用两棵树保障连通。", "核心核仁与 Shannon 开关图解"),

  // 展示字典树的异或标记和轮廓线动态规划。
  cpAdvancedVisuals: () => wrapFigure(`
    <!-- 二进制字典树的异或标记 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">用二进制字典树找 mex</text>
    <circle cx="165" cy="52" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="165" y="56" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">根</text>
    <text x="195" y="56" font-size="9.5" font-weight="700" fill="var(--lose)">异或这一位为 1，就换左右子树</text>

    <line x1="154" y1="62" x2="105" y2="104" stroke="var(--win)" stroke-width="2"/>
    <line x1="176" y1="62" x2="225" y2="104" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <rect x="65" y="104" width="80" height="34" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="105" y="125" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">左满 2ᵇ</text>
    <rect x="185" y="104" width="80" height="34" rx="6" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="225" y="125" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">右侧找 mex</text>

    <text x="165" y="166" text-anchor="middle" font-size="10" fill="var(--text-primary)">合并前，给整棵子树打上异或标记。</text>
    <text x="165" y="185" text-anchor="middle" font-size="9.8" fill="var(--accent)">若左边已满就走右边，否则走左边。</text>
    <text x="165" y="216" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">沿一条根到叶的路径即可找出缺失值。</text>

    <!-- 分栏 -->

    <!-- 用轮廓线位掩码表示棋局 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">轮廓线 DP 用相邻两位表示一步</text>
    <!-- 矩形网格 -->
    <rect x="420" y="50" width="44" height="34" fill="var(--win-bg)" stroke="var(--border-subtle)"/>
    <rect x="464" y="50" width="44" height="34" fill="var(--win-bg)" stroke="var(--border-subtle)"/>
    <rect x="508" y="50" width="44" height="34" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <rect x="420" y="84" width="44" height="34" fill="var(--win-bg)" stroke="var(--border-subtle)"/>
    <rect x="464" y="84" width="44" height="34" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2" stroke-dasharray="4 2"/>
    <text x="486" y="105" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">可落子!</text>
    <rect x="508" y="84" width="44" height="34" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <rect x="420" y="118" width="44" height="34" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <rect x="464" y="118" width="44" height="34" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <rect x="508" y="118" width="44" height="34" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>

    <!-- 自左下角到右上角描出轮廓边界 -->
    <polyline points="420,152 420,118 464,118 464,84 508,84 508,50 552,50"
              fill="none" stroke="var(--lose)" stroke-width="3"/>
    <text x="510" y="176" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--lose)">轮廓从 010101 开始，0 向上，1 向右。</text>
    <text x="510" y="196" text-anchor="middle" font-size="9.8" fill="var(--text-primary)">填一个凹角，就把相邻的 01 换成 10。</text>
    <text x="510" y="216" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">路径总数为 C(n+m,n)，要先估算状态数。</text>
  `, "图 17.1　找 mex 只沿一条路径下降，轮廓线转移只交换相邻两位。", "竞赛高阶 01-Trie 与轮廓线 DP 图解"),

  // 对比序列式线性规划与含环非公平游戏的状态转移。
  sequenceAndLoopyPartizan: () => wrapFigure(`
    <!-- 序列形式的线性规划变量 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">序列式用行动序列表示策略</text>
    <rect x="34" y="46" width="262" height="44" rx="7" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.5"/>
    <text x="165" y="65" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--accent)">用 x(σ) 表示本方行动序列的实现权重</text>
    <text x="165" y="81" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">同一信息集各选项的权重和等于前缀权重。</text>

    <line x1="165" y1="90" x2="165" y2="116" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>

    <rect x="34" y="118" width="262" height="46" rx="7" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.5"/>
    <text x="165" y="137" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--win)">若 x(σ) &gt; 0，则 β(I,a) = x(σa) / x(σ)</text>
    <text x="165" y="153" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">若前缀权重为 0，不可直接做除法。</text>

    <rect x="34" y="180" width="262" height="42" rx="7" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.3"/>
    <text x="165" y="198" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">Lemke–Howson 沿互补路径找一个均衡</text>
    <text x="165" y="214" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">检查枢轴是否成功，再验证双方的最佳回应。</text>

    <!-- 分栏 -->

    <!-- 有环非公平博弈的交替行动 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">有环不平等博弈要说明无限对局的规则</text>
    <circle cx="435" cy="108" r="24" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="435" y="112" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--accent)">a={1|b}</text>
    <circle cx="585" cy="108" r="24" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="585" y="112" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--lose)">b={a|0}</text>

    <path d="M 458 95 Q 510 70 562 95" fill="none" stroke="var(--lose)" stroke-width="2" marker-end="url(#arrow-lose)"/>
    <text x="510" y="76" text-anchor="middle" font-size="9.5" fill="var(--lose)">右方走 a → b</text>
    <path d="M 562 121 Q 510 146 458 121" fill="none" stroke="var(--accent)" stroke-width="2" marker-end="url(#arrow-accent)"/>
    <text x="510" y="150" text-anchor="middle" font-size="9.5" fill="var(--accent)">左方走 b → a</text>

    <text x="510" y="182" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--text-primary)">右方在 a、左方在 b 都能保留循环。</text>
    <text x="510" y="202" text-anchor="middle" font-size="9.8" fill="var(--win)">若循环算平局，两人都可选择不退出。</text>
    <text x="510" y="220" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">改变无限对局的判定，结果也会改变。</text>
  `, "图 18.1　序列式按行动前缀分配权重。有环对局要先约定一直走下去的结果。", "Sequence Form 与有环不平等博弈图解"),

  // 说明混色砍枝和乘积游戏的反向构造。
  mixedHackenbushAndTartan: () => wrapFigure(`
    <!-- 三色混合砍枝 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">混色砍边先区分谁能动哪条边</text>
    <line x1="65" y1="186" x2="265" y2="186" stroke="var(--text-secondary)" stroke-width="3"/>
    <!-- 左侧的红蓝链 -->
    <line x1="115" y1="186" x2="115" y2="136" stroke="var(--accent)" stroke-width="3"/>
    <line x1="115" y1="136" x2="115" y2="86" stroke="var(--lose)" stroke-width="3"/>
    <circle cx="115" cy="136" r="5" fill="var(--text-primary)"/>
    <circle cx="115" cy="86" r="5" fill="var(--text-primary)"/>
    <text x="86" y="162" font-size="10" font-weight="700" fill="var(--accent)">蓝(L)</text>
    <text x="86" y="112" font-size="10" font-weight="700" fill="var(--lose)">红(R)</text>
    <text x="115" y="70" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">LR = +1/2</text>

    <!-- 右侧的混色分支 -->
    <line x1="215" y1="186" x2="215" y2="136" stroke="var(--win)" stroke-width="3"/>
    <line x1="215" y1="136" x2="190" y2="90" stroke="var(--accent)" stroke-width="2.5"/>
    <line x1="215" y1="136" x2="240" y2="90" stroke="var(--lose)" stroke-width="2.5"/>
    <circle cx="215" cy="136" r="5" fill="var(--text-primary)"/>
    <text x="215" y="70" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--win)">绿色底边双方可砍</text>
    <text x="165" y="218" text-anchor="middle" font-size="10" fill="var(--text-secondary)">每次砍边后都要删去与地面断开的部分。</text>

    <!-- 分栏 -->

    <!-- 乘积游戏的三步反推 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">矩形翻转怎样把总异或 X 变成 0</text>
    <rect x="372" y="48" width="276" height="38" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="71" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">1. 选择正面朝上的右下角 (x,y)。</text>
    <line x1="510" y1="86" x2="510" y2="108" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <rect x="372" y="110" width="276" height="38" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="133" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">2. 枚举左上角 (a,b)，要求 a&lt;x 且 b&lt;y。</text>
    <line x1="510" y1="148" x2="510" y2="170" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <rect x="372" y="172" width="276" height="44" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="191" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">3. 检查四角的尼姆积之异或是否等于 X。</text>
    <text x="510" y="207" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">相等时一次翻转就能让总异或归零。</text>
  `, "图 19.1　砍边看行动权限，矩形翻转看四个角的贡献。", "混合 Hackenbush 与 Tartan 逆构造图解"),

  // 比较局面计数、占位策略与剪枝搜索。
  dpOfGamesAndMakerBreaker: () => wrapFigure(`
    <!-- 按博弈值统计局面 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">边递推胜负，边统计字符串个数</text>
    <rect x="42" y="48" width="246" height="40" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="165" y="72" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">每次在前面加一个字符 A、B 或空格</text>

    <line x1="165" y1="88" x2="165" y2="112" stroke="var(--accent)" stroke-width="1.8" marker-end="url(#arrow-accent)"/>

    <rect x="42" y="114" width="246" height="48" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="165" y="134" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">记录之后两个位置的胜负和字符信息</text>
    <text x="165" y="151" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">相同状态的方案数相加</text>

    <rect x="42" y="178" width="246" height="42" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="165" y="196" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">加满 N 个字符后只计左方先走能赢的状态</text>
    <text x="165" y="212" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">N = 1 时，A 和空格都符合，共 2 种。</text>

    <!-- 分栏 -->

    <!-- 占位势能与搜索剪枝 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">占点游戏的防守与对抗搜索</text>
    <rect x="368" y="48" width="284" height="72" rx="7" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="68" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--draw)">未防住的集合还缺 r 点时，计入 2⁻ʳ</text>
    <text x="510" y="88" text-anchor="middle" font-size="9.8" fill="var(--text-primary)">若总和小于 1/2，后手一定能防住。</text>
    <text x="510" y="106" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">每步选能消去最多权重的空点。</text>

    <rect x="368" y="136" width="284" height="84" rx="7" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="156" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--win)">Alpha-Beta 搜索与置换表</text>
    <text x="510" y="176" text-anchor="middle" font-size="9.8" fill="var(--text-primary)">区分精确值、下界、上界，按窗口剪枝。</text>
    <text x="510" y="194" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">限时搜索保留上一次完整搜完的结果。</text>
  `, "图 20.1　计数时合并等价状态，防守时比较剩余权重，搜索时保留上下界。", "DP of Games 与势能 Alpha-Beta 图解"),

  // 展示稀疏红蓝树的求值和带括号字符串的序数结构。
  treeHackenbushAndOrdinal: () => wrapFigure(`
    <!-- 稀疏红蓝树上的合并 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">从叶子向地面合并蓝红树</text>
    <line x1="65" y1="212" x2="265" y2="212" stroke="var(--text-secondary)" stroke-width="3"/>
    <line x1="165" y1="212" x2="165" y2="160" stroke="var(--accent)" stroke-width="3.2"/>
    <line x1="165" y1="160" x2="110" y2="110" stroke="var(--lose)" stroke-width="3"/>
    <line x1="165" y1="160" x2="220" y2="110" stroke="var(--accent)" stroke-width="3"/>
    <line x1="110" y1="110" x2="110" y2="62" stroke="var(--accent)" stroke-width="2.6"/>
    <circle cx="165" cy="160" r="5" fill="var(--text-primary)"/>
    <circle cx="110" cy="110" r="5" fill="var(--text-primary)"/>
    <circle cx="220" cy="110" r="5" fill="var(--text-primary)"/>
    <circle cx="110" cy="62" r="5" fill="var(--text-primary)"/>
    <text x="110" y="48" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">+1</text>
    <text x="72" y="138" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">f_R(+1)=-1/2</text>
    <text x="230" y="138" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">+1</text>
    <rect x="34" y="166" width="114" height="36" rx="5" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="91" y="181" text-anchor="middle" font-size="9.2" font-weight="700" fill="var(--accent)">用偏移量整体移位</text>
    <text x="91" y="195" text-anchor="middle" font-size="8.8" fill="var(--text-secondary)">相加时处理进位</text>
    <text x="165" y="232" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">地面上的两支相加，−1/2 + 1 = 1/2</text>

    <!-- 分栏 -->

    <!-- 带括号串的序数比较 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">长链、切蛋糕与纸带游戏</text>
    <rect x="364" y="40" width="292" height="54" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="59" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--win)">无限重复串 u(v)w</text>
    <text x="510" y="79" text-anchor="middle" font-size="9.6" fill="var(--text-primary)">先比较 ω 的系数，再比较常数项与微小项。</text>

    <rect x="364" y="106" width="292" height="54" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="125" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--accent)">切蛋糕，令 s 为不超过短边的最大二次幂</text>
    <text x="510" y="145" text-anchor="middle" font-size="9.6" fill="var(--text-primary)">长边能放 k 段时，优势大小为 k − 1。</text>

    <rect x="364" y="172" width="292" height="56" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="191" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--draw)">纸带放置要保留两端颜色</text>
    <text x="510" y="211" text-anchor="middle" font-size="9.5" fill="var(--text-primary)">同样长的一段，边界不同，允许的走法可能不同。</text>
  `, "图 21.1　树枝的精确值、矩形的短边、纸带的边界，分别决定能否合并。", "树上超现实数与超限 Hackenbush 图解"),

  // 展示决斗时机、相关均衡、议价和硬币模式的非传递性。
  duelsCorrelatedVotingLayer: () => wrapFigure(`
    <!-- 决斗、相关均衡和议价 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">决斗的行动时机与相关均衡</text>
    <!-- 命中率曲线 -->
    <line x1="48" y1="126" x2="178" y2="126" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="48" y1="126" x2="48" y2="46" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <path d="M 48 126 Q 92 86 174 50" fill="none" stroke="var(--accent)" stroke-width="2.4"/>
    <path d="M 48 126 Q 118 118 174 50" fill="none" stroke="var(--lose)" stroke-width="2.4"/>
    <circle cx="122" cy="86" r="4" fill="var(--win)"/>
    <line x1="122" y1="86" x2="122" y2="126" stroke="var(--win)" stroke-dasharray="3,3" stroke-width="1.4"/>
    <text x="113" y="141" text-anchor="middle" font-size="9.2" font-weight="700" fill="var(--win)">p₁(t*)+p₂(t*)=1</text>
    <text x="113" y="42" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">有声决斗的临界点</text>

    <!-- 比较相关均衡与纳什均衡 -->
    <rect x="192" y="44" width="132" height="92" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="258" y="63" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--win)">相关均衡</text>
    <text x="258" y="82" text-anchor="middle" font-size="9.2" fill="var(--text-primary)">用联合分布发建议</text>
    <text x="258" y="99" text-anchor="middle" font-size="9.8" font-weight="700" fill="var(--win)">逐一验证偏离收益</text>
    <text x="258" y="118" text-anchor="middle" font-size="8.8" fill="var(--text-secondary)">双方都不愿改变动作</text>

    <!-- 议价与投票权力 -->
    <rect x="34" y="152" width="290" height="74" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="179" y="171" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">纳什议价先扣除谈崩时的保底收益</text>
    <text x="179" y="191" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">等权时最大化 (u₁−d₁)(u₂−d₂)</text>
    <text x="179" y="210" text-anchor="middle" font-size="9.4" fill="var(--text-secondary)">分 1，保底 0.8 和 0.01，得到 0.895 和 0.105。</text>

    <!-- 分栏 -->

    <!-- 硬币模式、竞价与士兵势能 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">抛硬币时，哪个模式先出现</text>
    <!-- 四个模式组成非传递环 -->
    <rect x="374" y="48" width="84" height="32" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="416" y="68" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">HHT (2/3)</text>
    <rect x="562" y="48" width="84" height="32" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="604" y="68" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">THH (3/4)</text>
    <rect x="562" y="108" width="84" height="32" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="604" y="128" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">TTH (2/3)</text>
    <rect x="374" y="108" width="84" height="32" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="416" y="128" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">HTT (3/4)</text>
    <line x1="560" y1="64" x2="462" y2="64" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <line x1="604" y1="106" x2="604" y2="84" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <line x1="460" y1="124" x2="558" y2="124" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <line x1="416" y1="82" x2="416" y2="104" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <text x="510" y="98" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--text-secondary)">沿箭头有优势</text>

    <rect x="364" y="156" width="292" height="70" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="175" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">对阵的胜率取决于前后缀重叠</text>
    <text x="510" y="194" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">括号内是该模式先于箭头终点出现的概率。</text>
    <text x="510" y="212" text-anchor="middle" font-size="9.2" fill="var(--text-secondary)">例如 THH 先于 HHT 出现的概率是 3/4。</text>
  `, "图 22.1　沿箭头的每组对局，箭尾模式先出现的概率都超过一半。", "Ferguson 博弈论与 Winning Ways 经典图解"),

  // 归纳补图博弈、说谎者问题和多警察追捕的关键状态。
  omnibusComplementUlamCops: () => wrapFigure(`
    <!-- 补图和分层异或 -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">按规则选择合适的异或模型</text>
    <rect x="32" y="40" width="276" height="54" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="170" y="59" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">补图有向无环图</text>
    <text x="170" y="79" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">只检查所有来源都被禁掉的值与全局 mex。</text>

    <rect x="32" y="106" width="276" height="54" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="170" y="125" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">CF 1149E 按 SG 值分层</text>
    <text x="170" y="145" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">先确定最高非零层，再逐层消去贡献。</text>

    <rect x="32" y="172" width="276" height="56" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="170" y="191" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">矩形、行列式与树上删边</text>
    <text x="170" y="211" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">分别用尼姆积、尼姆数消元和树形 SG。</text>

    <!-- 分栏 -->

    <!-- 自适应问答和多警察追捕 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">允许说谎的询问与多警察追逃</text>
    <rect x="364" y="42" width="292" height="78" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="61" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">剩余 q 问最多容纳 2^q 种回答串</text>
    <text x="510" y="81" text-anchor="middle" font-size="9.6" fill="var(--text-primary)">Φ(q) = ∑ c[b]·∑_{j≤b} C(q,j) ≤ 2^q</text>
    <text x="510" y="100" text-anchor="middle" font-size="9.4" fill="var(--text-secondary)">先看总权重，再分别检查两条分支的容量。</text>

    <rect x="364" y="134" width="292" height="94" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="153" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">追逃问题按警察行动次数计轮</text>
    <text x="510" y="173" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">把警察位置、逃犯位置和轮到谁合在一起。</text>
    <text x="510" y="192" text-anchor="middle" font-size="9.4" fill="var(--win)">警察行动多记一轮，逃犯行动不增加轮数。</text>
    <text x="510" y="212" text-anchor="middle" font-size="9.2" fill="var(--text-secondary)">无法保证抓到时，接口返回 −1。</text>
  `, "图 23.1　补图只维护被禁的后继。带谎言的搜索与追逃都要把剩余机会记清楚。", "竞赛代数、谎言搜索与图追逃综合图解"),

  // 对比复合博弈、棋盘翻转和多人合作的求解方式。
  epilogueCompoundAndBoards: () => wrapFigure(`
    <!-- 复合游戏与微小数 -->
    <text x="170" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">独立游戏也可以同时行动</text>
    <rect x="24" y="38" width="292" height="84" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="170" y="57" text-anchor="middle" font-size="10.4" font-weight="700" fill="var(--accent)">正常玩法下，先检查何时结束</text>
    <text x="170" y="76" text-anchor="middle" font-size="8.8" fill="var(--text-primary)">任一分量结束即停，取最小 Remoteness。</text>
    <text x="170" y="95" text-anchor="middle" font-size="9.0" fill="var(--text-primary)">所有分量都结束才停，取最大 Suspense。</text>
    <text x="170" y="113" text-anchor="middle" font-size="8.8" fill="var(--text-secondary)">任选非空子集行动时，有单局必胜即可。</text>

    <rect x="24" y="136" width="292" height="92" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="170" y="156" text-anchor="middle" font-size="10.4" font-weight="700" fill="var(--win)">Tiny 与 Miny 互为负局面</text>
    <text x="170" y="176" text-anchor="middle" font-size="9.1" fill="var(--text-primary)">同一参数下，正负系数相消。</text>
    <text x="170" y="195" text-anchor="middle" font-size="9.0" fill="var(--text-secondary)">按参数升序，找第一个不为零的净系数。</text>
    <text x="170" y="214" text-anchor="middle" font-size="8.8" fill="var(--win)">净系数为正则左方赢，为负则右方赢。</text>

    <!-- 分栏 -->

    <!-- 硬币棋盘与合作博弈 -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">棋盘贡献与合作分配</text>
    <rect x="364" y="38" width="292" height="84" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="57" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">同样在棋盘上翻转，单枚贡献不同</text>
    <text x="510" y="76" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">Acrostic Twins 用行号与列号的异或。</text>
    <text x="510" y="95" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">翻矩形的四个角时，用行列的尼姆积。</text>
    <text x="510" y="113" text-anchor="middle" font-size="9.0" fill="var(--text-secondary)">多枚正面的贡献再按位异或。</text>

    <rect x="364" y="136" width="292" height="92" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="156" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">可转移收益的两人分配</text>
    <text x="510" y="176" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">先求最大总收益 σ 和收益差的博弈值 δ。</text>
    <text x="510" y="195" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">双方分别分得 (σ + δ)/2 和 (σ − δ)/2。</text>
    <text x="510" y="214" text-anchor="middle" font-size="9.0" fill="var(--text-secondary)">无法转移收益时还要检查分配是否可行。</text>
  `, "图 24.1　先规定允许同时动几个分量，再选择判断胜负的量。", "原著补遗终章全景图解")
};
