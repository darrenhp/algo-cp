// Lab 7: Omnibus Interactive Sandbox — Penney's Ante, Ulam-Renyi Liar Search, k-Cops & Robber

function esc(s) {
  return String(s).replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;").replace(/"/g, "&quot;");
}

function gcdBig(a, b) {
  a = a < 0n ? -a : a;
  b = b < 0n ? -b : b;
  while (b !== 0n) {
    const t = a % b;
    a = b;
    b = t;
  }
  return a;
}

// -----------------------------------------------------------------------------
// 7A. Penney's Ante (Conway-Li Leading Number Algorithm + Monte Carlo)
// -----------------------------------------------------------------------------

function penneyCorrBig(X, Y) {
  const lim = Math.min(X.length, Y.length);
  let sum = 0n;
  for (let m = 1; m <= lim; ++m) {
    if (X.slice(X.length - m) === Y.slice(0, m)) {
      sum += (1n << BigInt(m));
    }
  }
  return sum;
}

function penneyExactProb(A, B) {
  if (!A || !B || A === B) return { valid: false };
  if (B.includes(A)) {
    return { valid: true, num: 0n, den: 1n, prob: 0, cAA: penneyCorrBig(A, A), cBB: penneyCorrBig(B, B), cAB: 0n, cBA: 0n, note: "A 是 B 的连续子串（A 必先出现或同时完成）" };
  }
  if (A.includes(B)) {
    return { valid: true, num: 1n, den: 1n, prob: 1, cAA: penneyCorrBig(A, A), cBB: penneyCorrBig(B, B), cAB: 0n, cBA: 0n, note: "B 是 A 的连续子串（B 必先出现）" };
  }
  const cAA = penneyCorrBig(A, A);
  const cBB = penneyCorrBig(B, B);
  const cAB = penneyCorrBig(A, B);
  const cBA = penneyCorrBig(B, A);
  const num0 = cAA - cAB;
  const den0 = cAA + cBB - cAB - cBA;
  const g = gcdBig(num0, den0);
  const num = num0 / g;
  const den = den0 / g;
  const prob = Number(num) / Number(den);
  return { valid: true, num, den, prob, cAA, cBB, cAB, cBA, note: "" };
}

function penneyOptimalCounter(A) {
  if (A.length < 3) return A[0] === "H" ? "T" : "H";
  const flip = A[1] === "H" ? "T" : "H";
  return flip + A.slice(0, A.length - 1);
}

// -----------------------------------------------------------------------------
// 7B. Ulam-Renyi k-Liar Game (Exact BigInt Binomial Chip Potential)
// -----------------------------------------------------------------------------

function chipWeightBig(rem, lies) {
  if (lies < 0) return 0n;
  if (rem === 0) return 1n;
  if (lies >= rem) return 1n << BigInt(rem);
  let sum = 0n, c = 1n;
  for (let j = 0; j <= lies; ++j) {
    sum += c;
    c = (c * BigInt(rem - j)) / BigInt(j + 1);
  }
  return sum;
}

function chooseBalancedSplit(cnt, rem) {
  const K = cnt.length - 1;
  const y = new Array(K + 1).fill(0);
  let alive = 0;
  for (const c of cnt) alive += c;
  if (alive === 2) {
    for (let b = K; b >= 0; --b) {
      if (cnt[b] > 0) {
        y[b] = 1;
        break;
      }
    }
    return y;
  }
  let yesPot = 0n, noPot = 0n;
  for (let b = K; b >= 0; --b) {
    if (cnt[b] === 0) continue;
    const cb = cnt[b];
    const wKeep = chipWeightBig(rem - 1, b);
    const wDrop = chipWeightBig(rem - 1, b - 1);
    const dw = wKeep - wDrop;
    const baseY = yesPot + BigInt(cb) * wDrop;
    const baseN = noPot + BigInt(cb) * wKeep;
    let take = Math.floor(cb / 2);
    if (dw > 0n) {
      if (baseN > baseY) {
        const est = (baseN - baseY + dw) / (2n * dw);
        take = est >= BigInt(cb) ? cb : Number(est);
      } else {
        take = 0;
      }
    }
    take = Math.max(0, Math.min(cb, take));
    const yAfter = (t) => yesPot + BigInt(t) * wKeep + BigInt(cb - t) * wDrop;
    const nAfter = (t) => noPot + BigInt(t) * wDrop + BigInt(cb - t) * wKeep;
    const maxBig = (a, b2) => (a > b2 ? a : b2);
    let bestMax = maxBig(yAfter(take), nAfter(take));
    for (const d of [-1, 1]) {
      const cand = take + d;
      if (cand >= 0 && cand <= cb) {
        const m = maxBig(yAfter(cand), nAfter(cand));
        if (m < bestMax) {
          bestMax = m;
          take = cand;
        }
      }
    }
    y[b] = take;
    yesPot = yAfter(take);
    noPot = nAfter(take);
  }
  return y;
}

