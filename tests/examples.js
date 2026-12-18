const { readFileSync, writeFileSync, readdirSync } = require("fs");
const assert = require("assert");
const files = [
  "examples.js",
  "topics.js",
  "problems.js",
  "dp.js",
  "programs.js",
];
const {
  examples,
  topics,
  problems,
  lessons,
  dpExamples,
  dpTypes,
  dpCosts,
  program,
} = Function(
  files.map((f) => readFileSync(f, "utf8")).join("\n") +
    "\nreturn {examples,topics,problems,lessons,dpExamples,dpTypes,dpCosts,program}",
)();
assert.equal(topics.length, Object.keys(lessons).length);
assert.equal(topics.length, Object.keys(dpExamples).length);
assert.equal(topics.length, dpTypes.length);
assert.equal(topics.length, dpCosts.length);
assert.deepStrictEqual(
  readdirSync("snippets")
    .filter((f) => f.endsWith(".hpp"))
    .sort(),
  Object.keys(examples)
    .map((f) => f + ".hpp")
    .sort(),
);
for (const t of topics) {
  const item = lessons[t.title];
  assert(item && Object.values(item).every(Boolean), t.title);
  assert(examples[t.file] && dpExamples[t.title] && dpTypes[t.id], t.title);
  for (const id of t.problems) assert(problems[id], id);
}
if (process.argv[2]) {
  const load = (file) => readFileSync("snippets/" + file + ".hpp", "utf8");
  Promise.all(
    topics
      .concat(
        Object.keys(examples).map((f) => topics.find((t) => t.file === f)),
      )
      .map(async (t, i) =>
        writeFileSync(
          process.argv[2] + "/" + i + ".cpp",
          await program(t, load, i >= topics.length),
        ),
      ),
  ).catch((e) => {
    console.error(e);
    process.exitCode = 1;
  });
} else {
  console.log("#include <bits/stdc++.h>");
  for (const file of Object.keys(examples))
    console.log('#include "' + file + '.hpp"');
  console.log("int main(){");
  for (const code of [...Object.values(examples), ...Object.values(dpExamples)])
    console.log("{\n" + code + "\n}");
  console.log("}");
}
