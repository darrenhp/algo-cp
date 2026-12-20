// Interactive Lab 6 (Play-vs-Optimal-Bot) & Filterable CP Game Theory Problem Matrix
// Pure zero-dependency ES module aligned with site CSS custom properties.

const STYLE_ID = "lab-play-problems-styles";

function esc(str) {
  return String(str)
    .replace(/&/g, "&amp;")
    .replace(/</g, "&lt;")
    .replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;");
}

function ensureStyles() {
  if (typeof document === "undefined") return;
  if (document.getElementById(STYLE_ID)) return;

  const style = document.createElement("style");
  style.id = STYLE_ID;
  style.textContent = `
    .pvb-rule-bar {
      display: flex;
      flex-wrap: wrap;
      align-items: center;
      justify-content: space-between;
      gap: 0.55rem;
      margin-block-end: 0.7rem;
      padding: 0.55rem 0.8rem;
      background-color: var(--bg-elevated);
      border: 1px solid var(--border-subtle);
      border-radius: var(--radius-sm);
      font-size: 0.84rem;
      color: var(--text-secondary);
    }
    .pvb-rule-bar strong {
      color: var(--text-primary);
    }
    .pvb-log {
      margin-block-start: 0.65rem;
      padding: 0.55rem 0.75rem;
      background-color: var(--bg-elevated);
      border: 1px solid var(--border-subtle);
      border-radius: var(--radius-sm);
      font-size: 0.8rem;
      color: var(--text-secondary);
      max-block-size: 6.8rem;
      overflow-y: auto;
    }
    .pvb-log ol {
      margin: 0.25rem 0 0;
      padding-inline-start: 1.25rem;
      max-inline-size: none;
    }
    .pvb-log li + li {
      margin-block-start: 0.18rem;
    }
    .pvb-advisor-head {
      display: flex;
      flex-wrap: wrap;
      align-items: center;
      gap: 0.45rem;
      margin-block-end: 0.6rem;
    }
    .pvb-divider {
      border: 0;
      border-block-start: 1px solid var(--border-subtle);
      margin-block: 0.72rem;
    }
    .pvb-theory-note {
      font-size: 0.82rem;
      line-height: 1.55;
      color: var(--text-secondary);
      margin: 0;
    }
    .pvb-svg-btn {
      cursor: pointer;
    }
    .pvb-svg-btn:focus-visible {
      outline: 2px solid var(--accent);
      outline-offset: 2px;
    }
    .pvb-chomp-cell {
      transition: fill 120ms ease, opacity 120ms ease, stroke 120ms ease;
    }
    .pvb-db-hit {
      cursor: pointer;
    }
    .pvb-db-hit:hover + .pvb-db-vis,
    .pvb-db-hit:focus-visible + .pvb-db-vis {
      stroke: var(--accent);
      stroke-width: 7;
      opacity: 0.9;
    }

    /* Problem Matrix Styles */
    .pm-filter-row {
      display: flex;
      flex-wrap: wrap;
      align-items: center;
      gap: 0.5rem;
      margin-block-end: 0.75rem;
    }
    .pm-platform-group {
      display: inline-flex;
      flex-wrap: wrap;
      gap: 0.35rem;
    }
    .pm-pill {
      padding: 0.34rem 0.72rem;
      border-radius: 999px;
      border: 1px solid var(--border-subtle);
      background-color: var(--bg-elevated);
      color: var(--text-secondary);
      font: inherit;
      font-size: 0.82rem;
      font-weight: 600;
      cursor: pointer;
    }
    .pm-pill:hover {
      border-color: var(--accent);
      color: var(--text-primary);
    }
    .pm-pill[aria-pressed="true"] {
      background-color: var(--accent-soft);
      border-color: var(--accent);
      color: var(--accent-ink);
    }
    .pm-table-wrap {
      overflow: auto;
      max-inline-size: 100%;
      max-block-size: min(56rem, 72dvh);
      border: 1px solid var(--border-subtle);
      border-radius: var(--radius-md);
      background-color: var(--bg-surface);
    }
    .pm-table-wrap table {
      margin: 0;
      border: 0;
      border-radius: 0;
      border-collapse: separate;
      border-spacing: 0;
      min-inline-size: 40rem;
    }
    .pm-table-wrap thead th {
      position: sticky;
      inset-block-start: 0;
      z-index: 2;
      background-color: var(--bg-hero);
      border-block-end: 1px solid var(--border-subtle);
    }
    .pm-problem-id {
      font-family: var(--font-mono);
      font-weight: 700;
      font-size: 0.86rem;
      color: var(--text-primary);
      display: block;
    }
    .pm-problem-name {
      font-size: 0.83rem;
      color: var(--text-secondary);
      display: block;
      margin-block-start: 0.12rem;
    }
    .pm-meta-stack {
      display: flex;
      flex-direction: column;
      align-items: flex-start;
      gap: 0.28rem;
    }
    @container lab (min-inline-size: 68rem) {
      .pm-meta-stack {
        flex-direction: row;
        flex-wrap: wrap;
        gap: 0.28rem 0.35rem;
      }
      .pm-actions-cell {
        flex-direction: row;
        flex-wrap: wrap;
        align-items: center;
      }
    }
    .pm-actions-cell {
      display: flex;
      flex-direction: column;
      align-items: flex-start;
      gap: 0.35rem;
    }
    .pm-chapter-link {
      font-size: 0.82rem;
      font-weight: 600;
      text-decoration: none;
      color: var(--accent-ink);
    }
    .pm-chapter-link:hover {
      text-decoration: underline;
    }
    .pm-empty-cell {
      text-align: center;
      padding: 2rem 1rem;
      color: var(--text-secondary);
    }
  `;
  document.head.appendChild(style);
}

/* ============================================================================
 * PART 1: LAB 6 — Play-vs-Optimal-Bot (4 Exact AI Games)
 * ============================================================================ */

/* ---------- 1A. Chomp! (3 x 4) Exact Memoized Minimax Solver ---------- */
const CHOMP_ROWS = 3;
const CHOMP_COLS = 4;
const chompMemo = new Map();

function encodeChomp(rows) {
  return rows[0] * 25 + rows[1] * 5 + rows[2];
}

function applyChompMove(rows, r, c) {
  const next = [...rows];
  for (let i = r; i < CHOMP_ROWS; i++) {
    if (next[i] > c) next[i] = c;
  }
  return next;
}

function solveChomp(rows) {
  const key = encodeChomp(rows);
  if (chompMemo.has(key)) return chompMemo.get(key);

  if (rows[0] === 0) {
    const terminal = { outcome: 1, plies: 0, bestMove: null };
    chompMemo.set(key, terminal);
    return terminal;
  }
  if (rows[0] === 1 && rows[1] === 0 && rows[2] === 0) {
    const forced = { outcome: -1, plies: 1, bestMove: [0, 0] };
    chompMemo.set(key, forced);
    return forced;
  }

  let bestWin = null;
  let bestLose = { outcome: -1, plies: 1, bestMove: [0, 0] };

  for (let r = 0; r < CHOMP_ROWS; r++) {
    for (let c = 0; c < rows[r]; c++) {
      if (r === 0 && c === 0) continue; // Eating poison loses immediately (plies = 1)
      const childState = applyChompMove(rows, r, c);
      const child = solveChomp(childState);
      const plies = 1 + child.plies;
      if (child.outcome === -1) {
        if (!bestWin || plies < bestWin.plies) {
          bestWin = { outcome: 1, plies, bestMove: [r, c] };
        }
      } else if (plies > bestLose.plies) {
        bestLose = { outcome: -1, plies, bestMove: [r, c] };
      }
    }
  }

  const res = bestWin || bestLose;
  chompMemo.set(key, res);
  return res;
}

function evaluateChompMove(rows, r, c) {
  if (r === 0 && c === 0) {
    return { outcome: -1, plies: 1 };
  }
  const child = solveChomp(applyChompMove(rows, r, c));
  return { outcome: -child.outcome, plies: 1 + child.plies };
}

/* ---------- 1B. Toads-and-Frogs Exact Partizan Solver ---------- */
const TF_PRESETS = [
  { id: "TT...FF", label: "TT...FF (7格对称 · Fuzzy 先手胜)" },
  { id: "T.F.TF.", label: "T.F.TF. (7格优势 · > 0 Toad 必胜)" },
  { id: "TTF..FF", label: "TTF..FF (7格劣势 · < 0 Frog 必胜)" },
  { id: "T.F..TF", label: "T.F..TF (7格零态 · == 0 后手必胜)" },
  { id: "TT.FF", label: "TT.FF (5格经典 · Fuzzy)" },
  { id: "T.F.TF", label: "T.F.TF (6格热手 · Fuzzy)" },
  { id: "TTT..FFF", label: "TTT..FFF (8格双空 · Fuzzy)" }
];

const tfMemo = new Map();

function getToadFrogMoves(boardStr, turn) {
  const n = boardStr.length;
  const moves = [];
  for (let i = 0; i < n; i++) {
    if (boardStr[i] !== turn) continue;
    if (turn === "T") {
      if (i + 1 < n && boardStr[i + 1] === ".") {
        moves.push({ from: i, to: i + 1, kind: "slide" });
      } else if (i + 2 < n && boardStr[i + 1] === "F" && boardStr[i + 2] === ".") {
        moves.push({ from: i, to: i + 2, kind: "hop" });
      }
    } else {
      if (i - 1 >= 0 && boardStr[i - 1] === ".") {
        moves.push({ from: i, to: i - 1, kind: "slide" });
      } else if (i - 2 >= 0 && boardStr[i - 1] === "T" && boardStr[i - 2] === ".") {
        moves.push({ from: i, to: i - 2, kind: "hop" });
      }
    }
  }
  return moves;
}

function applyToadFrogMove(boardStr, move, turn) {
  const arr = boardStr.split("");
  arr[move.from] = ".";
  arr[move.to] = turn;
  return arr.join("");
}

function solveToadFrog(boardStr, turn) {
  const key = `${boardStr}|${turn}`;
  if (tfMemo.has(key)) return tfMemo.get(key);

  const moves = getToadFrogMoves(boardStr, turn);
  if (moves.length === 0) {
    const res = { outcome: -1, plies: 0, bestMove: null };
    tfMemo.set(key, res);
    return res;
  }

  const opp = turn === "T" ? "F" : "T";
  let bestWin = null;
  let bestLose = null;

  for (const mv of moves) {
    const nextStr = applyToadFrogMove(boardStr, mv, turn);
    const child = solveToadFrog(nextStr, opp);
    const plies = 1 + child.plies;
    if (child.outcome === -1) {
      if (!bestWin || plies < bestWin.plies) {
        bestWin = { outcome: 1, plies, bestMove: mv };
      }
    } else if (!bestLose || plies > bestLose.plies) {
      bestLose = { outcome: -1, plies, bestMove: mv };
    }
  }

  const res = bestWin || bestLose;
  tfMemo.set(key, res);
  return res;
}

function getPartizanClass(boardStr) {
  const tRes = solveToadFrog(boardStr, "T");
  const fRes = solveToadFrog(boardStr, "F");
  const tWin = tRes.outcome === 1;
  const fWin = fRes.outcome === 1;
  if (tWin && !fWin) return { symbol: "> 0", desc: "正博弈 (> 0 · Toad 无论先后必胜)", badge: "state-win" };
  if (!tWin && fWin) return { symbol: "< 0", desc: "负博弈 (< 0 · Frog 无论先后必胜)", badge: "state-lose" };
  if (!tWin && !fWin) return { symbol: "== 0", desc: "零博弈 (== 0 · 后手必胜)", badge: "state-draw" };
  return { symbol: "Fuzzy (∥ 0)", desc: "模糊博弈 (Fuzzy ∥ 0 · 先手必胜)", badge: "level-adv" };
}

/* ---------- 1C. Dots-and-Boxes (2 x 2 boxes, 12 edges) Exact Bitmask Solver ---------- */
const DB_BOX_EDGES = [
  [0, 2, 6, 7],   // Box 0 (top-left)
  [1, 3, 7, 8],   // Box 1 (top-right)
  [2, 4, 9, 10],  // Box 2 (bottom-left)
  [3, 5, 10, 11]  // Box 3 (bottom-right)
];
const DB_BOX_MASKS = DB_BOX_EDGES.map((es) => es.reduce((m, e) => m | (1 << e), 0));

const DB_EDGE_META = (() => {
  const xs = [70, 180, 290];
  const ys = [50, 160, 270];
  const list = [];
  for (let r = 0; r < 3; r++) {
    for (let c = 0; c < 2; c++) {
      list.push({
        id: r * 2 + c,
        x1: xs[c], y1: ys[r],
        x2: xs[c + 1], y2: ys[r],
        label: `横边 H(${r},${c})`
      });
    }
  }
  for (let r = 0; r < 2; r++) {
    for (let c = 0; c < 3; c++) {
      list.push({
        id: 6 + r * 3 + c,
        x1: xs[c], y1: ys[r],
        x2: xs[c], y2: ys[r + 1],
        label: `竖边 V(${r},${c})`
      });
    }
  }
  return list;
})();