function spencerVolumeBound(N, maxLies) {
  if (N <= 1) return 0;
  for (let q = 1; q <= 90; ++q) {
    if (BigInt(N) * chipWeightBig(q, maxLies) <= (1n << BigInt(q))) return q;
  }
  return 90;
}

function ulamMinQueries(N, maxLies) {
  if (N <= 1) return 0;
  if (N === 2) return 2 * maxLies + 1;
  let q = spencerVolumeBound(N, maxLies);
  const firstSplitOk = (cq) => {
    const y0 = Math.floor(N / 2);
    const n0 = N - y0;
    const wk = chipWeightBig(cq - 1, maxLies);
    const wd = chipWeightBig(cq - 1, maxLies - 1);
    const p1 = BigInt(y0) * wk + BigInt(n0) * wd;
    const p2 = BigInt(n0) * wk + BigInt(y0) * wd;
    const cap = 1n << BigInt(cq - 1);
    return p1 <= cap && p2 <= cap;
  };
  while (!firstSplitOk(q)) ++q;
  if (N <= 40 && maxLies <= 5) {
    const sim = (cnt, rem) => {
      let alive = 0;
      for (const c of cnt) alive += c;
      if (alive <= 1) return true;
      if (rem <= 0) return false;
      const y = chooseBalancedSplit(cnt, rem);
      const K = cnt.length - 1;
      const cy = new Array(K + 1).fill(0);
      const cn = new Array(K + 1).fill(0);
      for (let b = 0; b <= K; ++b) {
        cy[b] += y[b];
        if (b > 0) cy[b - 1] += cnt[b] - y[b];
        cn[b] += cnt[b] - y[b];
        if (b > 0) cn[b - 1] += y[b];
      }
      return sim(cy, rem - 1) && sim(cn, rem - 1);
    };
    const init = new Array(maxLies + 1).fill(0);
    init[maxLies] = N;
    while (!sim(init, q)) ++q;
  }
  return q;
}

// -----------------------------------------------------------------------------
// 7C. General k-Cops & Robber Level-Synchronous Retrograde Solver (k in {1, 2})
// -----------------------------------------------------------------------------

const COP_GRAPHS = {
  tree: {
    label: "Tree (8 点树 · 1 警必胜)",
    nodes: [
      { id: 0, x: 200, y: 40 },
      { id: 1, x: 115, y: 100 },
      { id: 2, x: 285, y: 100 },
      { id: 3, x: 60, y: 165 },
      { id: 4, x: 160, y: 165 },
      { id: 5, x: 245, y: 165 },
      { id: 6, x: 335, y: 165 },
      { id: 7, x: 245, y: 215 }
    ],
    edges: [[0,1],[0,2],[1,3],[1,4],[2,5],[2,6],[5,7]]
  },
  c5: {
    label: "C₅ 五元环 (1 警平 · 2 警必胜)",
    nodes: Array.from({ length: 5 }, (_, i) => {
      const a = -Math.PI / 2 + (2 * Math.PI * i) / 5;
      return { id: i, x: Math.round(200 + 82 * Math.cos(a)), y: Math.round(128 + 82 * Math.sin(a)) };
    }),
    edges: [[0,1],[1,2],[2,3],[3,4],[4,0]]
  },
  petersen: {
    label: "Petersen 图 (围长 5 · c(G)=3, 双警必败)",
    nodes: [
      ...Array.from({ length: 5 }, (_, i) => {
        const a = -Math.PI / 2 + (2 * Math.PI * i) / 5;
        return { id: i, x: Math.round(200 + 96 * Math.cos(a)), y: Math.round(128 + 96 * Math.sin(a)) };
      }),
      ...Array.from({ length: 5 }, (_, i) => {
        const a = -Math.PI / 2 + (2 * Math.PI * i) / 5;
        return { id: i + 5, x: Math.round(200 + 46 * Math.cos(a)), y: Math.round(128 + 46 * Math.sin(a)) };
      })
    ],
    edges: [
      [0,1],[1,2],[2,3],[3,4],[4,0],
      [0,5],[1,6],[2,7],[3,8],[4,9],
      [5,7],[7,9],[9,6],[6,8],[8,5]
    ]
  }
};

