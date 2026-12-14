#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd -P)"
PROJECT_ROOT="$(cd -- "$SCRIPT_DIR/.." && pwd -P)"
OPTIONS=(-rtc --delete-after --itemize-changes)

case "${1:---dry-run}" in
    --dry-run) OPTIONS+=(--dry-run) ;; 
    --apply) ;; 
    *) printf 'Usage: bash scripts/deploy.sh [--dry-run|--apply]\n' >&2; exit 1 ;;
esac
[[ $# -le 1 ]] || { printf 'Too many arguments.\n' >&2; exit 1; }

: "${SSH_HOST:?SSH_HOST is required}"
: "${SSH_PORT:?SSH_PORT is required}"
: "${SSH_USER:?SSH_USER is required}"
: "${SSH_REMOTE_PATH:?SSH_REMOTE_PATH is required}"
: "${SSH_PUBLISH_LOCK:?SSH_PUBLISH_LOCK is required}"

SSH_TARGET="${SSH_USER}@${SSH_HOST}"
SSH_OPTS=(-p "$SSH_PORT" -o BatchMode=yes -o StrictHostKeyChecking=yes -o ConnectTimeout=15)
RSYNC_SSH="ssh ${SSH_OPTS[*]} -i ${DEPLOY_SSH_KEY:-$HOME/.ssh/deploy_ed25519}"

rsync "${OPTIONS[@]}" \
    --filter="merge $SCRIPT_DIR/deploy.filters" \
    --rsync-path="flock -w 120 ${SSH_PUBLISH_LOCK} rsync" \
    -e "$RSYNC_SSH" \
    "$PROJECT_ROOT/" "$SSH_TARGET:$SSH_REMOTE_PATH/"

if [[ "${1:---dry-run}" == --apply ]]; then
    REMOTE_COMMAND="cd $(printf '%q' "$SSH_REMOTE_PATH") && bash scripts/publish.sh"
    ssh "${SSH_OPTS[@]}" -i "${DEPLOY_SSH_KEY:-$HOME/.ssh/deploy_ed25519}" "$SSH_TARGET" "$REMOTE_COMMAND"
fi