let dbTable = null;
function getDotsBoxesSolver() {
  if (dbTable) return dbTable;
  const N = 1 << 12;
  const val = new Int8Array(N);
  const bestEdge = new Int8Array(N).fill(-1);

  for (let mask = N - 2; mask >= 0; mask--) {
    let bestVal = -99;
    let bestGain = -1;
    let bestE = -1;
    for (let e = 0; e < 12; e++) {
      if ((mask >> e) & 1) continue;
      const nmask = mask | (1 << e);
      let gained = 0;
      for (let b = 0; b < 4; b++) {
        if ((mask & DB_BOX_MASKS[b]) !== DB_BOX_MASKS[b] && (nmask & DB_BOX_MASKS[b]) === DB_BOX_MASKS[b]) {
          gained++;
        }
      }
      const v = gained > 0 ? gained + val[nmask] : -val[nmask];
      if (v > bestVal || (v === bestVal && gained > bestGain)) {
        bestVal = v;
        bestGain = gained;
        bestE = e;
      }
    }
    val[mask] = bestVal;
    bestEdge[mask] = bestE;
  }

  dbTable = { val, bestEdge };
  return dbTable;
}

function countCompletedBoxes(prevMask, edgeId) {
  const nextMask = prevMask | (1 << edgeId);
  const completed = [];
  for (let b = 0; b < 4; b++) {
    if ((prevMask & DB_BOX_MASKS[b]) !== DB_BOX_MASKS[b] && (nextMask & DB_BOX_MASKS[b]) === DB_BOX_MASKS[b]) {
      completed.push(b);
    }
  }
  return completed;
}

/* ---------- 1D. Cat & Mouse Retrograde Analysis Solver ---------- */
const CM_PRESETS = {
  lc913: {
    label: "经典 LeetCode 913 图（含 Draw 环）",
    nodes: [
      { id: 0, x: 75, y: 150, label: "0 (Hole)" },
      { id: 1, x: 405, y: 150, label: "1" },
      { id: 2, x: 240, y: 65, label: "2" },
      { id: 3, x: 330, y: 235, label: "3" },
      { id: 4, x: 210, y: 235, label: "4" },
      { id: 5, x: 150, y: 150, label: "5" }
    ],
    edges: [[0, 2], [0, 5], [1, 3], [2, 4], [2, 5], [3, 4], [3, 5]],
    defaultM: 1,
    defaultC: 2
  },
  line: {
    label: "5 点直线通道 0-1-2-3-4（必分胜负）",
    nodes: [
      { id: 0, x: 60, y: 150, label: "0 (Hole)" },
      { id: 1, x: 150, y: 150, label: "1" },
      { id: 2, x: 240, y: 150, label: "2" },
      { id: 3, x: 330, y: 150, label: "3" },
      { id: 4, x: 420, y: 150, label: "4" }
    ],
    edges: [[0, 1], [1, 2], [2, 3], [3, 4]],
    defaultM: 2,
    defaultC: 4
  },
  trap: {
    label: "双环陷阱图（Cat 防守成环）",
    nodes: [
      { id: 0, x: 70, y: 150, label: "0 (Hole)" },
      { id: 1, x: 180, y: 75, label: "1" },
      { id: 2, x: 180, y: 225, label: "2" },
      { id: 3, x: 310, y: 75, label: "3" },
      { id: 4, x: 310, y: 225, label: "4" },
      { id: 5, x: 415, y: 150, label: "5" }
    ],
    edges: [[0, 1], [1, 2], [1, 3], [2, 4], [3, 4], [3, 5], [4, 5]],
    defaultM: 5,
    defaultC: 1
  }
};

const cmSolverCache = new Map();

function getCatMouseSolver(presetKey) {
  if (cmSolverCache.has(presetKey)) return cmSolverCache.get(presetKey);
  const preset = CM_PRESETS[presetKey];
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
  const outcome = new Int8Array(S); // 0=Draw, 1=Current Wins, -1=Current Loses
  const endTurn = new Int32Array(S).fill(-1);
  const bestNext = new Int32Array(S).fill(-1);
  const queue = [];

  const sid = (m, c, t) => ((m * n + c) << 1) | t;
  const decode = (s) => {
    const t = s & 1;
    const mc = s >> 1;
    return { m: Math.floor(mc / n), c: mc % n, t };
  };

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

  for (let head = 0; head < queue.length; head++) {
    const v = queue[head];
    for (const p of radj[v]) {
      if (outcome[p] !== 0) continue;
      if (outcome[v] === -1) {
        outcome[p] = 1;
        endTurn[p] = endTurn[v] + 1;
        bestNext[p] = v;
        queue.push(p);
      } else {
        outdeg[p]--;
        if (outdeg[p] === 0) {
          outcome[p] = -1;
          let mx = -1;
          for (const to of adj[p]) {
            if (endTurn[to] + 1 > mx) {
              mx = endTurn[to] + 1;
              bestNext[p] = to;
            }
          }
          endTurn[p] = mx;
          queue.push(p);
        }
      }
    }
  }

  // For Draw states, compute draw-preserving moves
  const solved = { n, g, adj, outcome, endTurn, bestNext, sid, decode };
  cmSolverCache.set(presetKey, solved);
  return solved;
}

function pickCatMouseBestNext(solver, stateId, lastStateId) {
  const out = solver.outcome[stateId];
  if (out !== 0) return solver.bestNext[stateId];
  const drawMoves = solver.adj[stateId].filter((ns) => solver.outcome[ns] === 0);
  if (drawMoves.length === 0) return solver.adj[stateId][0] ?? -1;
  const nonRepeat = drawMoves.find((ns) => ns !== lastStateId);
  return nonRepeat !== undefined ? nonRepeat : drawMoves[0];
}

