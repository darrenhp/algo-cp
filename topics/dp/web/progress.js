// Progress is local to this origin. Read both legacy keys without inferring
// independent solves from the old binary flag.
function trainingProgress(entries, storage) {
  const labels = {
    new: "未做",
    independent: "独立完成",
    hint: "看提示完成",
    editorial: "看题解完成",
    retry: "待重做",
    done: "已做",
  };
  const keys = new Set(entries.map((e) => e.task).filter(Boolean));
  const notes = new Set(entries.map((e) => e.name));
  const key = "cpdp-progress-v2";
  let warning = "";
  function read(k) {
    try {
      return JSON.parse(storage().getItem(k));
    } catch {
      warning = "浏览器记录无法读取。建议导出当前进度。";
      return null;
    }
  }
  function parse(data) {
    if (
      data?.version !== 2 ||
      !Array.isArray(data.tasks) ||
      !Array.isArray(data.notes)
    )
      throw Error("请选择 CP DP 导出的进度文件。");
    const tasks = new Map();
    for (const row of data.tasks) {
      if (
        !Array.isArray(row) ||
        row.length !== 2 ||
        !keys.has(row[0]) ||
        !Object.hasOwn(labels, row[1]) ||
        typeof row[1] !== "string"
      )
        throw Error("文件中有无法识别的题目或状态。");
      tasks.set(row[0], row[1]);
    }
    if (data.notes.some((n) => !notes.has(n)))
      throw Error("文件中有无法识别的笔记。");
    return { tasks, done: new Set(data.notes) };
  }
  function load() {
    const data = read(key);
    if (data) {
      try {
        return parse(data);
      } catch {
        warning = "当前进度格式异常，已尝试读取旧记录。";
      }
    }
    const old = (k) => {
      const a = read(k);
      return Array.isArray(a) ? a : [];
    };
    return {
      tasks: new Map(
        old("cpdp-solved")
          .filter((t) => keys.has(t))
          .map((t) => [t, "done"]),
      ),
      done: new Set(old("cpdp-v1").filter((n) => notes.has(n))),
    };
  }
  const { tasks, done } = load();
  function dump() {
    return JSON.stringify(
      { version: 2, tasks: [...tasks], notes: [...done] },
      null,
      2,
    );
  }
  function save() {
    try {
      storage().setItem(key, dump());
      warning = "";
    } catch {
      warning = "无法保存到本机，本次修改只在当前页有效。请导出备份。";
    }
  }
  function merge(text) {
    const other = parse(JSON.parse(text));
    let added = 0;
    for (const [t, status] of other.tasks)
      if (!tasks.has(t) && status !== "new") {
        tasks.set(t, status);
        ++added;
      }
    for (const n of other.done)
      if (!done.has(n)) {
        done.add(n);
        ++added;
      }
    save();
    return added;
  }
  return {
    labels,
    done,
    dump,
    merge,
    save,
    get warning() {
      return warning;
    },
    status: (t) => tasks.get(t) || "new",
    solved: (t) => tasks.has(t) && tasks.get(t) !== "retry",
    review: (t) => ["hint", "editorial", "retry"].includes(tasks.get(t)),
    record(t, status) {
      if (!keys.has(t) || !Object.hasOwn(labels, status))
        throw Error("未知状态");
      if (status === "new") tasks.delete(t);
      else tasks.set(t, status);
      save();
    },
  };
}
if (typeof module !== "undefined") module.exports = trainingProgress;
