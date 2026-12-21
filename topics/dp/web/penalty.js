function penaltyLab() {
  main.innerHTML =
    hero(
      "INTERACTIVE LAB",
      "WQS 二分实验",
      "移动罚金，观察最优次数和还原值。切换到非凸例子，看看哪些次数永远选不到。",
    ) +
    labNav() +
    `<section class="panel">
 <b>G(p) = minₓ { F(x) + px }　·　还原值 G(p) − pk</b>
 <div class="flex"><label>费用表 <select id="shape"><option>离散凸</option><option>并列最优</option><option>非凸反例</option></select></label>
 <label>目标次数 k <select id="target"></select></label>
 <button id="best">找到最佳整数罚金</button></div>
 <div class="flex"><label for="penalty">罚金 p</label><input id="penalty" type="range" min="-10" max="10" step="1" value="0"><b id="price"></b></div>
 <div style="overflow:auto"><table id="scores"></table></div>
 <p class="muted">绿色表示所有并列最优项。橙色表示未被选中的目标次数。点击任意次数可改变目标。</p>
 <div id="gap" class="warn" aria-live="polite"></div>
 <h3>为什么有时还原失败？</h3>
 <p>任取罚金，G(p) 都不超过 F(k)+pk。等号成立当且仅当 k 也取得最小值。把 p 增大，最优次数不会增加，即使原费用表不凸也如此。单靠次数单调还不能说明能还原每个 k。</p>
 <h3>怎样检查离散凸性？</h3>
 <p>逐项计算 F(x)−F(x−1)，检查差分是否不降。若是，内部点 k 的支持罚金范围为 [F(k)−F(k+1), F(k−1)−F(k)]。若多个次数并列，同价取次数小者可能跳过 k，但此时仍可用 G(p)−pk 精确还原。</p>
 </section>`;
  const examples = [
    [16, 9, 4, 1, 0, 1, 4],
    [8, 5, 3, 1, 0, 1, 3],
    [0, 3, 4],
  ];
  const shape = $("#shape"),
    target = $("#target"),
    slider = $("#penalty");
  const costs = () => examples[shape.selectedIndex];
  const evaluate = (p) => Math.min(...costs().map((v, x) => v + p * x));
  function draw() {
    const a = costs(),
      p = +slider.value,
      k = +target.value,
      g = evaluate(p),
      y = g - p * k;
    $("#price").textContent = p;
    const winners = a
      .map((v, x) => (v + p * x === g ? x : -1))
      .filter((x) => x >= 0);
    const rows = [
      ["次数 x", a.map((_, x) => x)],
      ["费用 F(x)", a],
      ["相邻差分", a.map((v, x) => (x ? v - a[x - 1] : "—"))],
      ["加罚费用", a.map((v, x) => v + p * x)],
    ];
    $("#scores").innerHTML = rows
      .map(
        ([name, values], r) =>
          "<tr><th>" +
          name +
          "</th>" +
          values
            .map(
              (v, x) =>
                '<td class="' +
                (winners.includes(x) ? "win" : x === k ? "cur" : "") +
                '">' +
                (r ? v : '<button data-count="' + x + '">' + x + "</button>") +
                "</td>",
            )
            .join("") +
          "</tr>",
      )
      .join("");
    $("#gap").textContent =
      "最优次数为 " +
      winners.join("、") +
      "。同价取小得到 " +
      winners[0] +
      "。还原值 " +
      g +
      " − (" +
      p +
      ") × " +
      k +
      " = " +
      y +
      "，真实费用 " +
      a[k] +
      "。" +
      (y === a[k] ? "当前罚金可以精确还原。" : "还差 " + (a[k] - y) + "。");
  }
  $("#scores").onclick = (e) => {
    const b = e.target.closest("[data-count]");
    if (b) {
      target.value = b.dataset.count;
      draw();
    }
  };
  $("#best").onclick = () => {
    let best = -10;
    for (let p = -9; p <= 10; p++)
      if (evaluate(p) - p * target.value > evaluate(best) - best * target.value)
        best = p;
    slider.value = best;
    draw();
  };
  function init() {
    target.innerHTML = costs()
      .map((_, x) => "<option>" + x + "</option>")
      .join("");
    target.value = [2, 2, 1][shape.selectedIndex];
    slider.value = [0, 2, -2][shape.selectedIndex];
    draw();
  }
  shape.onchange = init;
  target.onchange = slider.oninput = draw;
  init();
}
function labNav() {
  const tabs = [
    ["lab", "分段决策单调性"],
    ["wqs", "WQS 罚金与反例"],
    ["fit", "带权保序回归"],
  ];
  return (
    '<div class="flex">' +
    tabs
      .map(
        ([id, title]) =>
          '<a class="lab-tab ' +
          (page === id ? "primary" : "") +
          '" href="#' +
          id +
          '">' +
          title +
          "</a>",
      )
      .join("") +
    "</div>"
  );
}