/* ---------- Lab 6 Controller & Renderer ---------- */
export function initPlayVsBotLab() {
  if (typeof document === "undefined") return;
  const root = document.getElementById("play-bot-lab");
  if (!root) return;

  ensureStyles();
  root.classList.add("lab-panel");

  root.innerHTML = `
    <div class="lab-controls">
      <span class="control-pair">
        <label for="pvb-game">博弈项目：</label>
        <select id="pvb-game" class="lab-select">
          <option value="chomp">Chomp! 毒饼干棋 (3×4 网格)</option>
          <option value="toads">Toads-and-Frogs 青蛙蟾蜍 (Partizan)</option>
          <option value="dots">Dots-and-Boxes 点格棋 (2×2 格子)</option>
          <option value="catmouse">Cat &amp; Mouse 猫鼠追逐 (Retrograde)</option>
        </select>
      </span>
      <span class="control-pair" id="pvb-tf-wrap" hidden>
        <label for="pvb-tf-preset">棋局预设：</label>
        <select id="pvb-tf-preset" class="lab-select">
          ${TF_PRESETS.map((p) => `<option value="${esc(p.id)}">${esc(p.label)}</option>`).join("")}
        </select>
      </span>
      <span class="control-pair" id="pvb-cm-preset-wrap" hidden>
        <label for="pvb-cm-preset">预设图：</label>
        <select id="pvb-cm-preset" class="lab-select">
          ${Object.entries(CM_PRESETS).map(([k, v]) => `<option value="${esc(k)}">${esc(v.label)}</option>`).join("")}
        </select>
      </span>
      <span class="control-pair" id="pvb-cm-role-wrap" hidden>
        <label for="pvb-cm-role">我方角色：</label>
        <select id="pvb-cm-role" class="lab-select">
          <option value="mouse">🐭 Mouse (逃脱至 0)</option>
          <option value="cat">🐱 Cat (抓捕 Mouse)</option>
        </select>
      </span>
      <span class="control-pair">
        <label for="pvb-turn">先后手：</label>
        <select id="pvb-turn" class="lab-select">
          <option value="first">玩家先手 (First)</option>
          <option value="second">Bot 先手 / 玩家后手 (Second)</option>
        </select>
      </span>
      <label class="control-pair" style="cursor:pointer;">
        <input type="checkbox" id="pvb-hint-toggle">
        <span>棋盘高亮最优提示</span>
      </label>
      <button type="button" class="btn primary" id="pvb-new">新对局</button>
    </div>

    <div class="pvb-rule-bar" id="pvb-rule-bar"></div>

    <div class="lab-split">
      <div>
        <div id="pvb-board-wrap"></div>
        <div class="pvb-log" id="pvb-log" aria-live="off"></div>
      </div>
      <div class="state-inspector" id="pvb-advisor" aria-live="polite"></div>
    </div>
  `;

  const gameSel = root.querySelector("#pvb-game");
  const tfWrap = root.querySelector("#pvb-tf-wrap");
  const tfSel = root.querySelector("#pvb-tf-preset");
  const cmPresetWrap = root.querySelector("#pvb-cm-preset-wrap");
  const cmPresetSel = root.querySelector("#pvb-cm-preset");
  const cmRoleWrap = root.querySelector("#pvb-cm-role-wrap");
  const cmRoleSel = root.querySelector("#pvb-cm-role");
  const turnSel = root.querySelector("#pvb-turn");
  const hintToggle = root.querySelector("#pvb-hint-toggle");
  const newBtn = root.querySelector("#pvb-new");
  const ruleBar = root.querySelector("#pvb-rule-bar");
  const boardWrap = root.querySelector("#pvb-board-wrap");
  const logBox = root.querySelector("#pvb-log");
  const advisorBox = root.querySelector("#pvb-advisor");

  let state = null;

  function syncSubControls() {
    const g = gameSel.value;
    tfWrap.hidden = g !== "toads";
    cmPresetWrap.hidden = g !== "catmouse";
    cmRoleWrap.hidden = g !== "catmouse";
  }

  function startNewGame() {
    syncSubControls();
    const g = gameSel.value;
    const humanFirst = turnSel.value === "first";

    if (g === "chomp") {
      state = {
        game: "chomp",
        rows: [4, 4, 4],
        turn: humanFirst ? "human" : "bot",
        finished: false,
        winner: null,
        lastDiag: "开局尚无走子诊断",
        logs: []
      };
      if (!humanFirst) runBotMove();
    } else if (g === "toads") {
      const board = tfSel.value;
      state = {
        game: "toads",
        board,
        turn: humanFirst ? "T" : "F",
        finished: false,
        winner: null,
        lastDiag: "开局尚无走子诊断",
        logs: []
      };
      if (getToadFrogMoves(state.board, state.turn).length === 0) {
        state.finished = true;
        state.winner = state.turn === "T" ? "bot" : "human";
      } else if (!humanFirst) {
        runBotMove();
      }
    } else if (g === "dots") {
      state = {
        game: "dots",
        mask: 0,
        edgeOwner: new Array(12).fill(null),
        boxOwner: new Array(4).fill(null),
        humanScore: 0,
        botScore: 0,
        turn: humanFirst ? "human" : "bot",
        lastBotEdges: [],
        finished: false,
        winner: null,
        lastDiag: "开局尚无走子诊断",
        logs: []
      };
      if (!humanFirst) runBotMove();
    } else {
      const presetKey = cmPresetSel.value;
      const preset = CM_PRESETS[presetKey];
      const humanRole = cmRoleSel.value; // "mouse" | "cat"
      const initialTurn = humanFirst
        ? (humanRole === "mouse" ? 0 : 1)
        : (humanRole === "mouse" ? 1 : 0);
      const solver = getCatMouseSolver(presetKey);
      const initSid = solver.sid(preset.defaultM, preset.defaultC, initialTurn);
      const visits = new Map([[initSid, 1]]);
      state = {
        game: "catmouse",
        presetKey,
        humanRole,
        m: preset.defaultM,
        c: preset.defaultC,
        turn: initialTurn,
        lastSid: -1,
        visits,
        maxRepeat: 1,
        finished: false,
        winner: null,
        lastDiag: "开局尚无走子诊断",
        logs: []
      };
      const isBotTurn = (state.turn === 0 && humanRole === "cat") || (state.turn === 1 && humanRole === "mouse");
      if (isBotTurn) runBotMove();
    }

    renderAll();
  }

  function runBotMove() {
    if (!state || state.finished) return;

    if (state.game === "chomp") {
      const sol = solveChomp(state.rows);
      const [r, c] = sol.bestMove;
      if (r === 0 && c === 0) {
        state.rows = [0, 0, 0];
        state.finished = true;
        state.winner = "human";
        state.logs.push("Bot 被迫吃下毒饼干 (0, 0) → 你获胜！");
        return;
      }
      state.rows = applyChompMove(state.rows, r, c);
      state.logs.push(`Bot 吃掉 (${r}, ${c})`);
      state.turn = "human";
    } else if (state.game === "toads") {
      const moves = getToadFrogMoves(state.board, "F");
      if (moves.length === 0) {
        state.finished = true;
        state.winner = "human";
        state.logs.push("Bot (Frog) 无路可走 → 你获胜！");
        return;
      }
      const sol = solveToadFrog(state.board, "F");
      const mv = sol.bestMove;
      state.board = applyToadFrogMove(state.board, mv, "F");
      const kindStr = mv.kind === "hop" ? "越蛙跳" : "左滑";
      state.logs.push(`Bot (F): ${mv.from} → ${mv.to} (${kindStr})`);
      state.turn = "T";
      if (getToadFrogMoves(state.board, "T").length === 0) {
        state.finished = true;
        state.winner = "bot";
        state.logs.push("你 (Toad) 无合法着法 → Bot 获胜！");
      }
    } else if (state.game === "dots") {
      const solver = getDotsBoxesSolver();
      const botMoves = [];
      while (!state.finished && state.turn === "bot") {
        if (state.mask === (1 << 12) - 1) break;
        const e = solver.bestEdge[state.mask];
        const boxes = countCompletedBoxes(state.mask, e);
        state.mask |= 1 << e;
        state.edgeOwner[e] = "bot";
        for (const b of boxes) {
          state.boxOwner[b] = "bot";
          state.botScore++;
        }
        botMoves.push(`${DB_EDGE_META[e].label}${boxes.length ? ` (+${boxes.length}格)` : ""}`);
        state.lastBotEdges.push(e);
        if (state.mask === (1 << 12) - 1) {
          state.finished = true;
          state.winner = state.humanScore > state.botScore ? "human" : state.humanScore < state.botScore ? "bot" : "draw";
        } else if (boxes.length === 0) {
          state.turn = "human";
        }
      }
      if (botMoves.length > 0) {
        state.logs.push(`Bot 落边: ${botMoves.join(" → ")}`);
      }
    } else if (state.game === "catmouse") {
      const solver = getCatMouseSolver(state.presetKey);
      const curSid = solver.sid(state.m, state.c, state.turn);
      const nextSid = pickCatMouseBestNext(solver, curSid, state.lastSid);
      if (nextSid < 0) return;
      const dec = solver.decode(nextSid);
      const pieceName = state.turn === 0 ? "🐭M" : "🐱C";
      const fromNode = state.turn === 0 ? state.m : state.c;
      const toNode = state.turn === 0 ? dec.m : dec.c;
      state.lastSid = curSid;
      state.m = dec.m;
      state.c = dec.c;
      state.turn = dec.t;
      const cnt = (state.visits.get(nextSid) || 0) + 1;
      state.visits.set(nextSid, cnt);
      if (cnt > state.maxRepeat) state.maxRepeat = cnt;
      state.logs.push(`Bot (${pieceName}): ${fromNode} → ${toNode}`);

      if (state.m === 0) {
        state.finished = true;
        state.winner = state.humanRole === "mouse" ? "human" : "bot";
        state.logs.push("Mouse 进洞 (0) → Mouse 获胜！");
      } else if (state.m === state.c) {
        state.finished = true;
        state.winner = state.humanRole === "cat" ? "human" : "bot";
        state.logs.push(`Cat 在节点 ${state.c} 捕获 Mouse → Cat 获胜！`);
      }
    }
  }

  function handleHumanChomp(r, c) {
    if (state.finished || state.turn !== "human") return;
    if (c >= state.rows[r]) return;

    const bestBefore = solveChomp(state.rows);
    const chosen = evaluateChompMove(state.rows, r, c);
    const [br, bc] = bestBefore.bestMove;

    if (bestBefore.outcome === 1 && chosen.outcome === 1) {
      const diff = chosen.plies - bestBefore.plies;
      state.lastDiag = diff === 0
        ? `✓ 最优手 (${r},${c})：保持必胜，双方最优 ${bestBefore.plies} 步终结`
        : `✓ 保持必胜：多耗 ${diff} 步（最优 (${br},${bc}) 可 ${bestBefore.plies} 步取胜）`;
    } else if (bestBefore.outcome === 1 && chosen.outcome === -1) {
      state.lastDiag = `✕ 重大失误！走 (${r},${c}) 导致从必胜转为 ${chosen.plies} 步必败（错失最优手 (${br},${bc})）`;
    } else {
      const loss = bestBefore.plies - chosen.plies;
      state.lastDiag = loss === 0
        ? `✓ 最优抵抗 (${r},${c})：拖延至最长 ${bestBefore.plies} 步`
        : `⚠ 抵抗偏短：走 (${r},${c}) 少撑 ${loss} 步（最优 (${br},${bc}) 可拖 ${bestBefore.plies} 步）`;
    }

    if (r === 0 && c === 0) {
      state.rows = [0, 0, 0];
      state.finished = true;
      state.winner = "bot";
      state.logs.push("你吃下了毒饼干 (0, 0) → Bot 获胜！");
      renderAll();
      return;
    }

    state.rows = applyChompMove(state.rows, r, c);
    state.logs.push(`你吃掉 (${r}, ${c})`);
    state.turn = "bot";
    runBotMove();
    renderAll();
  }

  function handleHumanToadFrog(fromIdx) {
    if (state.finished || state.turn !== "T") return;
    const moves = getToadFrogMoves(state.board, "T");
    const mv = moves.find((m) => m.from === fromIdx || m.to === fromIdx);
    if (!mv) return;

    const bestBefore = solveToadFrog(state.board, "T");
    const nextStr = applyToadFrogMove(state.board, mv, "T");
    const oppAfter = solveToadFrog(nextStr, "F");
    const chosenOut = -oppAfter.outcome;
    const chosenPlies = 1 + oppAfter.plies;
    const bm = bestBefore.bestMove;

    if (bestBefore.outcome === 1 && chosenOut === 1) {
      const diff = chosenPlies - bestBefore.plies;
      state.lastDiag = diff === 0
        ? `✓ 最优手 T@${mv.from}→${mv.to}：保持必胜（${bestBefore.plies} 步内稳赢）`
        : `✓ 保持必胜：多耗 ${diff} 步（最优 T@${bm.from}→${bm.to} 可 ${bestBefore.plies} 步取胜）`;
    } else if (bestBefore.outcome === 1 && chosenOut === -1) {
      state.lastDiag = `✕ 致命失误！T@${mv.from}→${mv.to} 让局面由必胜逆转为必败（应走 T@${bm.from}→${bm.to}）`;
    } else {
      const loss = bestBefore.plies - chosenPlies;
      state.lastDiag = loss === 0
        ? `✓ 最优拖延：保持最长抵抗（${bestBefore.plies} 步）`
        : `⚠ 抵抗少撑 ${loss} 步（最优应走 T@${bm.from}→${bm.to}）`;
    }

    state.board = nextStr;
    state.logs.push(`你 (T): ${mv.from} → ${mv.to} (${mv.kind === "hop" ? "越蛙跳" : "右滑"})`);
    state.turn = "F";

    if (getToadFrogMoves(state.board, "F").length === 0) {
      state.finished = true;
      state.winner = "human";
      state.logs.push("Bot (Frog) 无路可走 → 你获胜！");
    } else {
      runBotMove();
    }
    renderAll();
  }

  function handleHumanDotsEdge(edgeId) {
    if (state.finished || state.turn !== "human") return;
    if ((state.mask >> edgeId) & 1) return;

    const solver = getDotsBoxesSolver();
    const bestE = solver.bestEdge[state.mask];
    const diffBefore = (state.humanScore - state.botScore) + solver.val[state.mask];

    const boxes = countCompletedBoxes(state.mask, edgeId);
    const nmask = state.mask | (1 << edgeId);
    const nextHumanScore = state.humanScore + boxes.length;
    const diffAfter = boxes.length > 0
      ? (nextHumanScore - state.botScore) + solver.val[nmask]
      : (nextHumanScore - state.botScore) - solver.val[nmask];
    const loss = diffBefore - diffAfter;

    state.lastDiag = loss === 0
      ? `✓ 最优手 ${DB_EDGE_META[edgeId].label}：分差无损失（保持最优净胜分 ${diffAfter >= 0 ? `+${diffAfter}` : diffAfter}）`
      : `⚠ 分差损失 ${loss} 分！走 ${DB_EDGE_META[edgeId].label} 使理论净胜分由 ${diffBefore >= 0 ? `+${diffBefore}` : diffBefore} 降至 ${diffAfter >= 0 ? `+${diffAfter}` : diffAfter}（建议 ${DB_EDGE_META[bestE].label}）`;

    state.mask = nmask;
    state.edgeOwner[edgeId] = "human";
    state.lastBotEdges = [];
    for (const b of boxes) {
      state.boxOwner[b] = "human";
      state.humanScore++;
    }
    state.logs.push(`你落边: ${DB_EDGE_META[edgeId].label}${boxes.length ? ` (+${boxes.length}格 · 奖回合)` : ""}`);

    if (state.mask === (1 << 12) - 1) {
      state.finished = true;
      state.winner = state.humanScore > state.botScore ? "human" : state.humanScore < state.botScore ? "bot" : "draw";
    } else if (boxes.length === 0) {
      state.turn = "bot";
      runBotMove();
    }
    renderAll();
  }

  function handleHumanCatMouseNode(nodeId) {
    if (state.finished) return;
    const isHumanTurn =
      (state.turn === 0 && state.humanRole === "mouse") ||
      (state.turn === 1 && state.humanRole === "cat");
    if (!isHumanTurn) return;

    const solver = getCatMouseSolver(state.presetKey);
    const curPiece = state.turn === 0 ? state.m : state.c;
    const neighbors = solver.g[curPiece];
    if (!neighbors.includes(nodeId)) return;
    if (state.turn === 1 && nodeId === 0) return; // Cat cannot enter Hole 0

    const curSid = solver.sid(state.m, state.c, state.turn);
    const bestOut = solver.outcome[curSid]; // 1: human win, 0: draw, -1: human lose
    const bestPlies = solver.endTurn[curSid];
    const optNextSid = pickCatMouseBestNext(solver, curSid, state.lastSid);
    const optDec = optNextSid >= 0 ? solver.decode(optNextSid) : null;
    const optNode = optDec ? (state.turn === 0 ? optDec.m : optDec.c) : null;

    const nextM = state.turn === 0 ? nodeId : state.m;
    const nextC = state.turn === 1 ? nodeId : state.c;
    const nextTurn = state.turn ^ 1;
    const nextSid = solver.sid(nextM, nextC, nextTurn);
    const chosenOut = -solver.outcome[nextSid];
    const chosenPlies = nextM === 0 || nextM === nextC ? 1 : 1 + solver.endTurn[nextSid];

    const outLabel = (v) => (v === 1 ? "必胜" : v === 0 ? "平局环" : "必败");
    if (chosenOut < bestOut) {
      state.lastDiag = `✕ 失误！移至 ${nodeId} 使局面从【${outLabel(bestOut)}】退化为【${outLabel(chosenOut)}】（最优应移至 ${optNode}）`;
    } else if (bestOut === 1) {
      const diff = chosenPlies - bestPlies;
      state.lastDiag = diff === 0
        ? `✓ 最优追击/逃脱 (${curPiece}→${nodeId})：${bestPlies} 步内稳赢`
        : `✓ 保持必胜：多耗 ${diff} 步（最优移至 ${optNode} 可 ${bestPlies} 步取胜）`;
    } else if (bestOut === 0) {
      state.lastDiag = `✓ 稳健手 (${curPiece}→${nodeId})：维持平局环不败`;
    } else {
      const loss = bestPlies - chosenPlies;
      state.lastDiag = loss === 0
        ? `✓ 最优拖延 (${curPiece}→${nodeId})：最长坚持 ${bestPlies} 步`
        : `⚠ 少撑 ${loss} 步（最优移至 ${optNode} 可拖 ${bestPlies} 步）`;
    }

    state.lastSid = curSid;
    state.m = nextM;
    state.c = nextC;
    state.turn = nextTurn;
    const cnt = (state.visits.get(nextSid) || 0) + 1;
    state.visits.set(nextSid, cnt);
    if (cnt > state.maxRepeat) state.maxRepeat = cnt;
    state.logs.push(`你 (${state.humanRole === "mouse" ? "🐭M" : "🐱C"}): ${curPiece} → ${nodeId}`);

    if (state.m === 0) {
      state.finished = true;
      state.winner = state.humanRole === "mouse" ? "human" : "bot";
      state.logs.push("Mouse 安全抵达鼠洞 (0) → Mouse 获胜！");
    } else if (state.m === state.c) {
      state.finished = true;
      state.winner = state.humanRole === "cat" ? "human" : "bot";
      state.logs.push(`Cat 在节点 ${state.c} 抓到 Mouse → Cat 获胜！`);
    } else {
      runBotMove();
    }
    renderAll();
  }

  function renderChompBoard(showHint) {
    const sol = !state.finished ? solveChomp(state.rows) : null;
    const opt = sol?.bestMove;
    const cellW = 76;
    const cellH = 56;
    const ox = 64;
    const oy = 42;

    let svgParts = [];
    for (let c = 0; c < CHOMP_COLS; c++) {
      svgParts.push(`<text x="${ox + c * cellW + cellW / 2}" y="${oy - 12}" text-anchor="middle" font-size="12" fill="var(--text-secondary)" font-family="var(--font-mono)">c=${c}</text>`);
    }
    for (let r = 0; r < CHOMP_ROWS; r++) {
      svgParts.push(`<text x="${ox - 16}" y="${oy + r * cellH + cellH / 2 + 4}" text-anchor="end" font-size="12" fill="var(--text-secondary)" font-family="var(--font-mono)">r=${r}</text>`);
    }

    for (let r = 0; r < CHOMP_ROWS; r++) {
      for (let c = 0; c < CHOMP_COLS; c++) {
        const alive = c < state.rows[r];
        const x = ox + c * cellW + 4;
        const y = oy + r * cellH + 4;
        const w = cellW - 8;
        const h = cellH - 8;
        const isPoison = r === 0 && c === 0;
        const isOpt = showHint && opt && opt[0] === r && opt[1] === c;

        if (!alive) {
          svgParts.push(`<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="8" fill="none" stroke="var(--border-subtle)" stroke-dasharray="4 4" opacity="0.4" />`);
          continue;
        }

        const fill = isPoison ? "var(--lose-bg)" : isOpt ? "var(--win-bg)" : "var(--bg-surface)";
        const stroke = isPoison ? "var(--lose)" : isOpt ? "var(--win)" : "var(--border-subtle)";
        const sw = isOpt || isPoison ? 2.5 : 1.5;

        svgParts.push(`
          <g class="pvb-svg-btn pvb-chomp-cell" data-r="${r}" data-c="${c}" role="button" tabindex="0" aria-label="吃掉方块 (${r}, ${c})${isPoison ? " 毒饼干" : ""}">
            <rect x="${x}" y="${y}" width="${w}" height="${h}" rx="8" fill="${fill}" stroke="${stroke}" stroke-width="${sw}" />
            <text x="${x + w / 2}" y="${y + h / 2 + 5}" text-anchor="middle" font-size="13" font-weight="700" fill="${isPoison ? "var(--lose)" : "var(--text-primary)"}" font-family="var(--font-mono)">
              ${isPoison ? "☠️ (0,0)" : `(${r},${c})`}
            </text>
          </g>
        `);
      }
    }

    boardWrap.innerHTML = `<svg class="svg-stage" viewBox="0 0 400 230" role="img" aria-label="Chomp 3x4 毒饼干棋盘">${svgParts.join("")}</svg>`;

    const cells = [...boardWrap.querySelectorAll(".pvb-chomp-cell")];
    const paintPreview = (hr, hc, on) => {
      cells.forEach((el) => {
        const cr = Number(el.dataset.r);
        const cc = Number(el.dataset.c);
        const rect = el.querySelector("rect");
        if (!rect) return;
        if (on && cr >= hr && cc >= hc) {
          rect.setAttribute("opacity", "0.45");
          rect.setAttribute("stroke", "var(--accent)");
        } else {
          rect.setAttribute("opacity", "1");
          const isP = cr === 0 && cc === 0;
          const isO = showHint && opt && opt[0] === cr && opt[1] === cc;
          rect.setAttribute("stroke", isP ? "var(--lose)" : isO ? "var(--win)" : "var(--border-subtle)");
        }
      });
    };

    cells.forEach((el) => {
      const r = Number(el.dataset.r);
      const c = Number(el.dataset.c);
      el.addEventListener("mouseenter", () => paintPreview(r, c, true));
      el.addEventListener("mouseleave", () => paintPreview(r, c, false));
      el.addEventListener("click", () => handleHumanChomp(r, c));
      el.addEventListener("keydown", (ev) => {
        if (ev.key === " ") ev.preventDefault();
        if (ev.key === "Enter") handleHumanChomp(r, c);
      });
      el.addEventListener("keyup", (ev) => {
        if (ev.key === " ") handleHumanChomp(r, c);
      });
    });
  }

  function renderToadFrogBoard(showHint) {
    const n = state.board.length;
    const moves = !state.finished && state.turn === "T" ? getToadFrogMoves(state.board, "T") : [];
    const movableMap = new Map(moves.map((m) => [m.from, m]));
    const sol = !state.finished && state.turn === "T" ? solveToadFrog(state.board, "T") : null;
    const optFrom = showHint && sol?.bestMove ? sol.bestMove.from : -1;

    const pad = 20;
    const gap = 8;
    const w = 480;
    const cellW = Math.floor((w - 2 * pad - (n - 1) * gap) / n);
    const startX = Math.floor((w - (n * cellW + (n - 1) * gap)) / 2);

    const cellsHtml = state.board.split("").map((ch, i) => {
      const x = startX + i * (cellW + gap);
      const y = 34;
      const h = 68;
      const mv = movableMap.get(i);
      const isOpt = i === optFrom;
      let fill = "var(--bg-surface)";
      let stroke = "var(--border-subtle)";
      let fg = "var(--text-secondary)";
      let label = "·";
      let sub = "";

      if (ch === "T") {
        fill = isOpt ? "var(--win-bg)" : "var(--accent-soft)";
        stroke = isOpt ? "var(--win)" : mv ? "var(--accent)" : "var(--border-subtle)";
        fg = isOpt ? "var(--win)" : "var(--accent)";
        label = "T →";
        sub = mv ? (mv.kind === "hop" ? `跳→${mv.to}` : `滑→${mv.to}`) : "受阻";
      } else if (ch === "F") {
        fill = "var(--lose-bg)";
        stroke = "var(--lose)";
        fg = "var(--lose)";
        label = "← F";
        sub = "Bot";
      }

      const interactive = Boolean(mv);
      return `
        <g class="${interactive ? "pvb-svg-btn pvb-tf-cell" : ""}" data-idx="${i}" ${interactive ? `role="button" tabindex="0" aria-label="移动蟾蜍 T 从格 ${i} 到 ${mv.to}"` : ""}>
          <text x="${x + cellW / 2}" y="22" text-anchor="middle" font-size="11" fill="var(--text-secondary)" font-family="var(--font-mono)">${i}</text>
          <rect x="${x}" y="${y}" width="${cellW}" height="${h}" rx="8" fill="${fill}" stroke="${stroke}" stroke-width="${mv || isOpt ? 2.5 : 1.5}" />
          <text x="${x + cellW / 2}" y="${y + 34}" text-anchor="middle" font-size="16" font-weight="700" fill="${fg}" font-family="var(--font-mono)">${label}</text>
          <text x="${x + cellW / 2}" y="${y + 54}" text-anchor="middle" font-size="11" fill="var(--text-secondary)">${sub}</text>
        </g>
      `;
    }).join("");

    boardWrap.innerHTML = `<svg class="svg-stage" viewBox="0 0 480 125" role="img" aria-label="Toads and Frogs 棋盘">${cellsHtml}</svg>`;

    boardWrap.querySelectorAll(".pvb-tf-cell").forEach((el) => {
      const idx = Number(el.dataset.idx);
      el.addEventListener("click", () => handleHumanToadFrog(idx));
      el.addEventListener("keydown", (ev) => {
        if (ev.key === " ") ev.preventDefault();
        if (ev.key === "Enter") handleHumanToadFrog(idx);
      });
      el.addEventListener("keyup", (ev) => {
        if (ev.key === " ") handleHumanToadFrog(idx);
      });
    });
  }

  function renderDotsBoxesBoard(showHint) {
    const solver = getDotsBoxesSolver();
    const optEdge = showHint && !state.finished && state.turn === "human" ? solver.bestEdge[state.mask] : -1;
    const xs = [70, 180, 290];
    const ys = [50, 160, 270];

    const boxesHtml = [0, 1, 2, 3].map((b) => {
      const r = Math.floor(b / 2);
      const c = b % 2;
      const owner = state.boxOwner[b];
      if (!owner) return "";
      const fill = owner === "human" ? "var(--accent-soft)" : "var(--lose-bg)";
      const fg = owner === "human" ? "var(--accent)" : "var(--lose)";
      return `
        <rect x="${xs[c] + 6}" y="${ys[r] + 6}" width="98" height="98" rx="10" fill="${fill}" />
        <text x="${xs[c] + 55}" y="${ys[r] + 62}" text-anchor="middle" font-size="18" font-weight="700" fill="${fg}">${owner === "human" ? "你" : "AI"}</text>
      `;
    }).join("");

    const edgesHtml = DB_EDGE_META.map((em) => {
      const taken = (state.mask >> em.id) & 1;
      const owner = state.edgeOwner[em.id];
      const isOpt = em.id === optEdge;
      const isLastBot = state.lastBotEdges.includes(em.id);

      let stroke = "var(--border-subtle)";
      let sw = 4;
      let dash = "6 5";
      if (taken) {
        stroke = owner === "human" ? "var(--accent)" : "var(--lose)";
        sw = isLastBot ? 8 : 6.5;
        dash = "none";
      } else if (isOpt) {
        stroke = "var(--win)";
        sw = 6;
        dash = "7 4";
      }

      if (taken) {
        return `<line x1="${em.x1}" y1="${em.y1}" x2="${em.x2}" y2="${em.y2}" stroke="${stroke}" stroke-width="${sw}" stroke-linecap="round" />`;
      }
      return `
        <g>
          <line class="pvb-db-hit" data-edge="${em.id}" x1="${em.x1}" y1="${em.y1}" x2="${em.x2}" y2="${em.y2}"
            stroke="transparent" stroke-width="22" stroke-linecap="round" role="button" tabindex="0" aria-label="连接 ${em.label}" />
          <line class="pvb-db-vis" pointer-events="none" x1="${em.x1}" y1="${em.y1}" x2="${em.x2}" y2="${em.y2}"
            stroke="${stroke}" stroke-width="${sw}" stroke-dasharray="${dash}" stroke-linecap="round" />
        </g>
      `;
    }).join("");

    const dotsHtml = [];
    for (let r = 0; r < 3; r++) {
      for (let c = 0; c < 3; c++) {
        dotsHtml.push(`<circle cx="${xs[c]}" cy="${ys[r]}" r="7" fill="var(--text-primary)" />`);
      }
    }

    boardWrap.innerHTML = `<svg class="svg-stage" viewBox="0 0 360 320" role="img" aria-label="2x2 点格棋棋盘">${boxesHtml}${edgesHtml}${dotsHtml.join("")}</svg>`;

    boardWrap.querySelectorAll(".pvb-db-hit").forEach((el) => {
      const eid = Number(el.dataset.edge);
      el.addEventListener("click", () => handleHumanDotsEdge(eid));
      el.addEventListener("keydown", (ev) => {
        if (ev.key === " ") ev.preventDefault();
        if (ev.key === "Enter") handleHumanDotsEdge(eid);
      });
      el.addEventListener("keyup", (ev) => {
        if (ev.key === " ") handleHumanDotsEdge(eid);
      });
    });
  }

  function renderCatMouseBoard(showHint) {
    const preset = CM_PRESETS[state.presetKey];
    const solver = getCatMouseSolver(state.presetKey);
    const curSid = solver.sid(state.m, state.c, state.turn);
    const optNext = pickCatMouseBestNext(solver, curSid, state.lastSid);
    const optNode = optNext >= 0 ? (state.turn === 0 ? solver.decode(optNext).m : solver.decode(optNext).c) : -1;

    const isHumanTurn =
      !state.finished &&
      ((state.turn === 0 && state.humanRole === "mouse") || (state.turn === 1 && state.humanRole === "cat"));
    const curPos = state.turn === 0 ? state.m : state.c;
    const legalNeighbors = new Set(
      isHumanTurn ? solver.g[curPos].filter((nb) => !(state.turn === 1 && nb === 0)) : []
    );

    const edgeHtml = preset.edges.map(([u, v]) => {
      const nu = preset.nodes[u];
      const nv = preset.nodes[v];
      const isOptEdge =
        showHint && !state.finished && optNode >= 0 &&
        ((u === curPos && v === optNode) || (v === curPos && u === optNode));
      return `<line x1="${nu.x}" y1="${nu.y}" x2="${nv.x}" y2="${nv.y}"
        stroke="${isOptEdge ? "var(--win)" : "var(--border-subtle)"}"
        stroke-width="${isOptEdge ? 4 : 2.2}"
        stroke-dasharray="${isOptEdge ? "6 3" : "none"}" />`;
    }).join("");

    const nodeHtml = preset.nodes.map((nd) => {
      const hasM = nd.id === state.m;
      const hasC = nd.id === state.c;
      const canClick = legalNeighbors.has(nd.id);
      const isOptTarget = showHint && !state.finished && nd.id === optNode;

      let fill = "var(--bg-surface)";
      let stroke = nd.id === 0 ? "var(--win)" : "var(--text-secondary)";
      let sw = nd.id === 0 ? 3 : 2;
      if (hasM && hasC) fill = "var(--lose-bg)";
      else if (hasM) fill = "var(--accent-soft)";
      else if (hasC) fill = "var(--draw-bg)";
      if (canClick) {
        stroke = isOptTarget ? "var(--win)" : "var(--accent)";
        sw = 3;
      }

      return `
        <g class="${canClick ? "pvb-svg-btn pvb-cm-node" : ""}" data-id="${nd.id}"
          ${canClick ? `role="button" tabindex="0" aria-label="移动到节点 ${nd.label}"` : ""}>
          ${canClick ? `<circle cx="${nd.x}" cy="${nd.y}" r="27" fill="none" stroke="${stroke}" stroke-width="1.5" stroke-dasharray="4 3" opacity="0.7" />` : ""}
          <circle cx="${nd.x}" cy="${nd.y}" r="22" fill="${fill}" stroke="${stroke}" stroke-width="${sw}" />
          <text x="${nd.x}" y="${nd.y + 4}" text-anchor="middle" font-size="13" font-weight="700" fill="var(--text-primary)">${nd.id}</text>
          ${nd.id === 0 ? `<text x="${nd.x}" y="${nd.y - 28}" text-anchor="middle" font-size="11" fill="var(--win)" font-weight="700">HOLE</text>` : ""}
          ${hasM ? `<text x="${nd.x - 16}" y="${nd.y + 38}" font-size="12" font-weight="700" fill="var(--accent)">🐭M</text>` : ""}
          ${hasC ? `<text x="${nd.x + 8}" y="${nd.y + 38}" font-size="12" font-weight="700" fill="var(--lose)">🐱C</text>` : ""}
        </g>
      `;
    }).join("");

    boardWrap.innerHTML = `<svg class="svg-stage" viewBox="0 0 480 300" role="img" aria-label="猫鼠追逐人机对弈图">${edgeHtml}${nodeHtml}</svg>`;

    boardWrap.querySelectorAll(".pvb-cm-node").forEach((el) => {
      const id = Number(el.dataset.id);
      el.addEventListener("click", () => handleHumanCatMouseNode(id));
      el.addEventListener("keydown", (ev) => {
        if (ev.key === " ") ev.preventDefault();
        if (ev.key === "Enter") handleHumanCatMouseNode(id);
      });
      el.addEventListener("keyup", (ev) => {
        if (ev.key === " ") handleHumanCatMouseNode(id);
      });
    });
  }

  function renderAdvisorAndChrome() {
    let statusBadge = "";
    let evalText = "";
    let optMoveText = "";
    let theoryText = "";
    let ruleSummary = "";

    if (state.game === "chomp") {
      ruleSummary = "<strong>Chomp! (3×4)</strong>：点击任意饼干 (r, c) 吃掉其右下方所有块；吃下左上角 ☠️ (0,0) 者立即判负。";
      if (state.finished) {
        statusBadge = state.winner === "human"
          ? `<span class="badge state-win">✓ 你赢了！</span>`
          : `<span class="badge state-lose">✕ Bot 赢了！</span>`;
        evalText = "终局已分胜负";
        optMoveText = "点击「新对局」再战一局";
      } else {
        const sol = solveChomp(state.rows);
        const [br, bc] = sol.bestMove;
        statusBadge = sol.outcome === 1
          ? `<span class="badge state-win">N-态（你当前必胜）</span>`
          : `<span class="badge state-lose">P-态（Bot 当前必胜）</span>`;
        evalText = `${sol.outcome === 1 ? "先手可强制获胜" : "最优防守可坚持"} · 距终局 ${sol.plies} 步`;
        optMoveText = `吃掉 (${br}, ${bc})`;
      }
      theoryText = "策略窃取证明任意非退化矩形 Chomp 先手必胜（非构造性），3×4 开局唯一必胜首步为 (1, 2)。";
    } else if (state.game === "toads") {
      ruleSummary = "<strong>Toads-and-Frogs</strong>：你执 <strong>Toad (T)</strong> 向右滑/跳越单个 F；Bot 执 <strong>Frog (F)</strong> 向左移动。无路可走者判负。";
      const cls = getPartizanClass(state.board);
      const tRes = solveToadFrog(state.board, "T");
      const fRes = solveToadFrog(state.board, "F");
      if (state.finished) {
        statusBadge = state.winner === "human"
          ? `<span class="badge state-win">✓ 你 (Toad) 获胜！</span>`
          : `<span class="badge state-lose">✕ Bot (Frog) 获胜！</span>`;
        evalText = `终局 · 当前残局类别 ${cls.symbol}`;
        optMoveText = "无合法着法（对局已结束）";
      } else {
        statusBadge = `<span class="badge ${cls.badge}">Partizan: ${esc(cls.desc)}</span>`;
        evalText = `T先手=${tRes.outcome === 1 ? `胜(${tRes.plies}步)` : `败(${tRes.plies}步)`} · F先手=${fRes.outcome === 1 ? `胜(${fRes.plies}步)` : `败(${fRes.plies}步)`}`;
        const bm = tRes.bestMove;
        optMoveText = bm ? `T@${bm.from} → ${bm.to} (${bm.kind === "hop" ? "越蛙跳" : "右滑"})` : "无";
      }
      theoryText = "不平等博弈 (Partizan) 的四大结局类：>0 (L胜)、<0 (R胜)、==0 (后手胜)、Fuzzy ∥ 0 (先手胜)。";
    } else if (state.game === "dots") {
      ruleSummary = `<strong>Dots-and-Boxes (2×2)</strong>：当前比分 <strong>你 ${state.humanScore} : ${state.botScore} Bot</strong>。围成 1 格得 +1 分并奖励连走 1 步。`;
      const solver = getDotsBoxesSolver();
      if (state.finished) {
        statusBadge = state.winner === "human"
          ? `<span class="badge state-win">✓ 你以 ${state.humanScore}:${state.botScore} 获胜！</span>`
          : state.winner === "bot"
            ? `<span class="badge state-lose">✕ Bot 以 ${state.botScore}:${state.humanScore} 获胜！</span>`
            : `<span class="badge state-draw">⚖ 2:2 平局！</span>`;
        evalText = `终局净胜分差：${state.humanScore - state.botScore >= 0 ? `+${state.humanScore - state.botScore}` : state.humanScore - state.botScore}`;
        optMoveText = "全 12 条边已落满";
      } else {
        const predDiff = (state.humanScore - state.botScore) + solver.val[state.mask];
        const be = solver.bestEdge[state.mask];
        statusBadge = predDiff > 0
          ? `<span class="badge state-win">预测你胜（净胜分 +${predDiff}）</span>`
          : predDiff < 0
            ? `<span class="badge state-lose">预测 Bot 胜（净胜分 ${predDiff}）</span>`
            : `<span class="badge state-draw">预测最终 2:2 平局 (0)</span>`;
        evalText = `当前 ${state.humanScore}:${state.botScore} · 双方最优最终分差 ${predDiff >= 0 ? `+${predDiff}` : predDiff}`;
        optMoveText = `${DB_EDGE_META[be].label}`;
      }
      theoryText = "4096 状态精确位掩码 Minimax 自动运用 Nimstring 奇偶性与 Double-Cross（故意舍 1 格逼迫对手开长链）。";
    } else {
      const roleName = state.humanRole === "mouse" ? "🐭 Mouse" : "🐱 Cat";
      ruleSummary = `<strong>Cat &amp; Mouse</strong>：你扮演 <strong>${roleName}</strong>，点击蓝色高亮相邻节点移动；Cat 不能进入洞 0。`;
      const solver = getCatMouseSolver(state.presetKey);
      const curSid = solver.sid(state.m, state.c, state.turn);
      const out = solver.outcome[curSid];
      const mouseWins = (state.turn === 0 && out === 1) || (state.turn === 1 && out === -1);
      const humanWins = (state.humanRole === "mouse" && mouseWins) || (state.humanRole === "cat" && !mouseWins);

      if (state.finished) {
        statusBadge = state.winner === "human"
          ? `<span class="badge state-win">✓ 你 (${roleName}) 获胜！</span>`
          : `<span class="badge state-lose">✕ Bot 获胜！</span>`;
        evalText = state.m === 0 ? "Mouse 成功进洞 (0)" : `Cat 在节点 ${state.c} 抓到 Mouse`;
        optMoveText = "对局已结束";
      } else if (out === 0) {
        statusBadge = state.maxRepeat >= 3
          ? `<span class="badge state-draw">🔄 已确认 Draw Loop（重复 ${state.maxRepeat} 次）</span>`
          : `<span class="badge state-draw">⚖ 理论平局环 (Draw Loop)</span>`;
        evalText = `无有限步终局（∞）${state.maxRepeat >= 3 ? " · 已成环可重开或尝试变招" : ""}`;
        const optSid = pickCatMouseBestNext(solver, curSid, state.lastSid);
        const dec = optSid >= 0 ? solver.decode(optSid) : null;
        const target = dec ? (state.turn === 0 ? dec.m : dec.c) : "-";
        optMoveText = `${state.turn === 0 ? "Mouse" : "Cat"} → 节点 ${target} (保平)`;
      } else {
        const winnerStr = mouseWins ? "Mouse 必胜" : "Cat 必胜";
        statusBadge = humanWins
          ? `<span class="badge state-win">✓ ${winnerStr}（对你有利）</span>`
          : `<span class="badge state-lose">✕ ${winnerStr}（对 Bot 有利）</span>`;
        evalText = `${winnerStr} · 精确终局距 ${solver.endTurn[curSid]} 步`;
        const optSid = pickCatMouseBestNext(solver, curSid, state.lastSid);
        const dec = optSid >= 0 ? solver.decode(optSid) : null;
        const target = dec ? (state.turn === 0 ? dec.m : dec.c) : "-";
        optMoveText = `${state.turn === 0 ? "Mouse" : "Cat"} → 节点 ${target}`;
      }
      theoryText = "有环图逆推分析 (Retrograde Analysis)：队列仅收敛绝对胜负态，未定型节点构成 Draw Loop 平局核。";
    }

    ruleBar.innerHTML = `<span>${ruleSummary}</span><span class="badge">${state.finished ? "已结束" : "轮到你行动"}</span>`;

    advisorBox.innerHTML = `
      <div class="pvb-advisor-head">
        <strong>AI 实时顾问</strong>
        ${statusBadge}
      </div>
      <dl class="metric-grid">
        <dt>局面精确评估</dt><dd><code>${esc(evalText)}</code></dd>
        <dt>建议最优着法</dt><dd><code>${esc(optMoveText)}</code></dd>
        <dt>上步质量/损失</dt><dd>${esc(state.lastDiag)}</dd>
      </dl>
      <hr class="pvb-divider">
      <p class="pvb-theory-note"><strong>算法原理：</strong>${esc(theoryText)}</p>
    `;

    const recent = state.logs.slice(-6);
    logBox.innerHTML = recent.length
      ? `<strong>最近对局记录：</strong><ol start="${Math.max(1, state.logs.length - recent.length + 1)}">${recent.map((l) => `<li>${esc(l)}</li>`).join("")}</ol>`
      : `<strong>对局记录：</strong><span>等待首步落子...</span>`;
  }

  function renderAll() {
    const showHint = hintToggle.checked;
    if (state.game === "chomp") renderChompBoard(showHint);
    else if (state.game === "toads") renderToadFrogBoard(showHint);
    else if (state.game === "dots") renderDotsBoxesBoard(showHint);
    else renderCatMouseBoard(showHint);

    renderAdvisorAndChrome();
  }

  gameSel.addEventListener("change", startNewGame);
  tfSel.addEventListener("change", startNewGame);
  cmPresetSel.addEventListener("change", startNewGame);
  cmRoleSel.addEventListener("change", startNewGame);
  turnSel.addEventListener("change", startNewGame);
  hintToggle.addEventListener("change", renderAll);
  newBtn.addEventListener("click", startNewGame);

  startNewGame();
}

