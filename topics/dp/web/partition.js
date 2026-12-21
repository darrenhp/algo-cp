function lab() {
  main.innerHTML =
    hero(
      "INTERACTIVE LAB",
      "分段 DP 实验",
      "把正整数序列切成 k 个非空连续段，最小化各段和的平方之和。",
    ) +

    '<div class="panel"><b>f[t,i] = min { f[t−1,j] + (S[i]−S[j])² }，t−1 ≤ j < i</b><p>S 为前缀和。绿色表示最左最优切点，橙色表示当前查看的候选。每一行固定前缀长度 i，每一列对应切点 j。</p><div class="tools flex"><input aria-label="正整数序列" value="3 1 4 1 5 9 2 6"><label>段数 <select aria-label="段数">' +
    [2, 3, 4, 5, 6].map((i) => "<option>" + i + "</option>").join("") +
    '</select></label></div><div id="matrix"></div><h3>为什么最优切点不回退？</h3><p>对 a < b ≤ i < h，令 w(a,i)=(S[i]−S[a])²。交叉差 w(a,h)+w(b,i)−w(a,i)−w(b,h)=2(S[b]−S[a])(S[h]−S[i]) ≥ 0。上一层的值按列相加，在作差时抵消。较晚切点一旦严格胜出，就不会输回去。</p></div>';
  function calc() {
    const v = $("input")
        .value.trim()
        .split(/[，,\s]+/)
        .map(Number),
      k = +$("select").value,
      n = v.length,
      out = $("#matrix");
    if (
      n < k ||
      n > 12 ||
      v.some((x) => !Number.isInteger(x) || x <= 0 || x > 99)
    ) {
      out.textContent = "请输入 " + k + " 至 12 个 1–99 的整数。";
      return;
    }
    const s = [0];
    v.forEach((x) => s.push(s.at(-1) + x));
    let f = s.map((x) => x * x),
      rows = [],
      prev;
    for (let t = 2; t <= k; t++) {
      prev = f;
      f = Array(n + 1).fill(Infinity);
      for (let i = t; i <= n; i++) {
        const row = Array.from({ length: n }, (_, j) =>
          j < t - 1 || j >= i ? Infinity : prev[j] + (s[i] - s[j]) ** 2,
        );
        f[i] = Math.min(...row);
        if (t === k) rows.push(row);
      }
    }
    out.innerHTML =
      '<div style="overflow:auto"><table><tr><th>i / j</th>' +
      v.map((_, j) => "<th>" + j + "</th>").join("") +
      "</tr>" +
      rows
        .map(
          (r, m) =>
            "<tr><th>" +
            (m + k) +
            "</th>" +
            r
              .map((x, j) =>
                isFinite(x)
                  ? '<td><button style="background:none;border:none;padding:0;color:inherit" data-cell="' +
                    (m + k) +
                    "," +
                    j +
                    '">' +
                    x +
                    "</button></td>"
                  : "<td>·</td>",
              )
              .join("") +
            "</tr>",
        )
        .join("") +
      "</table></div><h3>最小代价 " +
      f[n] +
      '</h3><p id="explain"></p>';
    out.querySelectorAll("[data-cell]").forEach((b) => {
      const [i, j] = b.dataset.cell.split(",").map(Number);
      if (rows[i - k].indexOf(f[i]) === j) b.parentNode.className = "win";
      b.onclick = () => {
        out.querySelector(".cur")?.classList.remove("cur");
        if (!b.parentNode.classList.contains("win"))
          b.parentNode.classList.add("cur");
        $("#explain").textContent =
          "前 " +
          i +
          " 项在第 " +
          j +
          " 项后切开，代价为 " +
          prev[j] +
          " + (" +
          s[i] +
          " − " +
          s[j] +
          ")² = " +
          b.textContent +
          "。该行最优为 " +
          f[i] +
          "。";
      };
    });
    out.querySelector("tr:last-child .win button").click();
  }
  $("input").oninput = $("select").onchange = calc;
  calc();
}
