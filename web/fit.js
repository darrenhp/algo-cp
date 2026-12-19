// Negative slope changes of the prefix minimum, grouped by position.
// Keep the exact prefix cost as the baseline for plotting the value function.
function fitSteps(a, weight) {
  const mass = new Map();
  let baseline = 0;
  const steps = [];
  for (let i = 0; i < a.length; ++i) {
    const z = a[i],
      w = weight[i];
    let remaining = w;
    const moved = [];
    for (const p of [...mass.keys()].sort((x, y) => y - x)) {
      if (p <= z || !remaining) break;
      const take = Math.min(remaining, mass.get(p));
      baseline += take * (p - z);
      remaining -= take;
      moved.push([p, take]);
      const rest = mass.get(p) - take;
      if (rest) mass.set(p, rest);
      else mass.delete(p);
    }
    mass.set(z, (mass.get(z) || 0) + 2 * w - remaining);
    const knots = [...mass].sort(([a], [b]) => a - b);
    steps.push({ moved, knots, min: baseline, end: knots.at(-1)[0] });
  }
  const fit = steps.map((s) => s.end);
  for (let i = fit.length - 2; i >= 0; --i)
    fit[i] = Math.min(fit[i], fit[i + 1]);
  return { steps, fit };
}
if (typeof module !== "undefined") module.exports = fitSteps;