/* ============================================================================
 * PART 2: Filterable CP Game Theory Problem Matrix (problem-index)
 * ============================================================================ */

const PLATFORM_FILTERS = ["全部", "Codeforces", "AtCoder", "洛谷 / 国内OJ", "LeetCode / 其他"];

const TOPIC_FILTERS = [
  "全部专题",
  "SG 代数与变形",
  "Nimber 与博弈计数",
  "删边与不平等博弈",
  "超现实数与不平等树串",
  "有环图与猫鼠追逐",
  "区间 / 树形与结构 DP",
  "随机 / 时机与一般和博弈",
  "构造与去博弈化",
  "经典模型与拓扑"
];

const PROBLEM_DB = [
  // Codeforces (13)
  {
    id: "CF455B",
    title: "A Lot of Games",
    platform: "Codeforces",
    topic: "区间 / 树形与结构 DP",
    level: "Div.1 B / ★1900",
    model: "Trie 树上同时递推 can_force_win 与 can_force_lose，应对 K 局败者下局先手串联",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "CF1404B",
    title: "Tree Tag",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "Div.1 B / ★1900",
    model: "树上双半径追捕：判初始 dist ≤ da、树直径 ≤ 2da 或 db ≤ 2da 即可锁死对手",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "CF794E",
    title: "Choosing Carrot",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "★2500",
    model: "去博弈化区间压制：按剩余长度奇偶锁定中间相邻双元素的 max / min",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "CF1451F",
    title: "Nullify The Matrix",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "Div.2 F / ★2400",
    model: "反对角线 (i + j = k) 异或和不变量：全部斜线 XOR = 0 则后手必胜",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "CF1147C",
    title: "Thanos Nim",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "★2000",
    model: "每次选 n/2 堆减正数：全局最小值出现次数超过 n/2 时先手必败",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "CF1527B2",
    title: "Palindrome Game (hard)",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "Div.2 B2 / ★1900",
    model: "对称翻转控场不变量：利用非回文串强迫对称，或靠奇回文中心 0 抢占主动权（4094 全串 DP 验证）",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_omnibus_algebra_search.hpp"
  },
  {
    id: "CF1537D",
    title: "Deleting Divisors",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "Div.2 D / ★1700",
    model: "减去非 1 非自身的真因子：奇数为 P-态，偶数仅当 n = 2^(2k+1) 时先手必败",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "CF786A",
    title: "Berzerk",
    platform: "Codeforces",
    topic: "有环图与猫鼠追逐",
    level: "Div.1 A / ★2000",
    model: "环形步长跳跃博弈：建立正反图出度数组用 Retrograde Analysis 逆推 BFS 定型 Loop",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/graph_game.hpp"
  },
  {
    id: "CF917B",
    title: "MADMAX",
    platform: "Codeforces",
    topic: "有环图与猫鼠追逐",
    level: "Div.1 B / ★1700",
    model: "DAG 双棋子字母序边权递增博弈：三维状态 (u, v, last_ch) 拓扑记忆化",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/graph_game.hpp"
  },
  {
    id: "CF2006A",
    title: "Iris and Game on the Tree",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "Div.1 A / ★1700",
    model: "树路径 01/10 仅取决于根与叶子权值：根确定时按叶子计数，根为 ? 时争奇偶缓冲",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "CF138D",
    title: "World of Darkraft",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "★2200",
    model: "棋盘按 (i+j) 奇偶旋转 45° 拆分，转化为两个独立二维矩形 Take-and-Break SG",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/advanced_search_cfr.hpp"
  },
  {
    id: "CF603C",
    title: "Lieges of Legendre",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "Div.1 C / ★2000",
    model: "取 1 或分裂为 k 个 a/2 堆：按 k 奇偶导出大值域 SG(n) 递归奇偶定理",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "CF1033C",
    title: "Permutation Game",
    platform: "Codeforces",
    topic: "有环图与猫鼠追逐",
    level: "★1600",
    model: "依权值严格递增跳跃的 DAG，按数值从大到小倒序递推 P/N 状态",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/graph_game.hpp"
  },

  // AtCoder (15)
  {
    id: "AGC002E",
    title: "Candy Piles",
    platform: "AtCoder",
    topic: "构造与去博弈化",
    level: "AGC E / ★2500",
    model: "降序直方图等价 Young 图右上行走，距主对角线前沿的边界步数奇偶判定胜负",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "AGC010D",
    title: "Decrementing",
    platform: "AtCoder",
    topic: "构造与去博弈化",
    level: "AGC D / ★2600",
    model: "减 1 后全体除 GCD：控制奇偶不变性，仅存在唯一偶数时可能靠除 2 反转胜负",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "AGC014D",
    title: "Black and White Tree",
    platform: "AtCoder",
    topic: "经典模型与拓扑",
    level: "AGC D / ★2400",
    model: "后手消除白孤立连通块的充要条件：原树存在完美匹配（每步沿匹配边对称染色）",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "AGC017D",
    title: "Game on Tree",
    platform: "AtCoder",
    topic: "删边与不平等博弈",
    level: "AGC D / ★2100",
    model: "树上删边 Green Hackenbush 标准题：Colon Principle 导出 SG(u) = ⊕(SG(v)+1)",
    chapterId: "green-hackenbush",
    chapterLabel: "05. Green Hackenbush",
    cpp: "cpp/green_hackenbush.hpp"
  },
  {
    id: "AGC029D",
    title: "Grid game",
    platform: "AtCoder",
    topic: "构造与去博弈化",
    level: "AGC D / ★1900",
    model: "网格下移/右下移障碍拦截：后手仅阻拦而不主动终结，追踪每列先手最小卡死行号",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "AGC043C",
    title: "Giant Graph",
    platform: "AtCoder",
    topic: "经典模型与拓扑",
    level: "AGC C / ★2700",
    model: "三图笛卡尔积权重 10^(18(x+y+z)) 最大独立集等价图核：SG1(x) ⊕ SG2(y) ⊕ SG3(z) = 0",
    chapterId: "bipartite-path",
    chapterLabel: "03. 二分图与路径博弈",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "AGC045A",
    title: "Xor Battle",
    platform: "AtCoder",
    topic: "构造与去博弈化",
    level: "AGC A / ★2200",
    model: "倒序线性基：从末尾操作者逆推稳住 XOR=0 的线性空间，破坏者向量独立即胜",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "AGC048D",
    title: "Pocky Game",
    platform: "AtCoder",
    topic: "区间 / 树形与结构 DP",
    level: "AGC D / ★2500",
    model: "阈值对调区间 DP：反设 f[l][r] 为区间 [l,r] 先手必胜所需左端最小石子数",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "ARC087E",
    title: "Prefix-free Game",
    platform: "AtCoder",
    topic: "SG 代数与变形",
    level: "ARC E / ★2300",
    model: "01-Trie 无前缀串补树：每棵未占用满二叉子树深度 h 贡献 SG(h) = lowbit(h)",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "ARC168B",
    title: "Arbitrary Nim",
    platform: "AtCoder",
    topic: "经典模型与拓扑",
    level: "ARC B / ★1600",
    model: "自选单次取子上限 k 的 mod(k+1) 博弈：异或非 0 则 k=∞，否则取最大奇数频次堆减 1",
    chapterId: "moore-welter-misere",
    chapterLabel: "09. Moore Nim 与 Misère",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "ABC201D",
    title: "Game in Momotetsu World",
    platform: "AtCoder",
    topic: "区间 / 树形与结构 DP",
    level: "ABC D / ★1100",
    model: "网格向右下行走的经典零和净得分差 Minimax DP",
    chapterId: "stochastic-nonzerosum",
    chapterLabel: "11. 随机与对抗 DP",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "ABC209E",
    title: "Shiritori",
    platform: "AtCoder",
    topic: "有环图与猫鼠追逐",
    level: "ABC E / ★1700",
    model: "三字符前后缀接龙有向图：含环的胜/负/平局三态 Retrograde Analysis 拓扑逆推",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/graph_game.hpp"
  },
  {
    id: "ABC229H",
    title: "Advance or Eat",
    platform: "AtCoder",
    topic: "删边与不平等博弈",
    level: "ABC H / ★2400",
    model: "不平等 Partizan 棋盘：每列独立且无先手必胜态，化为精确二进有理数求和判正负",
    chapterId: "surreal-partizan",
    chapterLabel: "06. 不平等与超现实数",
    cpp: "cpp/dyadic_rational.hpp"
  },
  {
    id: "ABC261Ex",
    title: "Game on Graph",
    platform: "AtCoder",
    topic: "有环图与猫鼠追逐",
    level: "ABC Ex / ★2200",
    model: "带非负边权有环图：先手极小化、后手极大化总权值，用 Min-Max Dijkstra 逆推",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/weighted_graph_game.hpp"
  },
  {
    id: "ABC278G",
    title: "Generalized Subtraction Game",
    platform: "AtCoder",
    topic: "构造与去博弈化",
    level: "ABC G / ★2200",
    model: "交互式区间删段：L ≠ R 或奇偶可配平则拆半对称模仿，否则 L = R 计算区间 SG",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },

  // 洛谷 / 国内OJ (16)
  {
    id: "洛谷 P1290",
    title: "欧几里得的游戏",
    platform: "洛谷 / 国内OJ",
    topic: "构造与去博弈化",
    level: "普及 / 提高-",
    model: "对 (a, b) 当 a ≥ 2b 时先手可选择保留 (b, a mod b) 或 (a mod b + b, b) 控奇偶主动权",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "洛谷 P1430",
    title: "序列取数",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "提高+ / 省选-",
    model: "允许两端一次性取任意连续段：维护区间前缀/后缀极小可留值实现 O(n²) 零和 DP",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "洛谷 P2252",
    title: "[SHOI2002] 取石子游戏",
    platform: "洛谷 / 国内OJ",
    topic: "经典模型与拓扑",
    level: "普及+ / 提高",
    model: "经典 Wythoff 威佐夫双堆博弈：奇异局势满足 a = floor(k * φ), b = a + k",
    chapterId: "classic-models",
    chapterLabel: "02. Wythoff 与 Fibonacci",
    cpp: "cpp/wythoff_fibonacci.hpp"
  },
  {
    id: "洛谷 P2490",
    title: "[SDOI2011] 黑白棋",
    platform: "洛谷 / 国内OJ",
    topic: "Nimber 与博弈计数",
    level: "省选 / NOI-",
    model: "相邻棋子间距化为 Moore Nim_k，按二进制位背包统计选中 ≡ 0 (mod k+1) 堆方案",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/moore_nim.hpp"
  },
  {
    id: "洛谷 P2575",
    title: "高手过招",
    platform: "洛谷 / 国内OJ",
    topic: "SG 代数与变形",
    level: "提高+ / 省选-",
    model: "20 格单行右跳空位为独立子游戏，状压预处理各行 SG 值后全部异或",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "洛谷 P2734",
    title: "[USACO3.3] 游戏 A Game",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "普及+ / 提高",
    model: "双端轮流取单枚石子，区间 DP 直接递推当前行动方最大净胜分差",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "洛谷 P3185",
    title: "[HNOI2007] 分裂游戏",
    platform: "洛谷 / 国内OJ",
    topic: "SG 代数与变形",
    level: "提高+ / 省选-",
    model: "每枚豆子彼此独立，拆至 j, k (i < j ≤ k) 等价 G_i → G_j + G_k，SG(i) = mex{SG(j)⊕SG(k)}",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "洛谷 P3210",
    title: "[HNOI2010] 取石头游戏",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "省选 / NOI-",
    model: "0 将序列拆为双端栈与自由队列，单调栈将局部上凸峰 x ≤ y ≥ z 坍缩为 x + z - y",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "洛谷 P3480",
    title: "[POI2009] KAM-Pebbles",
    platform: "洛谷 / 国内OJ",
    topic: "SG 代数与变形",
    level: "提高+ / 省选-",
    model: "维持单调不降序列取石子，差分构造等价于倒序阶梯 Nim 奇数层异或",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "洛谷 P4096",
    title: "[HEOI2013] Eden的新赌博游戏",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "省选 / NOI-",
    model: "树形结构对抗 DP：自底向上维护先手与后手在子树中的最优必胜代价与方案数",
    chapterId: "stochastic-nonzerosum",
    chapterLabel: "11. 随机与对抗 DP",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "洛谷 P4136",
    title: "棋盘游戏",
    platform: "洛谷 / 国内OJ",
    topic: "经典模型与拓扑",
    level: "普及 / 提高-",
    model: "n × n 网格不重复走步本质为二分图匹配路径博弈：n 为偶数存在完美匹配先手必胜",
    chapterId: "bipartite-path",
    chapterLabel: "03. 二分图与路径博弈",
    cpp: "cpp/graph_path_game.hpp"
  },
  {
    id: "洛谷 P4363",
    title: "[九省联考 2018] 一双木棋",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "省选 / NOI-",
    model: "用长度 h+w 的二进制轮廓线压缩合法阶梯状态，凹角落子等价于相邻 bit 01→10 Minimax",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "洛谷 P4576",
    title: "[CQOI2013] 棋盘游戏",
    platform: "洛谷 / 国内OJ",
    topic: "有环图与猫鼠追逐",
    level: "省选 / NOI-",
    model: "白子 1 步、黑子 1~2 步抓捕问题：引入有限步数上限破环进行四维 Minimax 搜索",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/cat_mouse_game.hpp"
  },
  {
    id: "洛谷 P4654",
    title: "[CEOI2017] Mousetrap",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "NOI / NOI+",
    model: "树上堵边捉鼠：二分操作预算 T，子树次大值转移 f[u] = smx + deg[u] - 1 检验分支封闭",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "洛谷 P5363",
    title: "[SDOI2019] 移动金币",
    platform: "洛谷 / 国内OJ",
    topic: "Nimber 与博弈计数",
    level: "省选 / NOI-",
    model: "m 枚金币空隙化为阶梯 Nim，按位背包计数奇数阶梯堆异或为 0 的组合方案数",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/game_counting.hpp"
  },
  {
    id: "洛谷 P6665",
    title: "[清华集训 2016] Alice and Bob play with Tree / COT3",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "NOI / 集训队",
    model: "删点并剪去到根路径：01-Trie 合并子树 SG 集合并下传全局异或懒标记，O(log V) 求 mex",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },

  // LeetCode / HDU / POJ / Library Checker (13)
  {
    id: "HDU 1524",
    title: "A Chess Game",
    platform: "LeetCode / 其他",
    topic: "SG 代数与变形",
    level: "经典模板",
    model: "DAG 多棋子独立移动的基础 Sprague-Grundy 定理与拓扑 mex 求解",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/graph_game.hpp"
  },
  {
    id: "HDU 1536",
    title: "S-Nim",
    platform: "LeetCode / 其他",
    topic: "SG 代数与变形",
    level: "经典模板",
    model: "给定有限步长集合 S 的 Take-Away 减法游戏 SG 函数打表与异或",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "HDU 1729",
    title: "Stone Game",
    platform: "LeetCode / 其他",
    topic: "SG 代数与变形",
    level: "经典提高",
    model: "单步最多加 x² 个石子：从容量上界 s 倒推边界点 t² + t < s 的分段 SG 公式",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "HDU 1730",
    title: "Northcott Game",
    platform: "LeetCode / 其他",
    topic: "SG 代数与变形",
    level: "经典模板",
    model: "每行黑白双子相对逼近，两子之间空格数 |w - b| - 1 等价于 Nim 堆石子数",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "HDU 2509",
    title: "Be the Winner",
    platform: "LeetCode / 其他",
    topic: "SG 代数与变形",
    level: "经典模板",
    model: "标准 Anti-Nim 取最后石子必败：SJ 定理（SG≠0 且存在 >1 堆，或 SG=0 且全 ≤1）",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "HDU 2516",
    title: "取石子游戏 (Fibonacci Nim)",
    platform: "LeetCode / 其他",
    topic: "经典模型与拓扑",
    level: "经典模板",
    model: "后手每次至多取前手 2 倍：Zeckendorf 斐波那契分解判定（仅 Fib 数先手必败）",
    chapterId: "classic-models",
    chapterLabel: "02. Wythoff 与 Fibonacci",
    cpp: "cpp/wythoff_fibonacci.hpp"
  },
  {
    id: "HDU 3094",
    title: "A tree game",
    platform: "LeetCode / 其他",
    topic: "删边与不平等博弈",
    level: "经典提高",
    model: "无权树删边博弈（Green Hackenbush 树特例）：Colon Principle 递归 ⊕(SG(v)+1)",
    chapterId: "green-hackenbush",
    chapterLabel: "05. Green Hackenbush",
    cpp: "cpp/green_hackenbush.hpp"
  },
  {
    id: "HDU 3595",
    title: "GG and MM",
    platform: "LeetCode / 其他",
    topic: "经典模型与拓扑",
    level: "高阶 SG",
    model: "Every-SG 同时推进全部未结束分量：必胜分量抢最短步、必败分量拖最长步，看最大步奇偶",
    chapterId: "cp-contest-advanced",
    chapterLabel: "17. 竞赛高阶实战",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "HDU 6173",
    title: "Boring Game",
    platform: "LeetCode / 其他",
    topic: "Nimber 与博弈计数",
    level: "区域赛金牌",
    model: "二维子矩形并集的 lowbit(x) ⊗ lowbit(y) 双线性扫描线 O(M log M) 求解（N ≤ 10⁹）",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_omnibus_algebra_search.hpp"
  },
  {
    id: "POJ 1704",
    title: "Georgia and Bob",
    platform: "LeetCode / 其他",
    topic: "SG 代数与变形",
    level: "经典模板",
    model: "同向不能越过棋子的左移棋局：相邻间距分组转化为经典阶梯 Nim",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "LeetCode 913",
    title: "Cat and Mouse",
    platform: "LeetCode / 其他",
    topic: "有环图与猫鼠追逐",
    level: "Hard / 经典",
    model: "无向有环图猫鼠追逐模板题：出度递减 + 队列逆推 BFS 精确识别 M win / C win / Draw 环",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/cat_mouse_game.hpp"
  },
  {
    id: "LeetCode 1728",
    title: "Cat and Mouse II",
    platform: "LeetCode / 其他",
    topic: "有环图与猫鼠追逐",
    level: "Hard / 进阶",
    model: "网格带墙与跳跃距离限制的三态有环猫鼠追逐，Retrograde BFS 逆向传播胜负",
    chapterId: "cat-and-mouse",
    chapterLabel: "07. 猫鼠与有环逆推",
    cpp: "cpp/cat_mouse_game.hpp"
  },
  {
    id: "Library Checker",
    title: "Nim Product",
    platform: "LeetCode / 其他",
    topic: "Nimber 与博弈计数",
    level: "标准评测基准",
    model: "64 位 Nimber 域 F_{2^64} 查表分治高速乘法（10^6 次查询级别优化）",
    chapterId: "nimber-field",
    chapterLabel: "04. Nimber 域与翻硬币",
    cpp: "cpp/nimber.hpp"
  },
  {
    id: "CF1149E",
    title: "Election Promises",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "Div.1 E / ★2400",
    model: "按 color(u)=mex{color(v)} 划分拓扑层级，保持每层异或和 X_c=0 并联动修平所有下层后继",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_omnibus_algebra_search.hpp"
  },
  {
    id: "CF1312F",
    title: "Attack on Red Kingdom",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "Edu F / ★2200",
    model: "三类攻击禁用连续同型动作：三态混合 SG 矩阵打表＋自动周期寻址降维至 10¹⁸",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "CF850C",
    title: "Arpa and a game with Mojtaba",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "Div.1 C / ★2100",
    model: "质因子相互独立，单个质数指数集合压位掩码上做 DAG 记忆化 SG 异或",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "CF1383B",
    title: "GameGame",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "Div.1 B / ★1900",
    model: "最高位 1 的计数决定分奇偶博弈对称性：4k+1 个数时先手必胜，4k+3 时看其余偶堆奇偶性",
    chapterId: "constructive-modeling",
    chapterLabel: "12. 去博弈化构造",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "CF1704F",
    title: "Colouring Game",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "Div.1+2 F / ★2600",
    model: "异色格子计净胜差 + 同色极长连续段等价于 Dawson's Chess / Octal 0.007 周期 SG 异或",
    chapterId: "smith-octal-nimstring",
    chapterLabel: "14. 八进制与 Misère 商",
    cpp: "cpp/misere_loopy_octal.hpp"
  },
  {
    id: "NC 15916",
    title: "下棋 (补图 DAG)",
    platform: "洛谷 / 国内OJ",
    topic: "经典模型与拓扑",
    level: "牛客 / ICPC 高阶",
    model: "u>v 补图 DAG O(N+M) 线性 global_mex 计数求 SG，配合离线右端点扫描线段树求区间入口 mex",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_omnibus_algebra_search.hpp"
  },
  {
    id: "GDOI2022 划愤",
    title: "排列 N 元组矩阵博弈",
    platform: "洛谷 / 国内OJ",
    topic: "Nimber 与博弈计数",
    level: "省选压轴",
    model: "N! 个 N 元组拆解为 2^N-1 子元组的 Tartan 乘积游戏，特征 2 下恒等式归约为 F_{2^64} Nimber 行列式消元",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_omnibus_algebra_search.hpp"
  },
  {
    id: "洛谷 P2148",
    title: "SDOI2009 E&D",
    platform: "洛谷 / 国内OJ",
    topic: "SG 代数与变形",
    level: "省选经典",
    model: "成对分石问题三维归纳表露出规律 SG(a,b) = ctz(~((a-1)|(b-1)))，O(1) 判定多组石堆",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "洛谷 P3235",
    title: "HNOI2014 江南乐",
    platform: "洛谷 / 国内OJ",
    topic: "SG 代数与变形",
    level: "省选经典",
    model: "将 n 分拆成若干大致相等的段：数论分块合并相同 (n/k) 余数与商值奇偶性，O(V√V) 计算 SG",
    chapterId: "sg-algebra",
    chapterLabel: "01. SG 代数进阶",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "洛谷 P4279",
    title: "SHOI2008 小约翰的游戏",
    platform: "洛谷 / 国内OJ",
    topic: "SG 代数与变形",
    level: "省选模板",
    model: "标准 Misère Nim 母题：SG ≠ 0 且存在 >1 堆或 SG = 0 且全 ≤ 1（anti_icg_first_wins）",
    chapterId: "moore-welter-misere",
    chapterLabel: "09. Moore Nim 与 Misère",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "Du2018 万级树 Hackenbush",
    title: "稀疏 Dyadic 蓝红树",
    platform: "洛谷 / 国内OJ",
    topic: "超现实数与不平等树串",
    level: "集训队讲义",
    model: "N ≤ 10⁵ 树上不平等 Hackenbush：offset 惰性移位 + 小到大二进制正负比特位消元归并 O(N log² N)",
    chapterId: "du-surreal-trees-cutcake",
    chapterLabel: "21. 万级树与超限 Hackenbush",
    cpp: "cpp/surreal_tree_duels_bargaining.hpp"
  },
  {
    id: "Du2018 超限括号串",
    title: "u(v)w 无限 01 博弈串",
    platform: "洛谷 / 国内OJ",
    topic: "超现实数与不平等树串",
    level: "集训队讲义",
    model: "三阶序数层级 (ω 系数, BigFrac 有理等比常项, 1/ω 末尾尾缀) 精确零误差判定和游胜负",
    chapterId: "du-surreal-trees-cutcake",
    chapterLabel: "21. 万级树与超限 Hackenbush",
    cpp: "cpp/surreal_tree_duels_bargaining.hpp"
  },
  {
    id: "Du2018 纸带双格 Col",
    title: "LnR / LnL / RnR 分治",
    platform: "洛谷 / 国内OJ",
    topic: "超现实数与不平等树串",
    level: "集训队讲义",
    model: "纸带禁止同色邻接的 2 格不平等放置：R5R = {*,0|1} = 1/2，SeatingCouplesSolver 自动兼顾 WW Couples",
    chapterId: "du-surreal-trees-cutcake",
    chapterLabel: "21. 万级树与超限 Hackenbush",
    cpp: "cpp/surreal_tree_duels_bargaining.hpp"
  },
  {
    id: "WW Cutcake",
    title: "横竖切蛋糕 (10¹⁸)",
    platform: "LeetCode / 其他",
    topic: "超现实数与不平等树串",
    level: "Winning Ways Ch.2",
    model: "O(1) 位运算闭式：k = ⌊log₂ min(h,w)⌋，按 h ≤ w 与否精确返回 ∓(⌊max/2^k⌋ - 1)",
    chapterId: "du-surreal-trees-cutcake",
    chapterLabel: "21. 万级树与超限 Hackenbush",
    cpp: "cpp/surreal_tree_duels_bargaining.hpp"
  },
  {
    id: "Ferguson Timing & CE",
    title: "有声/静默决斗 · Blotto · CE",
    platform: "LeetCode / 其他",
    topic: "随机 / 时机与一般和博弈",
    level: "Ferguson 全书核心",
    model: "p₁+p₂=1 决斗阈值、Blotto 资源零和、两阶段 Simplex 求 Aumann 相关均衡及 Chicken 最大福利 10.5",
    chapterId: "ferguson-duels-bargaining-penney",
    chapterLabel: "22. 决斗 / 相关均衡 / 议价",
    cpp: "cpp/surreal_tree_duels_bargaining.hpp"
  },
  {
    id: "Ferguson Bargaining & ESS",
    title: "Nash/Rubinstein 议价 · 投票权",
    platform: "LeetCode / 其他",
    topic: "随机 / 时机与一般和博弈",
    level: "Ferguson / 经济学",
    model: "Pareto 上凸壳三分、贴现比 (1-δ₂)/(1-δ₁δ₂)、ESS 切空间 Cholesky 负定与 O(n²Σw) 投票权 DP",
    chapterId: "ferguson-duels-bargaining-penney",
    chapterLabel: "22. 决斗 / 相关均衡 / 议价",
    cpp: "cpp/surreal_tree_duels_bargaining.hpp"
  },
  {
    id: "WW Penney & Richman",
    title: "Penney 领数 · Richman 竞价",
    platform: "LeetCode / 其他",
    topic: "随机 / 时机与一般和博弈",
    level: "Winning Ways Ch.14+",
    model: "不等长 Conway-Li 硬币领先数与非传递反制、图竞拍 R(u)=(min+max)/2、Conway 士兵 φ^(-d) 界",
    chapterId: "ferguson-duels-bargaining-penney",
    chapterLabel: "22. 决斗 / 相关均衡 / 议价",
    cpp: "cpp/surreal_tree_duels_bargaining.hpp"
  },
  {
    id: "Ulam-Rényi Liar Search",
    title: "k-谎言交互二分查找",
    platform: "LeetCode / 其他",
    topic: "构造与去博弈化",
    level: "Winning Ways / 信息论",
    model: "Spencer 二项筹码势能界与平衡对半拆分，修正小 N 奇偶体积鸿沟（N=3, k=1 最少 5 次询问）",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_omnibus_algebra_search.hpp"
  },
  {
    id: "k-Cops and Robber",
    title: "一般无向图多警察追逃",
    platform: "LeetCode / 其他",
    topic: "有环图与猫鼠追逐",
    level: "图论经典",
    model: "允许原地驻足的分层同步 Retrograde BFS：树图 c=1、C₅ 环图 c=2、Petersen 图双警必定失败 (c=3)",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_omnibus_algebra_search.hpp"
  },
  {
    id: "ONAG Remoteness & Tiny",
    title: "Steinhaus 复合合取和与 Tiny (+_x) 微小数序列",
    platform: "LeetCode / 其他",
    topic: "经典模型与拓扑",
    level: "ONAG 原著精粹",
    model: "O(V+E) 四表联合计算 Normal/Misère Remoteness 与 Suspense，以及 0<x<y ⇒ k·+_y ≪ +_x 首非零净重判胜",
    chapterId: "onag-ww-ferguson-epilogue",
    chapterLabel: "24. ONAG/WW3/Ferguson 终章",
    cpp: "cpp/onag_ww_ferguson_epilogue.hpp"
  },
  {
    id: "WW3 Mock Turtles &棋盘",
    title: "Mock Turtles · Acrostic · Fox & Geese · Magic 15 · Lewthwaite",
    platform: "LeetCode / 其他",
    topic: "经典模型与拓扑",
    level: "WW 卷三经典",
    model: "Odious 奇 popcount 闭式、Acrostic r⊕c、6×6 Fox&Geese DAG 极小极大、洛书≡井字棋、Lewthwaite 二分匹配奇偶",
    chapterId: "onag-ww-ferguson-epilogue",
    chapterLabel: "24. ONAG/WW3/Ferguson 终章",
    cpp: "cpp/onag_ww_ferguson_epilogue.hpp"
  },
  {
    id: "Ferguson NTU All-In",
    title: "Latin Square · TU Bargaining · Shapley λ-Transfer & All-In 残局",
    platform: "LeetCode / 其他",
    topic: "经典模型与拓扑",
    level: "Ferguson 原著终局",
    model: "Latin 方均值闭式、Nash-TU (σ±δ)/2、帕累托斜边与顶点二分求解 Shapley λ-Transfer 及 All-In (65/6, 535/6)",
    chapterId: "onag-ww-ferguson-epilogue",
    chapterLabel: "24. ONAG/WW3/Ferguson 终章",
    cpp: "cpp/onag_ww_ferguson_epilogue.hpp"
  },
  {
    id: "AGC016F",
    title: "Games on DAG",
    platform: "AtCoder",
    topic: "Nimber 与博弈计数",
    level: "AGC F / ★2500",
    model: "补集状压 DP 统计 SG(0)=SG(1) 的子图数：按 SG=0 独立集 S 与 SG≥1 集合 T 分层转移 O(N·3^N)",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_ultimate_ext.hpp"
  },
  {
    id: "ARC105D",
    title: "Let's Play Nim",
    platform: "AtCoder",
    topic: "构造与去博弈化",
    level: "ARC D / ★1900",
    model: "N 奇后手先走 Nim 霸占最大盘必胜；N 偶当且仅当袋子可两两配对相等时后手镜像迫使异或为 0 获胜",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "CF1110G",
    title: "Tree-Tac-Toe",
    platform: "Codeforces",
    topic: "区间 / 树形与结构 DP",
    level: "Div.1+2 G / ★2600",
    model: "初始白点挂接三叶爪归约为空树：判 deg≥4、deg=3 且含≥2 个非叶邻点，或双 deg=3 点边距离为偶数",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_advanced_games.hpp"
  },
  {
    id: "CF1194D",
    title: "1-2-K Game",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "Edu D / ★1700",
    model: "k%3≠0 时周期 3；k%3=0 时周期 k+1，令 r=n mod (k+1)，仅 r%3=0 且 r≠k 为必败态",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "CF1363C",
    title: "Game On Leaves",
    platform: "Codeforces",
    topic: "构造与去博弈化",
    level: "Div.2 C / ★1600",
    model: "特判 deg(x)≤1 一步直胜；否则双方避开暴露 x 直到剩 3 点，故先手胜当且仅当 n 为偶数",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "洛谷 P1288",
    title: "取数游戏 II",
    platform: "洛谷 / 国内OJ",
    topic: "经典模型与拓扑",
    level: "普及+ / 提高",
    model: "环上沿正权边清零封死退路：当且仅当顺/逆时针到首个 0 边的连续正权边数之一为奇数时先手必胜",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/graph_game.hpp"
  },
  {
    id: "ARC091F",
    title: "Strange Nim",
    platform: "AtCoder",
    topic: "SG 代数与变形",
    level: "ARC F / ★2400",
    model: "单堆可取 1..⌊A/K⌋：商跳跃递推一次跨过 ⌊r/(q+1)⌋ 步，单堆 O(√A) 计算极大值域 SG",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "ABC255G",
    title: "Constrained Nim",
    platform: "AtCoder",
    topic: "SG 代数与变形",
    level: "ABC G / ★2400",
    model: "M 条禁用转移 Nim：追踪被完全封锁全前驱的重复 SG 值维护全局双射偏移量，O((N+M) log M)",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "CF768E",
    title: "Game of Stones",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "★2100",
    model: "同堆禁取重复步长：SG 精确等于满足 k(k+1)/2 ≤ s 的最大三角数序号 k（0,1,1,2,2,2,…）",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/take_break_sg.hpp"
  },
  {
    id: "CF812E",
    title: "Sagheer and Apple Tree",
    platform: "Codeforces",
    topic: "SG 代数与变形",
    level: "Div.2 E / ★2000",
    model: "到叶距离偶节点等价阶梯 Nim 有效堆，开局按总异或 X 分类统计一次交换成必败态方案数",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_matrix_solutions.hpp"
  },
  {
    id: "洛谷 P2599",
    title: "[ZJOI2009] 取石子游戏",
    platform: "洛谷 / 国内OJ",
    topic: "区间 / 树形与结构 DP",
    level: "省选 / NOI-",
    model: "双端取任意石子：维护区间左/右端唯一必败石子阈值 L[l][r] 与 R[l][r] 实现 O(N²) 递推",
    chapterId: "cp-omnibus-complement-ulam",
    chapterLabel: "23. 补图/谎言/追逃收官",
    cpp: "cpp/cp_advanced_games.hpp"
  }
];

