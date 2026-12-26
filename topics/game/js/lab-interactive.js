// Interactive Game Theory Labs:
// 1. Cat & Mouse Retrograde Analysis Sandbox
// 2. Nimber F_{2^64} Calculator & Turning Corners Table
// 3. Surreal Number {L | R} & Blue-Red-Green Hackenbush Tree Evaluator
import { initPlayVsBotLab } from "./lab-play-problems.js";
import { initOmnibusLab } from "./lab-omnibus.js";

export function initGame(index) {
  return [initCatMouseLab, initNimberLab, initHackenbushLab, initSgMooreLab,
          initNashShapleyLab, initPlayVsBotLab, initOmnibusLab][index]();
}

/* ============================================================
 * LAB 1: Cat & Mouse Retrograde Analysis
 * ============================================================ */
function initCatMouseLab() {
  const svg = document.getElementById("cm-svg");
  if (!svg) return;

  const PRESETS = {
    lc913: {
      nodes: [
        { id: 0, x: 75, y: 150, label: "0 (Hole)" },
        { id: 1, x: 405, y: 150, label: "1" },
        { id: 2, x: 240, y: 65, label: "2" },
        { id: 3, x: 330, y: 235, label: "3" },
        { id: 4, x: 210, y: 235, label: "4" },
        { id: 5, x: 150, y: 150, label: "5" }
      ],
      edges: [[0,2],[0,5],[1,3],[2,4],[2,5],[3,4],[3,5],[4,2]],
      defaultM: 1,
      defaultC: 2
    },
    trap: {
      nodes: [
        { id: 0, x: 70, y: 150, label: "0 (Hole)" },
        { id: 1, x: 180, y: 75, label: "1" },
        { id: 2, x: 180, y: 225, label: "2" },
        { id: 3, x: 310, y: 75, label: "3" },
        { id: 4, x: 310, y: 225, label: "4" },
        { id: 5, x: 415, y: 150, label: "5" }
      ],
      edges: [[0,1],[1,2],[1,3],[2,4],[3,4],[3,5],[4,5]],
      defaultM: 5,
      defaultC: 1
    },
    grid6: {
      nodes: [
        { id: 0, x: 70,  y: 80,  label: "0 (Hole)" },
        { id: 1, x: 205, y: 80,  label: "1" },
        { id: 2, x: 345, y: 80,  label: "2" },
        { id: 3, x: 70,  y: 215, label: "3" },
        { id: 4, x: 205, y: 215, label: "4" },
        { id: 5, x: 345, y: 215, label: "5" }
      ],
      edges: [[0,1],[1,2],[0,3],[1,4],[2,5],[3,4],[4,5]],
      defaultM: 5,
      defaultC: 1
    },
    line: {
      nodes: [
        { id: 0, x: 60, y: 150, label: "0 (Hole)" },
        { id: 1, x: 150, y: 150, label: "1" },
        { id: 2, x: 240, y: 150, label: "2" },
        { id: 3, x: 330, y: 150, label: "3" },
        { id: 4, x: 420, y: 150, label: "4" }
      ],
      edges: [[0,1],[1,2],[2,3],[3,4]],
      defaultM: 2,
      defaultC: 4
    }
  };

  let currentKey = "lc913";
  let mousePos = 1;
  let catPos = 2;
  let placeTarget = "mouse";
  let sim = null;

  const presetSel = document.getElementById("cm-preset");
  const turnSel = document.getElementById("cm-turn");
  const stepBtn = document.getElementById("cm-step");
  const playBtn = document.getElementById("cm-play");
  const runBtn = document.getElementById("cm-run");
  const resetBtn = document.getElementById("cm-reset");
  const inspector = document.getElementById("cm-inspector");
  let playTimer = null;

  function stopPlay() {
    if (playTimer) {
      clearInterval(playTimer);
      playTimer = null;
    }
    if (playBtn) playBtn.textContent = "自动演示 ▶";
  }

  function buildSim(preset) {
    const n = preset.nodes.length;
    const g = Array.from({ length: n }, () => []);
    for (const [u, v] of preset.edges) {
      g[u].push(v);
      g[v].push(u);
    }
    const S = 2 * n * n;
    const adj = Array.from({ length: S }, () => []);
    const radj = Array.from({ length: S }, () => []);
    const outdeg = new Int32Array(S);
    const outcome = new Int8Array(S); // 0=Draw, 1=Win (for current player), -1=Lose
    const endTurn = new Int32Array(S).fill(-1);
    const bestNext = new Int32Array(S).fill(-1);
    const queue = [];

    const sid = (m, c, t) => ((m * n + c) << 1) | t;

    for (let m = 0; m < n; m++) {
      for (let c = 0; c < n; c++) {
        for (let t = 0; t < 2; t++) {
          const s = sid(m, c, t);
          if (m === 0) {
            outcome[s] = t === 0 ? 1 : -1;
            endTurn[s] = 0;
            queue.push(s);
          } else if (m === c) {
            outcome[s] = t === 1 ? 1 : -1;
            endTurn[s] = 0;
            queue.push(s);
          } else if (t === 0) {
            for (const nm of g[m]) {
              const ns = sid(nm, c, 1);
              adj[s].push(ns);
              radj[ns].push(s);
            }
          } else {
            for (const nc of g[c]) {
              if (nc === 0) continue;
              const ns = sid(m, nc, 0);
              adj[s].push(ns);
              radj[ns].push(s);
            }
          }
          outdeg[s] = adj[s].length;
        }
      }
    }

    return {
      n, g, S, adj, radj, outdeg, outcome, endTurn, bestNext,
      queue, qHead: 0, stepsDone: 0, lastEvent: "已初始化终局状态（Mouse 到洞 / Cat 抓到 Mouse）"
    };
  }

  function stepOne() {
    if (!sim || sim.qHead >= sim.queue.length) return false;
    const v = sim.queue[sim.qHead++];
    sim.stepsDone++;
    let newlyFixed = 0;
    for (const p of sim.radj[v]) {
      if (sim.outcome[p] !== 0) continue;
      if (sim.outcome[v] === -1) {
        sim.outcome[p] = 1;
        sim.endTurn[p] = sim.endTurn[v] + 1;
        sim.bestNext[p] = v;
        sim.queue.push(p);
        newlyFixed++;
      } else {
        sim.outdeg[p]--;
        if (sim.outdeg[p] === 0) {
          sim.outcome[p] = -1;
          let mx = -1;
          for (const to of sim.adj[p]) {
            if (sim.endTurn[to] + 1 > mx) {
              mx = sim.endTurn[to] + 1;
              sim.bestNext[p] = to;
            }
          }
          sim.endTurn[p] = mx;
          sim.queue.push(p);
          newlyFixed++;
        }
      }
    }
    const { m, c, t } = decodeState(v, sim.n);
    const label = sim.outcome[v] === 1 ? "WIN" : "LOSE";
    sim.lastEvent = `弹出 (M=${m}, C=${c}, t=${t}) [${label}]，新定型前驱 ${newlyFixed} 个`;
    return true;
  }

  function decodeState(s, n) {
    const t = s & 1;
    const mc = s >> 1;
    return { m: Math.floor(mc / n), c: mc % n, t };
  }

  function render() {
    const preset = PRESETS[currentKey];
    const t = Number(turnSel.value);
    const sid = ((mousePos * sim.n + catPos) << 1) | t;
    const out = sim.outcome[sid];
    const best = sim.bestNext[sid];
    let bestTargetNode = -1;
    if (best !== -1) {
      const dec = decodeState(best, sim.n);
      bestTargetNode = t === 0 ? dec.m : dec.c;
    }

    // Render SVG
    const edgeHtml = preset.edges.map(([u, v]) => {
      const nu = preset.nodes[u], nv = preset.nodes[v];
      const isBest =
        bestTargetNode !== -1 &&
        ((t === 0 && ((u === mousePos && v === bestTargetNode) || (v === mousePos && u === bestTargetNode))) ||
         (t === 1 && ((u === catPos && v === bestTargetNode) || (v === catPos && u === bestTargetNode))));
      return `<line x1="${nu.x}" y1="${nu.y}" x2="${nv.x}" y2="${nv.y}"
        stroke="${isBest ? "var(--win)" : "var(--border-subtle)"}"
        stroke-width="${isBest ? 4 : 2.2}"
        stroke-dasharray="${isBest ? "6 3" : "none"}" />`;
    }).join("");

    const nodeHtml = preset.nodes.map((nd) => {
      const hasM = nd.id === mousePos;
      const hasC = nd.id === catPos;
      let fill = "var(--bg-surface)";
      let stroke = nd.id === 0 ? "var(--win)" : "var(--text-secondary)";
      if (hasM && hasC) fill = "var(--lose-bg)";
      else if (hasM) fill = "var(--accent-soft)";
      else if (hasC) fill = "var(--draw-bg)";

      return `
        <g class="cm-node" data-id="${nd.id}" style="cursor:pointer" tabindex="0" role="button" aria-label="节点 ${nd.label}">
          <circle cx="${nd.x}" cy="${nd.y}" r="22" fill="${fill}" stroke="${stroke}" stroke-width="${nd.id === 0 ? 3 : 2}" />
          <text x="${nd.x}" y="${nd.y + 4}" text-anchor="middle" font-size="13" font-weight="700" fill="var(--text-primary)">${nd.id}</text>
          ${nd.id === 0 ? `<text x="${nd.x}" y="${nd.y - 28}" text-anchor="middle" font-size="11" fill="var(--win)" font-weight="700">HOLE</text>` : ""}
          ${hasM ? `<text x="${nd.x - 16}" y="${nd.y + 36}" font-size="12" font-weight="700" fill="var(--accent)">🐭M</text>` : ""}
          ${hasC ? `<text x="${nd.x + 8}" y="${nd.y + 36}" font-size="12" font-weight="700" fill="var(--lose)">🐱C</text>` : ""}
        </g>
      `;
    }).join("");

    svg.innerHTML = edgeHtml + nodeHtml;

    svg.querySelectorAll(".cm-node").forEach((el) => {
      const handleSelect = (ev) => {
        const id = Number(el.dataset.id);
        if (ev.shiftKey || placeTarget === "cat") {
          if (id !== 0) catPos = id;
        } else {
          mousePos = id;
        }
        render();
      };
      el.addEventListener("click", handleSelect);
      el.addEventListener("keydown", (ev) => {
        if (ev.key === "Enter" || ev.key === " ") {
          ev.preventDefault();
          handleSelect(ev);
        }
      });
    });

    // Outcome badge from absolute Mouse vs Cat perspective
    let badgeHtml = `<span class="badge state-draw">⏳ DRAW / 未确定或成环平局</span>`;
    if (out !== 0) {
      const mouseWins = (t === 0 && out === 1) || (t === 1 && out === -1);
      badgeHtml = mouseWins
        ? `<span class="badge state-win">✓ MOUSE WIN (老鼠胜)</span>`
        : `<span class="badge state-lose">✕ CAT WIN (猫胜)</span>`;
    }

    const fixedCount = sim.outcome.reduce((acc, v) => acc + (v !== 0 ? 1 : 0), 0);
    const finished = sim.qHead >= sim.queue.length;
    stepBtn.disabled = finished;
    runBtn.disabled = finished;
    if (playBtn) playBtn.disabled = finished;
    if (finished) stopPlay();

    inspector.innerHTML = `
      <div class="btn-group" style="margin-block-end:0.75rem;">
        <button type="button" class="btn ${placeTarget === "mouse" ? "primary" : ""}" id="cm-pick-m">点击放置：🐭 Mouse</button>
        <button type="button" class="btn ${placeTarget === "cat" ? "primary" : ""}" id="cm-pick-c">点击放置：🐱 Cat</button>
      </div>
      <div style="margin-block-end:0.55rem;">${badgeHtml}</div>
      <dl class="metric-grid">
        <dt>观察状态</dt><dd><code>(M=${mousePos}, C=${catPos}, turn=${t === 0 ? "Mouse" : "Cat"})</code></dd>
        <dt>剩余出度</dt><dd><code>outdeg = ${sim.outdeg[sid]}</code></dd>
        <dt>终局步数</dt><dd><code>end_turn = ${sim.endTurn[sid] >= 0 ? sim.endTurn[sid] : "∞ (Draw)"}</code></dd>
        <dt>最优策略</dt><dd><code>${bestTargetNode >= 0 ? (t === 0 ? `Mouse → ${bestTargetNode}` : `Cat → ${bestTargetNode}`) : "无（终局或兜圈）"}</code></dd>
      </dl>
      <hr style="border:0;border-block-start:1px solid var(--border-subtle);margin-block:0.75rem;">
      <p style="font-size:0.83rem;color:var(--text-secondary);margin:0;">
        <strong>逆推进度：</strong> 已弹出 ${sim.stepsDone} / 队列共 ${sim.queue.length} · 已定型状态 ${fixedCount} / ${sim.S} ${finished ? "<strong>（已全部收敛！）</strong>" : ""}<br>
        ${sim.lastEvent}
      </p>
    `;

    document.getElementById("cm-pick-m")?.addEventListener("click", () => { placeTarget = "mouse"; render(); });
    document.getElementById("cm-pick-c")?.addEventListener("click", () => { placeTarget = "cat"; render(); });
  }

  function resetAll() {
    stopPlay();
    const preset = PRESETS[currentKey];
    mousePos = preset.defaultM;
    catPos = preset.defaultC;
    sim = buildSim(preset);
    render();
  }

  presetSel.addEventListener("change", () => { currentKey = presetSel.value; resetAll(); });
  turnSel.addEventListener("change", render);
  stepBtn.addEventListener("click", () => { stopPlay(); stepOne(); render(); });
  playBtn?.addEventListener("click", () => {
    if (playTimer) {
      stopPlay();
      return;
    }
    playBtn.textContent = "暂停 ⏸";
    playTimer = setInterval(() => {
      if (!document.getElementById("cm-svg")) { stopPlay(); return; }
      const ok = stepOne();
      render();
      if (!ok) stopPlay();
    }, 180);
  });
  runBtn.addEventListener("click", () => { stopPlay(); while (stepOne()) {} render(); });
  resetBtn.addEventListener("click", resetAll);

  resetAll();
  return stopPlay;
}

