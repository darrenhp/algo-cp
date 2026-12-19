const programs = require("../web/programs.js");
const { execFileSync } = require("node:child_process");
const fs = require("node:fs");
const path = require("node:path");
const assert = require("node:assert/strict");
const out = process.argv[2];
assert(out);
const expected = [];
for (const sample of Object.values(programs)) {
  const src = "examples/" + sample.file + ".cpp";
  const exe = path.join(out, sample.file);
  expected.push(sample.file + ".cpp");
  execFileSync(process.env.CXX || "c++", ["-std=c++17", "-O2", src, "-o", exe]);
  const result = execFileSync(exe, {
    input: sample.input + "\n",
    encoding: "utf8",
    timeout: 8000,
  });
  assert.equal(result.trim(), sample.output, src);
}
assert.deepEqual(
  fs
    .readdirSync("examples")
    .filter((f) => f.endsWith(".cpp"))
    .sort(),
  expected.sort(),
);
console.log(expected.length, "standalone examples passed");
