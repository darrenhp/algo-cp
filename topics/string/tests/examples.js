const { readFileSync, writeFileSync, readdirSync } = require("fs");
const assert = require("assert");
const headerPath = key => "../../include/string/" + partPath(key).replace(/^snippets\//, "");
const files = [
  "applications.js",
  "examples.js",
  "chain.js",
  "classics.js",
  "guide.js",
  "topics.js",
  "problems.js",
  "dp.js",
  "bundler.js",
  "programs.js",
  "sais.js",
];
const {
  examples,
  coreGuide, topicGuide, resolveParts,
  apiCosts,
  topics,
  problems,
  lessons,
  dpExamples,
  dpTypes,
  dpCosts,
  saisSteps,
  program,
  standaloneSolution,
  solutionTopics, solutionFile, applications,
  chainStates, classicRows,
  partPath,
} = Function(
  files.map((f) => readFileSync(f, "utf8")).join("\n") +
    "\nreturn {examples,coreGuide,topicGuide,resolveParts,apiCosts,topics,problems,lessons,dpExamples,dpTypes,dpCosts,saisSteps,program,standaloneSolution,solutionTopics,solutionFile,applications,chainStates,classicRows,partPath}",
)();
assert.equal(classicRows(82, "aaaa").answer, "aa");
assert.equal(classicRows(82, "abcdabc").answer, "Just a legend");
assert.equal(classicRows(83, "abba").answer, "aa");
assert.equal(classicRows(83, "aabba").answer, "aaa");
assert.equal(classicRows(84, "ababa", [0,0,1,0,0]).answer, 5);
assert.equal(classicRows(84, "abcd", [0,1,1,1]).answer, 1);
assert.equal(classicRows(85, "abacaba").answer, "12 4 1 0 0 0 0");
for (const name of Object.keys(examples)) {
  assert(apiCosts[name]?.every(([api, cost]) => api && cost), name);
  const header = readFileSync(headerPath(name), "utf8");
  if (name === "sam") assert.match(header, /^#include "modules\/sam_core.hpp"/m);
  else assert.match(header, /^namespace cp \{/m, name);
}
for (const [s, length] of [["abc", 1], ["aaaaa", 5], ["ababa", 3], ["abracadabra", 3]]) {
  const rows = chainStates(s);
  assert.equal(Math.max(...rows.map(row => row.path.length)), length);
  for (const {path} of rows) for (let i = 1; i < path.length; ++i) {
    const a = path[i - 1], b = path[i];
    assert(b.endsWith(a) && b.slice(0, -1).includes(a));
  }
}
for (const word of ["banana", "mississippi"]) {
  const frames = [];
  const text = word + "$";
  const sa = saisSteps(
    [...text].map((c) => (c === "$" ? 0 : c.charCodeAt(0) - 96)),
    frames,
  );
  const expected = Array.from(text, (_, i) => i);
  expected.sort((i, j) => (text.slice(i) < text.slice(j) ? -1 : 1));
  assert.deepEqual(sa, expected);
  assert.deepEqual(frames.at(-1).sa, expected);
}
assert.equal(topics.length, Object.keys(lessons).length);
assert.equal(topics.length, Object.keys(dpExamples).length);
assert.equal(topics.length, dpTypes.length);
assert.equal(topics.length, dpCosts.length);
assert.deepStrictEqual(
  readdirSync("../../include/string", {recursive:true})
    .filter(f => !f.startsWith("modules/"))
    .map(f => f.split("/").at(-1))
    .filter((f) => f.endsWith(".hpp"))
    .sort(),
  Object.keys(examples).concat(require("../lessons.json")
    .filter(row => row.source.startsWith("string/")).map(row => row.source.slice(7)))
    .map((f) => f + ".hpp")
    .sort(),
);
assert.deepStrictEqual(Object.keys(coreGuide).sort(), Object.keys(examples).sort());
assert.deepStrictEqual(resolveParts(["fail_index"]), ["aho_corasick", "fail_index"]);
assert.deepStrictEqual(resolveParts(["border_tree", "fail_index"]), ["border_tree", "fail_index"]);
for (const [file, rows] of Object.entries(topicGuide)) {
  assert(apiCosts[file]?.length, file);
  assert(rows.length >= 2 && rows.every(([q, a]) => q && a), file);
}
for (const t of topics) {
  assert(applications[t.id]?.length, t.title);
  for (const [q, text, target] of applications[t.id])
    assert(q && text && (target == null || (topics[target] && target !== t.id)), t.title);
  const item = lessons[t.title];
  assert(item && Object.values(item).every(Boolean), t.title);
  assert(examples[t.file] && dpExamples[t.title] && dpTypes[t.id], t.title);
  for (const id of t.problems) assert(problems[id], id);
}
for (const [key, id] of Object.entries(solutionTopics)) {
  assert(topics[id].problems.includes(key), key);
  assert(readFileSync("verify/" + solutionFile(key) + ".cpp", "utf8").includes("int main("));
}
if (/^--(cf|nc)/.test(process.argv[2])) {
  const key = process.argv[2].slice(2).replace(/^cf/, "").toUpperCase();
  assert(Object.hasOwn(solutionTopics, key));
  standaloneSolution(readFileSync("verify/" + solutionFile(key) + ".cpp", "utf8"),
    name => readFileSync(headerPath(name), "utf8")).then(code => process.stdout.write(code));
} else if (process.argv[2]) {
  const load = (file) => readFileSync(headerPath(file), "utf8");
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
