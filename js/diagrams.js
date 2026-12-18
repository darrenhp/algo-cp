// Clean, theme-aware inline SVG diagrams for Chapters 00–08.
// Uses CSS custom properties so diagrams adapt cleanly to Light & Dark modes.

function wrapFigure(svgContent, caption, ariaLabel) {
  return `
    <figure class="diagram-figure">
      <div class="diagram-scroll">
        <svg class="diagram-svg" viewBox="0 0 680 250" role="img" aria-label="${ariaLabel}">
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
            <marker id="arrow-lose" viewBox="0 0 10 10" refX="8" refY="5" markerWidth="6" markerHeight="6" orient="auto-start-reverse">
              <path d="M 0 1 L 10 5 L 0 9 z" fill="var(--lose)" />
            </marker>
          </defs>
          ${svgContent}
        </svg>
      </div>
      <figcaption>${caption}</figcaption>
    </figure>
  `;
}

export const DIAGRAMS = {
  // 00: Taxonomy Flowchart
  overviewTaxonomy: () => wrapFigure(`
    <rect x="240" y="14" width="200" height="36" rx="8" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="340" y="37" text-anchor="middle" font-size="13" font-weight="700" fill="var(--accent)">双人完全信息 / 零和博弈</text>

    <line x1="340" y1="50" x2="155" y2="92" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="340" y1="50" x2="340" y2="92" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="340" y1="50" x2="525" y2="92" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>

    <rect x="45" y="95" width="220" height="40" rx="8" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.5"/>
    <text x="155" y="113" text-anchor="middle" font-size="12" font-weight="700" fill="var(--win)">1. 对称 + 无环 (ICG / DAG)</text>
    <text x="155" y="128" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">SG 定理 / Nim 积 / Hackenbush</text>

    <rect x="280" y="95" width="120" height="40" rx="8" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.5"/>
    <text x="340" y="113" text-anchor="middle" font-size="12" font-weight="700" fill="var(--draw)">2. 含环 / 追逐</text>
    <text x="340" y="128" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">Retrograde / Draw</text>

    <rect x="420" y="95" width="220" height="40" rx="8" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="1.5"/>
    <text x="530" y="113" text-anchor="middle" font-size="12" font-weight="700" fill="var(--lose)">3. 不平等 / 同时决策</text>
    <text x="530" y="128" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">Partizan 超现实数 / Minimax LP</text>

    <line x1="95" y1="135" x2="70" y2="175" stroke="var(--text-secondary)" stroke-width="1.3" marker-end="url(#arrow-muted)"/>
    <line x1="205" y1="135" x2="225" y2="175" stroke="var(--text-secondary)" stroke-width="1.3" marker-end="url(#arrow-muted)"/>
    <line x1="340" y1="135" x2="340" y2="175" stroke="var(--text-secondary)" stroke-width="1.3" marker-end="url(#arrow-muted)"/>
    <line x1="485" y1="135" x2="465" y2="175" stroke="var(--text-secondary)" stroke-width="1.3" marker-end="url(#arrow-muted)"/>
    <line x1="575" y1="135" x2="600" y2="175" stroke="var(--text-secondary)" stroke-width="1.3" marker-end="url(#arrow-muted)"/>

    <rect x="14" y="178" width="114" height="52" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="71" y="199" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">⊕ 异或和 / 缩环</text>
    <text x="71" y="216" text-anchor="middle" font-size="10" fill="var(--text-secondary)">01-SG · 05-Fusion</text>

    <rect x="142" y="178" width="132" height="52" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="208" y="199" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">⊗ 域 / 匹配必经点</text>
    <text x="208" y="216" text-anchor="middle" font-size="10" fill="var(--text-secondary)">04-Nimber · 03-MaxFlow</text>

    <rect x="288" y="178" width="112" height="52" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="344" y="199" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">三色逆推专题</text>
    <text x="344" y="216" text-anchor="middle" font-size="10" fill="var(--text-secondary)">07-Cat &amp; Mouse</text>

    <rect x="414" y="178" width="122" height="52" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="475" y="199" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">{L | R} · a+*b</text>
    <text x="475" y="216" text-anchor="middle" font-size="10" fill="var(--text-secondary)">06-超现实数 &amp; 温度</text>

    <rect x="548" y="178" width="118" height="52" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="607" y="199" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">混合纳什均衡</text>
    <text x="607" y="216" text-anchor="middle" font-size="10" fill="var(--text-secondary)">08-Simplex LP</text>
  `, "图 0.1：按状态结构与操作对称性快速定位算法竞赛博弈模型与对应章节", "博弈论模型分类决策树"),

  // 01: Staircase Nim Tree + Strategy Stealing Chomp
  staircaseAndChomp: () => wrapFigure(`
    <!-- Left panel: Tree Staircase Nim -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">树上阶梯 Nim：奇偶层配对抵消</text>
    <line x1="20" y1="62" x2="310" y2="62" stroke="var(--border-subtle)" stroke-dasharray="4 4"/>
    <line x1="20" y1="125" x2="310" y2="125" stroke="var(--border-subtle)" stroke-dasharray="4 4"/>
    <line x1="20" y1="190" x2="310" y2="190" stroke="var(--border-subtle)" stroke-dasharray="4 4"/>
    <text x="16" y="56" font-size="10" fill="var(--text-secondary)">d=0 根(弃置池)</text>
    <text x="16" y="119" font-size="10" font-weight="700" fill="var(--accent)">d=1 奇层(有效)</text>
    <text x="16" y="184" font-size="10" fill="var(--text-secondary)">d=2 偶层(缓冲)</text>

    <line x1="195" y1="62" x2="155" y2="125" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="195" y1="62" x2="255" y2="125" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="155" y1="125" x2="132" y2="190" stroke="var(--draw)" stroke-width="2" stroke-dasharray="4 2"/>
    <line x1="155" y1="125" x2="188" y2="190" stroke="var(--text-secondary)" stroke-width="2"/>
    <line x1="255" y1="125" x2="255" y2="190" stroke="var(--text-secondary)" stroke-width="2"/>

    <!-- Mirror arrows -->
    <path d="M 118 182 Q 108 152 136 131" fill="none" stroke="var(--draw)" stroke-width="2" marker-end="url(#arrow-lose)"/>
    <path d="M 160 112 Q 162 86 182 70" fill="none" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <text x="72" y="158" font-size="10" fill="var(--draw)" font-weight="700">对手移k</text>
    <text x="206" y="88" font-size="10" fill="var(--win)" font-weight="700">再移k抵消</text>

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

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right panel: Chomp Strategy Stealing -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Chomp! 策略窃取（反证法几何）</text>
    <g transform="translate(385, 45)">
      <!-- Grid 5x4 -->
      <rect x="0" y="0" width="240" height="144" rx="4" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.5"/>
      <!-- Poison cell (1,1) -->
      <rect x="0" y="0" width="48" height="36" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="1.5"/>
      <text x="24" y="22" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">☠(1,1)</text>
      <!-- Eaten region from (x0, y0) = (3, 2) -->
      <rect x="96" y="36" width="144" height="108" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8" opacity="0.85"/>
      <text x="168" y="88" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">直接窃取 (x₀,y₀)</text>
      <text x="168" y="105" text-anchor="middle" font-size="10" fill="var(--accent)">剩余区域完全相同！</text>
      <!-- Corner (n,m) -->
      <rect x="192" y="108" width="48" height="36" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
      <text x="216" y="130" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">(n,m)</text>
    </g>
    <text x="510" y="213" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">若先吃右下角 (n,m) 后对手有必胜招 (x₀,y₀)，</text>
    <text x="510" y="230" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">因 (x₀,y₀) 吃掉范围已包含 (n,m)，先手直接开局抢走即可！</text>
  `, "图 1.1：左为树上阶梯 Nim 的奇偶层抵消机制；右为 Chomp! 策略窃取（Strategy Stealing）反证示意图", "树上阶梯 Nim 与 Chomp 策略窃取图解"),

  // 02: Wythoff Beatty Rays & Fibonacci Zeckendorf
  wythoffAndFib: () => wrapFigure(`
    <!-- Left: Wythoff (a_k, b_k) plane -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Wythoff 平面 P-态与 Beatty 射线</text>
    <line x1="45" y1="205" x2="295" y2="205" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="45" y1="205" x2="45" y2="38" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <text x="300" y="209" font-size="11" fill="var(--text-secondary)">a</text>
    <text x="41" y="34" font-size="11" fill="var(--text-secondary)">b</text>

    <!-- Rays b = phi * a and b = a / phi -->
    <line x1="45" y1="205" x2="180" y2="42" stroke="var(--accent)" stroke-width="1.5" stroke-dasharray="5 3"/>
    <line x1="45" y1="205" x2="280" y2="115" stroke="var(--accent)" stroke-width="1.5" stroke-dasharray="5 3"/>
    <text x="172" y="56" font-size="10.5" fill="var(--accent)" font-weight="700">y = φ·x</text>
    <text x="242" y="112" font-size="10.5" fill="var(--accent)" font-weight="700">y = x/φ</text>

    <!-- P-positions: (0,0), (1,2), (3,5), (4,7) + symmetric -->
    <circle cx="45" cy="205" r="4.5" fill="var(--lose)"/>
    <circle cx="65" cy="165" r="4.5" fill="var(--lose)"/><text x="53" y="158" font-size="9.5" fill="var(--lose)">(1,2)</text>
    <circle cx="105" cy="105" r="4.5" fill="var(--lose)"/><text x="86" y="96" font-size="9.5" fill="var(--lose)">(3,5)</text>
    <circle cx="125" cy="65" r="4.5" fill="var(--lose)"/><text x="108" y="57" font-size="9.5" fill="var(--lose)">(4,7)</text>
    <circle cx="85" cy="185" r="4.5" fill="var(--lose)"/><text x="88" y="196" font-size="9.5" fill="var(--lose)">(2,1)</text>
    <circle cx="145" cy="145" r="4.5" fill="var(--lose)"/><text x="148" y="156" font-size="9.5" fill="var(--lose)">(5,3)</text>
    <circle cx="185" cy="125" r="4.5" fill="var(--lose)"/><text x="188" y="136" font-size="9.5" fill="var(--lose)">(7,4)</text>

    <!-- Winning move arrows from N-state (4,5) -->
    <circle cx="125" cy="105" r="5" fill="var(--win)"/>
    <text x="134" y="102" font-size="10" font-weight="700" fill="var(--win)">N=(4,5)</text>
    <line x1="125" y1="105" x2="108" y2="105" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Zeckendorf Fibonacci Nim -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Fibonacci Nim：Zeckendorf 隔离块</text>
    <text x="510" y="48" text-anchor="middle" font-size="11" fill="var(--text-secondary)">例：n = 12 = F₅(8) + F₃(3) + F₁(1)</text>

    <rect x="370" y="70" width="160" height="38" rx="6" fill="var(--bg-elevated)" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <text x="450" y="94" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">F₅ = 8 颗</text>

    <rect x="536" y="70" width="76" height="38" rx="6" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.5"/>
    <text x="574" y="94" text-anchor="middle" font-size="12" font-weight="700" fill="var(--accent)">F₃ = 3 颗</text>

    <rect x="618" y="70" width="42" height="38" rx="6" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="639" y="94" text-anchor="middle" font-size="12" font-weight="700" fill="var(--win)">1</text>

    <path d="M 639 114 L 639 144" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <text x="615" y="160" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">先手拿走最小块 F₁=1</text>

    <rect x="380" y="175" width="265" height="46" rx="8" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
    <text x="512" y="195" text-anchor="middle" font-size="11" fill="var(--text-primary)">由于下标不相邻：F₃ = 3 &gt; 2 × F₁</text>
    <text x="512" y="212" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">对手下一步最多取 2 颗，无法跨块清空 F₃！</text>
  `, "图 2.1：左为 Wythoff P-态沿 Beatty 互补射线的分布；右为 Fibonacci Nim 中 Zeckendorf 块隔离原理", "Wythoff 平面与 Fibonacci Zeckendorf 分解图解"),

  // 03: Bipartite Matching & GraphPathGame MaxFlow
  bipartiteMaxFlow: () => wrapFigure(`
    <!-- Left: Alternating path in classic bipartite matching -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">经典二分图博弈：最大匹配必经点</text>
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

    <!-- Matching edges (thick win/accent) & non-matching (dashed) -->
    <line x1="96" y1="75" x2="225" y2="75" stroke="var(--win)" stroke-width="3.2"/>
    <line x1="225" y1="84" x2="95" y2="138" stroke="var(--text-secondary)" stroke-width="1.6" stroke-dasharray="5 3"/>
    <line x1="95" y1="145" x2="225" y2="145" stroke="var(--win)" stroke-width="3.2"/>
    <line x1="95" y1="208" x2="225" y2="208" stroke="var(--win)" stroke-width="3.2"/>
    <line x1="225" y1="154" x2="95" y2="200" stroke="var(--text-secondary)" stroke-width="1.6" stroke-dasharray="5 3"/>

    <text x="160" y="66" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">先手走匹配边 M</text>
    <text x="165" y="238" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">实线=匹配边(先手必有)，虚线=非匹配边(后手)</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: GraphPathGame Residual Network -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">GraphPathGame：流网络与残余可达性</text>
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
    <text x="415" y="92" font-size="9.5" fill="var(--lose)">余量&gt;0</text>
    <line x1="400" y1="140" x2="460" y2="168" stroke="var(--win)" stroke-width="2.4" marker-end="url(#arrow-win)"/>
    <text x="413" y="172" font-size="9.5" fill="var(--win)">满流A[v]</text>

    <line x1="490" y1="82" x2="550" y2="82" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <line x1="490" y1="175" x2="550" y2="175" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <line x1="580" y1="88" x2="630" y2="120" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <line x1="580" y1="168" x2="630" y2="140" stroke="var(--text-secondary)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>

    <text x="515" y="218" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">残余网络中 S 可达的 L₁ 可被绕过（必败）；</text>
    <text x="515" y="234" text-anchor="middle" font-size="10.5" fill="var(--win)">不可达的 L₂ 在所有最大流中必饱和（先手必胜）</text>
  `, "图 3.1：左为经典二分图最大匹配交错路；右为多重容量 GraphPathGame 残余网络可达性判定", "二分图博弈与最大流残余网络图解"),

  // 04: Turning Corners & Nimber Fermat 2-power
  turningCorners: () => wrapFigure(`
    <!-- Left: Turning Corners 2D rectangle -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Turning Corners：矩形四角同时翻转</text>
    <g transform="translate(55, 42)">
      <!-- 5x4 grid -->
      <rect x="0" y="0" width="220" height="160" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
      <line x1="44" y1="0" x2="44" y2="160" stroke="var(--border-subtle)"/>
      <line x1="88" y1="0" x2="88" y2="160" stroke="var(--border-subtle)"/>
      <line x1="132" y1="0" x2="132" y2="160" stroke="var(--border-subtle)"/>
      <line x1="176" y1="0" x2="176" y2="160" stroke="var(--border-subtle)"/>
      <line x1="0" y1="40" x2="220" y2="40" stroke="var(--border-subtle)"/>
      <line x1="0" y1="80" x2="220" y2="80" stroke="var(--border-subtle)"/>
      <line x1="0" y1="120" x2="220" y2="120" stroke="var(--border-subtle)"/>

      <!-- Selected rectangle between (a,b)=(1,1) and (x,y)=(4,3) -->
      <rect x="66" y="60" width="132" height="80" fill="none" stroke="var(--accent)" stroke-width="2.5" stroke-dasharray="5 3"/>

      <!-- 4 corners -->
      <circle cx="66" cy="60" r="13" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
      <text x="66" y="64" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">(a,b)</text>
      <circle cx="198" cy="60" r="13" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
      <text x="198" y="64" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">(x,b)</text>
      <circle cx="66" cy="140" r="13" fill="var(--bg-surface)" stroke="var(--accent)" stroke-width="2"/>
      <text x="66" y="144" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">(a,y)</text>
      <circle cx="198" cy="140" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2.2"/>
      <text x="198" y="144" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">H(x,y)</text>
    </g>
    <text x="165" y="226" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">要求右下角 (x,y) 必须从 H → T，等价 g(x,y) = x ⊗ y</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: 64-bit byte split in hitonanode/nimber.hpp -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">hitonanode 64-bit 字节分块 O(1) 乘法</text>
    <rect x="355" y="48" width="312" height="32" rx="5" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="511" y="68" text-anchor="middle" font-size="9.8" font-family="var(--font-mono)" fill="var(--accent)">x = x₇|x₆|x₅|x₄|x₃|x₂|x₁|x₀ (8×8 bit)</text>

    <line x1="510" y1="80" x2="510" y2="112" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <text x="598" y="100" font-size="10" fill="var(--text-secondary)">分配律展开</text>

    <rect x="366" y="116" width="288" height="54" rx="8" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="510" y="138" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">x ⊗ y = ⨁_{d,e &lt; 8} precalc[d][e][ small[x_d][y_e] ]</text>
    <text x="510" y="157" text-anchor="middle" font-size="10" fill="var(--text-secondary)">small[256][256] 与 precalc[8][8][256] 均在编译/启动期算好</text>

    <rect x="385" y="185" width="250" height="40" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="203" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">费马 2-幂 Fₙ = 2^(2ⁿ) 降阶</text>
    <text x="510" y="218" text-anchor="middle" font-size="10" fill="var(--text-secondary)">x &lt; Fₙ ⇒ x⊗Fₙ = x·Fₙ ； Fₙ⊗Fₙ = 3/2 Fₙ</text>
  `, "图 4.1：Turning Corners 二维矩形翻转对应 Nim 积定义，及 64 位字节拆表加速结构", "Turning Corners 与 Nimber 乘法图解"),

  // 05: Green Hackenbush Colon & Fusion Principle
  hackenbushFusion: () => wrapFigure(`
    <!-- Step 1: Original rooted graph with odd & even cycles -->
    <text x="115" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">① 原图（含 3-环与 4-环）</text>
    <line x1="35" y1="205" x2="195" y2="205" stroke="var(--text-secondary)" stroke-width="3.5" stroke-dasharray="6 3"/>
    <text x="115" y="225" text-anchor="middle" font-size="10" fill="var(--text-secondary)">Ground (根)</text>
    <!-- 4-cycle (square) on ground -->
    <line x1="75" y1="205" x2="75" y2="145" stroke="var(--win)" stroke-width="3"/>
    <line x1="155" y1="205" x2="155" y2="145" stroke="var(--win)" stroke-width="3"/>
    <line x1="75" y1="145" x2="155" y2="145" stroke="var(--win)" stroke-width="3"/>
    <!-- 3-cycle roof on top -->
    <line x1="75" y1="145" x2="115" y2="85" stroke="var(--win)" stroke-width="3"/>
    <line x1="155" y1="145" x2="115" y2="85" stroke="var(--win)" stroke-width="3"/>
    <line x1="115" y1="85" x2="115" y2="48" stroke="var(--win)" stroke-width="3"/>
    <!-- nodes -->
    <circle cx="75" cy="205" r="5" fill="var(--text-primary)"/>
    <circle cx="155" cy="205" r="5" fill="var(--text-primary)"/>
    <circle cx="75" cy="145" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <circle cx="155" cy="145" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <circle cx="115" cy="85" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <circle cx="115" cy="48" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>

    <!-- Arrow 1 -> 2 -->
    <line x1="208" y1="130" x2="244" y2="130" stroke="var(--accent)" stroke-width="2" marker-end="url(#arrow-accent)"/>
    <text x="226" y="118" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">Fusion</text>

    <!-- Step 2: 2-ECC Fused into self-loops -->
    <text x="345" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">② Tarjan 边双缩点变自环</text>
    <line x1="265" y1="205" x2="425" y2="205" stroke="var(--text-secondary)" stroke-width="3.5" stroke-dasharray="6 3"/>
    <circle cx="345" cy="205" r="8" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="345" y="225" text-anchor="middle" font-size="10" fill="var(--accent)">5条内部边(奇)</text>
    <!-- Self loop representing 5 internal edges -> parity 1 -->
    <path d="M 339 199 C 288 155 342 150 344 197" fill="none" stroke="var(--win)" stroke-width="2.5"/>
    <line x1="345" y1="197" x2="345" y2="120" stroke="var(--win)" stroke-width="3"/>
    <circle cx="345" cy="120" r="5" fill="var(--bg-surface)" stroke="var(--text-primary)" stroke-width="2"/>
    <text x="394" y="168" font-size="10" fill="var(--win)" font-weight="700">奇数边=1叶</text>

    <!-- Arrow 2 -> 3 -->
    <line x1="440" y1="130" x2="476" y2="130" stroke="var(--accent)" stroke-width="2" marker-end="url(#arrow-accent)"/>
    <text x="458" y="118" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">Colon</text>

    <!-- Step 3: Equivalent Nim piles -->
    <text x="575" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">③ 等价竹竿 XOR 求和</text>
    <line x1="495" y1="205" x2="655" y2="205" stroke="var(--text-secondary)" stroke-width="3.5" stroke-dasharray="6 3"/>
    <line x1="545" y1="205" x2="545" y2="155" stroke="var(--win)" stroke-width="3.5"/>
    <text x="545" y="142" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">1</text>
    <line x1="605" y1="205" x2="605" y2="155" stroke="var(--win)" stroke-width="3.5"/>
    <text x="605" y="142" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">1</text>
    <circle cx="545" cy="205" r="5" fill="var(--text-primary)"/>
    <circle cx="605" cy="205" r="5" fill="var(--text-primary)"/>
    <text x="575" y="225" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">SG = 1 ⊕ 1 = 0</text>
  `, "图 5.1：一般含环 Green Hackenbush 经 Fusion 边双缩环（内部边奇偶决定 1/0 自环）与 Colon 树形化简流程", "Green Hackenbush Fusion 缩环图解"),

  // 06: Surreal Number Tree & Switch Temperature
  surrealTree: () => wrapFigure(`
    <!-- Left: Conway Surreal Birthdays Tree -->
    <text x="175" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">超现实数生日树（Simplicity Rule 几何）</text>
    <!-- Edges -->
    <line x1="175" y1="52" x2="95" y2="105" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <line x1="175" y1="52" x2="255" y2="105" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <line x1="95" y1="105" x2="55" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="95" y1="105" x2="135" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="255" y1="105" x2="215" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="255" y1="105" x2="295" y2="160" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <!-- Day labels -->
    <text x="14" y="56" font-size="9.5" fill="var(--text-secondary)">Day 0</text>
    <text x="14" y="109" font-size="9.5" fill="var(--text-secondary)">Day 1</text>
    <text x="14" y="164" font-size="9.5" fill="var(--text-secondary)">Day 2</text>

    <!-- Nodes -->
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

    <text x="175" y="205" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">{L | R} 取严格落在 (L, R) 中层级最浅（生日最早）的节点</text>
    <text x="175" y="222" text-anchor="middle" font-size="10.5" fill="var(--accent)">例如 {0 | 1} = ½ ，{-1 | 1} = 0</text>

    <line x1="345" y1="15" x2="345" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Switch {x | y} and Temperature -->
    <text x="515" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">热博弈 Switch {x | y} (x ≥ y) 与温度</text>
    <!-- Number line -->
    <line x1="380" y1="130" x2="650" y2="130" stroke="var(--text-secondary)" stroke-width="2"/>
    <circle cx="435" cy="130" r="5" fill="var(--lose)"/>
    <text x="435" y="152" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">y (Right 走)</text>
    <circle cx="595" cy="130" r="5" fill="var(--win)"/>
    <text x="595" y="152" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">x (Left 走)</text>
    <circle cx="515" cy="130" r="5" fill="var(--draw)"/>
    <text x="515" y="152" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">均值 u=(x+y)/2</text>

    <!-- Brace / temperature interval -->
    <line x1="515" y1="90" x2="595" y2="90" stroke="var(--draw)" stroke-width="2.5"/>
    <line x1="515" y1="84" x2="515" y2="96" stroke="var(--draw)" stroke-width="2"/>
    <line x1="595" y1="84" x2="595" y2="96" stroke="var(--draw)" stroke-width="2"/>
    <text x="555" y="78" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">温度 v = (x-y)/2</text>

    <rect x="380" y="176" width="270" height="46" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="515" y="196" text-anchor="middle" font-size="10.5" fill="var(--text-primary)">先抢者多得 2v 相对优势，故多个开关并存时</text>
    <text x="515" y="213" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">按温度 v 从大到小交替抢占（Thermography）</text>
  `, "图 6.1：左为 Conway 超现实数生日树及 Simplicity Rule；右为 Switch 热博弈的均值与温度区间", "超现实数生日树与开关温度图解"),

  // 07: Cat & Mouse Product Graph & Retrograde Wavefront
  catMouseRetrograde: () => wrapFigure(`
    <!-- Product Graph Layers & Retrograde Wave -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">状态乘积图展开 (t=0 鼠层 ⇄ t=1 猫层)</text>

    <rect x="30" y="42" width="115" height="175" rx="8" fill="var(--accent-soft)" stroke="var(--accent)" stroke-dasharray="4 3"/>
    <text x="87" y="60" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">t=0 Mouse 回合</text>
    <rect x="185" y="42" width="115" height="175" rx="8" fill="var(--draw-bg)" stroke="var(--draw)" stroke-dasharray="4 3"/>
    <text x="242" y="60" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">t=1 Cat 回合</text>

    <!-- Nodes in layers -->
    <circle cx="87" cy="95" r="19" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="87" y="99" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--win)">(0,c,0)</text>
    <circle cx="87" cy="148" r="19" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="87" y="152" text-anchor="middle" font-size="9.5" fill="var(--text-primary)">(m,c,0)</text>
    <circle cx="87" cy="196" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="87" y="200" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">(c,c,0)</text>

    <circle cx="242" cy="95" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="242" y="99" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">(0,c,1)</text>
    <circle cx="242" cy="148" r="19" fill="var(--bg-surface)" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <text x="242" y="152" text-anchor="middle" font-size="9.5" fill="var(--text-primary)">(m',c,1)</text>
    <circle cx="242" cy="196" r="19" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="242" y="200" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--win)">(c,c,1)</text>

    <line x1="106" y1="142" x2="222" y2="100" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <line x1="106" y1="150" x2="222" y2="150" stroke="var(--text-secondary)" stroke-width="1.6" marker-end="url(#arrow-muted)"/>
    <line x1="222" y1="156" x2="106" y2="190" stroke="var(--lose)" stroke-width="1.8" marker-end="url(#arrow-lose)"/>

    <text x="165" y="236" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">每走一步切换 t∈{0,1}，绿=当前必胜，红=当前必败</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Retrograde BFS 3-color propagation & cycle draw -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">三色逆推传播与平局环自然收敛</text>

    <!-- Rule A: Existential Win -->
    <circle cx="400" cy="76" r="19" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="400" y="80" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">p Win</text>
    <circle cx="495" cy="76" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="495" y="80" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">v Lose</text>
    <line x1="419" y1="76" x2="473" y2="76" stroke="var(--text-secondary)" stroke-width="1.6" marker-end="url(#arrow-muted)"/>
    <path d="M 477 59 Q 448 42 419 59" fill="none" stroke="var(--win)" stroke-width="2" stroke-dasharray="4 2" marker-end="url(#arrow-win)"/>
    <text x="595" y="73" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">任一后继 Lose</text>
    <text x="595" y="88" text-anchor="middle" font-size="10" fill="var(--text-secondary)">立刻短路定性 Win</text>

    <!-- Rule B: Universal Lose -->
    <circle cx="400" cy="145" r="19" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="400" y="149" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">p Lose</text>
    <circle cx="495" cy="126" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.8"/>
    <text x="495" y="130" text-anchor="middle" font-size="9.5" fill="var(--win)">Win</text>
    <circle cx="495" cy="164" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.8"/>
    <text x="495" y="168" text-anchor="middle" font-size="9.5" fill="var(--win)">Win</text>
    <line x1="419" y1="139" x2="479" y2="128" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="419" y1="151" x2="479" y2="162" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <text x="595" y="141" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--lose)">outdeg[p] 减至 0</text>
    <text x="595" y="156" text-anchor="middle" font-size="10" fill="var(--text-secondary)">全部出边皆败 ⇒ Lose</text>

    <!-- Rule C: Cycle remains Draw -->
    <circle cx="410" cy="206" r="15" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="410" y="210" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">D₁</text>
    <circle cx="485" cy="206" r="15" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="485" y="210" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">D₂</text>
    <path d="M 425 198 Q 447 186 470 198" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <path d="M 470 214 Q 447 226 425 214" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <text x="595" y="203" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">队列空后残余环</text>
    <text x="595" y="218" text-anchor="middle" font-size="10" fill="var(--text-secondary)">出度永不清零 ⇒ DRAW</text>
  `, "图 7.1：左为双人交替的乘积状态图展开；右为三色逆推短路定胜、全灭定败与平局环收敛机制", "猫鼠追逐乘积图与三色逆推图解"),

  // 08: Zero-sum 2xN Upper/Lower Envelope
  zeroSumEnvelope: () => wrapFigure(`
    <text x="340" y="24" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">2 × n 矩阵博弈的几何包络线求解（Indifference 交点即最优混合策略）</text>

    <!-- Axes -->
    <line x1="120" y1="195" x2="560" y2="195" stroke="var(--text-secondary)" stroke-width="1.8"/>
    <line x1="160" y1="45" x2="160" y2="210" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <line x1="500" y1="45" x2="500" y2="210" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <text x="160" y="226" text-anchor="middle" font-size="11" fill="var(--text-secondary)">p₁ = 0 (纯策略 II)</text>
    <text x="500" y="226" text-anchor="middle" font-size="11" fill="var(--text-secondary)">p₁ = 1 (纯策略 I)</text>

    <!-- Pure strategy lines for opponent columns j=1,2,3 -->
    <line x1="160" y1="65" x2="500" y2="178" stroke="var(--lose)" stroke-width="2" opacity="0.75"/>
    <text x="510" y="182" font-size="10.5" fill="var(--lose)">列 j₁ 收益</text>

    <line x1="160" y1="175" x2="500" y2="62" stroke="var(--accent)" stroke-width="2" opacity="0.75"/>
    <text x="510" y="66" font-size="10.5" fill="var(--accent)">列 j₂ 收益</text>

    <line x1="160" y1="138" x2="500" y2="112" stroke="var(--text-secondary)" stroke-width="1.6" stroke-dasharray="5 3"/>
    <text x="510" y="116" font-size="10.5" fill="var(--text-secondary)">列 j₃ (被包络支配)</text>

    <!-- Lower envelope highlight -->
    <polyline points="160,175 292,131 330,121 500,178" fill="none" stroke="var(--win)" stroke-width="3.6"/>
    <!-- Wait: intersection of (160,175)-(500,62) and (160,65)-(500,178) is at x=330, y=121.5! -->
    <circle cx="330" cy="121" r="6" fill="var(--win)" stroke="var(--bg-surface)" stroke-width="2"/>
    <line x1="330" y1="121" x2="330" y2="195" stroke="var(--win)" stroke-dasharray="4 3" stroke-width="1.6"/>
    <text x="330" y="92" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--win)">Minimax 最优值 V* (下包络线极大值)</text>
    <text x="330" y="211" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">p₁* = ½</text>
  `, "图 8.1：行玩家混合概率 p₁ 确定时，对手总选各列直线的最小下包络线；极大化下包络线即得纳什均衡", "零和矩阵博弈下包络线几何图解"),

  // 06b: Partizan Thermograph & Number Avoidance
  thermographDiagram: () => wrapFigure(`
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Thermograph：随温度 t 冷却的左右停靠点</text>
    <!-- Axes for Thermograph: vertical temperature t, horizontal mean x -->
    <line x1="45" y1="205" x2="295" y2="205" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <line x1="170" y1="215" x2="170" y2="54" stroke="var(--text-secondary)" stroke-width="1.3" stroke-dasharray="3 3"/>
    <text x="300" y="209" font-size="10.5" fill="var(--text-secondary)">值</text>
    <text x="170" y="47" text-anchor="middle" font-size="10" fill="var(--text-secondary)">温度 t ↑</text>
    <text x="170" y="221" text-anchor="middle" font-size="10" fill="var(--text-secondary)">u=(x+y)/2</text>

    <!-- Mast (vertical line above v0) -->
    <line x1="170" y1="100" x2="170" y2="56" stroke="var(--draw)" stroke-width="3"/>
    <circle cx="170" cy="100" r="4.5" fill="var(--draw)"/>
    <text x="228" y="96" font-size="10" font-weight="700" fill="var(--draw)">熔点 t = (x-y)/2</text>

    <!-- Left and Right Slanted Walls -->
    <line x1="170" y1="100" x2="255" y2="205" stroke="var(--win)" stroke-width="2.5"/>
    <line x1="170" y1="100" x2="85" y2="205" stroke="var(--lose)" stroke-width="2.5"/>
    <text x="255" y="221" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">x (Left)</text>
    <text x="85" y="221" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--lose)">y (Right)</text>
    <text x="234" y="148" font-size="9.5" fill="var(--win)">x - t</text>
    <text x="104" y="148" font-size="9.5" fill="var(--lose)">y + t</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Number Avoidance Theorem -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">避数定理（Number Avoidance）与正则化简</text>
    <rect x="365" y="48" width="135" height="68" rx="8" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
    <text x="432" y="74" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--draw)">Hot 分量 G</text>
    <text x="432" y="92" text-anchor="middle" font-size="10" fill="var(--text-secondary)">如 Switch {2 | -1}</text>
    <text x="432" y="106" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">✓ 优先在此落子！</text>

    <text x="513" y="86" text-anchor="middle" font-size="16" font-weight="700" fill="var(--text-primary)">+</text>

    <rect x="526" y="48" width="135" height="68" rx="8" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.5"/>
    <text x="593" y="74" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--text-primary)">纯数字 x</text>
    <text x="593" y="92" text-anchor="middle" font-size="10" fill="var(--text-secondary)">如 ½ 或 2</text>
    <text x="593" y="106" text-anchor="middle" font-size="10" fill="var(--lose)">✕ 绝不先动纯数字</text>

    <rect x="365" y="136" width="296" height="86" rx="8" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
    <text x="513" y="158" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">正则形式化简两步法 (Canonical Form)</text>
    <text x="513" y="179" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">1. 删支配项：Left 选项中若 A ≤ B，删去劣选 A</text>
    <text x="513" y="198" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">2. 绕过可逆步：若 GL 走后对手可立即反制回 ≤ G，直接替换</text>
  `, "图 6.2：左为热博弈 Thermograph 温度冷却三角形；右为避数定理与正则形式化简规则", "Thermograph 与避数定理图解"),

  // 07b: Weighted Min-Max Dijkstra & Chordal Corner Elimination
  weightedAndChordal: () => wrapFigure(`
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">带权图 Min-Max Dijkstra 逆推差异</text>
    <circle cx="70" cy="85" r="18" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="70" y="89" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">Min u</text>
    <circle cx="220" cy="65" r="17" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="220" y="69" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">Sink 0</text>
    <circle cx="220" cy="145" r="17" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="220" y="149" text-anchor="middle" font-size="10" font-weight="700" fill="var(--draw)">v</text>

    <line x1="88" y1="80" x2="201" y2="67" stroke="var(--lose)" stroke-width="2" marker-end="url(#arrow-lose)"/>
    <text x="145" y="60" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">w = 100</text>
    <line x1="88" y1="92" x2="202" y2="140" stroke="var(--win)" stroke-width="2.2" marker-end="url(#arrow-win)"/>
    <text x="132" y="138" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">w=2, dp[v]=3</text>

    <rect x="28" y="182" width="275" height="44" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="165" y="201" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">虽然 0 先出队入栈，但 Min 不能直接锁定 100！</text>
    <text x="165" y="217" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--win)">需按 dp 最小堆弹出：v(3) 先定 ⇒ u 选 2+3=5</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Chordal Graph Corner Retract -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">Cops &amp; Robbers：弦图角落退缩 c(G)=1</text>
    <!-- Triangle + corner v_i -->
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
    <text x="510" y="207" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">N[vᵢ] ⊆ N[u] ⇒ 角落点 vᵢ 被 u 严格支配</text>
    <text x="510" y="222" text-anchor="middle" font-size="10" fill="var(--text-secondary)">警察只需在归纳图抓住影子，再一步吃掉角落点！</text>
  `, "图 7.2：左为带权 Min-Max Dijkstra 避免劣边锁定；右为弦图角落支配退缩（Cop Number = 1）", "带权 Dijkstra 逆推与弦图退缩图解"),

  // 11: Moore's Nim_k, Welter & Dots-and-Boxes Double-Cross
  mooreWelterDots: () => wrapFigure(`
    <!-- Left: Moore Nim_k bit column sum mod (k+1) -->
    <text x="115" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">① Moore Nimₖ (k=2)</text>
    <rect x="26" y="42" width="180" height="145" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="116" y="64" text-anchor="middle" font-size="11" font-family="var(--font-mono)" fill="var(--text-primary)">堆1: 5 = 1 0 1</text>
    <text x="116" y="86" text-anchor="middle" font-size="11" font-family="var(--font-mono)" fill="var(--text-primary)">堆2: 5 = 1 0 1</text>
    <text x="116" y="108" text-anchor="middle" font-size="11" font-family="var(--font-mono)" fill="var(--text-primary)">堆3: 5 = 1 0 1</text>
    <line x1="42" y1="120" x2="190" y2="120" stroke="var(--border-subtle)"/>
    <text x="116" y="140" text-anchor="middle" font-size="11" font-family="var(--font-mono)" font-weight="700" fill="var(--win)">列和:    3 0 3</text>
    <text x="116" y="162" text-anchor="middle" font-size="10.5" fill="var(--win)">每位 ≡ 0 (mod k+1)</text>
    <text x="116" y="178" text-anchor="middle" font-size="10" fill="var(--text-secondary)">一次改至多k位无法破坏</text>
    <text x="115" y="212" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">k=1 时即普通异或</text>

    <line x1="226" y1="15" x2="226" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Middle: Silver Dollar vs Welter -->
    <text x="340" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">② 滑子 vs 跳子 (Welter)</text>
    <g transform="translate(245, 52)">
      <rect x="0" y="0" width="38" height="34" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
      <rect x="38" y="0" width="38" height="34" fill="var(--accent-soft)" stroke="var(--accent)"/>
      <rect x="76" y="0" width="38" height="34" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
      <rect x="114" y="0" width="38" height="34" fill="var(--win-bg)" stroke="var(--win)"/>
      <rect x="152" y="0" width="38" height="34" fill="var(--bg-surface)" stroke="var(--border-subtle)"/>
      <text x="19" y="22" text-anchor="middle" font-size="10" fill="var(--text-secondary)">0</text>
      <circle cx="57" cy="17" r="10" fill="var(--accent)"/>
      <text x="57" y="21" text-anchor="middle" font-size="10" font-weight="700" fill="#fff">1</text>
      <text x="95" y="22" text-anchor="middle" font-size="10" fill="var(--text-secondary)">2</text>
      <circle cx="133" cy="17" r="10" fill="var(--win)"/>
      <text x="133" y="21" text-anchor="middle" font-size="10" font-weight="700" fill="#fff">3</text>
      <text x="171" y="22" text-anchor="middle" font-size="10" fill="var(--text-secondary)">4</text>
    </g>
    <text x="340" y="114" text-anchor="middle" font-size="10.2" fill="var(--accent)">不可跨过 (Silver Dollar): 间距梯 Nim</text>
    <text x="340" y="132" text-anchor="middle" font-size="10.2" fill="var(--win)">可越过 (Welter): [a|b] = (a⊕b) - 1</text>
    <rect x="242" y="150" width="196" height="58" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="340" y="170" text-anchor="middle" font-size="10" font-weight="700" fill="var(--text-primary)">Conway 配对定理 (Mating)</text>
    <text x="340" y="187" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">按最高共同低位配对两枚硬币，</text>
    <text x="340" y="201" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">化简各对后直接 XOR 累加！</text>

    <line x1="454" y1="15" x2="454" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Dots-and-Boxes Double Cross -->
    <text x="568" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">③ 点格棋 Double-Cross</text>
    <g transform="translate(476, 52)">
      <!-- 3 boxes chain -->
      <rect x="0" y="0" width="180" height="54" fill="var(--bg-elevated)" stroke="var(--text-secondary)" stroke-width="2"/>
      <line x1="60" y1="0" x2="60" y2="54" stroke="var(--border-subtle)" stroke-dasharray="4 3" stroke-width="2"/>
      <line x1="120" y1="0" x2="120" y2="54" stroke="var(--lose)" stroke-width="3"/>
      <text x="30" y="32" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">拿走+1</text>
      <text x="90" y="32" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">留2格!</text>
      <text x="150" y="32" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">留2格!</text>
    </g>
    <text x="568" y="135" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--lose)">切红边=一箭双雕(弃2分保控制权)</text>
    <text x="568" y="158" text-anchor="middle" font-size="10" fill="var(--text-secondary)">被迫丢分的同时把下一条长链的</text>
    <text x="568" y="175" text-anchor="middle" font-size="10" fill="var(--text-secondary)">首切权交给对手 ⇒ 归约为 Nimstring！</text>
  `, "图 9.1：Moore Nim_k 模 (k+1) 平衡、Silver Dollar vs Welter 跳子配对定理、及点格棋 Double-Cross 控制权转移", "Moore Nim_k、Welter 与点格棋图解"),

  // 12: Nimber Log Pohlig-Hellman & FWT Counting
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

    <!-- Right: FWT XOR Convolution Counting -->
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

  // 13: Cyclic Stochastic Game & Non-Zero-Sum Kuhn Tree
  stochasticKuhn: () => wrapFigure(`
    <!-- Left: Cyclic Stochastic Graph Game -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">有环随机博弈：概率转移线性方程组</text>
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

    <text x="165" y="220" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">高斯消元：p₀=0.5+0.5p₁, p₁=0.5p₀ ⇒ p₀=⅔</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Bimatrix / Non-Zero-Sum Kuhn Tree -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">非零和扩展式 Kuhn 博弈树逆向归纳</text>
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

    <text x="510" y="226" text-anchor="middle" font-size="10.2" fill="var(--text-secondary)">B 最大化第2分量分别选 (1,5) 与 (4,3)；故 A 选右分支得 (4,3)！</text>
  `, "图 11.1：左为有环随机博弈高斯消元求解；右为非零和博弈树（双方各自最大化向量分量 (u₁, u₂)）", "随机博弈与非零和博弈树图解"),

  // 12: Mirror Strategy & Adaptive Adversary
  mirrorAndAdversary: () => wrapFigure(`
    <!-- Left: Mirror Strategy -->
    <text x="165" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">对称模仿策略（中心 / 图同构配对）</text>
    <rect x="75" y="48" width="180" height="140" rx="10" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.6"/>
    <line x1="120" y1="88" x2="210" y2="148" stroke="var(--accent)" stroke-width="1.6" stroke-dasharray="4 3"/>
    <circle cx="165" cy="118" r="18" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2.2"/>
    <text x="165" y="122" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">先手占心</text>
    <circle cx="110" cy="82" r="13" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="1.8"/>
    <text x="110" y="86" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">B</text>
    <circle cx="220" cy="154" r="13" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="220" y="158" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">A</text>
    <text x="165" y="212" text-anchor="middle" font-size="10.5" fill="var(--text-secondary)">先手占正中，后手下 B 必对称存在空闲位置 A！</text>
    <text x="165" y="229" text-anchor="middle" font-size="10" fill="var(--win)">无需算任何 SG 值，直接 O(1) 获胜</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Adaptive Adversary Information Game -->
    <text x="510" y="22" text-anchor="middle" font-size="12.5" font-weight="700" fill="var(--text-primary)">自适应交互对抗：候选空间 S 的极小极大</text>
    <rect x="368" y="48" width="284" height="36" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="510" y="70" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">当前可行解空间 |S|</text>

    <line x1="465" y1="84" x2="430" y2="118" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>
    <line x1="555" y1="84" x2="590" y2="118" stroke="var(--lose)" stroke-width="2" marker-end="url(#arrow-lose)"/>

    <rect x="362" y="122" width="136" height="44" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="430" y="141" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">回答 YES ⇒ |S₁|</text>
    <text x="430" y="157" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">较小的分支</text>

    <rect x="522" y="122" width="136" height="44" rx="6" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="590" y="141" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--lose)">回答 NO ⇒ |S₂|</text>
    <text x="590" y="157" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">自适应对手选 max(|S₁|,|S₂|)</text>

    <rect x="368" y="182" width="284" height="42" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="200" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">询问者目标：选查询 Q 最小化 max(|S₁|, |S₂|)</text>
    <text x="510" y="216" text-anchor="middle" font-size="10" fill="var(--text-secondary)">势能 Φ = log |S| 每步保证稳定收缩</text>
  `, "图 12.1：左为中心对称模仿必胜构造；右为交互题自适应评测机的势能压缩对抗模型", "对称模仿与自适应交互对抗图解"),

  // 13: Cooling, Heating, Thermostrat & Atomic Weight
  coolingAndAtomic: () => wrapFigure(`
    <!-- Left: Compound Thermograph & Thermostrat -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">多分量热图宽度 W_i(t) 与 Thermostrat</text>
    <line x1="40" y1="192" x2="305" y2="192" stroke="var(--text-secondary)" stroke-width="1.4"/>
    <line x1="170" y1="45" x2="170" y2="198" stroke="var(--border-subtle)" stroke-width="1.2" stroke-dasharray="3 3"/>
    <!-- Hot switch triangle -->
    <polygon points="88,192 252,192 170,74" fill="var(--accent-soft)" fill-opacity="0.55" stroke="var(--accent)" stroke-width="2"/>
    <line x1="170" y1="74" x2="170" y2="46" stroke="var(--accent)" stroke-width="2.4"/>
    <!-- Inner steeper curve -->
    <path d="M 118 192 L 155 128 L 155 46" fill="none" stroke="var(--win)" stroke-width="2"/>
    <!-- Ambient temperature T line -->
    <line x1="56" y1="128" x2="288" y2="128" stroke="var(--lose)" stroke-width="1.8" stroke-dasharray="5 3"/>
    <text x="285" y="122" text-anchor="end" font-size="10" font-weight="700" fill="var(--lose)">环境温度 T</text>
    <text x="170" y="210" text-anchor="middle" font-size="10" fill="var(--text-secondary)">左壁 L(t) vs 右壁 R(t)，W(t)=max W_i(t)</text>
    <text x="170" y="228" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">误差 ≤ max t(G_i)，优先抢最宽热点！</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Norton Atomic Weight Calculus -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">All-Small 原子权（Uppitiness）与远程星</text>
    <rect x="366" y="46" width="288" height="44" rx="7" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.5"/>
    <text x="510" y="65" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">aw(↑) = 1，aw(*) = 0，aw(↓) = -1，aw(↓↓) = -2</text>
    <text x="510" y="81" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">G₀ = { aw(G^L) - 2 | aw(G^R) + 2 }（±2 冷却偏置）</text>

    <line x1="510" y1="90" x2="510" y2="120" stroke="var(--text-secondary)" stroke-width="1.6" marker-end="url(#arrow-muted)"/>

    <rect x="366" y="122" width="288" height="46" rx="7" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.5"/>
    <text x="510" y="142" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">整数偏心检查：对比远程星 ★ = *M</text>
    <text x="510" y="158" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">若 g &gt; ★ 取最大 &lt; R+2；若 g &lt; ★ 取最小 &gt; L-2</text>

    <rect x="366" y="182" width="288" height="42" rx="7" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="200" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">aw(G) ≥ 2 ⇒ G &gt; 0 必胜；aw(G) ≥ 1 ⇒ g + ★ ≥ 0</text>
    <text x="510" y="216" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">全小博弈彻底摆脱 Nim 杂音的精确上/下界度量</text>
  `, "图 13.1：左为多分量热图复合宽度与 Thermostrat 策略；右为 All-Small 博弈原子权偏移与远程星判定", "Thermostrat 与原子权图解"),

  // 14: Smith Loopy SG & Misere Quotient
  smithLoopyAndQuotient: () => wrapFigure(`
    <!-- Left: C.A.B. Smith Loopy SG -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Smith 有环广义 SG：∞(S) 与求和规则</text>
    <circle cx="95" cy="95" r="20" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="95" y="99" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">∞({0})</text>
    <circle cx="220" cy="95" r="20" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="2"/>
    <text x="220" y="99" text-anchor="middle" font-size="11" font-weight="700" fill="var(--draw)">∞({0})</text>
    <path d="M 113 82 Q 158 58 202 82" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>
    <path d="M 202 108 Q 158 132 113 108" fill="none" stroke="var(--draw)" stroke-width="1.8" marker-end="url(#arrow-muted)"/>

    <circle cx="158" cy="175" r="18" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="158" y="179" text-anchor="middle" font-size="11" font-weight="700" fill="var(--lose)">g=0</text>
    <line x1="108" y1="112" x2="146" y2="160" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <line x1="208" y1="112" x2="170" y2="160" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>

    <text x="165" y="213" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">∞(S) + *k = 胜 iff k ∈ S，否则平局</text>
    <text x="165" y="230" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">∞(S₁) + ∞(S₂) 恒平局（谁进有限 k∈S 对手必胜）</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Octal & Misere Quotient -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Octal 八进制掩码 &amp; Misère 商幺半群</text>
    <rect x="366" y="46" width="288" height="58" rx="7" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="510" y="65" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">八进制编码 d₀ . d₁ d₂ d₃ ...</text>
    <text x="510" y="83" text-anchor="middle" font-size="10" fill="var(--text-secondary)">d_k 第 j 位 = 取走 k 颗后允许分裂成 j 非空堆</text>
    <text x="510" y="97" text-anchor="middle" font-size="9.5" fill="var(--win)">例：0.137 (Dawson 周期34) · 0.77 (Kayles 周期12)</text>

    <rect x="366" y="120" width="288" height="104" rx="7" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.4"/>
    <text x="510" y="140" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">Plambeck–Siegel Misère 商结构 Q(G)</text>
    <text x="510" y="160" text-anchor="middle" font-size="10" fill="var(--text-primary)">X ≡ Y  ⟺  ∀ 上下文 Z，o⁻(X + Z) = o⁻(Y + Z)</text>
    <text x="510" y="180" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">把无限分裂反常局面压缩成有限可交换幺半群 + 必败核 P</text>
    <text x="510" y="200" text-anchor="middle" font-size="9.8" fill="var(--lose)">彻底解决 Take-and-Break 中 SJ 定理失效难题</text>
  `, "图 14.1：左为 Smith 有环广义 SG 与无限平局态求和规律；右为 Octal 编码及 Plambeck–Siegel 反常商同态", "Smith 广义 SG 与 Misere 商图解"),

  // 15: Ferguson Part II Complete
  fergusonShapleyBehavioral: () => wrapFigure(`
    <!-- Left: Shapley Bellman Contraction & 2xN Lower Envelope -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Shapley 随机博弈 Bellman 压缩算子</text>
    <rect x="42" y="48" width="246" height="44" rx="7" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.5"/>
    <text x="165" y="67" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">状态 k 局部收益阵 M_k(v)</text>
    <text x="165" y="83" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">m_ij = r_ij^(k) + ∑ P_ij^(k)(ℓ) · v_ℓ</text>

    <line x1="165" y1="92" x2="165" y2="120" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>

    <rect x="42" y="122" width="246" height="44" rx="7" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.5"/>
    <text x="165" y="141" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">值迭代 v_k^(t+1) ← Val(M_k(v^(t)))</text>
    <text x="165" y="157" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">停机概率 s &gt; 0 ⇒ 压缩因子 (1 - s) &lt; 1</text>

    <text x="165" y="192" text-anchor="middle" font-size="10.2" fill="var(--text-primary)">Banach 不动点定理保证唯一稳态最优策略 (p*, q*)</text>
    <text x="165" y="212" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">亦涵盖 2×n 下包络与 Brown–Robinson 虚拟对弈</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Kuhn Information Set & Behavioral Strategy -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">不完全信息 Kuhn 树与信息集 (Poker)</text>
    <circle cx="510" cy="48" r="14" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.8"/>
    <text x="510" y="52" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">自然</text>
    <line x1="498" y1="59" x2="430" y2="96" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <text x="454" y="75" font-size="9.5" fill="var(--win)">1/4 好牌</text>
    <line x1="522" y1="59" x2="590" y2="96" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <text x="566" y="75" font-size="9.5" fill="var(--lose)">3/4 差牌</text>

    <circle cx="430" cy="108" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="430" y="112" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">P1</text>
    <circle cx="590" cy="108" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="590" y="112" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">P1</text>

    <line x1="430" y1="122" x2="430" y2="152" stroke="var(--accent)" stroke-width="1.8"/>
    <line x1="590" y1="122" x2="590" y2="152" stroke="var(--accent)" stroke-width="1.8"/>

    <!-- Shared Information Set dashed oval -->
    <rect x="394" y="146" width="232" height="36" rx="18" fill="var(--bg-elevated)" stroke="var(--lose)" stroke-width="1.8" stroke-dasharray="5 3"/>
    <circle cx="430" cy="164" r="12" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="430" y="168" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">P2</text>
    <circle cx="590" cy="164" r="12" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="590" y="168" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">P2</text>
    <text x="510" y="168" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--lose)">P2 同一信息集 (不知手牌)</text>

    <text x="510" y="206" text-anchor="middle" font-size="10" fill="var(--text-secondary)">P1 差牌按概率诈唬（Bluff），P2 用行为策略混选跟/弃</text>
    <text x="510" y="224" text-anchor="middle" font-size="9.8" fill="var(--accent)">完美记忆 ⇒ 行为策略与全局混合策略严格等价</text>
  `, "图 15.1：左为 Shapley 随机博弈压缩不动点；右为扑克终局的 Kuhn 树共享信息集与行为策略", "随机博弈与信息集行为策略图解"),

  // 16: Nash Equilibrium, Coalitional Core & Shannon Switching
  nashCoalitionShapley: () => wrapFigure(`
    <!-- Left: TU Coalitional Core & Nucleolus vs Nash -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">多人联盟博弈：分配单纯形、核心与核仁</text>
    <polygon points="165,48 68,188 262,188" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.8"/>
    <!-- Core polyhedron inside imputation simplex -->
    <polygon points="165,92 118,162 212,162" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <circle cx="165" cy="138" r="5.5" fill="var(--accent)"/>
    <text x="165" y="128" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">Nucleolus</text>
    <text x="165" y="153" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--win)">Core 核心</text>
    <text x="165" y="42" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">v({1})</text>
    <text x="64" y="202" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">v({2})</text>
    <text x="266" y="202" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">v({3})</text>
    <text x="165" y="224" text-anchor="middle" font-size="10" fill="var(--text-primary)">∀S: x(S) ≥ v(S)；Nucleolus 字典序极小化最大不满</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Shannon Switching Two Edge-Disjoint Trees -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Shannon 开关博弈：双边不交生成树 (K₄)</text>
    <!-- K4 with blue tree T1 and red tree T2 -->
    <circle cx="430" cy="76" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="430" y="80" text-anchor="middle" font-size="11" font-weight="700" fill="var(--accent)">s</text>
    <circle cx="590" cy="76" r="14" fill="var(--win-bg)" stroke="var(--win)" stroke-width="2"/>
    <text x="590" y="80" text-anchor="middle" font-size="11" font-weight="700" fill="var(--win)">t</text>
    <circle cx="430" cy="166" r="13" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.8"/>
    <text x="430" y="170" text-anchor="middle" font-size="10.5" fill="var(--text-primary)">u</text>
    <circle cx="590" cy="166" r="13" fill="var(--bg-elevated)" stroke="var(--border-subtle)" stroke-width="1.8"/>
    <text x="590" y="170" text-anchor="middle" font-size="10.5" fill="var(--text-primary)">v</text>

    <!-- Tree 1 (accent solid): s-u-v-t -->
    <line x1="430" y1="90" x2="430" y2="153" stroke="var(--accent)" stroke-width="2.5"/>
    <line x1="443" y1="166" x2="577" y2="166" stroke="var(--accent)" stroke-width="2.5"/>
    <line x1="590" y1="153" x2="590" y2="90" stroke="var(--accent)" stroke-width="2.5"/>
    <!-- Tree 2 (win dashed): u-t, s-t, s-v -->
    <line x1="444" y1="76" x2="576" y2="76" stroke="var(--win)" stroke-width="2.2" stroke-dasharray="5 3"/>
    <line x1="441" y1="86" x2="579" y2="158" stroke="var(--win)" stroke-width="2.2" stroke-dasharray="5 3"/>
    <line x1="441" y1="158" x2="579" y2="86" stroke="var(--win)" stroke-width="2.2" stroke-dasharray="5 3"/>

    <text x="510" y="204" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">实线 T₁ 与虚线 T₂ 边不交 ⇒ 后手 Short 必胜</text>
    <text x="510" y="224" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">Edmonds 拟阵交增广对偶检测 2-树连通块 (Clump)</text>
  `, "图 16.1：左为三人博弈核心多面体与唯一核仁；右为 Lehman 定理下的双生成树边不交分解", "核心核仁与 Shannon 开关图解"),

  // 17: CP Contest Advanced Tricks (01-Trie XOR+MEX & Contour DP)
  cpAdvancedVisuals: () => wrapFigure(`
    <!-- Left: 01-Trie XOR Lazy Tag & Global MEX -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">01-Trie 全局异或 Tag + O(log V) MEX</text>
    <circle cx="165" cy="52" r="14" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.8"/>
    <text x="165" y="56" text-anchor="middle" font-size="10" font-weight="700" fill="var(--accent)">根</text>
    <text x="235" y="56" font-size="9.5" font-weight="700" fill="var(--lose)">lazy ^= tag (交换左右子树)</text>

    <line x1="154" y1="62" x2="105" y2="104" stroke="var(--win)" stroke-width="2"/>
    <line x1="176" y1="62" x2="225" y2="104" stroke="var(--text-secondary)" stroke-width="1.6"/>
    <rect x="65" y="104" width="80" height="34" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="105" y="125" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">满子树 cnt=2^b</text>
    <rect x="185" y="104" width="80" height="34" rx="6" fill="var(--lose-bg)" stroke="var(--lose)"/>
    <text x="225" y="125" text-anchor="middle" font-size="10" font-weight="700" fill="var(--lose)">未满 → 进右找 mex</text>

    <text x="165" y="166" text-anchor="middle" font-size="10" fill="var(--text-primary)">子树 SG 合并时兄弟异或和整体下传 lazy 标记</text>
    <text x="165" y="185" text-anchor="middle" font-size="9.8" fill="var(--accent)">左满进右、左缺进左：直接得出全局 mex</text>
    <text x="165" y="216" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">P6665 [清华集训2016] · 复杂度 O(n log V)</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Contour Staircase Mask 01 -> 10 (P4363) -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">轮廓线 Minimax DP：阶梯位掩码 01 → 10</text>
    <!-- 4x3 grid outline -->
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

    <!-- Staircase polyline: bottom-left (420,152) -> up to (420,118) -> right (464,118) -> up (464,84) -> right (508,84) -> up (508,50) -> right (552,50) -->
    <polyline points="420,152 420,118 464,118 464,84 508,84 508,50 552,50"
              fill="none" stroke="var(--lose)" stroke-width="3"/>
    <text x="510" y="176" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--lose)">轮廓位串 = 0(上) 1(右) 0(上) 1(右) 0(上) 1(右)</text>
    <text x="510" y="196" text-anchor="middle" font-size="9.8" fill="var(--text-primary)">填入 (1,1) 即把凹角 "01" 翻转为 "10"（状态数 C(n+m,n)）</text>
    <text x="510" y="216" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">同期亦适 AGC002E Young 图表行走不变量</text>
  `, "图 17.1：左为 01-Trie 全局异或懒标记合并求 mex；右为阶梯轮廓线状压 Minimax（一双木棋 / Young 图）", "竞赛高阶 01-Trie 与轮廓线 DP 图解"),

  // 18: Sequence-Form LP & Lemke-Howson & Everett / Loopy Partizan
  sequenceAndLoopyPartizan: () => wrapFigure(`
    <!-- Left: Sequence Form LP vs Exponential Normal Form -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Sequence-Form LP：多项式行为策略矩阵</text>
    <rect x="34" y="46" width="262" height="44" rx="7" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="1.5"/>
    <text x="165" y="65" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--accent)">序列变量 x(σ) ≥ 0 代替纯策略指数枚举</text>
    <text x="165" y="81" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">实现计划约束：E x = e，F y = f（大小 O(叶子数)）</text>

    <line x1="165" y1="90" x2="165" y2="116" stroke="var(--win)" stroke-width="2" marker-end="url(#arrow-win)"/>

    <rect x="34" y="118" width="262" height="46" rx="7" fill="var(--win-bg)" stroke="var(--win)" stroke-width="1.5"/>
    <text x="165" y="137" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--win)">行为概率 β(I, a) = x(σ·a) / x(σ)</text>
    <text x="165" y="153" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">免指数展开即解扑克多轮信息集 + Everett 零停机递归</text>

    <rect x="34" y="180" width="262" height="42" rx="7" fill="var(--draw-bg)" stroke="var(--draw)" stroke-width="1.3"/>
    <text x="165" y="198" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">Lemke–Howson 互补枢轴追踪 Nash</text>
    <text x="165" y="214" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">突破 m,n ≤ 12 支撑枚举上限，支持任意维双矩阵</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Loopy Partizan Sides/Stoppers (on, off, dud, ko) -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">有环不平等博弈：Sides / Stoppers 与围棋劫争</text>
    <circle cx="435" cy="108" r="24" fill="var(--accent-soft)" stroke="var(--accent)" stroke-width="2"/>
    <text x="435" y="112" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--accent)">a={1|b}</text>
    <circle cx="585" cy="108" r="24" fill="var(--lose-bg)" stroke="var(--lose)" stroke-width="2"/>
    <text x="585" y="112" text-anchor="middle" font-size="11.5" font-weight="700" fill="var(--lose)">b={a|0}</text>

    <path d="M 458 95 Q 510 70 562 95" fill="none" stroke="var(--lose)" stroke-width="2" marker-end="url(#arrow-lose)"/>
    <text x="510" y="76" text-anchor="middle" font-size="9.5" fill="var(--lose)">Right 走 a → b</text>
    <path d="M 562 121 Q 510 146 458 121" fill="none" stroke="var(--accent)" stroke-width="2" marker-end="url(#arrow-accent)"/>
    <text x="510" y="150" text-anchor="middle" font-size="9.5" fill="var(--accent)">Left 走 b → a</text>

    <text x="510" y="182" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--text-primary)">交替上/下不动点逼近：on / off / over / dud</text>
    <text x="510" y="202" text-anchor="middle" font-size="9.8" fill="var(--win)">on = {on | } &gt; 所有数字 · off = { | off} &lt; 所有数字</text>
    <text x="510" y="220" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">dud = {dud | dud} 永不停机，严格定阶复合 Ko 劫争和</text>
  `, "图 18.1：左为多项式级 Sequence-Form 行为策略与 Lemke–Howson；右为有环不平等博弈 Sides/Stoppers 环流", "Sequence Form 与有环不平等博弈图解"),

  // 19: Mixed 3-Color Hackenbush & Tartan Reverse Construct
  mixedHackenbushAndTartan: () => wrapFigure(`
    <!-- Left: Blue-Red-Green Mixed Hackenbush -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Blue-Red-Green 三色 Hackenbush 缩图</text>
    <line x1="65" y1="186" x2="265" y2="186" stroke="var(--text-secondary)" stroke-width="3"/>
    <!-- Left Blue/Red chain -->
    <line x1="115" y1="186" x2="115" y2="136" stroke="var(--accent)" stroke-width="3"/>
    <line x1="115" y1="136" x2="115" y2="86" stroke="var(--lose)" stroke-width="3"/>
    <circle cx="115" cy="136" r="5" fill="var(--text-primary)"/>
    <circle cx="115" cy="86" r="5" fill="var(--text-primary)"/>
    <text x="86" y="162" font-size="10" font-weight="700" fill="var(--accent)">蓝(L)</text>
    <text x="86" y="112" font-size="10" font-weight="700" fill="var(--lose)">红(R)</text>
    <text x="115" y="70" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--accent)">LR = +1/2</text>

    <!-- Right Mixed Red/Blue/Green loop -->
    <line x1="215" y1="186" x2="215" y2="136" stroke="var(--win)" stroke-width="3"/>
    <line x1="215" y1="136" x2="190" y2="90" stroke="var(--accent)" stroke-width="2.5"/>
    <line x1="215" y1="136" x2="240" y2="90" stroke="var(--lose)" stroke-width="2.5"/>
    <circle cx="215" cy="136" r="5" fill="var(--text-primary)"/>
    <text x="215" y="70" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--win)">绿(E): ↓+*</text>
    <text x="165" y="218" text-anchor="middle" font-size="10" fill="var(--text-secondary)">砍边后清除不连地悬空块，自动映射到 PartizanArena</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Tartan 3-Step Reverse Construct -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Tartan 乘积 G₁ × G₂ 必胜翻转矩形反推</text>
    <rect x="372" y="48" width="276" height="38" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="71" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">1. 求 u₁&lt;v₁, u₂&lt;v₂ 使 (u₁⊗u₂)⊕(u₁⊗v₂)⊕(v₁⊗u₂) = u</text>
    <line x1="510" y1="86" x2="510" y2="108" stroke="var(--text-secondary)" stroke-width="1.5" marker-end="url(#arrow-muted)"/>
    <rect x="372" y="110" width="276" height="38" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="133" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">2. 在一维 G₁, G₂ 分别找步 M₁ (v₁→u₁), M₂ (v₂→u₂)</text>
    <line x1="510" y1="148" x2="510" y2="170" stroke="var(--win)" stroke-width="1.8" marker-end="url(#arrow-win)"/>
    <rect x="372" y="172" width="276" height="44" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="191" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">3. 笛卡尔积翻转 M₁ × M₂ ⇒ 精确击中目标 u！</text>
    <text x="510" y="207" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">Ferguson I.5.4 (Mock Turtles × Ruler 百格瞬解)</text>
  `, "图 19.1：左为混合三色 Hackenbush 任意根图缩减；右为 Tartan 乘积游戏三步构造必胜翻转集合", "混合 Hackenbush 与 Tartan 逆构造图解"),

  // 20: DP of Games & Maker-Breaker / Alpha-Beta Zobrist
  dpOfGamesAndMakerBreaker: () => wrapFigure(`
    <!-- Left: DP of Games -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">DP of Games：以内层博弈值为状态计数</text>
    <rect x="42" y="48" width="246" height="40" rx="6" fill="var(--bg-elevated)" stroke="var(--border-subtle)"/>
    <text x="165" y="72" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">通配棋盘模板：A B ? . ? B A</text>

    <line x1="165" y1="88" x2="165" y2="112" stroke="var(--accent)" stroke-width="1.8" marker-end="url(#arrow-accent)"/>

    <rect x="42" y="114" width="246" height="48" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="165" y="134" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">外层状态：dp[列 i][累计 (a + *b)] += 方案</text>
    <text x="165" y="151" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">按 ? ∈ {A, B, .} 累加各列 NumberAndStar 值</text>

    <rect x="42" y="178" width="246" height="42" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="165" y="196" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">终态统计 ∑ {dp[N][v] | v 满足 Left 胜}</text>
    <text x="165" y="212" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">杜瑜皓 OI 集训队论文 P3 经典范式</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Erdos-Selfridge Potential & Zobrist Alpha-Beta -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Maker–Breaker 势能 &amp; Zobrist Alpha-Beta</text>
    <rect x="368" y="48" width="284" height="72" rx="7" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="68" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--draw)">Erdős–Selfridge 势能：Φ = ∑ 2^(-|未染 A|)</text>
    <text x="510" y="88" text-anchor="middle" font-size="9.8" fill="var(--text-primary)">若初始 Φ &lt; 1/2 ⇒ Breaker 后手必破坏一切赢集</text>
    <text x="510" y="106" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">每步贪心挑使 ∑(含x的剩余边权) 最大的 x 染黑！</text>

    <rect x="368" y="136" width="284" height="84" rx="7" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="156" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--win)">通用对抗引擎：Alpha-Beta + Zobrist TT</text>
    <text x="510" y="176" text-anchor="middle" font-size="9.8" fill="var(--text-primary)">64-bit Zobrist 哈希 + EXACT / LOWER / UPPER 截断</text>
    <text x="510" y="194" text-anchor="middle" font-size="9.8" fill="var(--text-secondary)">叠加迭代加深（IDDFS）秒级逼近极大极小最优解</text>
  `, "图 20.1：左为 DP of Games 博弈值状态计数框架；右为 Erdős–Selfridge 在线构造势能与置换表 Alpha-Beta", "DP of Games 与势能 Alpha-Beta 图解"),

  // 21: Sparse Blue-Red Tree Hackenbush & Ordinal Bracketed String + Cutcake
  treeHackenbushAndOrdinal: () => wrapFigure(`
    <!-- Left: O(N log^2 N) Sparse Dyadic Tree Hackenbush -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">O(N log² N) 蓝红树上超现实数归并</text>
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
    <text x="91" y="181" text-anchor="middle" font-size="9.2" font-weight="700" fill="var(--accent)">offset 惰性平移 O(1)</text>
    <text x="91" y="195" text-anchor="middle" font-size="8.8" fill="var(--text-secondary)">pos/neg 启发式进位</text>
    <text x="165" y="232" text-anchor="middle" font-size="10" font-weight="700" fill="var(--win)">总和 +1/2 ⇒ offset-=k 零高精度溢出</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: u(v)w Ordinal Hierarchy + Cutcake / Strip Col -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">超限括号串 u(v)w 与不平等分治</text>
    <rect x="364" y="40" width="292" height="54" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="59" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--win)">三阶字典序：ω 系数 ≻ 有理常项 ≻ (1/ω) 后缀</text>
    <text x="510" y="79" text-anchor="middle" font-size="9.6" fill="var(--text-primary)">全同前缀 uv^∞ → ±ω + tail(w)；否则等比求精确 BigFrac</text>

    <rect x="364" y="106" width="292" height="54" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="125" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--accent)">Cutcake O(1)：k = ⌊log₂ min(h,w)⌋</text>
    <text x="510" y="145" text-anchor="middle" font-size="9.6" fill="var(--text-primary)">h ≤ w → -(⌊w/2^k⌋-1)；h &gt; w → +(⌊h/2^k⌋-1)</text>

    <rect x="364" y="172" width="292" height="56" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="191" text-anchor="middle" font-size="10.8" font-weight="700" fill="var(--draw)">纸带双格 Col (Du 2018 P17)</text>
    <text x="510" y="211" text-anchor="middle" font-size="9.5" fill="var(--text-primary)">R5R = {R3L+L0R, R2L+L1R | R1R+R2R} = {*,0|1} = +1/2</text>
  `, "图 21.1：左为支持 N=10⁵ 的稀疏 dyadic 惰性平移归并树；右为超限括号 Hackenbush 三阶序、Cutcake 与纸带双格 Col", "树上超现实数与超限 Hackenbush 图解"),

  // 22: Ferguson Duels, Correlated Equilibrium, Bargaining & Penney's Ante
  duelsCorrelatedVotingLayer: () => wrapFigure(`
    <!-- Left: Ferguson Noisy/Silent Duel & Correlated Equilibrium -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Timing Duel 决斗阈值与相关均衡 CE</text>
    <!-- Duel plot -->
    <line x1="48" y1="126" x2="178" y2="126" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <line x1="48" y1="126" x2="48" y2="46" stroke="var(--text-secondary)" stroke-width="1.5"/>
    <path d="M 48 126 Q 92 86 174 50" fill="none" stroke="var(--accent)" stroke-width="2.4"/>
    <path d="M 48 126 Q 118 118 174 50" fill="none" stroke="var(--lose)" stroke-width="2.4"/>
    <circle cx="122" cy="86" r="4" fill="var(--win)"/>
    <line x1="122" y1="86" x2="122" y2="126" stroke="var(--win)" stroke-dasharray="3,3" stroke-width="1.4"/>
    <text x="113" y="141" text-anchor="middle" font-size="9.2" font-weight="700" fill="var(--win)">p₁(t*)+p₂(t*)=1</text>
    <text x="113" y="42" text-anchor="middle" font-size="9.5" fill="var(--text-secondary)">有声决斗最优开枪 t*</text>

    <!-- CE vs Nash box -->
    <rect x="192" y="44" width="132" height="92" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="258" y="63" text-anchor="middle" font-size="10.2" font-weight="700" fill="var(--win)">相关均衡 LP</text>
    <text x="258" y="82" text-anchor="middle" font-size="9.2" fill="var(--text-primary)">Chicken CE 收益</text>
    <text x="258" y="99" text-anchor="middle" font-size="9.8" font-weight="700" fill="var(--win)">5.25 + 5.25 = 10.5</text>
    <text x="258" y="118" text-anchor="middle" font-size="8.8" fill="var(--text-secondary)">优于混合 Nash 9.33</text>

    <!-- Bargaining & Power bottom left -->
    <rect x="34" y="152" width="290" height="74" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="179" y="171" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">议价解 &amp; 演化稳定 &amp; 匹配</text>
    <text x="179" y="191" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">Nash: max (u₁-d₁)^α (u₂-d₂)^(1-α) · Rubinstein: (1-δ₂)/(1-δ₁δ₂)</text>
    <text x="179" y="210" text-anchor="middle" font-size="9.4" fill="var(--text-secondary)">ESS 切空间负定 Cholesky · Shapley–Shubik DP · TTC Core</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Winning Ways Penney's Ante Cycle, Richman & Conway Soldiers -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Penney 非传递硬币环、Richman 与士兵上界</text>
    <!-- Non-transitive 4-cycle -->
    <rect x="374" y="48" width="84" height="32" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="416" y="68" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">HHT</text>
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
    <text x="510" y="98" text-anchor="middle" font-size="9.5" font-weight="700" fill="var(--text-secondary)">Conway 领数非传递反制</text>

    <rect x="364" y="156" width="292" height="70" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="175" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">Richman 竞价 R(u)=(min_L + max_R)/2</text>
    <text x="510" y="194" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">Conway's Soldiers：黄金比势能 ∑ φ^(-d) ≤ 1 证明 y=5 不可达</text>
    <text x="510" y="212" text-anchor="middle" font-size="9.2" fill="var(--text-secondary)">总预算 1 竞拍走步权，严格介于纯随机与组合博弈之间</text>
  `, "图 22.1：左为 Ferguson 有声/静默决斗阈值、相关均衡 LP 与议价/ESS；右为 Penney 非传递硬币环、Richman 竞价与黄金比势能", "Ferguson 博弈论与 Winning Ways 经典图解"),

  // 23: Omnibus Algorithms — Complement DAG, CF1149E, HDU6173, Ulam Liar, k-Cops
  omnibusComplementUlamCops: () => wrapFigure(`
    <!-- Left: NC 15916 Complement DAG & CF1149E Layer-XOR -->
    <text x="165" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">补图 DAG · 层级异或 · Nimber 矩阵</text>
    <rect x="32" y="40" width="276" height="54" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="170" y="59" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">NC 15916 补图 DAG：O(N+M) global_mex</text>
    <text x="170" y="79" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">只需对比 global_mex 与禁边集 bad[g]==total[g]</text>

    <rect x="32" y="106" width="276" height="54" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="170" y="125" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">CF1149E：按 color(u)=mex 分层求 X_c</text>
    <text x="170" y="145" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">挑最高非零层最高位点下降并顺带异或修平后继</text>

    <rect x="32" y="172" width="276" height="56" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="170" y="191" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">HDU 6173 / GDOI2022 / AGC017D</text>
    <text x="170" y="211" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">lowbit⊗lowbit 扫描线 · F_{2^64} 行列式 · 换根全树 SG</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: Ulam Liar Chip Game & k-Cops vs Robber -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">Spencer k-谎言二分 &amp; 一般图多警察追逃</text>
    <rect x="364" y="42" width="292" height="78" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="61" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">Ulam–Rényi Spencer 筹码势能界</text>
    <text x="510" y="81" text-anchor="middle" font-size="9.6" fill="var(--text-primary)">Φ(q) = ∑ c[b]·∑_{j≤b} C(q,j) ≤ 2^q</text>
    <text x="510" y="100" text-anchor="middle" font-size="9.4" fill="var(--text-secondary)">对称平衡分配 YES/NO 令双分支 ≤ 2^(q-1)，全自动防小 N 奇偶坑</text>

    <rect x="364" y="134" width="292" height="94" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="510" y="153" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--win)">k-Cops &amp; Robber 分层同步 Retrograde BFS</text>
    <text x="510" y="173" text-anchor="middle" font-size="9.4" fill="var(--text-primary)">轮次 d 同步展开防 0/1 环干扰，精确给出最少抓捕步数</text>
    <text x="510" y="192" text-anchor="middle" font-size="9.4" fill="var(--win)">树图 c=1 · 圈图 C_5 c=2 · Petersen 围长5正则图 c=3</text>
    <text x="510" y="212" text-anchor="middle" font-size="9.2" fill="var(--text-secondary)">统一覆盖 CF1527B2 回文不变量 (4094 全串穷举校验)</text>
  `, "图 23.1：左为补图 DAG、层级 XOR 构造、矩形 lowbit 与 Nimber 消元；右为 Spencer k-谎言筹码平衡与 k-警察追逃", "竞赛代数、谎言搜索与图追逃综合图解"),

  // 24: Epilogue — ONAG Compound/Tiny, WW3 Coin/Board & Ferguson NTU
  epilogueCompoundAndBoards: () => wrapFigure(`
    <!-- Left: ONAG Ch.14-15 Compound & Infinitesimals -->
    <text x="170" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">ONAG 复合和 &amp; 微小数 (+_x / -_x)</text>
    <rect x="24" y="38" width="292" height="84" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="170" y="57" text-anchor="middle" font-size="10.4" font-weight="700" fill="var(--accent)">Remoteness R(G) vs Suspense S(G)</text>
    <text x="170" y="76" text-anchor="middle" font-size="8.8" fill="var(--text-primary)">Conjunctive: min(R₁, R₂) 奇胜 · Continued: max(S₁, S₂) 奇胜</text>
    <text x="170" y="95" text-anchor="middle" font-size="9.0" fill="var(--text-primary)">Selective: 子集多选 ≡ 存在单分量 Rᵢ 为奇</text>
    <text x="170" y="113" text-anchor="middle" font-size="8.8" fill="var(--text-secondary)">单次逆拓扑同时导出 Normal 与 Misere 四张不变量表</text>

    <rect x="24" y="136" width="292" height="92" rx="6" fill="var(--win-bg)" stroke="var(--win)"/>
    <text x="170" y="156" text-anchor="middle" font-size="10.4" font-weight="700" fill="var(--win)">Tiny +_x = {0 | {0 | -x}} 非阿基米德序</text>
    <text x="170" y="176" text-anchor="middle" font-size="9.1" fill="var(--text-primary)">0 &lt; x &lt; y ⇒ k·(+_y) ≪ +_x ≪ ↑ ≪ 2^(-n)</text>
    <text x="170" y="195" text-anchor="middle" font-size="9.0" fill="var(--text-secondary)">线性组合 ∑ cᵢ (+_{xᵢ}) 胜负 = 最小索引净系数正负</text>
    <text x="170" y="214" text-anchor="middle" font-size="8.8" fill="var(--win)">PartizanArena 实测：+_1 - 2·(+_2) ∈ L，+_{1/2} - 3·(+_1) ∈ L</text>

    <line x1="340" y1="15" x2="340" y2="235" stroke="var(--border-subtle)" stroke-width="1.2"/>

    <!-- Right: WW3 Coin/Board & Ferguson TU / NTU -->
    <text x="510" y="22" text-anchor="middle" font-size="12" font-weight="700" fill="var(--text-primary)">WW3 硬币棋盘 &amp; Ferguson TU/NTU</text>
    <rect x="364" y="38" width="292" height="84" rx="6" fill="var(--draw-bg)" stroke="var(--draw)"/>
    <text x="510" y="57" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--draw)">Mock Turtles · Acrostic · 棋盘经典</text>
    <text x="510" y="76" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">Mock Turtles: Odious(2n, 2n+1) · Acrostic: r ⊕ c</text>
    <text x="510" y="95" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">Fox &amp; Geese 6×6 极小极大 · Magic 15 ≡ 井字棋和局</text>
    <text x="510" y="113" text-anchor="middle" font-size="9.0" fill="var(--text-secondary)">Lewthwaite n×n：偶盘先手胜；奇盘 (r+c) 偶则完美匹配后手胜</text>

    <rect x="364" y="136" width="292" height="92" rx="6" fill="var(--accent-soft)" stroke="var(--accent)"/>
    <text x="510" y="156" text-anchor="middle" font-size="10.5" font-weight="700" fill="var(--accent)">Latin 方 · TU 与 Shapley λ-Transfer NTU</text>
    <text x="510" y="176" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">Latin 方 v = avg(行)；TU φ* = ((σ+δ)/2, (σ-δ)/2)</text>
    <text x="510" y="195" text-anchor="middle" font-size="9.3" fill="var(--text-primary)">帕累托斜边 + 顶点二分定位 λ* ⇒ φ(λ*) ∈ conv(S)</text>
    <text x="510" y="214" text-anchor="middle" font-size="9.0" fill="var(--text-secondary)">All-In 扑克终局 (100,10,0.1)：(10,90) 跃升至 (65/6, 535/6)</text>
  `, "图 24.1：左为 ONAG 三大复合和与微小数非阿基米德序；右为 WW 卷三硬币棋盘与 Ferguson TU/NTU λ-Transfer 终局", "原著补遗终章全景图解")
};