function renderProblemRow(p) {
  const searchBlob = `${p.id} ${p.title} ${p.platform} ${p.topic} ${p.level} ${p.model} ${p.chapterLabel} ${p.cpp || ""}`.toLowerCase();
  const cppBtn = p.cpp
    ? `<button type="button" class="code-modal-trigger" data-cpp="${esc(p.cpp)}">${esc(p.cpp)}</button>`
    : "";

  return `
    <tr data-platform="${esc(p.platform)}" data-topic="${esc(p.topic)}" data-search="${esc(searchBlob)}">
      <td>
        <span class="pm-problem-id">${esc(p.id)}</span>
        <span class="pm-problem-name">${esc(p.title)}</span>
      </td>
      <td>
        <div class="pm-meta-stack">
          <span class="badge">${esc(p.platform)}</span>
          <span class="badge level-adv">${esc(p.topic)}</span>
          <span class="badge">${esc(p.level)}</span>
        </div>
      </td>
      <td>${esc(p.model)}</td>
      <td>
        <div class="pm-actions-cell">
          <a class="pm-chapter-link" href="#${esc(p.chapterId)}">${esc(p.chapterLabel)} ↗</a>
          ${cppBtn}
        </div>
      </td>
    </tr>
  `;
}

export function renderProblemMatrixHtml() {
  const platformButtons = PLATFORM_FILTERS.map(
    (pf, idx) =>
      `<button type="button" class="pm-pill" data-pm-platform="${esc(pf)}" aria-pressed="${idx === 0 ? "true" : "false"}">${esc(pf)}</button>`
  ).join("");

  const topicOptions = TOPIC_FILTERS.map(
    (tp) => `<option value="${esc(tp)}">${esc(tp)}</option>`
  ).join("");

  const rowsHtml = PROBLEM_DB.map(renderProblemRow).join("");

  return `
    <div class="lab-panel" data-problem-matrix>
      <div class="pm-filter-row">
        <div class="pm-platform-group" role="group" aria-label="按平台筛选真题">
          ${platformButtons}
        </div>
        <span class="badge level-adv" id="pm-count" aria-live="polite">显示 ${PROBLEM_DB.length} / ${PROBLEM_DB.length} 题</span>
      </div>
      <div class="lab-controls">
        <span class="control-pair">
          <label for="pm-topic">专题分类：</label>
          <select id="pm-topic" class="lab-select">${topicOptions}</select>
        </span>
        <span class="control-pair" style="flex:1 1 14rem;">
          <label for="pm-search">关键词搜索：</label>
          <input type="search" id="pm-search" class="lab-input" style="inline-size:100%;max-inline-size:22rem;" placeholder="搜题号 / 题名 / 技巧 (如 Trie, Nimber, 阶梯)..." autocomplete="off">
        </span>
        <button type="button" class="btn" id="pm-reset">重置筛选</button>
      </div>
      <div class="pm-table-wrap" role="region" aria-label="竞赛博弈论经典真题速查矩阵" tabindex="0">
        <table>
          <caption class="visually-hidden">竞赛博弈论真题速查矩阵：支持平台、专题与关键词组合过滤</caption>
          <thead>
            <tr>
              <th scope="col" style="inline-size:9.5rem;">题号与名称</th>
              <th scope="col" style="inline-size:9.25rem;">平台 / 专题 / 难度</th>
              <th scope="col">核心建模与破局技巧</th>
              <th scope="col" style="inline-size:15.5rem;">站内章节 &amp; C++ 模板</th>
            </tr>
          </thead>
          <tbody id="pm-tbody">
            ${rowsHtml}
            <tr id="pm-empty" hidden>
              <td colspan="4" class="pm-empty-cell">未找到匹配的竞赛真题，请放宽平台、专题或关键词筛选条件。</td>
            </tr>
          </tbody>
        </table>
      </div>
    </div>
  `;
}

