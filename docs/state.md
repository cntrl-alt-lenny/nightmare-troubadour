# Decisions

Decisions and their reasons, newest last. No live status: that is in the pull requests and in
`tools/progress.py`.

## The goal

Rebuild *Yu-Gi-Oh! Nightmare Troubadour* byte for byte from readable C, for EUR, USA and JPN, in
the way of the finished GX Spirit Caller project of the same owner. In this order: rebuild all three
games from original pieces; find the compiler of each part; bring over the Spirit Caller functions
that also match here, with their names; then match the rest in rounds, until the owner says stop.

## 29 December 2026: the start

- **Original pieces first.** All three games rebuild byte for byte with no C at all: every function
  that has no source file yet is taken out of the owner's own ROM at build time. No assembly is
  committed. So the games keep rebuilding while C files replace the pieces one by one.
- **An older compiler, provisionally.** Functions return with `pop {.., lr}` and `bx lr`. Of the
  25 versions tried on one small function that calls another, with this project's flags, four did
  that: `1.2/base`, `1.2/b56`, `1.2/sp2` and `1.2/sp2p3`. `1.2/sp3`, `1.2/sp4` and all versions tried
  of 2.0 (10) and dsi (9) used `pop {.., pc}`. Other flags or
  code may behave otherwise. `1.2/sp2p3` is the default until a comparison says better. The table in `tools/compilers.py` is the only place
  that says which compiler builds what. The linker is `2.0/sp1p5`, which rebuilds all
  three games exactly.
- **EUR leads.** Functions are matched in the European game; USA and JPN are derived from it.
- **The tools are Spirit Caller's**, without what served only that game: the repairs of its overlay 4,
  the machinery that turned committed assembly into C, and the agent framework. Baselines and
  exceptions started empty.
- **One gate.** `tools/gate3.py` builds the three games at the same time, then runs the checks and
  the tests at the same time. Nothing else counts as proof.
- **The repository is private**, so GitHub minutes are limited: one Linux job checks every pull
  request, a second compiles changed C, and nothing runs twice for one change.
- **Merging and models.** Brain merges under the rule in `AGENTS.md`. No model reviews its own work.
  The owner chooses the models for each round; no document names them.
