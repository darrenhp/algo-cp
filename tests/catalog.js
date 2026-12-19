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
const tasks = new Set(),
  titles = new Set(),
  headers = new Set();
for (const row of rows.split("\n")) {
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
    .readdirSync("snippets")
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