/* ============================================================
 * LAB 2: Nimber F_{2^64} Field Calculator & Turning Corners
 * ============================================================ */
function initNimberLab() {
  const calcBtn = document.getElementById("nim-calc");
  const outEl = document.getElementById("nim-output");
  const tableWrap = document.getElementById("nim-table-wrap");
  if (!calcBtn || !outEl || !tableWrap) return;

  const small = Array.from({ length: 256 }, () => new BigUint64Array(256));
  const precalc = Array.from({ length: 8 }, () =>
    Array.from({ length: 8 }, () => new BigUint64Array(256))
  );

  function recMul(x, y) {
    if (x === 0n || y === 0n) return 0n;
    if (x < y) [x, y] = [y, x];
    if (y === 1n) return x;
    for (let shift = 32n; ; shift >>= 1n) {
      const mask = (1n << shift) - 1n;
      if (y >> shift) {
        const v00 = recMul(x & mask, y & mask);
        const v01 = recMul(x & mask, y >> shift);
        const v10 = recMul(x >> shift, y & mask);
        const v11 = recMul(x >> shift, y >> shift);
        return v00 ^ ((v01 ^ v10 ^ v11) << shift) ^ recMul(v11, 1n << (shift - 1n));
      } else if (x >> shift) {
        return (recMul(x >> shift, y) << shift) ^ recMul(x & mask, y);
      }
    }
  }

  for (let i = 0; i < 256; i++) {
    for (let j = 0; j < 256; j++) small[i][j] = recMul(BigInt(i), BigInt(j));
  }
  for (let d = 0; d < 8; d++) {
    for (let e = 0; e < 8; e++) {
      const p = recMul(1n << BigInt(8 * d), 1n << BigInt(8 * e));
      for (let i = 0; i < 256; i++) precalc[d][e][i] = recMul(p, BigInt(i));
    }
  }

  function nimMul(x, y) {
    let ret = 0n;
    for (let d = 0; d < 8; d++) {
      const a = Number((x >> BigInt(d * 8)) & 255n);
      if (!a) continue;
      for (let e = 0; e < 8; e++) {
        const b = Number((y >> BigInt(e * 8)) & 255n);
        if (!b) continue;
        ret ^= precalc[d][e][Number(small[a][b])];
      }
    }
    return ret;
  }

  function nimPow(base, exp) {
    let res = 1n, b = base;
    while (exp > 0n) {
      if (exp & 1n) res = nimMul(res, b);
      b = nimMul(b, b);
      exp >>= 1n;
    }
    return res;
  }

  // Linear basis for x^2 + x = a
  const basisX = new BigUint64Array(63);
  const basisWay = new BigUint64Array(63);
  for (let i = 0; i < 63; i++) {
    const w = 1n << BigInt(i + 1);
    let val = nimMul(w, w) ^ w;
    let way = w;
    for (let b = 62; b >= 0; b--) {
      if (!((val >> BigInt(b)) & 1n)) continue;
      if (basisX[b] !== 0n) {
        val ^= basisX[b];
        way ^= basisWay[b];
      } else {
        basisX[b] = val;
        basisWay[b] = way;
        break;
      }
    }
  }

  function solveQuad(a) {
    if ((a >> 63n) & 1n) return null;
    let rem = a, x = 0n;
    for (let b = 62; b >= 0; b--) {
      if ((rem >> BigInt(b)) & 1n) {
        rem ^= basisX[b];
        x ^= basisWay[b];
      }
    }
    return [x, x ^ 1n];
  }

  function parseBig(str) {
    const s = str.trim();
    const v = BigInt(s);
    if (v < 0n || v >= (1n << 64n)) throw new Error("需在 [0, 2^64 - 1] 范围内");
    return v;
  }

  function compute() {
    try {
      const a = parseBig(document.getElementById("nim-a").value);
      const b = parseBig(document.getElementById("nim-b").value);
      const sum = a ^ b;
      const prod = nimMul(a, b);
      const invA = a === 0n ? "不存在 (a=0)" : nimPow(a, (1n << 64n) - 2n).toString();
      const sqrtA = nimPow(a, 1n << 63n);
      const q = solveQuad(a);
      const qStr = q ? `{ ${q[0]}, ${q[1]} }` : "无解（topbit(a) = 1，Trace ≠ 0）";

      outEl.innerHTML = `
        <p><code>a ⊕ b</code> = <code>${sum}</code> &nbsp;|&nbsp; <code>a ⊗ b</code> = <code>${prod}</code></p>
        <p><code>a⁻¹</code> = <code>${invA}</code> &nbsp;|&nbsp; <code>√a</code> = <code>${sqrtA}</code></p>
        <p>方程 <code>x² ⊕ x = a</code> 的解：<code>${qStr}</code></p>
      `;
    } catch (e) {
      outEl.innerHTML = `<span class="badge state-lose">输入错误：${e.message}</span>`;
    }
  }

  // Render 16x16 Turning Corners SG matrix
  let gridHtml = `<div class="matrix-grid" style="grid-template-columns: repeat(17, minmax(2.1rem, 1fr));">`;
  gridHtml += `<div class="matrix-cell" style="font-weight:700;background:var(--bg-elevated)">⊗</div>`;
  for (let j = 0; j < 16; j++) {
    gridHtml += `<div class="matrix-cell" style="font-weight:700;background:var(--bg-elevated)">${j}</div>`;
  }
  for (let i = 0; i < 16; i++) {
    gridHtml += `<div class="matrix-cell" style="font-weight:700;background:var(--bg-elevated)">${i}</div>`;
    for (let j = 0; j < 16; j++) {
      const val = Number(small[i][j]);
      const bg = val === 0 ? "var(--lose-bg)" : "var(--bg-surface)";
      gridHtml += `<div class="matrix-cell" style="background:${bg}">${val}</div>`;
    }
  }
  gridHtml += `</div>`;
  tableWrap.innerHTML = gridHtml;

  calcBtn.addEventListener("click", compute);
  compute();
}

