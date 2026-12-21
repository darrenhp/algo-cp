const assert = require("node:assert/strict");
const trainingProgress = require("../web/progress");
const rows = [
  { task: "A", name: "Alpha" },
  { task: "B", name: "Beta" },
  { task: "C", name: "Gamma" },
];
const values = new Map([
  ["cpdp-solved", '["A"]'],
  ["cpdp-v1", '["Beta"]'],
]);
const storage = () => ({
  getItem: (k) => values.get(k) ?? null,
  setItem: (k, v) => values.set(k, v),
});
const a = trainingProgress(rows, storage);
assert.equal(a.status("A"), "done");
assert(a.done.has("Beta"));
a.record("A", "independent");
a.record("B", "editorial");
a.record("C", "retry");
const b = trainingProgress(rows, storage);
assert(b.solved("A") && !b.review("A"));
assert(b.solved("B") && b.review("B"));
assert(!b.solved("C") && b.review("C"));
assert.equal(a.dump(), b.dump());
a.record("B", "new");
a.record("A", "hint");
assert.equal(a.merge(b.dump()), 1);
assert.equal(a.status("A"), "hint");
assert.equal(a.status("B"), "editorial");
const before = a.dump();
for (const invalid of [
  "not json",
  "{}",
  '{"version":2,"tasks":[["B","new"],["C","__proto__"]],"notes":[]}',
  '{"version":2,"tasks":[],"notes":["unknown"]}',
]) {
  assert.throws(() => a.merge(invalid));
  assert.equal(a.dump(), before);
}
const broken = trainingProgress(rows, () => {
  throw Error("blocked");
});
broken.record("B", "retry");
assert(broken.warning && broken.review("B"));
console.log("Progress migration, backup merge and storage fallback passed");
