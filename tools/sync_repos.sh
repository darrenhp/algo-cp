#!/usr/bin/env bash
#
# sync_repos.sh —— 从 config/git-list.txt 克隆 GitHub 仓库到 tpl/ 目录
#
# 用法:
#   bash tools/sync_repos.sh                 # 默认冲突策略 error，仓库并行处理
#   CONFLICT_STRATEGY=rebuild bash tools/sync_repos.sh
#   MAX_JOBS=2 bash tools/sync_repos.sh      # 限制并发子进程数为 2
#
# 功能:
#   1. 自动定位项目根目录（从 tools/ 或项目根目录执行均可）
#   2. 读取 config/git-list.txt 中的仓库地址（每行一个）
#   3. 将 https 地址自动转换为 git 地址
#   4. 以 "用户名-仓库名" 命名克隆到 tpl/
#   5. 同名冲突时校验远程地址：一致则 git pull；不一致按策略处理
#   6. 对“自动提交/推送仓库”（AUTO_PUSH_SLUGS）在 pull 后自动 commit + push，
#      且提交前主动过滤体积大于 MAX_FILE_BYTES 的文件（不纳入提交）
#
# 冲突处理策略（环境变量 CONFLICT_STRATEGY 控制）:
#   - "error"   （默认，安全）：报错并跳过该仓库，不破坏本地数据
#   - "rebuild" ：删除旧目录并重新克隆（会丢失本地未提交修改）
#
# 自动提交/推送（环境变量）:
#   - AUTO_PUSH_SLUGS  需要自动 commit+push 的仓库 slug 列表（空格分隔），默认 "darrenhp-ex"
#   - MAX_FILE_BYTES   提交时允许纳入的最大文件字节数，默认 512000（500K）
#
set -u  # 仅启用 nounset；不使用 set -e，保证单个仓库失败不影响其余

# ---------------------------------------------------------------------------
# 0. 定位项目根目录（不依赖当前工作目录）
# ---------------------------------------------------------------------------
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]:-$0}")" && pwd)"
PROJECT_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"

CONFIG_DIR="$PROJECT_ROOT/config"
TPL_DIR="$PROJECT_ROOT/tpl"
LIST_FILE="$CONFIG_DIR/git-list.txt"
LOG_FILE="$PROJECT_ROOT/sync_repos.log"

# ---------------------------------------------------------------------------
# 1. 可配置项
# ---------------------------------------------------------------------------
CONFLICT_STRATEGY="${CONFLICT_STRATEGY:-error}"   # error | rebuild
REMOTE_NAME="origin"

# 自动提交/推送仓库（slug 列表，空格分隔）。除 pull 外还会自动 commit + push
AUTO_PUSH_SLUGS="${AUTO_PUSH_SLUGS:-darrenhp-ex}"
# 提交时允许纳入的最大文件字节数（默认 500K = 512000B）
MAX_FILE_BYTES="${MAX_FILE_BYTES:-512000}"
# 并行处理的并发子进程数；0 表示不限制（仓库越多越能提速）
MAX_JOBS="${MAX_JOBS:-0}"

# ---------------------------------------------------------------------------
# 2. 日志函数
# ---------------------------------------------------------------------------
log() {
    local level="$1"; shift
    local msg
    msg="$(printf '[%s] [%s] %s' "$(date '+%Y-%m-%d %H:%M:%S')" "$level" "$*")"
    printf '%s\n' "$msg" >&2
    # 并行模式下子进程将日志写入各自的临时文件，由父进程结束后汇总，避免文件交错
    if [[ -n "${REPO_LOG:-}" ]]; then
        printf '%s\n' "$msg" >> "$REPO_LOG"
    else
        printf '%s\n' "$msg" >> "$LOG_FILE"
    fi
}
log_info()  { log "INFO"  "$@"; }
log_warn()  { log "WARN"  "$@"; }
log_error() { log "ERROR" "$@"; }