function fitLab() {
  main.innerHTML =
    hero(
      "INTERACTIVE LAB",
      "带权保序回归",
      "逐项读入观测值，观察前缀最小化如何截去正斜率，再反向还原非降序列。",
    ) +
    labNav() +
    `
  <section class="panel">
  <div class="flex fit-controls">
    <label>观测值 a <input id="fit-data" value="8 3 6 2 7 4" /></label>
    <label>权重 w <input id="fit-weight" value="1 2 1 3 1 1" /></label>
    <button id="fit-unit">全部权重设为 1</button>
    <button id="fit-reset">恢复示例</button>
  </div>
  <p class="muted">输入 1 至 16 对整数，观测值 −99 至 99，权重 1 至 99。用空格或逗号分隔。</p>
  <p role="alert" id="fit-error"></p>
  <div id="fit-body"><div class="flex">
    <button id="fit-prev">上一步</button>
    <input id="fit-step" type="range" aria-label="当前前缀长度" min="1" value="4"/>
    <button id="fit-next">下一步</button>
    <b id="fit-index"></b>
  </div>
  <div class="fit-layout">
    <div><div class="fit-plot" id="fit-plot"></div>
    <p class="muted">横轴为末值上界 t，纵轴为费用。虚线表示上一步，绿色折线表示当前步，橙色圆点表示最早达到最低费用的位置。</p></div>
    <section aria-live="polite" id="fit-readout"></section>
  </div>
  <div style="overflow:auto"><table id="fit-table"></table></div>
  <p class="muted">橙色标记反向还原时被调低的位置。拖动滑块可以比较不同前缀的结果。</p>
  <h3>为什么要移动折点？</h3>
  <p>设 Gᵢ(t) 是前 i 项非降、末项不超过 t 的最小代价。固定末项为 x 时，费用为 Gᵢ₋₁(x) + wᵢ|x−aᵢ|。再对 x ≤ t 取最小，得到先下降再水平的凸折线。</p>
  <p>把每个折点写成位置 p 和斜率增量 m，它对 Gᵢ(t) 的贡献是 m·max(p−t,0)。先在 aᵢ 增加 2wᵢ 个单位，再从最大位置开始删掉 wᵢ 个单位。每个被删掉的 p &gt; aᵢ 都让最低费用增加 p−aᵢ。</p>
  <h3>如何恢复取值？</h3><p>从末项往前，取当前前缀的最优末值与后一项中较小者。若后一项限制更紧，凸函数在最优区间左侧单调不增，所以选能取到的最大值即可。</p>
  <div class="flex"><a href="#code?recipe=cf713c">严格递增例题 →</a><a href="snippets/isotonic_l1.hpp" download>下载带权模板 ↓</a></div>
  </div></section>`;
  const data = $("#fit-data"),
    weights = $("#fit-weight"),
    slider = $("#fit-step");
  const parse = (input) =>
    input.value
      .trim()
      .split(/[，,\s]+/)
      .map((x) => (/^-?\d+$/.test(x) ? Number(x) : NaN));
  function draw() {
    const a = parse(data),
      w = parse(weights);
    const valid =
      a.length <= 16 &&
      a.length === w.length &&
      a.every((x) => Number.isInteger(x) && Math.abs(x) <= 99) &&
      w.every((x) => Number.isInteger(x) && x > 0 && x <= 99) &&
      data.value.trim() !== "";
    $("#fit-body").hidden = !valid;
    $("#fit-error").textContent = valid
      ? ""
      : "请检查取值范围，并确认两行的数字个数相同。";
    if (!valid) return;
    slider.max = a.length;
    const i = Number(slider.value);
    $("#fit-prev").disabled = i === 1;
    $("#fit-next").disabled = i === a.length;
    $("#fit-index").textContent = "前缀 " + i + " / " + a.length;
    const { steps, fit } = fitSteps(a.slice(0, i), w);
    const cur = steps.at(-1),
      old = steps.at(-2) || { min: 0, knots: [] };
    const left = Math.min(...a) - 1,
      right = Math.max(...a) + 1;
    const value = (s, t) =>
      s.knots.reduce((v, [p, m]) => v + m * Math.max(0, p - t), s.min);
    const max = value(cur, left);
    const X = (x) => 66 + (544 * (x - left)) / (right - left),
      Y = (y) => 250 - (216 * y) / max;
    const line = (s) =>
      [left, ...s.knots.map(([p]) => p), right]
        .map((x) => X(x) + "," + Y(value(s, x)))
        .join(" ");
    const ticks = [...new Set([left, cur.end, right])].filter(
      (x) => x === cur.end || Math.abs(X(x) - X(cur.end)) > 45,
    );
    $("#fit-plot").innerHTML =
      `<svg viewBox="0 0 656 302" role="img" aria-label="最小费用 ${cur.min}，最优末值 ${cur.end}">
      ${[...new Set([0, 1, 2, 3, 4].map((j) => Math.round((max * j) / 4)))]
        .map((y) => {
          return `<path d="M66 ${Y(y)}H610" stroke="#d8e5e1"/><text x="58" y="${Y(y) + 5}" text-anchor="end">${y}</text>`;
        })
        .join("")}
      <path d="M66 28V250H614" stroke="#647976" fill="none"/>
      <polyline points="${line(old)}" fill="none" stroke="#77898a" stroke-width="2" stroke-dasharray="6 5"/>
      <polyline points="${line(cur)}" fill="none" stroke="#007866" stroke-width="4"/>
      ${cur.knots.map(([p]) => `<circle cx="${X(p)}" cy="${Y(value(cur, p))}" r="5" fill="#007866"/>`).join("")}
      <circle cx="${X(cur.end)}" cy="${Y(cur.min)}" r="7" fill="#df8121" stroke="white" stroke-width="2"/>
      ${ticks.map((x) => `<text x="${X(x)}" y="277" text-anchor="middle">${x}</text>`).join("")}
      <text x="630" y="256">t</text><text x="66" y="18">G(t)</text></svg>`;
    $("#fit-readout").innerHTML = `<b>读入 ${a[i - 1]}，权重 ${w[i - 1]}</b>
    <p>${cur.moved.length ? "向当前观测值移动 " + cur.moved.map(([p, m]) => p + " 处的 " + m + " 单位").join("、") : "没有更大的折点需要移动"}。</p>
    <h3>折点与斜率增量</h3><div class="flex">${cur.knots.map(([p, m]) => `<span class="tag">${p} × ${m}</span>`).join("")}</div>
    <h3>当前最小费用 ${cur.min}</h3><p>比上一步增加 ${cur.min - old.min}，最小最优末值为 ${cur.end}。</p>`;
    const row = (name, items, last = false) =>
      "<tr><th>" +
      name +
      "</th>" +
      items
        .map(
          (v, j) =>
            '<td class="' +
            (last && v !== steps[j].end ? "cur" : "") +
            '">' +
            v +
            "</td>",
        )
        .join("") +
      "</tr>";
    $("#fit-table").innerHTML =
      row("观测值", a.slice(0, i)) +
      row("权重", w.slice(0, i)) +
      row(
        "前缀最优末值",
        steps.map((s) => s.end),
      ) +
      row("还原序列", fit, true);
  }
  data.oninput = weights.oninput = slider.oninput = draw;
  $("#fit-unit").onclick = () => {
    weights.value = parse(data)
      .map(() => 1)
      .join(" ");
    draw();
  };
  $("#fit-reset").onclick = () => {
    data.value = data.defaultValue;
    weights.value = weights.defaultValue;
    slider.max = 6;
    slider.value = 4;
    draw();
  };
  $("#fit-next").onclick = () => {
    slider.stepUp();
    draw();
  };
  $("#fit-prev").onclick = () => {
    slider.stepDown();
    draw();
  };
  draw();
}