function solveCopsAndRobbers(graphKey, k) {
  const g = COP_GRAPHS[graphKey];
  const n = g.nodes.length;
  const adj = Array.from({ length: n }, (_, u) => [u]);
  for (const [u, v] of g.edges) {
    adj[u].push(v);
    adj[v].push(u);
  }
  const copStates = k === 1 ? n : n * n;
  const tot = copStates * n;
  const distC = new Int32Array(tot).fill(-1);
  const distR = new Int32Array(tot).fill(-1);
  const degR = new Int32Array(tot).fill(0);
  const encode = (c1, c2, r) => (k === 1 ? c1 : c1 * n + c2) * n + r;

  let curC = [], curR = [];
  for (let c1 = 0; c1 < n; ++c1) {
    const c2Lim = k === 1 ? 1 : n;
    for (let c2 = 0; c2 < c2Lim; ++c2) {
      for (let r = 0; r < n; ++r) {
        const s = encode(c1, c2, r);
        degR[s] = adj[r].length;
        if (c1 === r || (k === 2 && c2 === r)) {
          distC[s] = 0;
          distR[s] = 0;
          curC.push(s);
          curR.push(s);
        }
      }
    }
  }

  for (let d = 0; curC.length > 0 || curR.length > 0; ++d) {
    for (const s of curC) {
      const cid = Math.floor(s / n), r = s % n;
      const c1 = k === 1 ? cid : Math.floor(cid / n);
      const c2 = k === 1 ? 0 : cid % n;
      for (const pr of adj[r]) {
        const ps = encode(c1, c2, pr);
        if (distR[ps] !== -1) continue;
        if (--degR[ps] === 0) {
          distR[ps] = d;
          curR.push(ps);
        }
      }
    }
    curC = [];
    const nextC = [];
    for (const s of curR) {
      const cid = Math.floor(s / n), r = s % n;
      const c1 = k === 1 ? cid : Math.floor(cid / n);
      const c2 = k === 1 ? 0 : cid % n;
      for (const pc1 of adj[c1]) {
        if (k === 1) {
          const ps = encode(pc1, 0, r);
          if (distC[ps] === -1) {
            distC[ps] = d + 1;
            nextC.push(ps);
          }
        } else {
          for (const pc2 of adj[c2]) {
            const ps = encode(pc1, pc2, r);
            if (distC[ps] === -1) {
              distC[ps] = d + 1;
              nextC.push(ps);
            }
          }
        }
      }
    }
    curR = [];
    curC = nextC;
  }

  let bestStart = null;
  let bestWorst = 1e9;
  for (let c1 = 0; c1 < n; ++c1) {
    const c2Lim = k === 1 ? 1 : n;
    for (let c2 = 0; c2 < c2Lim; ++c2) {
      let worst = 0, ok = true;
      for (let r = 0; r < n; ++r) {
        const d = distC[encode(c1, c2, r)];
        if (d === -1) { ok = false; break; }
        if (d > worst) worst = d;
      }
      if (ok && worst < bestWorst) {
        bestWorst = worst;
        bestStart = k === 1 ? [c1] : [c1, c2];
      }
    }
  }
  return { n, k, adj, encode, distC, distR, bestStart, bestWorst };
}

// -----------------------------------------------------------------------------
// Main Lab 7 initializer
// -----------------------------------------------------------------------------

