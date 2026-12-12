# Comparing pr-gate (GCC) with pr-gate-clang

Both workflows run on every pull request. pr-gate-clang is a trial: it builds x86_64 (blocking within its own workflow) and arm64 (tier 2) with clang 19, then boots them exactly as pr-gate does. x86_gcc2h stays GCC-only, since gcc 2.95 cannot be replaced by clang, so a full replacement keeps that leg on GCC.

## Setup in the fork

1. Fork main must carry the clang build fixes (exp/clang-libstdcxx) and these workflows, because a pull_request run uses the workflow files and sources of the PR merged onto main.
2. Set the repository variable `TOOLCHAIN_OWNER=renkuos` (Settings, Secrets and variables, Actions, Variables). pr-gate.yml then pulls renkuos's public GCC images, and toolchain-clang.yml uses them as its base.
3. Run toolchain-clang once (Actions, toolchain-clang, Run workflow). It pushes `ghcr.io/<fork owner>/cross-compiler:{x86_64,arm64}-clang19-<BUILDTOOLS_REV>`.
4. Make that package public (the package's settings on GitHub). A new GHCR package is private, and the gates pull without logging in.
5. Replay upstream PRs: `.github/clang/replay-pr.sh <n>` cherry-picks upstream PR n onto the fork's main as `replay/pr-<n>` and prints the `git push` and `gh pr create --repo DruSatori/Source ...` commands. Keep `--repo`: gh otherwise targets the parent repository.

## What to compare, per PR

- Build time per leg: the "Configure and build" step of each build job. pr-gate also writes it as "Build time" in the job summary; the API figure below includes the same work.
- Pass or fail per leg: build and boot, for x86_64 and arm64 in both gates (tier 2 arm64 shows as failed in the job even when the run stays green).
- Failures only one gate caught: a leg red in one gate and green in the other on the same commit. For each, note whether it is a real defect (clang diagnostics GCC lets through, or a GCC-only miscompile) or a gate artifact (toolchain image, flaky download, emulator timeout). The serial logs are `serial-<arch>-pr<n>` (GCC) and `clang-serial-<arch>-pr<n>` (clang).
- Boot: kernel banner time in each boot job's summary, to spot code-generation differences.

## Extracting timings

Job name, conclusion, job seconds and build-step seconds for the latest run of each gate on a branch:

```sh
R=DruSatori/Source
BRANCH=replay/pr-1297
for wf in pr-gate.yml pr-gate-clang.yml; do
  id=$(gh run list --repo "$R" --workflow "$wf" --branch "$BRANCH" --limit 1 --json databaseId --jq '.[0].databaseId')
  echo "== $wf run $id"
  gh api "repos/$R/actions/runs/$id/jobs" --paginate --jq '.jobs[] | [.name, .conclusion, ((.completed_at|fromdate)-(.started_at|fromdate)), ([.steps[]? | select(.name=="Configure and build") | (.completed_at|fromdate)-(.started_at|fromdate)][0] // "-")] | @tsv'
done
```

All replayed PRs at once, one TSV line per job, for a spreadsheet:

```sh
R=DruSatori/Source
for wf in pr-gate.yml pr-gate-clang.yml; do
  gh run list --repo "$R" --workflow "$wf" --event pull_request --status completed --limit 100 --json databaseId,headBranch --jq '.[] | "\(.databaseId) \(.headBranch)"' |
  while read -r id branch; do
    gh api "repos/$R/actions/runs/$id/jobs" --paginate --jq ".jobs[] | [\"$wf\", \"$branch\", .name, .conclusion, ((.completed_at|fromdate)-(.started_at|fromdate)), ([.steps[]? | select(.name==\"Configure and build\") | (.completed_at|fromdate)-(.started_at|fromdate)][0] // \"-\")] | @tsv"
  done
done
```

Compare like with like: the two gates of one PR start together, but runner hardware varies between jobs, so judge build time over several PRs rather than one.