/* ============================================================
 * LAB 3: Surreal Numbers {L | R} & Hackenbush Interactive Tree
 * ============================================================ */
function initHackenbushLab() {
  const evalBtn = document.getElementById("sur-eval");
  const surOut = document.getElementById("sur-output");
  const hbSvg = document.getElementById("hb-svg");
  const hbReset = document.getElementById("hb-reset");
  const hbStatus = document.getElementById("hb-status");
  if (!evalBtn || !hbSvg) return;

  function parseFrac(token) {
    const s = token.trim();
    if (!s) return null;
    if (s.includes("/")) {
      const [p, q] = s.split("/").map(Number);
      if (!Number.isFinite(p) || !Number.isFinite(q) || q === 0) throw new Error(`非法分数: ${s}`);
      return p / q;
    }
    const v = Number(s);
    if (!Number.isFinite(v)) throw new Error(`非法数字: ${s}`);
    return v;
  }

  function simplestBetween(l, r) {
    if (l === -Infinity && r === Infinity) return { num: 0, den: 1, str: "0" };
    // Try integers first closest to 0
    const loInt = l === -Infinity ? -1e9 : Math.floor(l) + 1;
    const hiInt = r === Infinity ? 1e9 : Math.ceil(r) - 1;
    if (loInt <= hiInt) {
      let best = 0;
      if (loInt <= 0 && 0 <= hiInt) best = 0;
      else if (loInt > 0) best = loInt;
      else best = hiInt;
      return { num: best, den: 1, str: `${best}` };
    }
    // Search smallest power of 2 denominator
    for (let k = 1; k <= 20; k++) {
      const den = 1 << k;
      const mMin = Math.floor(l * den) + 1;
      const mMax = Math.ceil(r * den) - 1;
      if (mMin <= mMax) {
        return { num: mMin, den, str: `${mMin}/${den}` };
      }
    }
    return { num: (l + r) / 2, den: 1, str: ((l + r) / 2).toFixed(4) };
  }

  function evalSurreal() {
    try {
      const lList = document.getElementById("sur-l").value.split(",").map(parseFrac).filter((x) => x !== null);
      const rList = document.getElementById("sur-r").value.split(",").map(parseFrac).filter((x) => x !== null);
      const L = lList.length ? Math.max(...lList) : -Infinity;
      const R = rList.length ? Math.min(...rList) : Infinity;

      if (L < R) {
        const s = simplestBetween(L, R);
        const cls = s.num > 0 ? "L (Left 必胜)" : s.num < 0 ? "R (Right 必胜)" : "P (后手必胜)";
        surOut.innerHTML = `
          <p><strong>Simplicity Rule 结果：</strong> <code>${s.str}</code>（≈ ${s.num / s.den}）</p>
          <p><strong>结局类：</strong> <span class="badge level-adv">${cls}</span></p>
        `;
      } else if (L === R) {
        surOut.innerHTML = `
          <p><strong>相等边界 ($L = R = ${L}$)：</strong> 生成带 $*$ 项：<code>${L === 0 ? "*" : `${L} + *`}</code></p>
          <p><strong>结局类：</strong> <span class="badge state-draw">${L > 0 ? "L (Left 必胜)" : L < 0 ? "R (Right 必胜)" : "N (先手必胜)"}</span></p>
        `;
      } else {
        const mean = (L + R) / 2;
        const temp = (L - R) / 2;
        surOut.innerHTML = `
          <p><strong>热博弈 Switch：</strong> <code>{ ${L} | ${R} } = ${mean} ± ${temp}</code></p>
          <p><strong>均值 $u$：</strong> <code>${mean}</code> · <strong>温度 $t(G)$：</strong> <code>${temp}</code>（多个开关并存时优先抢高温）</p>
        `;
      }
    } catch (e) {
      surOut.innerHTML = `<span class="badge state-lose">${e.message}</span>`;
    }
  }
  evalBtn.addEventListener("click", evalSurreal);
  evalSurreal();

  // Interactive Blue-Red-Green Hackenbush Tree
  const DEFAULT_NODES = [
    { id: 0, x: 240, y: 215, ground: true },
    { id: 1, x: 140, y: 145 },
    { id: 2, x: 340, y: 145 },
    { id: 3, x: 95,  y: 75 },
    { id: 4, x: 185, y: 75 },
    { id: 5, x: 300, y: 75 },
    { id: 6, x: 385, y: 75 }
  ];
  const DEFAULT_EDGES = [
    { id: 0, u: 0, v: 1, color: "L" }, // Blue
    { id: 1, u: 1, v: 3, color: "R" }, // Red -> 1 + (-1/2)? Wait: Blue-then-Red is 1/2!
    { id: 2, u: 1, v: 4, color: "G" }, // Green
    { id: 3, u: 0, v: 2, color: "R" }, // Red
    { id: 4, u: 2, v: 5, color: "L" }, // Blue
    { id: 5, u: 2, v: 6, color: "G" }  // Green
  ];

  let activeEdges = [];

  function pruneDisconnected(edges) {
    const adj = new Map();
    for (const e of edges) {
      if (!adj.has(e.u)) adj.set(e.u, []);
      if (!adj.has(e.v)) adj.set(e.v, []);
      adj.get(e.u).push(e.v);
      adj.get(e.v).push(e.u);
    }
    const vis = new Set([0]);
    const q = [0];
    while (q.length) {
      const u = q.shift();
      for (const v of (adj.get(u) || [])) {
        if (!vis.has(v)) { vis.add(v); q.push(v); }
      }
    }
    return edges.filter((e) => vis.has(e.u) && vis.has(e.v));
  }

  // Exact recursive evaluator for small Hackenbush (Number + Star + Switch)
  const memo = new Map();
  function solveHB(edges) {
    const key = edges.map((e) => e.id).sort((a, b) => a - b).join(",");
    if (memo.has(key)) return memo.get(key);
    if (edges.length === 0) return { val: 0, star: 0, text: "0", cls: "P (后手必胜)" };

    const leftOps = [], rightOps = [];
    for (let i = 0; i < edges.length; i++) {
      const e = edges[i];
      const next = pruneDisconnected(edges.filter((_, idx) => idx !== i));
      const res = solveHB(next);
      if (e.color === "L" || e.color === "G") leftOps.push(res);
      if (e.color === "R" || e.color === "G") rightOps.push(res);
    }

    // Try NumberAndStar exact evaluation
    let xl = -Infinity, xr = Infinity;
    let lb = [], rb = [];
    for (const t of leftOps) {
      if (t.val === null) { xl = null; break; }
      if (t.val > xl) { xl = t.val; lb = []; }
      if (t.val === xl) lb.push(t.star);
    }
    for (const t of rightOps) {
      if (t.val === null) { xr = null; break; }
      if (t.val < xr) { xr = t.val; rb = []; }
      if (t.val === xr) rb.push(t.star);
    }
    const mex = (arr) => {
      const s = new Set(arr);
      let m = 0;
      while (s.has(m)) m++;
      return m;
    };

    let ans;
    if (xl !== null && xr !== null && xl < xr) {
      const s = simplestBetween(xl, xr);
      const v = s.num / s.den;
      const cls = v > 0 ? "L (Left 必胜)" : v < 0 ? "R (Right 必胜)" : "P (后手必胜)";
      ans = { val: v, star: 0, text: s.str, cls };
    } else if (xl !== null && xr !== null && xl === xr && mex(lb) === mex(rb)) {
      const st = mex(lb);
      const str = xl === 0 ? (st ? `*${st}` : "0") : (st ? `${xl} + *${st}` : `${xl}`);
      const cls = xl > 0 ? "L (Left 必胜)" : xl < 0 ? "R (Right 必胜)" : (st ? "N (先手必胜)" : "P (后手必胜)");
      ans = { val: xl, star: st, text: str, cls };
    } else {
      // Exact minimax outcome check
      const lWins = leftOps.some((o) => o.cls.startsWith("L") || o.cls.startsWith("P"));
      const rWins = rightOps.some((o) => o.cls.startsWith("R") || o.cls.startsWith("P"));
      const cls = lWins && rWins ? "N (先手必胜)" : lWins ? "L (Left 必胜)" : rWins ? "R (Right 必胜)" : "P (后手必胜)";
      ans = { val: null, star: 0, text: "Switch / 复合温度局", cls };
    }
    memo.set(key, ans);
    return ans;
  }

  function renderHB() {
    const colorMap = { L: "var(--accent)", R: "var(--lose)", G: "var(--win)" };
    const labelMap = { L: "蓝(L)", R: "红(R)", G: "绿(L/R)" };
    const groundLine = `<line x1="40" y1="215" x2="440" y2="215" stroke="var(--text-secondary)" stroke-width="4" stroke-dasharray="8 4" />`;

    const edgesHtml = activeEdges.map((e) => {
      const u = DEFAULT_NODES[e.u], v = DEFAULT_NODES[e.v];
      const mx = (u.x + v.x) / 2, my = (u.y + v.y) / 2;
      return `
        <g class="hb-edge" data-eid="${e.id}" style="cursor:pointer" tabindex="0" role="button" aria-label="删除${labelMap[e.color]}边">
          <line x1="${u.x}" y1="${u.y}" x2="${v.x}" y2="${v.y}" stroke="${colorMap[e.color]}" stroke-width="6" stroke-linecap="round" />
          <circle cx="${mx}" cy="${my}" r="10" fill="var(--bg-surface)" stroke="${colorMap[e.color]}" stroke-width="2" />
          <text x="${mx}" y="${my + 3.5}" text-anchor="middle" font-size="10" font-weight="700" fill="${colorMap[e.color]}">${e.color}</text>
        </g>
      `;
    }).join("");

    const nodesHtml = DEFAULT_NODES.map((nd) => `
      <circle cx="${nd.x}" cy="${nd.y}" r="${nd.ground ? 9 : 6}" fill="${nd.ground ? "var(--text-primary)" : "var(--bg-surface)"}" stroke="var(--text-primary)" stroke-width="2" />
    `).join("");

    hbSvg.innerHTML = groundLine + edgesHtml + nodesHtml;
    hbSvg.querySelectorAll(".hb-edge").forEach((el) => {
      const del = () => {
        const eid = Number(el.dataset.eid);
        activeEdges = pruneDisconnected(activeEdges.filter((e) => e.id !== eid));
        renderHB();
      };
      el.addEventListener("click", del);
      el.addEventListener("keydown", (ev) => {
        if (ev.key === "Enter" || ev.key === " ") { ev.preventDefault(); del(); }
      });
    });

    const res = solveHB(activeEdges);
    hbStatus.textContent = `当前局面值: ${res.text} ｜ 结局类: ${res.cls}`;
  }

  hbReset.addEventListener("click", () => {
    activeEdges = DEFAULT_EDGES.map((e) => ({ ...e }));
    renderHB();
  });
  activeEdges = DEFAULT_EDGES.map((e) => ({ ...e }));
  renderHB();
}

