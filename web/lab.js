// Each frame is independent so that stepping back needs no inverse operations.
const labs = {
  valley: [
    "非相邻选取",
    "4 1 3 2 6",
    (a) => {
      const s = [Infinity],
        out = [],
        frames = [];
      const snap = (msg, mark = []) =>
        frames.push({
          values: s.slice(),
          mark,
          msg,
          stat: "已提取费用  " + (out.join(" · ") || "—"),
        });
      for (const x of [...a, Infinity]) {
        s.push(x);
        snap("压入 " + fmt(x), [s.length - 1]);
        while (s.length >= 3) {
          const [l, m, r] = s.slice(-3);
          if (!(l > m && m <= r)) break;
          const z = l + r - m;
          snap(
            "找到谷底 " +
              m +
              "，用 " +
              fmt(l) +
              " + " +
              fmt(r) +
              " − " +
              m +
              " = " +
              fmt(z) +
              " 替换三项。",
            [s.length - 2],
          );
          s.splice(-3, 3, z);
          out.push(m);
          snap("记下 " + m + "，继续检查栈顶。", [s.length - 1]);
        }
      }
      const sorted = out.slice().sort((x, y) => x - y);
      let sum = 0;
      frames.push({
        values: sorted,
        mark: [],
        msg:
          "按费用升序排列。依次选 1 到 " + sorted.length + " 项的最小和如下。",
        stat: sorted.map((x) => (sum += x)).join(" · "),
      });
      return frames;
    },
    "minMNonAdjacentSum",
  ],
  merge: [
    "Garsia–Wachs",
    "4 3 2 5 1",
    (a) => {
      const frames = [];
      let sum = 0;
      while (a.length > 1) {
        let i = 0;
        while (i + 2 < a.length && a[i] > a[i + 2]) i++;
        let x = a[i] + a[i + 1],
          j = i;
        while (j && a[j - 1] < x) j--;
        frames.push({
          values: a.slice(),
          mark: [i, i + 1],
          msg: "合并得 " + x + "，向左跨过 " + (i - j) + " 项。",
          stat: "累计费用 " + sum,
        });
        a.splice(i, 2);
        a.splice(j, 0, x);
        sum += x;
      }
      frames.push({
        values: a,
        mark: [0],
        msg: "已合成一项。中间的次序只用于计算费用。",
        stat: "最小费用 " + sum,
      });
      return frames;
    },
    "garsiaWachs",
  ],
  snow: [
    "环上铲雪",
    "3 1 3 1",
    (a) => {
      let d = 0,
        h = 0;
      return a.map((x, i) => {
        const p = a[(i + a.length - 1) % a.length],
          diff = Math.max(0, x - p);
        h = Math.max(h, x);
        d += diff;
        return {
          values: a,
          mark: [i],
          msg:
            "前一格 " +
            p +
            "，本格 " +
            x +
            "，正差分增加 " +
            diff +
            "。" +
            (i === a.length - 1 ? "最少操作 " + Math.max(h, d) + " 次。" : ""),
          stat: "峰值 " + h + "　正差分和 " + d,
        };
      });
    },
    "snowRing",
  ],
  trade: [
    "买低卖高",
    "1 3 5 2 8",
    (a) => {
      let sum = 0;
      const q = [];
      return a.map((x, i) => {
        let msg = "仅保留一个买入机会。";
        if (q.length && q[0] < x) {
          let y = q.shift();
          sum += x - y;
          q.push(x);
          msg =
            "替换 " + y + "，利润增加 " + (x - y) + "，将 " + x + " 放入两次。";
        }
        q.push(x);
        q.sort((a, b) => a - b);
        return {
          values: q.slice(),
          mark: [q.indexOf(x)],
          msg: "第 " + (i + 1) + " 天，价格 " + x + "。" + msg,
          stat: "最优利润 " + sum + "　·　堆内按升序展示",
        };
      });
    },
    "trading",
  ],
};
function fmt(x) {
  return x === Infinity ? "∞" : x;
}
function lab(key) {
  const [title, example, run, id] = labs[key];
  main.innerHTML =
    heading("推演实验", "修改输入，逐步观察一次局部决策如何改变候选集合。") +
    '<div class="tabs">' +
    Object.entries(labs)
      .map(([k, v]) => link("lab/" + k, v[0], k === key))
      .join("") +
    "</div>" +
    '<section class="panel lab"><h2>' +
    title +
    '</h2><form><input id="numbers" aria-label="输入数列" value="' +
    example +
    '"><button class="solid">重新推演</button></form><small id="help">输入 1 至 16 个' +
    (key === "valley" ? "整数" : "非负整数") +
    '，绝对值不超过 10⁶。</small><div id="frame"></div><div class="actions"><button id="prev">← 上一步</button><span id="count"></span><button id="next" class="solid">下一步 →</button><button id="last">到结尾</button><a href="#read/' +
    id +
    '">查看证明 ↗</a></div></section>';
  let frames, step;
  function paint() {
    const { values, mark, msg, stat } = frames[step];
    $("#frame").innerHTML =
      '<div class="cells">' +
      values
        .map(
          (v, i) =>
            '<b class="' +
            (mark.includes(i) ? "hit" : "") +
            '">' +
            fmt(v) +
            "</b>",
        )
        .join("") +
      "</div><p>" +
      msg +
      "</p><strong>" +
      stat +
      "</strong>";
    $("#count").textContent = step + 1 + " / " + frames.length;
    $("#prev").disabled = !step;
    $("#next").disabled = $("#last").disabled = step === frames.length - 1;
  }
  $("form").onsubmit = (e) => {
    e.preventDefault();
    const vals = $("#numbers")
      .value.trim()
      .split(/[，,\s]+/);
    if (
      vals.length > 16 ||
      vals.some(
        (v) =>
          !/^[-]?\d+$/.test(v) ||
          Math.abs(+v) > 1e6 ||
          (key !== "valley" && +v < 0),
      )
    )
      return toast("请检查整数范围和数量");
    frames = run(vals.map(Number));
    step = 0;
    paint();
  };
  $("#next").onclick = () => {
    step++;
    paint();
  };
  $("#prev").onclick = () => {
    step--;
    paint();
  };
  $("#last").onclick = () => {
    step = frames.length - 1;
    paint();
  };
  $("form").requestSubmit();
}
