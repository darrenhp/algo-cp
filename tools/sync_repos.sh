#!/usr/bin/env bash
#
# sync_repos.sh —— 从 config/git-list.txt 克隆 GitHub 仓库到 tpl/ 目录
#
# 用法:
#   bash tools/sync_repos.sh                 # 默认冲突策略 error
#   CONFLICT_STRATEGY=rebuild bash tools/sync_repos.sh
#
# 功能:
#   1. 自动定位项目根目录（从 tools/ 或项目根目录执行均可）
#   2. 读取 config/git-list.txt 中的仓库地址（每行一个）
#   3. 将 https 地址自动转换为 git 地址
#   4. 以 "用户名-仓库名" 命名克隆到 tpl/
#   5. 同名冲突时校验远程地址：一致则 git pull；不一致按策略处理
#
# 冲突处理策略（环境变量 CONFLICT_STRATEGY 控制）:
#   - "error"   （默认，安全）：报错并跳过该仓库，不破坏本地数据
#   - "rebuild" ：删除旧目录并重新克隆（会丢失本地未提交修改）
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

# ---------------------------------------------------------------------------
# 2. 日志函数
# ---------------------------------------------------------------------------
log() {
    local level="$1"; shift
    local msg
    msg="$(printf '[%s] [%s] %s' "$(date '+%Y-%m-%d %H:%M:%S')" "$level" "$*")"
    printf '%s\n' "$msg" >&2
    printf '%s\n' "$msg" >> "$LOG_FILE"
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

# ---------------------------------------------------------------------------
# 4. 前置检查
# ---------------------------------------------------------------------------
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
log_info "开始同步仓库列表..."

# ---------------------------------------------------------------------------
# 5. 主循环
# ---------------------------------------------------------------------------
total=0; ok=0; skipped=0

while IFS= read -r line || [[ -n "$line" ]]; do
    line="$(printf '%s\n' "$line" | sed -e 's/^[[:space:]]*//' -e 's/[[:space:]]*$//')"
    [[ -z "$line" ]] && continue
    [[ "$line" == \#* ]] && continue

    total=$((total + 1))

    if ! git_url="$(normalize_git_url "$line")"; then
        log_error "无法识别的仓库地址，已跳过: $line"; skipped=$((skipped + 1)); continue
    fi
    if ! slug="$(repo_slug "$git_url")"; then
        log_error "无法解析用户名/仓库名，已跳过: $line"; skipped=$((skipped + 1)); continue
    fi

    target="$TPL_DIR/$slug"
    log_info "[$total] 处理: $line  ->  $slug"

    if [[ -e "$target" ]]; then
        if [[ ! -d "$target/.git" ]]; then
            log_error "目标存在且不是 git 仓库，跳过以避免误删: $target"
            skipped=$((skipped + 1)); continue
        fi
        remote_url="$(get_remote_url "$target")"
        if [[ "$remote_url" == "$git_url" ]]; then
            log_info "远程地址一致，执行 git pull: $slug"
            if git -C "$target" pull; then
                log_info "pull 完成: $slug"; ok=$((ok + 1))
            else
                log_error "pull 失败: $slug"; skipped=$((skipped + 1))
            fi
            continue
        fi
        log_warn "远程地址不一致！期望: $git_url  实际: $remote_url"
        if [[ "$CONFLICT_STRATEGY" == "rebuild" ]]; then
            log_warn "策略=rebuild：删除并重新克隆: $slug"
            rm -rf "$target" || { log_error "删除失败: $target"; skipped=$((skipped+1)); continue; }
        else
            log_error "策略=error：冲突未解决，跳过（如需覆盖重建请设 CONFLICT_STRATEGY=rebuild）: $slug"
            skipped=$((skipped + 1)); continue
        fi
    fi

    log_info "克隆仓库: $git_url  ->  $target"
    if git clone "$git_url" "$target"; then
        log_info "克隆完成: $slug"; ok=$((ok + 1))
    else
        log_error "克隆失败: $slug"; skipped=$((skipped + 1))
    fi
done < "$LIST_FILE"

log_info "同步结束。总计: $total  成功: $ok  跳过/失败: $skipped"
exit 0
