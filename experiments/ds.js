export function mount(root,id,esc) {
  const x = {id, category: id === "binary_lifting" ? "jump" : ""};
  const $ = selector => root.querySelector(selector);
function waveletLab() {
  const pos = $("#wm-pos"),
    value = $("#wm-value"),
    left = $("#wm-left"),
    right = $("#wm-right"),
    rank = $("#wm-k");
  function update() {
    let row = [4, 1, 4, 2, 7, 1, 6, 3].map((v) => ({ v }));
    if (pos) row.splice(+pos.value, 0, { v: +value.value, added: true });
    let l = +left.value;
    right.min = l + 1;
    let r = +right.value;
    rank.max = r - l - 1;
    let k = +rank.value,
      answer = 0;
    const cells = (render) =>
      `<div class="cells">${row.map((item, i) => `<span class="${i >= l && i < r ? "chosen" : ""} ${item.added ? "inserted" : ""}">${render(item.v)}</span>`).join("")}</div>`;
    let html = `<b>查询 [${l}, ${r})，k = ${k}</b>${cells((x) => x)}`;
    for (let bit = 2; bit >= 0; --bit) {
      const digit = (x) => (x >> bit) & 1;
      const zero = row.filter((x) => !digit(x.v)),
        one = row.filter((x) => digit(x.v));
      const ones = (i) => row.slice(0, i).filter((x) => digit(x.v)).length;
      const a = ones(l),
        b = ones(r),
        count = r - l - b + a,
        goRight = k >= count;
      html += `<div>第 ${bit} 位 · [${l}, ${r}) 内有 ${count} 个 0</div>${cells(digit)}`;
      if (pos) {
        const i = row.findIndex((x) => x.added),
          s = ones(i),
          v = digit(row[i].v);
        html += `<small>插入位置 ${i} → ${v ? zero.length + s : i - s}（${v ? "零数 " + zero.length + " + 前缀一数 " + s : "前缀零数 " + (i - s)}）</small><br>`;
      }
      if (goRight) {
        l = zero.length + a;
        r = zero.length + b;
        k -= count;
        answer += 1 << bit;
      } else {
        l -= a;
        r -= b;
      }
      html += `<small>选 ${Number(goRight)} → [${l}, ${r})，k = ${k}</small><hr>`;
      row = zero.concat(one);
    }
    $("#wm-result").innerHTML = html + `<strong>答案为 ${answer}</strong>`;
  }
  for (const slider of [pos, value, left, right, rank])
    if (slider) slider.oninput = update;
  update();
}
function rankLab() {
  const sample = [4, 1, 4, 2, 7, 1, 6, 3];
  const keys = [...new Set(sample)].sort((a, b) => a - b);
  const [left, right, rank] = ["left", "right", "rank"].map((id) =>
    $("#lab-" + id),
  );
  function update() {
    const l = +left.value;
    right.min = l + 1;
    const r = +right.value;
    rank.max = r - l - 1;
    let k = +rank.value,
      lo = 0,
      hi = keys.length;
    const part = sample.slice(l, r);
    const steps = [];
    while (hi - lo > 1) {
      const mid = (lo + hi) >> 1,
        cut = keys[mid];
      const prefix = (end) =>
        sample.slice(0, end).filter((x) => x >= keys[lo] && x < cut).length;
      const a = prefix(l),
        b = prefix(r),
        c = b - a;
      const goLeft = k < c;
      steps.push(
        `<li>左侧 [${keys[lo]}, ${cut}) 有 ${b} − ${a} = ${c} 项。<br>k = ${k}，${goLeft ? "向左，排名不变" : "向右，扣除 " + c + " 项"}。</li>`,
      );
      if (goLeft) hi = mid;
      else {
        lo = mid;
        k -= c;
      }
    }
    $("#lab-result").innerHTML =
      `<div class="cells">${sample.map((x, i) => `<span class="${l <= i && i < r ? "chosen" : ""}">${x}</span>`).join("")}</div><b>[${l}, ${r}) 内 k = ${rank.value}，答案为 ${keys[lo]}</b><ol>${steps.join("")}</ol>排序核对　${part.sort((a, b) => a - b).join(" · ")}`;
  }
  for (const slider of [left, right, rank]) slider.oninput = update;
  update();
}
function rangeSegTreeLab() {
  const steps = [
    ["add(1, 4, 2)", 1, 4, 1, 2],
    ["assign(0, 2, 3)", 0, 2, 0, 3],
    ["mul(2, 4, -1)", 2, 4, -1, 0],
    ["set(2, 0)", 2, 3, 0, 0],
  ];
  const back = $("#range-back"), next = $("#range-next");
  let step = 0;
  function update() {
    const a = [1, 2, 3, 4];
    for (const [, l, r, k, b] of steps.slice(0, step))
      for (let i = l; i < r; ++i) a[i] = k * a[i] + b;
    const [call, l, r] = steps[step - 1] ?? ["", 0, 0];
    $("#range-call").textContent = step ? "第 " + step + " 步　t." + call : "初始数组";
    $("#range-array").innerHTML = a.map((v, i) =>
      '<span class="' + (l <= i && i < r ? 'chosen' : '') + '"><small>a[' + i + ']</small><b>' + v + '</b></span>'
    ).join("");
    const stats = [a.reduce((s, x) => s + x, 0), Math.min(...a), Math.max(...a)];
    $("#range-output").textContent = "t.prod(0, 4) = {" + stats.join(", ") + "}";
    back.disabled = step === 0;
    next.textContent = step < steps.length ? "执行 t." + steps[step][0] : "回到初始数组";
  }
  back.onclick = () => { --step; update(); };
  next.onclick = () => { step = (step + 1) % (steps.length + 1); update(); };
  update();
}
function tagLab() {
  const ops = {
    add: [1, 3, "加 3"],
    mul: [2, 0, "乘 2"],
    set: [0, 5, "覆盖为 5"],
  };
  function update() {
    const [a, b, first] = ops[$("#first-op").value],
      [c, d, last] = ops[$("#second-op").value];
    const xs = [1, 2, 4, 7],
      ys = xs.map((x) => a * x + b),
      zs = ys.map((y) => c * y + d);
    const cells = (title, row) =>
      `<div>${title}<div class="cells">${row.map((x) => `<span>${x}</span>`).join("")}<span class="chosen">Σ ${row.reduce((s, x) => s + x, 0)}</span></div></div>`;
    $("#tag-result").innerHTML =
      cells("初始区间", xs) +
      cells(first, ys) +
      cells(last, zs) +
      `<b>合成标记　${c * a}x + ${c * b + d}</b><p>新标记 f 作用在旧标记 g 之后。composition(f, g) = f(g(x))，所以区间和变为 ${c * a} × 14 + ${c * b + d} × 4 = ${zs.reduce((s, x) => s + x, 0)}。</p>`;
  }
  $("#first-op").onchange = $("#second-op").onchange = update;
  update();
}
function jumpLab() {
  const to = [1, 2, 3, 4, 2],
    w = [3, 1, 4, 1, 5];
  function update() {
    let v = +$("#jump-start").value,
      k = +$("#jump-steps").value,
      sum = 0;
    const steps = [];
    let next = to,
      weight = w;
    for (let size = 1; size <= k; size *= 2) {
      if (k & size) {
        steps.push(
          `<li>走 ${size} 步　${v} → ${next[v]}，累加 ${weight[v]}</li>`,
        );
        sum += weight[v];
        v = next[v];
      }
      weight = weight.map((x, i) => x + weight[next[i]]);
      next = next.map((i) => next[i]);
    }
    const start = +$("#jump-start").value;
    const path = [];
    let u = start;
    while (!path.includes(u)) {
      path.push(u);
      u = to[u];
    }
    const depth = path.indexOf(u);
    $("#jump-result").innerHTML =
      `<b>从 ${$("#jump-start").value} 出发走 ${k} 步</b><ol>${steps.join("")}</ol>终点 ${v}，累计权值 ${sum}<p>${depth ? "起点在环外" : "起点在环内"} · 入环点 ${u} · 到环距离 ${depth} · 环长 ${path.length - depth}</p>`;
  }
  $("#jump-start").oninput = $("#jump-steps").oninput = update;
  update();
}
function versionLab(x) {
  const left = $("#copy-l"),
    right = $("#copy-r"),
    multiply = $("#copy-multiply");
  const original = [1, 2, 3, 4, 5, 6, 7, 8];
  const dst = original.map((v) => v + 4);
  function update() {
    const l = +left.value;
    right.min = l;
    const r = +right.value;
    const src = multiply.checked ? original.map((v) => v * 2) : original;
    const inside = (i) => i >= l && i < r;
    const result = dst.map((v, i) => (inside(i) ? src[i] : v));
    const row = (name, a, highlight) =>
      `<div>${name}<div class="cells">${a.map((v, i) => `<span class="${highlight(i) ? "chosen" : ""}">${v}</span>`).join("")}</div></div>`;
    const blocks = [];
    function visit(a, b) {
      if (l === r || b <= l || a >= r) blocks.push(`A[${a},${b})`);
      else if (l <= a && b <= r) blocks.push(`B[${a},${b})`);
      else {
        const m = (a + b) / 2;
        visit(a, m);
        visit(m, b);
      }
    }
    visit(0, 8);
    const joins = blocks.length - 1;
    // 这里只有整段修改过的版本才有根标记。直接复用整棵树无需下传。
    const tagged = joins
      ? blocks.filter((v) => multiply.checked || v.startsWith("A")).length
      : 0;
    const op = x.id === "persistent_affine" ? "copy" : "copy_range";
    $("#copy-result").innerHTML =
      `<b>${op}(A, B, ${l}, ${r})</b>` +
      row("A · 原数组各项加 4", dst, (i) => !inside(i)) +
      row(
        multiply.checked ? "B · 原数组各项乘 2" : "B · 未修改的原数组",
        src,
        inside,
      ) +
      row("新版本 · 高亮部分来自 B", result, inside) +
      `<b>区间总和 ${result.reduce((a, b) => a + b, 0)}</b><p>从两棵树中选取的整段</p><code>${blocks.join(" + ")}</code>
       <p id="copy-cost">新增 ${joins + tagged} 个节点。${joins ? `合并边界需要 ${joins} 个父节点，另有 ${tagged} 个子树根需要补上祖先标记。其余子树直接共享。` : "整棵树直接使用旧根。"}</p>`;
  }
  left.oninput = right.oninput = multiply.oninput = update;
  update();
}
function timelineLab() {
  const intervals = [
    ["A–B", 0, 6],
    ["B–C", 1, 8],
    ["A–C", 3, 7],
  ];
  const slider = $("#time-step");
  function update() {
    const t = +slider.value;
    const active = intervals.filter(([, l, r]) => l <= t && t < r);
    const path = [];
    for (let size = 8; size; size >>= 1) {
      const l = Math.floor(t / size) * size,
        r = l + size;
      const here = active
        .filter(([, a, b]) => {
          const parent = Math.floor(t / (size * 2)) * size * 2;
          return (
            a <= l &&
            r <= b &&
            (size === 8 || a > parent || b < parent + 2 * size)
          );
        })
        .map(([name]) => name);
      path.push(
        `<li>[${l}, ${r})　${here.length ? "加入 " + here.join("、") : "无新增约束"}</li>`,
      );
    }
    $("#time-result").innerHTML =
      intervals
        .map(
          ([name, l, r]) =>
            `<div>${name} · [${l}, ${r})<div class="cells">${Array.from({ length: 8 }, (_, i) => `<span class="${l <= i && i < r ? "chosen" : ""} ${i === t ? "cursor" : ""}">${i}</span>`).join("")}</div></div>`,
        )
        .join("") +
      `<b>时刻 ${t} · ${active.length === 3 ? "三条边组成奇环，无法二染色" : "可以二染色"}</b><ol>${path.join("")}</ol><p>离开当前节点时，撤销在该节点加入的约束。</p>`;
  }
  slider.oninput = update;
  update();
}
function matrixLab() {
  const split = $("#matrix-cut"),
    sample = $("#matrix-word");
  // Run the single-character DP from every start state to get a segment matrix.
  function transitions(word) {
    return Array.from({ length: 5 }, (_, i) => {
      let row = Array(5).fill(Infinity);
      row[i] = 0;
      for (const c of word) {
        const next = Array(5).fill(Infinity);
        for (let j = 0; j <= 4; j++) {
          next[j] = Math.min(next[j], row[j] + 1);
          if (c === "6" && j >= 3) continue;
          const k = c === "2017"[j] ? j + 1 : j;
          next[k] = Math.min(next[k], row[j]);
        }
        row = next;
      }
      return row;
    });
  }
  const fmt = (x) => (Number.isFinite(x) ? x : "∞");
  function update() {
    const word = sample.value;
    split.max = word.length;
    const k = Number(split.value);
    const l = word.slice(0, k),
      r = word.slice(k);
    const left = transitions(l)[0],
      right = transitions(r).map((row) => row[4]);
    const cost = left.map((v, i) => v + right[i]),
      best = Math.min(...cost);
    const cell = (v, i) =>
      `<td class="${cost[i] === best && Number.isFinite(best) ? "opt" : ""}">${fmt(v)}</td>`;
    const row = (name, vs) =>
      `<tr><th scope="row">${name}</th>${vs.map(cell).join("")}</tr>`;
    $("#matrix-result").innerHTML =
      `<p>左段 <code>${esc(l) || "ε"}</code>　右段 <code>${esc(r) || "ε"}</code></p>
    <table><thead><tr><th>状态</th>${["ε", "2", "20", "201", "2017"].map((x) => `<th scope="col">${x}</th>`).join("")}</tr></thead>
    <tbody>${row("左段", left)}${row("右段", right)}${row("合计", cost)}</tbody></table>
    <p><strong>${Number.isFinite(best) ? "最少删除 " + best + " 个字符" : "无法保留 2017，答案为 -1"}</strong></p>`;
  }
  split.oninput = sample.onchange = update;
  update();
}
function xorLab() {
  const a = [5, -8, 4, -2, 3, -6, 2, -1],
    controls = $("#xor-buttons");
  let mask = 0;
  function update() {
    const order = a.map((_, i) => i ^ mask);
    let best = 0,
      l = 0,
      r = 0;
    for (let i = 0; i < a.length; i++) {
      let total = 0;
      for (let j = i; j < a.length; j++) {
        total += a[order[j]];
        if (total > best) {
          best = total;
          l = i;
          r = j + 1;
        }
      }
    }
    for (const button of controls.querySelectorAll("[data-bit]"))
      button.setAttribute(
        "aria-pressed",
        String(Boolean(mask & (1 << Number(button.dataset.bit)))),
      );
    const cells = (values, highlight = false) =>
      `<div class="cells">${values.map((v, i) => `<span class="${highlight && i >= l && i < r ? "chosen" : ""}">${v}</span>`).join("")}</div>`;
    $("#xor-result").innerHTML =
      `<strong>mask = ${mask}（${mask.toString(2).padStart(3, "0")}）</strong>
    <p>原数组</p>${cells(a)}
    <p>每个位置读取的原下标 i xor mask</p>${cells(order)}
    <p>重排后 · 高亮为最优子段</p>${cells(
      order.map((i) => a[i]),
      true,
    )}
    <b>[${l}, ${r}) 的和为 ${best}</b>`;
  }
  controls.onclick = (event) => {
    const b = event.target.closest("button");
    if (!b) return;
    event.stopPropagation();
    mask =
      b.dataset.bit === undefined ? 0 : mask ^ (1 << Number(b.dataset.bit));
    update();
  };
  update();
}
function catTreeLab() {
  const a = "ABCDEFGH",
    left = $("#dst-l"),
    right = $("#dst-r");
  function update(event) {
    if (+left.value >= +right.value) {
      if (event?.target === left) right.value = +left.value + 1;
      else left.value = +right.value - 1;
    }
    const l = +left.value,
      r = +right.value;
    const h = 31 - Math.clz32(l ^ (r - 1));
    const mid = h < 0 ? r : ((l >> h) + 1) << h;
    const cells = [...a]
      .map((letter, i) => {
        const side = i < l || i >= r ? "" : i < mid ? "chosen" : "dst-right";
        return `<span class="${side}">${letter}</span>`;
      })
      .join("");
    const detail =
      h < 0
        ? "单点区间，直接取值。"
        : `最高不同位 h = ${h}，分割点 m = ${mid}。<br>左后缀 [${l},${mid}) · ${a.slice(l, mid)}　右前缀 [${mid},${r}) · ${a.slice(mid, r)}`;
    $("#dst-result").innerHTML =
      `<strong>[${l},${r}) → ${a.slice(l, r)}</strong><div class="cells">${cells}</div>${detail}`;
  }
  left.oninput = right.oninput = update;
  update();
}
function prodRunsLab() {
  const a = [12, 18, 6, 9, 3];
  const lo = $("#runs-l"), hi = $("#runs-r"), change = $("#runs-change");
  const directions = [$("#runs-right"), $("#runs-left")];
  let left = false;
  function gcd(x, y) {
    while (y) [x, y] = [y, x % y];
    return x;
  }
  function update() {
    const l = +lo.value, r = +hi.value;
    const fixed = left ? r : l, moving = left ? l : r;
    const step = left ? -1 : 1, end = left ? 0 : a.length;
    const groups = [];
    let g = 0;
    for (let i = fixed; i !== end; i += step) {
      g = gcd(g, a[left ? i - 1 : i]);
      const last = groups.at(-1), p = i + step;
      if (!last || last.value !== g) groups.push({value: g, from: p, to: p});
      else if (left) last.from = p;
      else last.to = p;
    }
    directions.forEach((b, i) => b.setAttribute("aria-pressed", i === Number(left)));
    $("#runs-l-text").textContent = (left ? "移动" : "固定") + " l = " + l;
    $("#runs-r-text").textContent = (left ? "固定" : "移动") + " r = " + r;
    $("#runs-array").innerHTML = a.map((v, i) =>
      '<span class="' + (l <= i && i < r ? 'chosen' : '') + '"><small>a[' + i + ']</small><b>' + v + '</b></span>'
    ).join("");
    const active = groups.find(t => t.from <= moving && moving <= t.to);
    const name = left ? "left_runs" : "right_runs";
    $("#runs-call").textContent = name + "(" + fixed + ") → " + groups.length + " 段";
    $("#runs-groups").innerHTML = groups.map(t =>
      '<span class="' + (t === active ? 'chosen' : '') + '"><b>{' + t.value + ', ' + t.from + ', ' + t.to +
      '}</b><small>' + (left ? 'l' : 'r') + ' ∈ [' + t.from + ', ' + t.to + ']</small></span>'
    ).join("");
    $("#runs-output").textContent = "prod(" + l + ", " + r + ") = " + active.value + "，这一段有 " +
      (active.to - active.from + 1) + " 个端点。";
  }
  directions.forEach((b, i) => b.onclick = () => { left = i === 1; update(); });
  lo.oninput = hi.oninput = event => {
    if (+lo.value >= +hi.value) {
      if (event.target === lo) hi.value = +lo.value + 1;
      else lo.value = +hi.value - 1;
    }
    update();
  };
  if (change) change.onclick = () => {
    a[1] = a[1] === 18 ? 12 : 18;
    change.textContent = a[1] === 18 ? "执行 set(1, 12)" : "还原 set(1, 18)";
    update();
  };
  update();
}
function fenwickExtremaLab() {
  const a = [4, 9, 2, 6, 0, -3, 7, 5];
  const from = $("#fw-from"), to = $("#fw-to"), change = $("#fw-change");
  function update() {
    const l = +from.value, r = +to.value + 1;
    $("#fw-from-text").textContent = "from = " + l;
    $("#fw-to-text").textContent = "to = " + (r - 1);
    $("#fw-array").innerHTML = a.map((v, i) =>
      '<span class="' + (l <= i && i < r ? 'chosen' : '') + '"><small>a[' + i + ']</small><b>' + v + '</b></span>'
    ).join("");
    // 与 prod 使用相同的分块顺序，再按原数组的位置展示。
    const blocks = [];
    let i = l, j = r;
    while (i < j && (j & (j - 1)) >= i) {
      const k = j & (j - 1);
      blocks.push([k, j]);
      j = k;
    }
    while (i < j) {
      const k = i + (i & -i);
      blocks.push([i, k]);
      i = k;
    }
    let mn = Infinity, mx = -Infinity;
    $("#fw-blocks").innerHTML = blocks.sort(([x], [y]) => x - y).map(([x, y]) => {
      const block = a.slice(x, y), low = Math.min(...block), high = Math.max(...block);
      mn = Math.min(mn, low);
      mx = Math.max(mx, high);
      return '<span><small>[' + x + ', ' + y + ')</small><b>{' + low + ', ' + high + '}</b></span>';
    }).join("");
    $("#fw-call").textContent = "query(" + l + ", " + (r - 1) + ") = prod(" + l + ", " + r + ")";
    $("#fw-answer").textContent = "最小值 " + mn + "，最大值 " + mx;
    change.textContent = a[1] === 9 ? "执行 update(1, 1)" : "还原 update(1, 9)";
  }
  from.oninput = to.oninput = event => {
    if (+from.value > +to.value) {
      if (event.target === from) to.value = from.value;
      else from.value = to.value;
    }
    update();
  };
  change.onclick = () => { a[1] = a[1] === 9 ? 1 : 9; update(); };
  update();
}
function experiment(x) {
  if (x.id === "range_segtree")
    return `<div class="range-demo"><h2>逐步执行区间修改</h2>
    <div aria-live="polite">
      <strong id="range-call"></strong><div class="cells" id="range-array"></div>
      <b id="range-output"></b>
    </div>
    <small>高亮本步修改的位置。查询整个数组，依次返回和、最小值、最大值。</small>
    <div class="actions">
      <button type="button" id="range-back">上一步</button>
      <button type="button" id="range-next"></button>
    </div></div>`;
  if (x.id === "fenwick_extrema")
    return `<div class="range-demo"><h2>把最大值 9 改小，会发生什么？</h2>
    <label><span id="fw-from-text"></span><input id="fw-from" type="range" min="0" max="7" value="1"></label>
    <label><span id="fw-to-text"></span><input id="fw-to" type="range" min="0" max="7" value="3"></label>
    <div class="cells" id="fw-array"></div>
    <div class="actions"><button type="button" id="fw-change"></button><b id="fw-answer" aria-live="polite"></b></div>
    <strong id="fw-call"></strong><div class="cells" id="fw-blocks"></div>
    <small>每块显示 {最小值, 最大值}。拖动闭区间的端点，观察哪些块参与合并。</small>
    </div>`;
  if (x.id === "sparse_table" || x.id === "segtree")
    return `<div class="range-demo prod-runs"><h2>哪些端点得到相同的 GCD？</h2>
    <div class="actions">
      <button type="button" id="runs-right">向右扩展</button>
      <button type="button" id="runs-left">向左扩展</button>
      ${x.id === "segtree" ? '<button type="button" id="runs-change">执行 set(1, 12)</button>' : ""}
    </div>
    <label><span id="runs-l-text"></span><input id="runs-l" type="range" min="0" max="4" value="0"></label>
    <label><span id="runs-r-text"></span><input id="runs-r" type="range" min="1" max="5" value="4"></label>
    <div class="cells" id="runs-array"></div>
    <div id="runs-output" aria-live="polite"></div>
    <strong id="runs-call"></strong>
    <div class="cells" id="runs-groups"></div>
    <small>上排标出查询区间 [l,r)，下排标出移动端点所在的分段 {值, from, to}。拖动滑块，观察 GCD 何时改变。</small>
    </div>`;
  if (x.id === "disjoint_sparse_table")
    return `<h2>猫树怎样拆分查询区间</h2><div class="rank-lab">
    <p>拖动端点，把选中的字母按原顺序拼起来。观察 l 与 r−1 的最高不同位怎样决定分割点。</p>
    <label>左端 l<input id="dst-l" type="range" min="0" max="7" value="1"></label>
    <label>右端 r<input id="dst-r" type="range" min="1" max="8" value="7"></label>
    <div id="dst-result" aria-live="polite"></div></div>`;
  if (x.id === "xor_segtree")
    return `<h2>翻转下标位，观察最大子段和</h2><div class="rank-lab">
    <p>每次切换第 k 位，连续的两组长度 2^k 的元素互换。再次切换同一位即可撤销。</p>
    <div class="actions" id="xor-buttons">${[0, 1, 2].map((k) => `<button data-bit="${k}">第 ${k} 位</button>`).join("")}<button>重置</button></div>
    <div id="xor-result" aria-live="polite"></div></div>`;
  if (x.id === "tropical_matrix")
    return `<h2>枚举分割处的中间状态</h2><div class="rank-lab">
  <p>保留子序列 2017，且不能出现子序列 2016。拖动分割点，看最优路径在哪个状态交接。</p>
  <label>字符串<select id="matrix-word"><option>201676</option><option>20162017</option><option>2017</option><option>2016</option></select></label>
  <label>分割点<input type="range" min="0" max="6" value="3" id="matrix-cut"></label>
  <div id="matrix-result" aria-live="polite"></div>
  <small>每列对应已匹配的前缀，ε 为空。左段从空前缀出发，右段从本列走到 2017。∞ 表示不可达。</small></div>`;
  if (["persistent_affine", "persistent_lazy_segtree"].includes(x.id))
    return `<h2>从两个版本拼出新数组</h2><div class="rank-lab split-lab"><p>原数组为 1 到 8。拖动端点，将 B 的一段复制到 A 的同一位置。原版本保持不变。</p>
 <label>左端 l<input type="range" id="copy-l" min="0" max="8" value="2"></label>
 <label>右端 r<input type="range" id="copy-r" min="0" max="8" value="6"></label>
 <label><input id="copy-multiply" type="checkbox" checked>给 B 整段乘 2，保留根标记</label>
 <div id="copy-result" aria-live="polite"></div></div>`;
  if (["time_segment_tree", "rollback_parity"].includes(x.id))
    return `<h2>沿时间树检查生效的边</h2><div class="rank-lab split-lab"><p>每条边要求两端异色。实色方格表示生效，描边列是选中的时刻。观察根到叶路径上在哪一层加入每条边。</p>
 <label>时刻 t<input id="time-step" type="range" min="0" max="7" value="3"></label>
 <div id="time-result" aria-live="polite"></div></div>`;

  if (
    ["lazy_segtree", "affine_sum", "lazy_treap", "dual_segtree"].includes(x.id)
  ) {
    return `<h2>懒标记的复合顺序</h2><div class="rank-lab">
 ${["first", "second"].map((name, i) => `<label>第 ${i + 1} 次操作<select id="${name}-op"><option value="add">加 3</option><option value="mul" ${i ? "selected" : ""}>乘 2</option><option value="set">覆盖为 5</option></select></label>`).join("")}
 <div id="tag-result" aria-live="polite"></div></div>`;
  }
  if (x.category === "jump")
    return `<h2>把步数拆成二次幂</h2><div class="rank-lab"><p>后继为 [1,2,3,4,2]，离开各点时加上 [3,1,4,1,5]。从低位开始跳，每次都用当前落点查下一块。</p>
 <label>起点<input type="range" min="0" max="4" value="0" id="jump-start"></label>
 <label>步数<input type="range" min="0" max="63" value="13" id="jump-steps"></label>
 <div id="jump-result" aria-live="polite"></div></div>
 <p>要枚举各环或计算两点间的有向距离，可用 <a href="https://darrenhp.github.io/cp_graph/#functional_graph">CP Graph · FunctionalGraph ↗</a>。</p>`;
  if (["wavelet_matrix", "dynamic_wavelet_matrix"].includes(x.id)) {
    const dynamic = x.id === "dynamic_wavelet_matrix",
      n = dynamic ? 9 : 8;
    return `<h2>小波矩阵如何追踪第 k 小</h2><div class="rank-lab"><p>只看低三位。实色表示本层查询范围，每层先排 0，再排 1，组内保持顺序。${dynamic ? "描边标出新插入的元素。" : ""}</p>
    ${dynamic ? '<label>插入位置<input id="wm-pos" type="range" min="0" max="8" value="2"></label><label>插入值<input id="wm-value" type="range" min="0" max="7" value="5"></label>' : ""}
    <label>左端 l<input id="wm-left" type="range" min="0" max="${n - 1}" value="0"></label>
    <label>右端 r<input id="wm-right" type="range" min="1" max="${n}" value="${n}"></label>
    <label>排名 k<input id="wm-k" type="range" min="0" max="${n - 1}" value="3"></label>
    <div id="wm-result" aria-live="polite"></div></div>`;
  }
  if (!["chairman", "parallel_bs"].includes(x.id)) return "";
  return `<h2>用主席树追踪第 k 小</h2><div class="rank-lab"><p>拖动端点与排名。每一步用两个前缀版本相减，计算左半值域有多少项。</p>
 ${[
   ["left", "左端 l", 0, 7, 1],
   ["right", "右端 r", 2, 8, 7],
   ["rank", "排名 k", 0, 5, 2],
 ]
   .map(
     ([id, label, min, max, value]) =>
       `<label>${label}<input id="lab-${id}" type="range" min="${min}" max="${max}" value="${value}"></label>`,
   )
   .join("")}
 <div id="lab-result" aria-live="polite"></div></div>`;
}
  root.innerHTML = experiment(x);
  if ($("#range-array")) rangeSegTreeLab();
  if ($("#fw-array")) fenwickExtremaLab();
  if ($("#runs-array")) prodRunsLab();
  if ($("#dst-result")) catTreeLab();
  if ($("#xor-result")) xorLab();
  if ($("#matrix-result")) matrixLab();
  if ($("#copy-result")) versionLab(x);
  if ($("#time-result")) timelineLab();
  if ($("#lab-result")) rankLab();
  if ($("#wm-result")) waveletLab();
  if ($("#tag-result")) tagLab();
  if ($("#jump-result")) jumpLab();
}
