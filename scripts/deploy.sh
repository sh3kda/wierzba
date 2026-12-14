#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
PROJECT_ROOT="$(cd -- "$SCRIPT_DIR/.." && pwd -P)"
OPTIONS=(-rtc --delete-after --itemize-changes)
MODE='dry-run'

case "${1:---dry-run}" in
    --dry-run) OPTIONS+=(--dry-run) ;;
    --apply|--sync-only|--from-github) MODE='sync-only' ;;
    *) printf 'Usage: bash scripts/deploy.sh [--dry-run|--apply|--sync-only|--from-github]\n' >&2; exit 1 ;;
esac
[[ $# -le 1 ]] || { printf 'Too many arguments.\n' >&2; exit 1; }

: "${SSH_HOST:?SSH_HOST is required}"
: "${SSH_PORT:?SSH_PORT is required}"
: "${SSH_USER:?SSH_USER is required}"
: "${SSH_REMOTE_PATH:?SSH_REMOTE_PATH is required}"
: "${SSH_PUBLISH_LOCK:?SSH_PUBLISH_LOCK is required}"

SSH_TARGET="${SSH_USER}@${SSH_HOST}"
SSH_KEY="${DEPLOY_SSH_KEY:-$HOME/.ssh/deploy_ed25519}"
SSH_OPTS=(-p "$SSH_PORT" -i "$SSH_KEY" -o BatchMode=yes -o StrictHostKeyChecking=yes -o ConnectTimeout=15)
RSYNC_SSH="ssh ${SSH_OPTS[*]}"

rsync "${OPTIONS[@]}" \
    --delete-after \
    --chmod=Du=rwx,Dg-rwx,Do=x,Fu+rw,Fg-rwx,Fo=r \
    --filter="merge $SCRIPT_DIR/deploy.filters" \
    --rsync-path="flock -w 120 ${SSH_PUBLISH_LOCK} rsync" \
    -e "$RSYNC_SSH" \
    "$PROJECT_ROOT/" "$SSH_TARGET:$SSH_REMOTE_PATH/"

if [[ "$MODE" == 'sync-only' ]]; then
    ssh "${SSH_OPTS[@]}" "$SSH_TARGET" \
        "bash -s -- $(printf '%q' "$SSH_REMOTE_PATH") $(printf '%q' "$SSH_PUBLISH_LOCK")" <<'REMOTE'
set -euo pipefail
export GIT_TERMINAL_PROMPT=0
remote_path="$1"
publish_lock="$2"
state_dir="$HOME/.local/state/wierzba"
repository="$state_dir/repository.git"

[[ -d "$repository" ]] || {
    printf 'Błąd synchronizacji: brak repozytorium serwerowego: %s\n' "$repository" >&2
    exit 1
}
command -v flock >/dev/null || {
    printf 'Błąd synchronizacji: wymagany jest flock\n' >&2
    exit 1
}

exec 9>"$publish_lock"
flock -w 120 9 || {
    printf 'Błąd synchronizacji: blokada publikacji/synchronizacji jest zajęta\n' >&2
    exit 1
}

chmod u+x "$remote_path"/scripts/*.sh
find "$remote_path" -type d -exec chmod 701 {} +
find "$remote_path" -type f -exec chmod 604 {} +
chmod u+x "$remote_path"/scripts/*.sh
bash "$remote_path/scripts/reindex.sh" --recursive
find "$remote_path" -type d -exec chmod 701 {} +
find "$remote_path" -type f -exec chmod 604 {} +
chmod u+x "$remote_path"/scripts/*.sh

git -C "$remote_path" --git-dir="$repository" --work-tree="$remote_path" \
    fetch --no-tags origin refs/heads/main:refs/remotes/origin/main

if ! git -C "$remote_path" --git-dir="$repository" --work-tree="$remote_path" \
    merge-base --is-ancestor HEAD refs/remotes/origin/main; then
    printf 'Błąd synchronizacji: HEAD serwera nie jest przodkiem origin/main; nie wykonano resetu\n' >&2
    exit 1
fi

git -C "$remote_path" --git-dir="$repository" --work-tree="$remote_path" \
    reset --mixed refs/remotes/origin/main
REMOTE
fi