export function initOmnibusLab() {
  const root = document.getElementById("omnibus-lab");
  if (!root) return;

  root.innerHTML = `
    <div class="lab-shell">
      <div class="lab-tablist" role="tablist" aria-label="Omnibus 前沿博弈交互实验">
        <button type="button" class="lab-tab" id="tab-penney" role="tab" aria-selected="true" tabindex="0">7A · Penney's Ante 硬币领数</button>
        <button type="button" class="lab-tab" id="tab-ulam" role="tab" aria-selected="false" tabindex="-1">7B · Ulam–Rényi 谎言二分</button>
        <button type="button" class="lab-tab" id="tab-cops" role="tab" aria-selected="false" tabindex="-1">7C · 一般图 k-Cops 追逃</button>
      </div>

      <div id="panel-penney" role="tabpanel" aria-labelledby="tab-penney">
        <div class="lab-tabpanel-inner">
          <div class="lab-controls">
            <span class="control-pair">
              <label for="pn-preset">经典对决预设：</label>
              <select id="pn-preset" class="lab-select">
                <option value="HHT,THH">同长环: HHT vs THH (3/4)</option>
                <option value="HT,THH">不等长: HT vs THH (1/4)</option>
                <option value="HHH,THH">极端非对称: HHH vs THH (7/8)</option>
                <option value="HTT,THTH">不等长: HTT vs THTH (1/4)</option>
                <option value="HTHT,THTH">4位对抗: HTHT vs THTH (9/14)</option>
              </select>
            </span>
            <span class="control-pair">
              <label for="pn-a">先选 A：</label>
              <input id="pn-a" type="text" class="lab-input mono" value="HHT" maxlength="16" style="inline-size:6.5rem;text-transform:uppercase;">
            </span>
            <span class="control-pair">
              <label for="pn-b">后选 B：</label>
              <input id="pn-b" type="text" class="lab-input mono" value="THH" maxlength="16" style="inline-size:6.5rem;text-transform:uppercase;">
            </span>
            <button type="button" class="btn" id="pn-counter-btn">⚡ 自动反制 B</button>
            <button type="button" class="btn primary" id="pn-mc-btn">🎲 模拟 10,000 局</button>
          </div>
          <div id="pn-out" class="state-inspector" aria-live="polite"></div>
        </div>
      </div>

      <div id="panel-ulam" role="tabpanel" aria-labelledby="tab-ulam" hidden>
        <div class="lab-tabpanel-inner">
          <div class="lab-controls">
            <span class="control-pair">
              <label for="ul-n">区间 N：</label>
              <input id="ul-n" type="number" class="lab-input mono" value="12" min="2" max="1000000" style="inline-size:6rem;">
            </span>
            <span class="control-pair">
              <label for="ul-k">最多说谎 k：</label>
              <input id="ul-k" type="number" class="lab-input mono" value="1" min="0" max="4" style="inline-size:4rem;">
            </span>
            <button type="button" class="btn primary" id="ul-start-btn">启动平衡搜寻</button>
            <button type="button" class="btn" id="ul-yes-btn">答 YES</button>
            <button type="button" class="btn" id="ul-no-btn">答 NO</button>
            <button type="button" class="btn" id="ul-adv-btn">🤖 最坏对抗器一步</button>
          </div>
          <div id="ul-out" class="state-inspector" aria-live="polite"></div>
        </div>
      </div>

      <div id="panel-cops" role="tabpanel" aria-labelledby="tab-cops" hidden>
        <div class="lab-tabpanel-inner">
          <div class="lab-controls">
            <span class="control-pair">
              <label for="cr-graph">图拓扑：</label>
              <select id="cr-graph" class="lab-select">
                <option value="tree">Tree (8 点树 · 1 警必胜)</option>
                <option value="c5">C₅ 五元环 (1 警平 · 2 警必胜)</option>
                <option value="petersen">Petersen 图 (围长 5 · c(G)=3)</option>
              </select>
            </span>
            <span class="control-pair">
              <label for="cr-k">警察数 k：</label>
              <select id="cr-k" class="lab-select">
                <option value="1">1 名警察</option>
                <option value="2" selected>2 名警察</option>
              </select>
            </span>
            <button type="button" class="btn primary" id="cr-solve-btn">计算 Retrograde 全图</button>
            <button type="button" class="btn" id="cr-step-btn">走最优一步</button>
            <button type="button" class="btn" id="cr-reset-btn">重置起点</button>
          </div>
          <div class="lab-split">
            <div class="svg-stage-wrap">
              <svg id="cr-svg" class="svg-stage" viewBox="0 0 400 250" role="img" aria-label="一般无向图 k-Cops and Robber 追逃棋盘"></svg>
            </div>
            <div id="cr-info" class="state-inspector" aria-live="polite"></div>
          </div>
        </div>
      </div>
    </div>
  `;

  // Tab switching (follows modern-web-guidance: single row, selection follows focus + click)
  const tabs = [...root.querySelectorAll('[role="tab"]')];
  const panels = [...root.querySelectorAll('[role="tabpanel"]')];
  function selectTab(idx, focusTab = false) {
    tabs.forEach((t, i) => {
      const active = i === idx;
      t.setAttribute("aria-selected", active ? "true" : "false");
      t.tabIndex = active ? 0 : -1;
      panels[i].hidden = !active;
      if (active && focusTab) t.focus();
    });
  }
  tabs.forEach((tab, idx) => {
    tab.addEventListener("click", () => selectTab(idx));
    tab.addEventListener("keydown", (e) => {
      let next = null;
      if (e.key === "ArrowRight") next = (idx + 1) % tabs.length;
      else if (e.key === "ArrowLeft") next = (idx - 1 + tabs.length) % tabs.length;
      else if (e.key === "Home") next = 0;
      else if (e.key === "End") next = tabs.length - 1;
      if (next !== null) {
        e.preventDefault();
        selectTab(next, true);
      }
    });
  });

  // -------------------------------------------------------------------------
  // 7A Wiring: Penney's Ante
  // -------------------------------------------------------------------------
  const pnPreset = root.querySelector("#pn-preset");
  const pnA = root.querySelector("#pn-a");
  const pnB = root.querySelector("#pn-b");
  const pnCounterBtn = root.querySelector("#pn-counter-btn");
  const pnMcBtn = root.querySelector("#pn-mc-btn");
  const pnOut = root.querySelector("#pn-out");

  const sanitizeHT = (s) => s.toUpperCase().replace(/[^HT]/g, "").slice(0, 16);

  function renderPenney(mcResult = null) {
    const A = sanitizeHT(pnA.value);
    const B = sanitizeHT(pnB.value);
    if (pnA.value !== A) pnA.value = A;
    if (pnB.value !== B) pnB.value = B;
    if (!A || !B || A === B) {
      pnOut.innerHTML = `<span class="badge state-lose">请输入两个不同且仅含 H/T 的非空模式串</span>`;
      return;
    }
    const r = penneyExactProb(A, B);
    const optCounter = A.length >= 3 ? penneyOptimalCounter(A) : null;
    const winCls = r.prob > 0.5 ? "state-win" : r.prob < 0.5 ? "state-lose" : "state-draw";
    pnOut.innerHTML = `
      <p>
        <strong>精确胜率 <code>P(B 先于 A 出现)</code>：</strong>
        <span class="badge ${winCls}">${r.num}/${r.den} = ${(r.prob * 100).toFixed(2)}%</span>
        ${r.note ? `<small style="color:var(--text-secondary)">（${esc(r.note)}）</small>` : ""}
      </p>
      <p>
        <strong>Conway–Li 领数相关性（权重 <code>2^m</code>）：</strong>
        <code>A*A = ${r.cAA}</code> · <code>B*B = ${r.cBB}</code> · <code>A*B = ${r.cAB}</code> · <code>B*A = ${r.cBA}</code>
      </p>
      ${optCounter ? `<p><strong>最优 <code>O(L)</code> 反制模式：</strong> 对抗 <code>${esc(A)}</code> 应选 <code>${esc(optCounter)}</code>（保证胜率 <code>≥ 2/3</code>）</p>` : ""}
      ${mcResult ? `<p><strong>🎲 10,000 局公平硬币实测：</strong> B 胜 <code>${mcResult.bWins}</code> 局（<strong>${((mcResult.bWins / 10000) * 100).toFixed(2)}%</strong>），平均局长 <code>${mcResult.avgLen.toFixed(2)}</code> 步</p>` : ""}
    `;
  }

  pnPreset.addEventListener("change", () => {
    const [a, b] = pnPreset.value.split(",");
    pnA.value = a;
    pnB.value = b;
    renderPenney();
  });
  pnA.addEventListener("input", () => renderPenney());
  pnB.addEventListener("input", () => renderPenney());
  pnCounterBtn.addEventListener("click", () => {
    const A = sanitizeHT(pnA.value);
    if (A.length >= 1) pnB.value = penneyOptimalCounter(A);
    renderPenney();
  });
  pnMcBtn.addEventListener("click", () => {
    const A = sanitizeHT(pnA.value);
    const B = sanitizeHT(pnB.value);
    if (!A || !B || A === B) return renderPenney();
    let bWins = 0, totFlips = 0;
    const trials = 10000;
    for (let t = 0; t < trials; ++t) {
      let buf = "";
      while (true) {
        buf += Math.random() < 0.5 ? "H" : "T";
        ++totFlips;
        const hitA = buf.endsWith(A);
        const hitB = buf.endsWith(B);
        if (hitA && hitB) {
          if (B.length < A.length) ++bWins;
          break;
        }
        if (hitB) { ++bWins; break; }
        if (hitA) break;
        if (buf.length > 32) buf = buf.slice(-16);
      }
    }
    renderPenney({ bWins, avgLen: totFlips / trials });
  });
  renderPenney();

  // -------------------------------------------------------------------------
  // 7B Wiring: Ulam-Renyi k-Liar Interactive Search
  // -------------------------------------------------------------------------
  const ulN = root.querySelector("#ul-n");
  const ulK = root.querySelector("#ul-k");
  const ulStartBtn = root.querySelector("#ul-start-btn");
  const ulYesBtn = root.querySelector("#ul-yes-btn");
  const ulNoBtn = root.querySelector("#ul-no-btn");
  const ulAdvBtn = root.querySelector("#ul-adv-btn");
  const ulOut = root.querySelector("#ul-out");

  let ulState = null;

  function initUlam() {
    const N = Math.max(2, Math.min(1000000, parseInt(ulN.value, 10) || 12));
    const K = Math.max(0, Math.min(4, parseInt(ulK.value, 10) || 1));
    ulN.value = String(N);
    ulK.value = String(K);
    const totalQ = ulamMinQueries(N, K);
    const volQ = spencerVolumeBound(N, K);
    const cnt = new Array(K + 1).fill(0);
    cnt[K] = N;
    const items = N <= 48 ? Array.from({ length: N }, (_, i) => ({ val: i, lies: K })) : null;
    ulState = { N, K, totalQ, volQ, remQ: totalQ, round: 0, cnt, items, log: [] };
    prepareUlamSplit();
    renderUlam();
  }

  function prepareUlamSplit() {
    const st = ulState;
    let alive = 0;
    for (const c of st.cnt) alive += c;
    if (alive <= 1 || st.remQ <= 0) {
      st.curY = null;
      st.yesIds = null;
      return;
    }
    st.curY = chooseBalancedSplit(st.cnt, st.remQ);
    if (st.items) {
      const remPick = st.curY.slice();
      st.yesIds = new Set();
      for (const it of st.items) {
        if (remPick[it.lies] > 0) {
          --remPick[it.lies];
          st.yesIds.add(it.val);
        }
      }
    } else {
      st.yesIds = null;
    }
  }

  function stepUlam(answerYes) {
    const st = ulState;
    if (!st.curY) return;
    const cy = new Array(st.K + 1).fill(0);
    const cn = new Array(st.K + 1).fill(0);
    for (let b = 0; b <= st.K; ++b) {
      cy[b] += st.curY[b];
      if (b > 0) cy[b - 1] += st.cnt[b] - st.curY[b];
      cn[b] += st.cnt[b] - st.curY[b];
      if (b > 0) cn[b - 1] += st.curY[b];
    }
    st.cnt = answerYes ? cy : cn;
    if (st.items) {
      const nextItems = [];
      for (const it of st.items) {
        const inYes = st.yesIds.has(it.val);
        if (answerYes === inYes) {
          nextItems.push({ val: it.val, lies: it.lies });
        } else if (it.lies > 0) {
          nextItems.push({ val: it.val, lies: it.lies - 1 });
        }
      }
      st.items = nextItems;
    }
    ++st.round;
    --st.remQ;
    st.log.push(`Q${st.round}: 答 ${answerYes ? "YES" : "NO"}`);
    prepareUlamSplit();
    renderUlam();
  }

  function potentialOf(cnt, rem) {
    let pot = 0n;
    for (let b = 0; b < cnt.length; ++b) {
      if (cnt[b] > 0) pot += BigInt(cnt[b]) * chipWeightBig(rem, b);
    }
    return pot;
  }

  function renderUlam() {
    const st = ulState;
    let alive = 0;
    for (const c of st.cnt) alive += c;
    const pot = potentialOf(st.cnt, st.remQ);
    const cap = 1n << BigInt(st.remQ);
    const done = alive <= 1;
    ulYesBtn.disabled = done || !st.curY;
    ulNoBtn.disabled = done || !st.curY;
    ulAdvBtn.disabled = done || !st.curY;

    let chipsHtml = "";
    if (st.items) {
      chipsHtml = `<div class="ulam-chip-grid">${st.items.map((it) => {
        const mark = st.yesIds && st.yesIds.has(it.val) ? "in-yes" : "";
        return `<span class="ulam-chip ${mark}">${it.val}<small>(命=${it.lies})</small></span>`;
      }).join("")}</div>`;
    }

    let splitSummary = "";
    if (done) {
      const winner = st.items ? (st.items.length === 1 ? `唯一锁定秘密值 x = ${st.items[0].val}` : "无合法剩余候选（对方说谎超出 k 次！）") : "已压缩至唯一存活候选";
      splitSummary = `<p><span class="badge state-win">搜寻完成 (${st.round}/${st.totalQ} 步)</span> &nbsp; <strong>${winner}</strong></p>`;
    } else if (st.curY) {
      const cy = new Array(st.K + 1).fill(0), cn = new Array(st.K + 1).fill(0);
      for (let b = 0; b <= st.K; ++b) {
        cy[b] += st.curY[b];
        if (b > 0) cy[b - 1] += st.cnt[b] - st.curY[b];
        cn[b] += st.cnt[b] - st.curY[b];
        if (b > 0) cn[b - 1] += st.curY[b];
      }
      splitSummary = `
        <p><strong>第 ${st.round + 1} 问平衡拆分：</strong> YES 桶各生命配额 <code>[${st.curY.join(", ")}]</code>
        → 分支后势能 <code>Φ_YES = ${potentialOf(cy, st.remQ - 1)}</code> vs <code>Φ_NO = ${potentialOf(cn, st.remQ - 1)}</code>（上限 <code>2^${st.remQ - 1} = ${1n << BigInt(st.remQ - 1)}</code>）</p>
      `;
    }

    ulOut.innerHTML = `
      <p>
        <strong>Spencer 体积下界：</strong><code>${st.volQ}</code> 问 ·
        <strong>修正后必胜步数：</strong><code>${st.totalQ}</code> 问 ${st.totalQ > st.volQ ? `<span class="badge state-draw">奇偶/小规模修正 +${st.totalQ - st.volQ}</span>` : ""}
        · 当前剩余 <code>${st.remQ}</code> 问 · 存活候选 <code>${alive}</code> 个
      </p>
      <p><strong>当前剩余生命分布 cnt[0..${st.K}]：</strong> <code>[${st.cnt.join(", ")}]</code> · 势能 <code>Φ = ${pot} ≤ 2^${st.remQ} = ${cap}</code></p>
      ${splitSummary}
      ${chipsHtml}
      ${st.log.length ? `<p style="color:var(--text-secondary);font-size:0.84rem">记录：${esc(st.log.slice(-8).join(" → "))}</p>` : ""}
    `;
  }

  ulStartBtn.addEventListener("click", initUlam);
  ulYesBtn.addEventListener("click", () => stepUlam(true));
  ulNoBtn.addEventListener("click", () => stepUlam(false));
  ulAdvBtn.addEventListener("click", () => {
    const st = ulState;
    if (!st.curY) return;
    const cy = new Array(st.K + 1).fill(0), cn = new Array(st.K + 1).fill(0);
    for (let b = 0; b <= st.K; ++b) {
      cy[b] += st.curY[b];
      if (b > 0) cy[b - 1] += st.cnt[b] - st.curY[b];
      cn[b] += st.cnt[b] - st.curY[b];
      if (b > 0) cn[b - 1] += st.curY[b];
    }
    const pickYes = potentialOf(cy, st.remQ - 1) >= potentialOf(cn, st.remQ - 1);
    stepUlam(pickYes);
  });
  initUlam();

  // -------------------------------------------------------------------------
  // 7C Wiring: General k-Cops and Robber Retrograde Solver
  // -------------------------------------------------------------------------
  const crGraph = root.querySelector("#cr-graph");
  const crK = root.querySelector("#cr-k");
  const crSolveBtn = root.querySelector("#cr-solve-btn");
  const crStepBtn = root.querySelector("#cr-step-btn");
  const crResetBtn = root.querySelector("#cr-reset-btn");
  const crSvg = root.querySelector("#cr-svg");
  const crInfo = root.querySelector("#cr-info");

  let crSolver = null;
  let crPos = { c1: 0, c2: 0, r: 0, copTurn: true };

  function resetCops(recompute = true) {
    const gk = crGraph.value;
    const k = parseInt(crK.value, 10) || 2;
    if (recompute || !crSolver || crSolver.graphKey !== gk || crSolver.k !== k) {
      crSolver = { graphKey: gk, ...solveCopsAndRobbers(gk, k) };
    }
    const n = crSolver.n;
    const startC = crSolver.bestStart || (k === 1 ? [0] : [0, Math.min(2, n - 1)]);
    const c1 = startC[0], c2 = k === 2 ? startC[1] : 0;
    // Choose worst robber starting vertex for demo
    let worstR = n - 1, worstD = -2;
    for (let r = 0; r < n; ++r) {
      if (r === c1 || (k === 2 && r === c2)) continue;
      const d = crSolver.distC[crSolver.encode(c1, c2, r)];
      if (d === -1) { worstR = r; break; }
      if (d > worstD) { worstD = d; worstR = r; }
    }
    crPos = { c1, c2, r: worstR, copTurn: true };
    renderCops();
  }

  function stepCops() {
    if (!crSolver) return;
    const { n, k, adj, encode, distC, distR } = crSolver;
    if (crPos.c1 === crPos.r || (k === 2 && crPos.c2 === crPos.r)) return;
    if (crPos.copTurn) {
      let best = { c1: crPos.c1, c2: crPos.c2, d: 1e9 };
      for (const nc1 of adj[crPos.c1]) {
        const list2 = k === 1 ? [0] : adj[crPos.c2];
        for (const nc2 of list2) {
          const s = encode(nc1, nc2, crPos.r);
          const d = distR[s];
          if (d !== -1 && d < best.d) best = { c1: nc1, c2: nc2, d };
        }
      }
      crPos.c1 = best.c1;
      crPos.c2 = best.c2;
      crPos.copTurn = false;
    } else {
      let bestR = crPos.r, bestD = -2;
      for (const nr of adj[crPos.r]) {
        const d = distC[encode(crPos.c1, crPos.c2, nr)];
        if (d === -1) { bestR = nr; bestD = 1e9; break; }
        if (d > bestD) { bestD = d; bestR = nr; }
      }
      crPos.r = bestR;
      crPos.copTurn = true;
    }
    renderCops();
  }

  function renderCops() {
    const g = COP_GRAPHS[crSolver.graphKey];
    const { k, adj, encode, distC, distR, bestStart, bestWorst } = crSolver;
    const caught = crPos.c1 === crPos.r || (k === 2 && crPos.c2 === crPos.r);

    const edgesHtml = g.edges.map(([u, v]) => {
      const a = g.nodes[u], b = g.nodes[v];
      return `<line x1="${a.x}" y1="${a.y}" x2="${b.x}" y2="${b.y}" stroke="var(--text-secondary)" stroke-opacity="0.7" stroke-width="2.2"/>`;
    }).join("");

    const nodesHtml = g.nodes.map((nd) => {
      const hasC1 = nd.id === crPos.c1;
      const hasC2 = k === 2 && nd.id === crPos.c2;
      const hasR = nd.id === crPos.r;
      let fill = "var(--bg-elevated)", stroke = "var(--text-secondary)", lbl = String(nd.id);
      if (hasR && (hasC1 || hasC2)) { fill = "var(--win-bg)"; stroke = "var(--win)"; lbl = "抓获!"; }
      else if (hasC1 || hasC2) { fill = "var(--accent-soft)"; stroke = "var(--accent)"; lbl = hasC1 && hasC2 ? "P1·2" : (hasC1 ? "P1" : "P2"); }
      else if (hasR) { fill = "var(--lose-bg)"; stroke = "var(--lose)"; lbl = "R"; }
      return `
        <g style="cursor:pointer" data-cr-node="${nd.id}">
          <circle cx="${nd.x}" cy="${nd.y}" r="16" fill="${fill}" stroke="${stroke}" stroke-width="2.4"/>
          <text x="${nd.x}" y="${nd.y + 4}" text-anchor="middle" font-size="11" font-weight="700" fill="var(--text-primary)">${lbl}</text>
        </g>
      `;
    }).join("");

    crSvg.innerHTML = `${edgesHtml}${nodesHtml}`;
    const s = encode(crPos.c1, crPos.c2, crPos.r);
    const curD = crPos.copTurn ? distC[s] : distR[s];

    crInfo.innerHTML = `
      <p><strong>全图可抓捕判定：</strong> ${
        bestStart
          ? `<span class="badge state-win">${k} 警全图必胜（最坏 ${bestWorst} 步，推荐起点 [${bestStart.join(", ")}]）</span>`
          : `<span class="badge state-lose">${k} 警无法必胜（歹徒可在平局环永续逃逸！）</span>`
      }</p>
      <p><strong>当前状态：</strong> 警察 <code>${k === 1 ? crPos.c1 : `${crPos.c1}, ${crPos.c2}`}</code> · 歹徒 <code>${crPos.r}</code> · 回合：<strong>${caught ? "已抓获！" : (crPos.copTurn ? "警察行动（点相邻点或P1移动）" : "歹徒逃跑（点相邻点移动）")}</strong></p>
      <p><strong>精确 Retrograde 步距：</strong> <code>${caught ? "0" : (curD === -1 ? "∞ (DRAW / 歹徒可永久逃生)" : `${curD} 回合抓获`)}</code></p>
      <p style="color:var(--text-secondary);font-size:0.84rem">提示：点击「走最优一步」观察双方极大极小最优轨迹；也可以直接点击画布中的相邻节点交互操纵。</p>
    `;

    crSvg.querySelectorAll("[data-cr-node]").forEach((el) => {
      el.addEventListener("click", () => {
        if (caught) return;
        const nid = parseInt(el.getAttribute("data-cr-node"), 10);
        if (crPos.copTurn) {
          if (adj[crPos.c1].includes(nid)) {
            crPos.c1 = nid;
            crPos.copTurn = false;
            renderCops();
          }
        } else {
          if (adj[crPos.r].includes(nid)) {
            crPos.r = nid;
            crPos.copTurn = true;
            renderCops();
          }
        }
      });
    });
  }

  crGraph.addEventListener("change", () => resetCops(true));
  crK.addEventListener("change", () => resetCops(true));
  crSolveBtn.addEventListener("click", () => resetCops(true));
  crStepBtn.addEventListener("click", stepCops);
  crResetBtn.addEventListener("click", () => resetCops(false));
  resetCops(true);
}
