#!/bin/bash
# Usage: replay-pr.sh <upstream-pr-number>
#
# Replays an upstream pull request in the fork, so pr-gate.yml and
# pr-gate-clang.yml both run on it there (see COMPARE.md). Fetches the PR's
# commits from upstream, cherry-picks them onto the fork's main as branch
# replay/pr-<n>, and prints, without running, the push and the PR command.
#
# Environment (defaults in brackets):
#   UPSTREAM     upstream repository URL [https://github.com/RenkuOS/Source.git]
#   FORK_REMOTE  git remote of the fork [fork]
#   FORK_REPO    the fork as owner/name, for gh [DruSatori/Source]
#
# Run it in a worktree you do not mind switching branches in. Merge commits in
# the PR are skipped; their content arrives through the commits they merge.
# The printed PR text avoids owner/repo#n on purpose: that would put a
# cross-reference on the upstream PR.
set -euo pipefail

n=${1:-}
[[ $n =~ ^[1-9][0-9]*$ ]] || { echo "usage: $0 <upstream-pr-number>" >&2; exit 1; }
upstream=${UPSTREAM:-https://github.com/RenkuOS/Source.git}
remote=${FORK_REMOTE:-fork}
repo=${FORK_REPO:-DruSatori/Source}
branch=replay/pr-$n

git fetch --quiet "$remote" main
git fetch --quiet "$upstream" \
	"+refs/heads/main:refs/replay/upstream-main" \
	"+refs/pull/$n/head:refs/replay/pr-$n"

# The PR's own commits: on its head but not on upstream main.
# Plain words, not mapfile: macOS still ships bash 3.2.
commits=$(git rev-list --reverse --no-merges \
	"refs/replay/upstream-main..refs/replay/pr-$n")
count=$(echo "$commits" | grep -c .) || true
[ "$count" -gt 0 ] || { echo "PR #$n has no commits outside upstream main" >&2; exit 1; }

git switch --create "$branch" "$remote/main"
# shellcheck disable=SC2086 # SHAs, split on purpose
git cherry-pick $commits

echo
echo "Replayed $count commit(s) of upstream PR $n onto $remote/main as $branch."
echo "To open it in the fork (gh defaults to the parent repository, hence --repo):"
echo
echo "  git push $remote $branch"
echo "  gh pr create --repo $repo --base main --head $branch \\"
echo "    --title \"replay: upstream PR $n\" --body \"Replay of upstream PR $n for the gate comparison.\""