/* ============================================================
 * LAB 4: SG Period Detector & Moore's Nim_k Checker
 * ============================================================ */
function initSgMooreLab() {
  const sgBtn = document.getElementById("sg-detect-btn");
  const sgOut = document.getElementById("sg-period-out");
  const mooreBtn = document.getElementById("moore-check-btn");
  const mooreOut = document.getElementById("moore-out");
  if (!sgBtn || !mooreBtn) return;

  function runSgPeriod() {
    try {
      const moves = document
        .getElementById("sg-sub-set")
        .value.split(",")
        .map((x) => parseInt(x.trim(), 10))
        .filter((x) => Number.isInteger(x) && x > 0);
      if (moves.length === 0) throw new Error("请输入至少一个正整数步长");

      const N = 48;
      const sg = new Array(N).fill(0);
      for (let i = 1; i < N; i++) {
        const s = new Set();
        for (const d of moves) if (i >= d) s.add(sg[i - d]);
        let m = 0;
        while (s.has(m)) m++;
        sg[i] = m;
      }

      // Detect period
      let mu = N, lam = 0;
      const checkLen = 12;
      for (let p = 1; p <= Math.floor(N / 2); p++) {
        let ok = true;
        for (let i = N - 1; i >= N - checkLen - p && i - p >= 0; i--) {
          if (sg[i] !== sg[i - p]) { ok = false; break; }
        }
        if (ok) {
          mu = N - p;
          while (mu > 0 && sg[mu - 1] === sg[mu - 1 + p]) mu--;
          lam = p;
          break;
        }
      }

      const cells = sg
        .slice(0, 28)
        .map((v, i) => {
          const isZero = v === 0;
          const bg = isZero ? "var(--lose-bg)" : "var(--bg-surface)";
          const fg = isZero ? "var(--lose)" : "var(--text-primary)";
          return `<div class="matrix-cell" style="background:${bg};color:${fg}" title="n=${i}">${v}</div>`;
        })
        .join("");

      sgOut.innerHTML = `
        <p><strong>探测结果：</strong> ${lam > 0 ? `起始前周期 <code>μ = ${mu}</code>，最小周期 <code>λ = ${lam}</code>` : "前 48 项暂未发现稳定周期"}</p>
        <p style="font-size:0.84rem;color:var(--text-secondary)">前 28 项 SG(0..27)（红底表示 P-态 SG=0）：</p>
        <div class="matrix-grid" style="grid-template-columns: repeat(14, minmax(1.9rem, 1fr));">${cells}</div>
      `;
    } catch (e) {
      sgOut.innerHTML = `<span class="badge state-lose">${e.message}</span>`;
    }
  }

  function runMooreCheck() {
    try {
      const piles = document
        .getElementById("moore-piles")
        .value.split(",")
        .map((x) => parseInt(x.trim(), 10))
        .filter((x) => Number.isInteger(x) && x >= 0);
      const k = parseInt(document.getElementById("moore-k").value, 10);
      if (piles.length === 0) throw new Error("请输入至少一个石子堆");
      if (!Number.isInteger(k) || k < 1) throw new Error("k 必须为正整数");

      const maxVal = Math.max(1, ...piles);
      const bits = Math.max(4, Math.floor(Math.log2(maxVal)) + 1);
      const colSums = new Array(bits).fill(0);
      for (const x of piles) {
        for (let b = 0; b < bits; b++) {
          if ((x >> b) & 1) colSums[b]++;
        }
      }
      const isLosing = colSums.every((c) => c % (k + 1) === 0);
      const modStr = [...colSums].reverse().map((c) => c % (k + 1)).join(" ");
      const sumStr = [...colSums].reverse().join(" ");

      mooreOut.innerHTML = `
        <p>${isLosing ? `<span class="badge state-lose">P-态（先手必败）</span>` : `<span class="badge state-win">N-态（先手必胜）</span>`}</p>
        <p><strong>二进制各列 1 的个数（高位→低位）：</strong> <code>${sumStr}</code></p>
        <p><strong>模 k+1 (${k + 1}) 余数：</strong> <code>${modStr}</code></p>
      `;
    } catch (e) {
      mooreOut.innerHTML = `<span class="badge state-lose">${e.message}</span>`;
    }
  }

  sgBtn.addEventListener("click", runSgPeriod);
  mooreBtn.addEventListener("click", runMooreCheck);
  runSgPeriod();
  runMooreCheck();
}

