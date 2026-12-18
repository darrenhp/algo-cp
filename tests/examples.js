const { readFileSync } = require("fs");
const assert = require("assert");
const files = ["examples.js", "topics.js", "problems.js", "dp.js"];
const { examples, topics, problems, lessons, dpExamples } = Function(
  files.map((f) => readFileSync(f, "utf8")).join("\n") +
    "\nreturn {examples,topics,problems,lessons,dpExamples}",
)();
assert.equal(topics.length, Object.keys(lessons).length);
for (const t of topics) {
  const item = lessons[t.title];
  assert(item && Object.values(item).every(Boolean), t.title);
  assert(!t.file || examples[t.file], t.file);
  for (const id of t.problems) assert(problems[id], id);
}
for (const title of Object.keys(dpExamples)) assert(lessons[title], title);
console.log("#include <bits/stdc++.h>");
for (const file of Object.keys(examples))
  console.log('#include "' + file + '.hpp"');
console.log("int main(){");
for (const code of [...Object.values(examples), ...Object.values(dpExamples)])
  console.log("{\n" + code + "\n}");
console.log("}");