# ---------------------------------------------------------------------------
# 3. URL 规范化与目录名解析
# ---------------------------------------------------------------------------
# 归一化为 git@host:owner/repo.git（兼容 git@ 与 https 两种形态、有无 .git 后缀）
# 注意：macOS 自带 bash 3.2 的 [[ =~ ]] 使用 BSD 正则，不支持非贪婪量词(+?)，
# 因此用 [^/]+ 与 (.+) 精确切分 host/owner/repo。
normalize_git_url() {
    local url="$1"
    if [[ "$url" =~ ^git@([^:]+):([^/]+)/(.+)[.]git$ ]]; then
        printf 'git@%s:%s/%s.git' "${BASH_REMATCH[1]}" "${BASH_REMATCH[2]}" "${BASH_REMATCH[3]}"; return 0
    fi
    if [[ "$url" =~ ^https?://([^/]+)/([^/]+)/(.+)[.]git$ ]]; then
        printf 'git@%s:%s/%s.git' "${BASH_REMATCH[1]}" "${BASH_REMATCH[2]}" "${BASH_REMATCH[3]}"; return 0
    fi
    if [[ "$url" =~ ^git@([^:]+):([^/]+)/(.+)$ ]]; then
        printf 'git@%s:%s/%s.git' "${BASH_REMATCH[1]}" "${BASH_REMATCH[2]}" "${BASH_REMATCH[3]}"; return 0
    fi
    if [[ "$url" =~ ^https?://([^/]+)/([^/]+)/(.+)$ ]]; then
        printf 'git@%s:%s/%s.git' "${BASH_REMATCH[1]}" "${BASH_REMATCH[2]}" "${BASH_REMATCH[3]}"; return 0
    fi
    return 1
}

# git@github.com:owner/repo.git -> owner-repo
repo_slug() {
    local url="$1"
    if [[ "$url" =~ ^git@[^:]+:([^/]+)/(.+)[.]git$ ]]; then
        printf '%s-%s' "${BASH_REMATCH[1]}" "${BASH_REMATCH[2]}"; return 0
    fi
    return 1
}

get_remote_url() {
    local dir="$1"
    local raw
    raw="$(git -C "$dir" remote get-url "$REMOTE_NAME" 2>/dev/null)" || return 1
    normalize_git_url "$raw"
}

# 返回文件字节数（文件不存在则返回空）
file_size() {
    local p="$1"
    [[ -e "$p" ]] || { printf ''; return; }
    if [[ "$(uname -s)" == "Darwin" ]]; then
        stat -f%z "$p" 2>/dev/null
    else
        stat -c%s "$p" 2>/dev/null
    fi
}

# 判断 slug 是否属于“自动提交/推送”仓库
is_auto_push() {
    local slug="$1"
    [[ " $AUTO_PUSH_SLUGS " == *" $slug "* ]]
}

# 对“自动提交/推送”仓库：在 pull 之后自动 commit + push，提交前过滤大于 MAX_FILE_BYTES 的文件
#   $1 = 仓库本地路径   $2 = slug
# 返回 0 表示成功（或无变更可提交），非 0 表示失败
commit_and_push_repo() {
    local target="$1" slug="$2"
    log_info "[自动提交/推送] 处理变更: $slug"

    # 1) 暂存所有变更（新增/修改/删除）
    if ! git -C "$target" add -A; then
        log_error "[自动提交/推送] git add 失败: $slug"; return 1
    fi

    # 2) 过滤大于 MAX_FILE_BYTES 的文件：从暂存区移除，不纳入提交
    local big=0 f sz
    while IFS= read -r f; do
        [[ -z "$f" ]] && continue
        sz="$(file_size "$target/$f")"
        if [[ -n "$sz" && "$sz" -gt "$MAX_FILE_BYTES" ]]; then
            git -C "$target" reset -q -- "$f"
            log_warn "[自动提交/推送] 过滤大于 ${MAX_FILE_BYTES}B 的文件(不提交): $f (${sz}B)"
            big=$((big + 1))
        fi
    done < <(git -C "$target" diff --cached --name-only)

    # 3) 暂存区为空则无变更可提交
    if git -C "$target" diff --cached --quiet; then
        log_info "[自动提交/推送] 无符合条件的新增/变更，跳过提交: $slug"
        return 0
    fi

    # 4) 提交
    local msg="auto-sync: $(date '+%Y-%m-%d %H:%M:%S')"
    if ! git -C "$target" commit -q -m "$msg"; then
        log_error "[自动提交/推送] git commit 失败: $slug"; return 1
    fi
    log_info "[自动提交/推送] 已提交($big 个大文件被过滤): $slug"

    # 5) 推送
    if git -C "$target" push; then
        log_info "[自动提交/推送] push 完成: $slug"
    else
        log_error "[自动提交/推送] push 失败: $slug"; return 1
    fi
    return 0
}

# ---------------------------------------------------------------------------
# 3.5 单仓库处理（在独立子进程中运行，实现并行）
#   $1 = 原始行   $2 = 序号（用于临时日志/结果文件命名）
# 结果写入 $TMP_DIR/$2.result（ok | skipped），日志写入 $TMP_DIR/$2.log
# ---------------------------------------------------------------------------
process_repo() {
    local raw_line="$1" index="$2"
    local REPO_LOG="$TMP_DIR/$index.log"
    local REPO_RESULT="$TMP_DIR/$index.result"
    : > "$REPO_LOG"

    local line result="skipped" git_url slug target remote_url do_clone=0

    line="$(printf '%s\n' "$raw_line" | sed -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//')"
    log_info "[$index] 处理: $line"

    if ! git_url="$(normalize_git_url "$line")"; then
        log_error "无法识别的仓库地址，已跳过: $line"
    elif ! slug="$(repo_slug "$git_url")"; then
        log_error "无法解析用户名/仓库名，已跳过: $line"
    else
        target="$TPL_DIR/$slug"
        log_info "[$index] 规范化: $git_url  ->  $slug"

        if [[ -e "$target" ]]; then
            if [[ ! -d "$target/.git" ]]; then
                log_error "目标存在且不是 git 仓库，跳过以避免误删: $target"
            else
                remote_url="$(get_remote_url "$target")"
                if [[ "$remote_url" == "$git_url" ]]; then
                    log_info "远程地址一致，执行 git pull: $slug"
                    if git -C "$target" pull; then
                        log_info "pull 完成: $slug"; result="ok"
                        if is_auto_push "$slug"; then
                            commit_and_push_repo "$target" "$slug" \
                                || log_error "自动提交/推送失败（pull 已成功）: $slug"
                        fi
                    else
                        log_error "pull 失败: $slug"
                    fi
                else
                    log_warn "远程地址不一致！期望: $git_url  实际: $remote_url"
                    if [[ "$CONFLICT_STRATEGY" == "rebuild" ]]; then
                        log_warn "策略=rebuild：删除并重新克隆: $slug"
                        if rm -rf "$target"; then do_clone=1
                        else log_error "删除失败: $target"; fi
                    else
                        log_error "策略=error：冲突未解决，跳过（如需覆盖重建请设 CONFLICT_STRATEGY=rebuild）: $slug"
                    fi
                fi
            fi
        else
            do_clone=1
        fi

        if [[ "$do_clone" -eq 1 ]]; then
            log_info "克隆仓库: $git_url  ->  $target"
            if git clone "$git_url" "$target"; then
                log_info "克隆完成: $slug"; result="ok"
                if is_auto_push "$slug"; then
                    commit_and_push_repo "$target" "$slug" \
                        || log_error "自动提交/推送失败（克隆已成功）: $slug"
                fi
            else
                log_error "克隆失败: $slug"
            fi
        fi
    fi

    printf '%s\n' "$result" > "$REPO_RESULT"
}

# ---------------------------------------------------------------------------
# 4. 前置检查
# ---------------------------------------------------------------------------
# 为每个仓库准备独立的临时目录（并行子进程各自写日志/结果，结束后由父进程汇总）
TMP_DIR="$(mktemp -d "${TMPDIR:-/tmp}/sync_repos.XXXXXX")" || { log_error "无法创建临时目录"; exit 1; }
cleanup() { [[ -n "${TMP_DIR:-}" && -d "$TMP_DIR" ]] && rm -rf "$TMP_DIR"; }
trap cleanup EXIT

: > "$LOG_FILE"   # 清空/新建日志文件

if ! command -v git >/dev/null 2>&1; then
    log_error "未找到 git 命令，请先安装 git。"; exit 1
fi
if [[ ! -f "$LIST_FILE" ]]; then
    log_error "仓库列表文件不存在: $LIST_FILE"; exit 1
fi
if ! mkdir -p "$TPL_DIR"; then
    log_error "无法创建目录: $TPL_DIR"; exit 1
fi

log_info "项目根目录: $PROJECT_ROOT"
log_info "模板目录  : $TPL_DIR"
log_info "列表文件  : $LIST_FILE"
log_info "冲突策略  : $CONFLICT_STRATEGY"
log_info "并发子进程: $([[ "$MAX_JOBS" -gt 0 ]] && printf '%s' "$MAX_JOBS" || printf '无限制')"
log_info "开始并行同步仓库列表..."

# ---------------------------------------------------------------------------
# 5. 并行主循环：每个仓库在独立子进程中处理，父进程控制并发并汇总
# ---------------------------------------------------------------------------
total=0
pids=()

while IFS= read -r raw_line || [[ -n "$raw_line" ]]; do
    raw_line="$(printf '%s\n' "$raw_line" | sed -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//')"
    [[ -z "$raw_line" ]] && continue
    [[ "$raw_line" == \#* ]] && continue

    total=$((total + 1))
    process_repo "$raw_line" "$total" &
    pids+=("$!")

    # 达到并发上限则等待最早的子进程，控制并行度（兼容 bash 3.2，不用 wait -n）
    if [[ "$MAX_JOBS" -gt 0 && ${#pids[@]} -ge "$MAX_JOBS" ]]; then
        wait "${pids[0]}"
        pids=("${pids[@]:1}")
    fi
done < "$LIST_FILE"

# 等待其余所有子进程结束
wait

# 汇总各仓库日志（按原顺序）与统计
ok=0; skipped=0
for ((i = 1; i <= total; i++)); do
    f="$TMP_DIR/$i.log"
    [[ -f "$f" ]] && cat "$f" >> "$LOG_FILE"
    r="$TMP_DIR/$i.result"
    if [[ -f "$r" ]] && grep -qx ok "$r"; then
        ok=$((ok + 1))
    else
        skipped=$((skipped + 1))
    fi
done

log_info "同步结束。并发: $([[ "$MAX_JOBS" -gt 0 ]] && printf '%s' "$MAX_JOBS" || printf '无限制')  总计: $total  成功: $ok  跳过/失败: $skipped"
exit 0
