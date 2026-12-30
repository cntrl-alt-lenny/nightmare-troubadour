# Building

You need your own clean copy of the game. This repository holds no game, no Nintendo files and no
compiler, and never will.

## Quick start

```text
python -m pip install -r tools/requirements.txt
```

Put your copy at `orig/baserom_eur.nds` (or `usa`, `jpn`). Then:

```text
python tools/configure.py eur
ninja sha1
```

The last line must be `nightmare-troubadour_eur.nds: OK`: the rebuilt game is the original, byte for
byte. `configure.py` compares your copy with the known SHA-1 first; if that fails, the copy is
damaged or changed. Get a clean one, do not switch the check off.

The first run downloads the compilers and [dsd](https://github.com/AetiasHax/ds-decomp), takes the
game apart, compiles what has a source file, links and packs it again.

| System | Install first | Windows compilers run |
|---|---|---|
| Windows | Python 3.11 or newer, `winget install Ninja-build.Ninja` | directly |
| Linux (x86-64) | Python 3.11 or newer, `ninja-build` | with [wibo](https://github.com/decompals/wibo), downloaded by the build |
| macOS | Python 3.11 or newer, `brew install ninja`, Rosetta 2 | with `wine` or `wine64` from the `PATH` |

Only Windows is in daily use here. The GitHub checks run on Linux; macOS is untested for this game.

## How it works

Every function belongs to one of two kinds:

- **It has a source file.** `config/<region>/.../delinks.txt` names the file and its address range.
  The file is compiled and linked.
- **It has none yet.** `dsd delink` cuts the original piece out of your own copy at build time.

So the games always rebuild, and C files replace the pieces one by one.

```text
orig/                your copies of the games (never committed)
extract/<region>/    the game taken apart (never committed)
config/<region>/     what dsd knows: names, address ranges, references
src/<module>/        C for the European game: main, itcm, overlay000 ...
src/usa/, src/jpn/   the same for the other two, made with tools/region_sync.py
include/, libs/      headers; library code shared by all three
tools/, tests/       the tools and their tests
build/<region>/      results (never committed)
docs/                decisions, style, compiler notes, the ledger of tries
```

`python tools/configure.py <region>` writes `build/<region>/build.ninja` and copies it to
`./build.ninja`, so plain `ninja` works on the region configured last. Run it again after adding,
moving or deleting a source file. For another region without configuring again:
`ninja -f build/usa/build.ninja sha1`.

## Compilers

All are Metrowerks compilers for the DS. The end of a file's name picks one:
[`tools/compilers.py`](tools/compilers.py) holds the table and the flags, and every tool reads it.
A tier is a compiler version. To change it for a file suffix, edit that line.
The default is `1.2/base`. The two files `func_02037754.sp1p2.c` and `func_0203777c.sp1p2.c`
in `src/main/` use `2.0/sp1p2`. The checksums of ten
versions are in [`tools/tool_hashes.json`](tools/tool_hashes.json); a version that is not there needs
its checksum first. The linker and assembler are 2.0/sp1p5. What the compilers do that surprises is
in [`docs/compiler-quirks.md`](docs/compiler-quirks.md).

## Matching one function

1. Choose one in `config/eur/.../symbols.txt` and look for it in
   [`docs/ledger/attempts.tsv`](docs/ledger/attempts.tsv).
2. Write a draft anywhere and compare: `python tools/match.py eur func_02001234 draft.c`. With
   `--cc all` it tries every compiler. Repeat until it says 100%.
3. Move it to `src/<module>/func_02001234.c` and give it an entry in the `delinks.txt` of its module:

   ```text
   src/main/func_02001234.c:
       complete
       .text start:0x02001234 end:0x02001268
   ```

4. Run `python tools/configure.py eur`, then `python tools/fastmatch.py eur src/main/func_02001234.c`:
   it checks the real file with its entry.
5. If it does not match, record the try: `python tools/record_attempt.py func_02001234 --result parked`
   with `--pct` and `--why`. A match needs no record: the source file and its entry say it.
6. Before a merge: the gate.

## The gate

```text
python tools/gate3.py --scope all --log gate.log
```

It builds all three games at the same time and compares them with the originals. Then it runs these
checks, and the tests, also at the same time. The last line is `gate3: GATE EXIT 0` when everything
passed. `--clean` first deletes `build/<region>/` and the built ROM, so nothing old can help; use it
after deleting or moving source files. Without it, a region is not built again when it
passed before at this same commit, `git status` shows no change now (it does not look at ignored
files, such as those in `build/`), and the built ROM still has the SHA-1 it had then. Nothing else
of the earlier build is looked at. The checks and the tests always run.

The same bytes are necessary, not enough. So the gate also demands:

- **The same references** (`check_references.py`): where the original names a function or a variable,
  ours must name the same one and not write its address as a number. Each of our functions must have
  the name that `symbols.txt` has at its address.
- **No fake matches** (`check_fake_matches.py`): no data written as code, no forced sections or
  registers, no `do { } while (0)`, no volatile locals in sources or headers except the fill value
  in `MI_CpuFill16`, `MI_CpuFill32` and `MI_CpuFillFast` in `nitro/mi.h`.
- **Calls that fit** (`check_call_mismatches.py`), as far as the tool can see. It fails on a call
  with too few or too many arguments, on a used or returned result of a function that we define as
  `void`, and on a declaration that gives such a function a result, unless
  [`docs/ledger/call-mismatches.tsv`](docs/ledger/call-mismatches.tsv) explains it. Other wrong
  declarations (number or type of the parameters, an empty list, a pointer against a number) do not
  fail it: only `--list` shows them. It does not see calls through pointers or inside macros, or
  functions that have no C definition here; the start of the tool lists the rest.
- **Declaration checks** (`check_signatures.py`) fail on strong evidence of missing arguments,
  an empty parameter list where arguments are needed, a lost or halved result, or an address
  declared as a number. Use `--likely` for weaker evidence. The offline check validates the
  fields in `config/eur/signatures.tsv` and requires one row per function in the EUR symbol files.
  When EUR is in scope the gate also regenerates the table from the game and compares it.
- **Home folders** (`check_home_paths.py`) must never appear as absolute paths in tracked files.

The first two have a list of tolerated findings, a baseline: `tools/reference_baseline.txt` and
`tools/fake_match_baseline.txt`. Both are empty now and may only shrink. `--prune-baseline` removes
lines that are no longer true.

A region without any source file passes these checks as "no source yet". As soon as there is a file
or an entry, they check it in full.

## Tools

| Tool | For |
|---|---|
| `configure.py <region>` | writing the build files |
| `gate3.py` | the full check before a merge |
| `match.py` | comparing a draft with the original, without a build |
| `fastmatch.py` | comparing a source file with its entry in `delinks.txt` |
| `record_attempt.py`, `validate_attempts.py` | writing and checking the ledger of tries ([columns](docs/ledger/attempts-schema.md)) |
| `progress.py --version <region>` | how much is done; `--by-module` for each part |
| `generate_progress_bars.py`, `generate_heatmap.py` | the progress pictures, in `assets/` (not committed) |
| `rename_symbol.py --cascade` | renaming a function or variable everywhere; a placeholder also needs `--version` |
| `region_sync.py --version <usa or jpn> [--write]` | carrying the European C and names over to another region |
| `port_to_region.py`, `find_region_siblings.py` | porting one file, or finding the same function, by its fingerprint |
| `check_delink_dupes.py`, `fix_delink_suffixes.py`, `sort_delinks.py` | after editing a `delinks.txt` |
| `check_relocs_kept.py --base <commit>`, `check_open_relocs.py` | after editing a `relocs.txt`. A line that disappears hides a mistake, so it needs its evidence in `tools/relocs_exceptions.txt`. Never run `dsd format` on a line with a negative `add:`; dsd cannot read back what it writes |
| `check_match_invariants.py --version <region>` | whether sources, names and config fit together |
| `check_baseline_growth.py --base <commit>` | whether a baseline grew |
| `compile_changed.py --base <commit>` | compiling what changed, without a game |
| `check_ci_contract.py` | after editing a workflow |
| `link_baseroms.py <worktree>` | giving another worktree the games |
| `download_tool.py` | used by the build; `--local` installs from a copy you have |

Comments in the tools sometimes name a "brief", a "round" or `docs/research`: notes of the Spirit
Caller project, where the tools come from. They are not in this repository.

## Downloaded tools

| Tool | Version | From | Checksum known |
|---|---|---|---|
| Metrowerks compilers, linker, assembler | ten versions | `http://decomp.aetias.com/files/mwccarm.zip` | yes |
| dsd | v0.11.0 | [ds-decomp](https://github.com/AetiasHax/ds-decomp/releases) | Windows only |
| objdiff-cli | v2.7.1 | [objdiff](https://github.com/encounter/objdiff/releases) | no |
| wibo (Linux) | 1.3.0 | [wibo](https://github.com/decompals/wibo/releases) | yes |

The compilers come over plain HTTP, and who may pass them on is not known. The checksums were taken
from working copies: they prove that a file is the same, not where it comes from. A tool that is
already there is not downloaded again; to change a version, change it in `configure.py` and delete
the old file.