export function initProblemMatrix(options = {}) {
  if (typeof document === "undefined") return;
  const onModalTrigger = typeof options === "function" ? options : options?.onModalTrigger;

  let root = document.querySelector("[data-problem-matrix]");
  let injectedHere = false;
  if (!root) {
    const host = document.getElementById("problem-index");
    if (!host) return;
    ensureStyles();
    host.innerHTML = renderProblemMatrixHtml();
    root = host.querySelector("[data-problem-matrix]") || host;
    injectedHere = true;
  } else {
    ensureStyles();
  }

  const platformBtns = [...root.querySelectorAll("[data-pm-platform]")];
  const topicSel = root.querySelector("#pm-topic");
  const searchInput = root.querySelector("#pm-search");
  const resetBtn = root.querySelector("#pm-reset");
  const countBadge = root.querySelector("#pm-count");
  const tbody = root.querySelector("#pm-tbody");
  const emptyRow = root.querySelector("#pm-empty");
  if (!tbody || !topicSel || !searchInput) return;

  const dataRows = [...tbody.querySelectorAll("tr[data-platform]")];
  let activePlatform = "全部";

  if (typeof onModalTrigger === "function") {
    root.querySelectorAll(".code-modal-trigger").forEach((btn) => {
      if (injectedHere) {
        btn.addEventListener("click", () => onModalTrigger(btn.dataset.cpp, btn));
      } else {
        // Replace button node to strip any pre-bound anonymous trigger so callback fires cleanly once
        const fresh = btn.cloneNode(true);
        btn.replaceWith(fresh);
        fresh.addEventListener("click", () => onModalTrigger(fresh.dataset.cpp, fresh));
      }
    });
  }

  function applyFilter() {
    const topic = topicSel.value;
    const query = searchInput.value.trim().toLowerCase();
    const tokens = query ? query.split(/\s+/).filter(Boolean) : [];
    let visible = 0;

    for (const row of dataRows) {
      const pfMatch = activePlatform === "全部" || row.dataset.platform === activePlatform;
      const tpMatch = topic === "全部专题" || row.dataset.topic === topic;
      const hay = row.dataset.search || "";
      const kwMatch = tokens.every((tk) => hay.includes(tk));
      const show = pfMatch && tpMatch && kwMatch;
      row.hidden = !show;
      if (show) visible++;
    }

    if (emptyRow) emptyRow.hidden = visible > 0;
    if (countBadge) {
      countBadge.textContent = `显示 ${visible} / ${dataRows.length} 题`;
    }
  }

  platformBtns.forEach((btn) => {
    btn.addEventListener("click", () => {
      activePlatform = btn.dataset.pmPlatform || "全部";
      platformBtns.forEach((b) => b.setAttribute("aria-pressed", String(b === btn)));
      applyFilter();
    });
  });

  topicSel.addEventListener("change", applyFilter);
  searchInput.addEventListener("input", applyFilter);
  searchInput.addEventListener("keydown", (ev) => {
    if (ev.key === "Escape" && searchInput.value) {
      ev.preventDefault();
      searchInput.value = "";
      applyFilter();
    }
  });

  resetBtn?.addEventListener("click", () => {
    activePlatform = "全部";
    platformBtns.forEach((b) => b.setAttribute("aria-pressed", String(b.dataset.pmPlatform === "全部")));
    topicSel.value = "全部专题";
    searchInput.value = "";
    applyFilter();
  });

  applyFilter();
}