/* ============================================================
 * LAB 5: 2x2 Bimatrix Nash & 3-Player Shapley / Core Explorer
 * ============================================================ */
function initNashShapleyLab() {
  const nashBtn = document.getElementById("nash-solve-btn");
  const nashPreset = document.getElementById("nash-preset");
  const nashOut = document.getElementById("nash-out");
  const shapBtn = document.getElementById("shapley-solve-btn");
  const shapPreset = document.getElementById("shapley-preset");
  const shapOut = document.getElementById("shapley-out");
  if (!nashBtn || !shapBtn) return;

  const BIMATRIX_PRESETS = {
    bos: [2, 1, 0, 0, 0, 0, 1, 2],      // Battle of Sexes
    pd: [3, 3, 0, 5, 5, 0, 1, 1],       // Prisoner's Dilemma
    chicken: [0, 0, -1, 1, 1, -1, -5, -5]
  };
  const SHAPLEY_PRESETS = {
    glove: [0, 0, 0, 1, 1, 0, 1],       // P1 left, P2/P3 right
    airport: [1, 2, 3, 2, 3, 3, 3],     // Cost / value dual or runway
    majority: [0, 0, 0, 1, 1, 1, 1]     // Simple 3-way majority vote
  };

  const setN = (id, v) => { const el = document.getElementById(id); if (el) el.value = String(v); };
  const getN = (id) => parseFloat(document.getElementById(id)?.value ?? "0");

  nashPreset?.addEventListener("change", () => {
    const arr = BIMATRIX_PRESETS[nashPreset.value];
    if (!arr) return;
    ["n-a00", "n-b00", "n-a01", "n-b01", "n-a10", "n-b10", "n-a11", "n-b11"].forEach((id, i) => setN(id, arr[i]));
    runNash();
  });

  shapPreset?.addEventListener("change", () => {
    const arr = SHAPLEY_PRESETS[shapPreset.value];
    if (!arr) return;
    ["sh-1", "sh-2", "sh-3", "sh-12", "sh-13", "sh-23", "sh-123"].forEach((id, i) => setN(id, arr[i]));
    runShapley();
  });

  function solve2x2ZeroSum(m) {
    const [[a, b], [c, d]] = m;
    // Saddle check
    const r0 = Math.min(a, b), r1 = Math.min(c, d);
    const c0 = Math.max(a, c), c1 = Math.max(b, d);
    if (Math.max(r0, r1) >= Math.min(c0, c1) - 1e-9) return Math.max(r0, r1);
    const den = a - b - c + d;
    if (Math.abs(den) < 1e-12) return Math.max(r0, r1);
    return (a * d - b * c) / den;
  }

  function runNash() {
    try {
      const A = [[getN("n-a00"), getN("n-a01")], [getN("n-a10"), getN("n-a11")]];
      const B = [[getN("n-b00"), getN("n-b01")], [getN("n-b10"), getN("n-b11")]];
      const eps = 1e-9;
      const pse = [];
      for (let i = 0; i < 2; i++) {
        for (let j = 0; j < 2; j++) {
          if (A[i][j] + eps >= A[1 - i][j] && B[i][j] + eps >= B[i][1 - j]) {
            pse.push(`(行${i + 1}, 列${j + 1}) → (${A[i][j]}, ${B[i][j]})`);
          }
        }
      }
      const s1 = solve2x2ZeroSum(A);
      const s2 = solve2x2ZeroSum([[B[0][0], B[1][0]], [B[0][1], B[1][1]]]);

      // Strict mixed equilibrium via indifference on B for p, on A for q
      let mixedStr = "无内部完全混合均衡";
      const dB = B[0][0] - B[0][1] - B[1][0] + B[1][1];
      const dA = A[0][0] - A[1][0] - A[0][1] + A[1][1];
      if (Math.abs(dB) > 1e-9 && Math.abs(dA) > 1e-9) {
        const p0 = (B[1][1] - B[1][0]) / dB;
        const q0 = (A[1][1] - A[0][1]) / dA;
        if (p0 > eps && p0 < 1 - eps && q0 > eps && q0 < 1 - eps) {
          const u1 = p0 * (q0 * A[0][0] + (1 - q0) * A[0][1]) + (1 - p0) * (q0 * A[1][0] + (1 - q0) * A[1][1]);
          const u2 = p0 * (q0 * B[0][0] + (1 - q0) * B[0][1]) + (1 - p0) * (q0 * B[1][0] + (1 - q0) * B[1][1]);
          mixedStr = `p=(${p0.toFixed(3)}, ${(1 - p0).toFixed(3)}), q=(${q0.toFixed(3)}, ${(1 - q0).toFixed(3)}), 收益=(${u1.toFixed(3)}, ${u2.toFixed(3)})`;
        }
      }
      nashOut.innerHTML = `
        <p><strong>安全水平（Maximin）：</strong> 玩家1 = <code>${s1.toFixed(3)}</code>，玩家2 = <code>${s2.toFixed(3)}</code></p>
        <p><strong>纯策略 Nash 均衡 (PSE)：</strong> ${pse.length ? pse.map((x) => `<code>${x}</code>`).join(" , ") : "无纯策略均衡"}</p>
        <p><strong>非退化混合 Nash 均衡：</strong> <code>${mixedStr}</code></p>
      `;
    } catch (e) {
      nashOut.innerHTML = `<span class="badge state-lose">${e.message}</span>`;
    }
  }

  function runShapley() {
    try {
      const v = {
        0: 0,
        1: getN("sh-1"),
        2: getN("sh-2"),
        4: getN("sh-3"),
        3: getN("sh-12"),
        5: getN("sh-13"),
        6: getN("sh-23"),
        7: getN("sh-123")
      };
      const fact = [1, 1, 2, 6];
      const phi = [0, 0, 0];
      for (let mask = 0; mask < 8; mask++) {
        let sz = 0;
        for (let b = 0; b < 3; b++) if ((mask >> b) & 1) sz++;
        const w = (fact[sz] * fact[2 - sz]) / fact[3];
        for (let i = 0; i < 3; i++) {
          if ((mask >> i) & 1) continue;
          phi[i] += w * (v[mask | (1 << i)] - v[mask]);
        }
      }
      const inCorePhi =
        phi[0] + 1e-7 >= v[1] &&
        phi[1] + 1e-7 >= v[2] &&
        phi[2] + 1e-7 >= v[4] &&
        phi[0] + phi[1] + 1e-7 >= v[3] &&
        phi[0] + phi[2] + 1e-7 >= v[5] &&
        phi[1] + phi[2] + 1e-7 >= v[6];
      // Bondareva-Shapley 3-player Core non-emptiness check:
      // sum v({i}) <= v(N), v({i})+v(N\i) <= v(N), and 0.5*(v(12)+v(13)+v(23)) <= v(N)
      const coreNonEmpty =
        v[1] + v[2] + v[4] <= v[7] + 1e-7 &&
        v[1] + v[6] <= v[7] + 1e-7 &&
        v[2] + v[5] <= v[7] + 1e-7 &&
        v[4] + v[3] <= v[7] + 1e-7 &&
        0.5 * (v[3] + v[5] + v[6]) <= v[7] + 1e-7;

      shapOut.innerHTML = `
        <p><strong>Shapley Value 分配：</strong> <code>(${phi.map((x) => x.toFixed(4)).join(", ")})</code>（总和 = <code>${(phi[0] + phi[1] + phi[2]).toFixed(3)}</code>）</p>
        <p><strong>Core 非空性（Bondareva–Shapley）：</strong> ${
          coreNonEmpty
            ? `<span class="badge state-win">Core 非空</span>`
            : `<span class="badge state-lose">Core 为空（必有联盟想反叛）</span>`
        } &nbsp; Shapley 点是否在 Core 内：<code>${inCorePhi ? "是" : "否"}</code></p>
      `;
    } catch (e) {
      shapOut.innerHTML = `<span class="badge state-lose">${e.message}</span>`;
    }
  }

  nashBtn.addEventListener("click", runNash);
  shapBtn.addEventListener("click", runShapley);
  runNash();
  runShapley();
}
