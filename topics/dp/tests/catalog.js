// Check the catalog and print a C++ translation unit containing the public examples.
const fs = require("node:fs");
const vm = require("node:vm");
const assert = require("node:assert/strict");
const scripts = ["data", "training", "ratings"].map((name) =>
  fs.readFileSync("web/" + name + ".js", "utf8"),
);
const { rows, usage, ratings, walkthrough } = vm.runInNewContext(
  scripts.join("\n") +
    "\n({rows:[basic, advanced, training].join('\\n'), usage, ratings, walkthrough})",
);
const { sharedNames, recipes } = require("../web/shared.js");
const tasks = new Set(),
  titles = new Set(),
  headers = new Set();
const programs = require("../web/programs.js");
for (const [id, row] of rows.split("\n").entries()) {
  const parts = row.split("|");
  const [key, name, time, hint, idea, pit, src, task] = parts;
  assert(parts.length >= 7 && parts.length <= 8, name);
  assert.match(key, /^[0-6][0-7]$/);
  assert(name && time && hint && idea && pit);
  assert(!titles.has(name), name);
  titles.add(name);
  if (task) {
    assert(!tasks.has(task), task);
    tasks.add(task);
    if (task.startsWith("CF:"))
      assert(ratings[task]?.score && ratings[task].title, task);
  }
  assert.equal(Boolean(programs[id]), !src, name);
  if (src.includes("/")) assert(sharedNames.includes(src), src);
  if (src && !src.includes("/")) {
    assert(usage[src], src);
    headers.add(src);
  }
}
for (const task of [...Object.keys(walkthrough), ...Object.keys(ratings)])
  assert(tasks.has(task), task);
assert.deepEqual([...headers].sort(), Object.keys(usage).sort());
assert.deepEqual(
  [...headers].map((s) => s + ".hpp").sort(),
  fs
    .readdirSync("../../include/dp")
    .filter((s) => s.endsWith(".hpp"))
    .sort(),
);
console.error(
  titles.size,
  "notes,",
  tasks.size,
  "problems,",
  headers.size,
  "headers",
);
for (const name of headers) console.log('#include "' + name + '.hpp"');
console.log("int main(){");
for (const example of Object.values(usage))
  console.log("{\n" + example + "\n}");
console.log("}");

// Exercise the exact browser bundler. Run the public examples with both modes.
const { api, presets } = require("../web/bundle.js");
assert.deepEqual(Object.keys(api).sort(), [...headers].sort());
for (const recipe of Object.values(recipes)) {
  if (recipe.task) {
    assert(tasks.has(recipe.task), recipe.task);
    assert(recipe.input?.trim() && !recipe.input.includes("\\n"), recipe.task);
  }
  for (const name of recipe.names)
    assert(headers.has(name) || sharedNames.includes(name), name);
}
const load = (name) => fs.readFileSync("../../include/dp/" + name + ".hpp", "utf8");
for (const [, names] of presets) for (const n of names) assert(headers.has(n));
const pairs = [...presets, ["all", [...headers]]];
async function checkBundles(){
  if (process.argv[2])
  for (const [i, [label, names]] of pairs.entries()) {
    for (const compact of [false, true]) {
      const pack = await require("../web/shared.js").build(
        [...names, ...names.slice().reverse()], compact, load);
      assert.equal(pack.names.length, new Set(pack.names).size);
      assert(pack.names.every((n) => headers.has(n)));
      let src = pack.code + "\nint main(){\n";
      for (const name of pack.names) src += "{\n" + usage[name] + "\n}\n";
      src += "}\n";
      fs.writeFileSync(
        process.argv[2] + "/bundle" + i + "-" + Number(compact) + ".cpp",
        src,
      );
    }
  }

}
checkBundles().catch(e=>{console.error(e);process.exitCode=1});
