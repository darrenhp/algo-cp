const assert = require("node:assert/strict");
const fitSteps = require("../web/fit");
for (let code = 0; code < 4096; ++code) {
  let a = [],
    w = [];
  for (let i = 0; i < 4; ++i) {
    a.push(((code >> (3 * i)) & 3) - 2);
    w.push(1 + ((code >> (3 * i + 2)) & 1));
  }
  const { steps, fit } = fitSteps(a, w);
  let dp = Array(6).fill(0),
    sum = 0;
  for (let i = 0; i < a.length; ++i) {
    const step = steps[i];
    for (let j = 0; j < dp.length; ++j) {
      const t = j - 3;
      dp[j] += w[i] * Math.abs(a[i] - t);
      if (j) dp[j] = Math.min(dp[j - 1], dp[j]);
      assert.equal(
        step.min +
          step.knots.reduce((s, [p, m]) => s + m * Math.max(0, p - t), 0),
        dp[j],
      );
    }
    if (i) assert(fit[i - 1] <= fit[i]);
    sum += w[i] * Math.abs(a[i] - fit[i]);
  }
  assert.equal(sum, dp.at(-1));
}
console.log("4096 weighted convex function plots checked");
