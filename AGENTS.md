# Yu-Gi-Oh! Nightmare Troubadour decompilation

Instructions for every AI agent in this repository, whatever tool it runs in. Tool-specific files
(`CLAUDE.md`) only point here.

A matching decompilation of *Yu-Gi-Oh! Nightmare Troubadour* for the Nintendo DS: C source that
rebuilds byte-identical ROMs, proved by SHA-1, for EUR (`AYGP`), USA (`AYGE`) and JPN (`AYGJ`).
Decisions are in [`docs/state.md`](docs/state.md); building, tools and layout in
[`BUILD.md`](BUILD.md).

## Merge rule

Brain may merge without asking when all of these hold for the exact commit to be merged:

1. an independent review by another model accepted the work;
2. every game that rebuilds still rebuilds byte for byte;
3. all GitHub checks are green.

No model reviews its own work, and what Brain edits counts as the work of Brain's model. The owner
chooses the models for each round. A finding that is fixed makes a new commit, which the reviewer
looks at again. Only the owner changes this rule.

## Roles

| Role | Does |
|---|---|
| Owner | Decides what is built and why; chooses the models; can stop anything |
| Brain | Plans, divides the work, merges under the rule above, talks to the owner |
| Worker | Does one piece of work in its own worktree and branch, runs the checks, never merges |
| Reviewer | Judges one exact commit from the real diff and evidence, never edits it |

- A worktree is `.worktrees/<name>` on a branch of its own, made from the main checkout with
  `git worktree add`; `python tools/link_baseroms.py <worktree>` gives it the games. Nobody works
  in the worktree of another.
- Workers side by side own separate address ranges. Nobody changes anything outside their own.
- Only Brain commits to the shared lists: the baselines, `tools/relocs_exceptions.txt` and
  `config/*/proven_objects.txt`, each time with evidence that a reviewer has checked.
- After each merge, before the next, Brain runs the gate on the combined tree.
- A worker that needs a decision stops and says so. The owner is not technical: Brain asks about
  results and risks, in plain words, never about technique.

## Never

- **Never commit** games (`*.nds`), BIOS files, anything out of them (`extract/`), `build/`, or
  downloaded compilers and tools. `.gitignore` covers them; do not force past it.
- **Never bypass the SHA-1 check** of a game or a result. A failing check is information.
- **Never break a match.** A function that matched stays matched.
- **Never hand-edit** `config/*/arm9/config.yaml`, and never drop entries from `symbols.txt`.
- **Never add a line to a baseline** to make a check pass.
- **Never stop a program you did not start.** Others share this machine.
- **No personal paths, names or e-mail addresses** in the repository.

## Working rules

- Success is a named function at 100%, proved by the gate; never "the percentage went up". Quote
  progress only from `tools/progress.py --version <region>`, at a stated commit.
- C must be honest: no data disguised as code, no raw addresses for named things, no tricks that
  only move registers. `check_fake_matches.py` and `check_references.py` look for these, but they
  do not see everything.
- Record every try that did not match with `tools/record_attempt.py`, and look in the ledger before
  trying a function again.
- The end of the file name picks the compiler; the table is [`tools/compilers.py`](tools/compilers.py).
- `src/<module>/` is EUR; `src/usa/` and `src/jpn/` are made from it with `tools/region_sync.py`;
  `libs/` is for all three. Run `tools/configure.py <region>` after adding a file.
- Fix the whole class of a mistake, not the first example.
- [`docs/state.md`](docs/state.md) holds decisions, never live status.
- Use `python` on Windows. British English, plain words, in everything the owner reads.

## Evidence

Paste real output with its exit code and the commit it belongs to.

| Changed | Needed |
|---|---|
| Anything the build reads: `src/`, `libs/`, `include/`, `config/`, or a tool that the build or the gate runs | `python tools/gate3.py --scope all --log <log>`: `SHA1 PASS` for `[eur]`, `[usa]` and `[jpn]`, a test summary without failures, and the last line `gate3: GATE EXIT 0`. A region that says `SKIP` passed at this same commit before; a reviewer runs it with `--clean`. After deleting or moving a source file, always `--clean`. |
| Other tools, tests | `python -m pytest -q tests` and `ruff check .` |
| Documents | the GitHub checks |
| A new test | shown failing on a bad input first |

Read the log for `SHA1`, `INFRASTRUCTURE`, `SKIP`, `GATE`, `passed` and `failed`. Do not pipe the
gate into another program: that replaces its exit code. A unit test cannot see a changed ROM.

## What GitHub enforces

The job in [`.github/required-checks.txt`](.github/required-checks.txt) runs on every pull request.
GitHub has no ROM, so the byte-for-byte proof is only ever made locally. That workers never merge,
and that Brain waits for review and checks, are rules the agents keep, not locks.
