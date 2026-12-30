# Decisions

Decisions and their reasons, newest last. No live status: that is in the pull requests and in
`tools/progress.py`.

## The goal

Rebuild *Yu-Gi-Oh! Nightmare Troubadour* byte for byte from readable C, for EUR, USA and JPN, in
the way of the finished GX Spirit Caller project of the same owner. In this order: rebuild all three
games from original pieces; find the compiler of each part; bring over the Spirit Caller functions
that also match here, with their names; then match the rest in rounds, until the owner says stop.

## 29 December 2026: the start

- **Original pieces first.** The first builds used no C. The build still takes each unmatched
  function from the owner's copy of the game. The assembly example in `docs/compiler-probes/`
  is a compiler test outside the build.
- **An older compiler.** Functions return with `pop {.., lr}` and `bx lr`. Of the 25 versions tried
  on one small function that calls another, with this project's flags, four did that: `1.2/base`,
  `1.2/b56`, `1.2/sp2` and `1.2/sp2p3`. `1.2/base` is the default; what else was compared, and what
  cannot be told apart, is in [`compiler-map.md`](compiler-map.md). The table in `tools/compilers.py`
  is the only place that says which compiler builds what. The linker is `2.0/sp1p5`, which rebuilds
  all three games exactly.
- **EUR leads.** Functions are matched in the European game; USA and JPN are derived from it.
- **The tools are Spirit Caller's**, without what served only that game: the repairs of its overlay 4,
  the machinery that turned committed assembly into C, and the agent framework. Baselines and
  exceptions started empty.
- **One gate.** `tools/gate3.py` builds the three games at the same time, then runs the checks and
  the tests at the same time. Nothing else counts as proof.
- **Merging and models.** Brain merges under the rule in `AGENTS.md`. No model reviews its own work.
  The owner chooses the models for each round; no document names them.

## 30 December 2026

- The repository has been public since 30 December 2026.
- The names in [port-names.tsv](ledger/port-names.tsv) came from matching code and references in GX Spirit Caller.
  Fifteen were changed since, to the card titles of this game.
