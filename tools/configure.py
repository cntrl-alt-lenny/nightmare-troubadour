#!/usr/bin/env python3

"""
Generates build.ninja for the Yu-Gi-Oh! Nightmare Troubadour decompilation.

Adapted from zeldaret/ph (CC0, https://github.com/zeldaret/ph; see THIRD-PARTY.md),
by way of dqix (https://github.com/StanHash/dqix). Two project-specific divergences:

  1. The clean baserom lives at orig/baserom_<version>.nds (not extract/),
     keeping user-supplied input separate from dsd's extraction output.
  2. A SHA-1 check on the baserom runs at configure time. A wrong or
     modified dump fails loudly before any build.ninja is generated.

Usage:
    python tools/configure.py usa
"""

import argparse
import hashlib
import io
import os
import re
import shlex
import sys
from pathlib import Path
from typing import NamedTuple

import ninja_syntax

from compilers import CC_FLAGS as CC_FLAG_LIST, COMPILERS, LINKER, compiler_of, language_flag
from get_platform import get_platform


DEFAULT_WIBO_PATH = "./wibo"
# macOS auto-detects whichever Win32 runner is on PATH:
#   - `wine`   → wine-stable cask (deprecated, disabled 2026-09-01)
#   - `wine64` → Gcenx/wine/game-porting-toolkit cask (post-deprecation)
DEFAULT_MACOS_WINE_CANDIDATES = ("wine", "wine64")


def _resolve_macos_wine(
    candidates: tuple[str, ...] = DEFAULT_MACOS_WINE_CANDIDATES,
    which=None,
) -> str:
    """Pick the first candidate that resolves on PATH; otherwise the
    first candidate, so the resulting build.ninja error surfaces as a
    clear "wine: command not found" rather than a silent miss here.

    `which` is injectable for tests."""
    if which is None:
        from shutil import which as _which
        which = _which
    for cand in candidates:
        if which(cand):
            return cand
    return candidates[0]


parser = argparse.ArgumentParser(description="Generates build.ninja")
parser.add_argument('-w', type=str, default=None, dest="wine", required=False,
                    help="Path to the Win32 runner. Linux: wibo (auto-downloaded). macOS: auto-detects wine (wine-stable cask) or wine64 (game-porting-toolkit cask) on PATH. Unused on Windows.")
parser.add_argument("--compiler", type=Path, required=False, help="Path to pre-installed compiler root directory")
parser.add_argument("--no-extract", action="store_true", help="Skip extract step")
parser.add_argument("--dsd", type=Path, required=False, help="Path to pre-installed dsd CLI")
parser.add_argument("--skip-sha1", action="store_true", help="Skip baserom SHA-1 verification (not recommended)")
parser.add_argument("--only-region-file", action="store_true",
                    help="Write build/<version>/build.ninja only and leave ./build.ninja alone "
                         "(gate3.py builds all regions at once that way)")
parser.add_argument('version', help='Game version (e.g. "usa")')
args = parser.parse_args()


# --------------------------------------------------------------------------- #
# Project config
# --------------------------------------------------------------------------- #

GAME = "nightmare-troubadour"
DSD_VERSION = 'v0.11.0'
# 0.6.16 makes mwccarm miscompile some large functions. A new version needs its checksum
# in tools/tool_hashes.json.
WIBO_VERSION = '1.3.0'
OBJDIFF_VERSION = 'v2.7.1'
# Known-good SHA-1 hashes of clean baserom dumps, keyed by version.
# Leave None until a verified dump is hashed by a human; once set, a wrong
# dump fails configure.py with a clear error.
BASEROM_SHA1: dict[str, str | None] = {
    "usa": "64d34892bc27e8ba69f7cf9213bd6be0faa0295c",  # AYGE
    "eur": "34e60dfa20509f80596e2d622d6e2cb95e616939",  # AYGP — En,Fr,De,Es,It
    "jpn": "581ddab1dad531c3eef0ff01d82dca6a71112ece",  # AYGJ
}

GAME_CODE = {
    "eur": "AYGP",
    "usa": "AYGE",
    "jpn": "AYGJ",
}

CC_FLAGS = " ".join(CC_FLAG_LIST)
LD_FLAGS = " ".join([
    "-proc arm946e",
    "-nostdlib",
    "-interworking",
    "-m Entry",
    "-map closure,unused",
    "-msgstyle gcc",
    "-nodead",
])
# mwasmarm invocation for hand-written .s files. Kept minimal:
#   -proc arm5TE   ARM9 is armv5te; mwasmarm's valid-list uses this
#                  exact spelling (case-sensitive — `v5te`,
#                  `arm5te`, `ARM5TE` all rejected by our build of
#                  mwasmarm). pokediamond uses the same knob.
#   -msgstyle gcc  Consistent with the C-compile rule.
#   -g             Debug info. `-sym on` (the mwccarm knob) is
#                  rejected by mwasmarm as unknown.
# We do not enable `-MD` on the asm rule: mwasmarm doesn't reliably
# emit depfiles, and hand-written .s files rarely have include chains
# worth tracking. If the decomper later adds .s files with #includes
# that need automatic rebuild, revisit this decision.
ASM_FLAGS = " ".join([
    "-proc arm5TE",
    "-msgstyle gcc",
    "-g",
])
DSD_OBJDIFF_ARGS = " ".join([
    f'--c-flags "{CC_FLAGS} -lang=c99"',
    "--custom-make ninja",
])


# --------------------------------------------------------------------------- #
# Paths
# --------------------------------------------------------------------------- #

current_path     = Path(__name__)
root_path        = current_path.parent
build_ninja_path = root_path / "build.ninja"
arm7_bios_path   = root_path / "arm7_bios.bin"
config_path      = root_path / "config"
build_path       = root_path / "build"
src_path         = root_path / "src"
libs_path        = root_path / "libs"
extract_path     = root_path / "extract"
orig_path        = root_path / "orig"
tools_path       = root_path / "tools"
mwcc_root        = args.compiler or tools_path / "mwccarm"


# --------------------------------------------------------------------------- #
# Includes (expand once src/ and libs/ have contents)
# --------------------------------------------------------------------------- #

includes = [str(root_path / "include")]
if libs_path.is_dir():
    for root, dirs, _ in os.walk(libs_path):
        for d in dirs:
            if d == "include":
                includes.append(Path(root) / d)
CC_INCLUDES = " ".join(f"-i {include}" for include in includes)


# --------------------------------------------------------------------------- #
# Platform detection
# --------------------------------------------------------------------------- #

platform = get_platform()
if platform is None:
    exit(1)
EXE = platform.exe
# Pick the Win32 runner for running mwccarm.exe / mwldarm.exe on non-Windows hosts.
# Linux: wibo (auto-downloaded via a ninja rule). macOS: probe PATH
# for either `wine` (wine-stable cask) or `wine64` (game-porting-toolkit cask).
if platform.system == "windows":
    WINE = ""
    WINE_ENV = ""
elif platform.system == "macos":
    WINE = args.wine if args.wine is not None else _resolve_macos_wine()
    # Every checkout
    # sharing the default `~/.wine` serialises on ONE wineserver, even
    # across worktrees -- transform_dep.py already reads WINEPREFIX from
    # the environment (falling back to ~/.wine), set by nobody. Defaulting
    # it per-worktree instead gives each lane its own wineserver ->
    # concurrent compiles (measured ~3.66x aggregate at 4 lanes, 0
    # deadlocks). An explicit WINEPREFIX in the environment still wins,
    # matching transform_dep.py's own resolution order.
    WINEPREFIX = os.environ.get("WINEPREFIX") or str((root_path / ".wine-lane").resolve())
    WINE_ENV = f'WINEPREFIX="{WINEPREFIX}" '
else:
    WINE = args.wine if args.wine is not None else DEFAULT_WIBO_PATH
    WINE_ENV = ""  # wibo has no wineserver/prefix concept
# Ninja fetches wibo, so every step that runs it must depend on it.
DOWNLOADS_WIBO = platform.system == "linux" and WINE == DEFAULT_WIBO_PATH
RUNNER_DEPS = [WINE] if DOWNLOADS_WIBO else []
DSD = str(args.dsd or os.path.join('.', str(root_path / f"dsd{EXE}")))
OBJDIFF = os.path.join('.', str(root_path / f"objdiff-cli{EXE}"))


def mwcc_tool(version: str, tool: str) -> str:
    return os.path.join('.', str(mwcc_root / version / tool))


LD = mwcc_tool(LINKER, "mwldarm.exe")
# mwasmarm ships in the same bundle; for hand-written .s files.
ASM = mwcc_tool(LINKER, "mwasmarm.exe")
PYTHON = sys.executable


# --------------------------------------------------------------------------- #
# Shell-chain wrap for Windows
# --------------------------------------------------------------------------- #

def _wrap_chain_for_windows(chain: str, system: str | None = None) -> str:
    """Make a `&&`-chained command line runnable under Ninja on Windows.

    Ninja on Windows invokes commands via `CreateProcess` directly — no
    `cmd.exe` shell — so `&&` lands as a literal argv token to the
    first executable in the chain (`dsd.exe`, `mwasmarm.exe`, etc.)
    and the build dies on the first such rule. Wrapping in
    `cmd /c "..."` defers chain parsing to cmd, which interprets `&&`
    natively. No-op on non-Windows hosts (Ninja on POSIX uses
    `/bin/sh -c`, which handles `&&` correctly).

    The `mwcc` / `mwcc_legacy` / `mwcc_legacy_sp3` rules use a
    different idiom: they omit their post-processing tail on Windows
    entirely because `transform_dep.py` is a host-tool nicety, not
    correctness. The three rules treated here — `delink`, `lcf`,
    `mwasm` — chain steps that are required on every platform (gap
    `.o` alignment fixups, LCF rewrites, mwasm size-trim), so the
    Windows fix has to keep running them.

    `system` is injectable for tests; falls back to the module-level
    `platform.system` (set at import time by `get_platform()`).
    """
    if system is None:
        system = platform.system
    if system == "windows":
        return f'cmd /c "{chain}"'
    return chain


# --------------------------------------------------------------------------- #
# Baserom SHA-1 verification
# --------------------------------------------------------------------------- #

def verify_baserom(version: str) -> Path:
    """Hash orig/baserom_<version>.nds and compare to BASEROM_SHA1[version].
    Fails loudly with a clear error if the file is missing or wrong."""
    baserom = orig_path / f"baserom_{version}.nds"
    game_code = GAME_CODE[version]
    if not baserom.is_file():
        print(
            f"\nERROR: baserom not found at {baserom}\n"
            f"\n"
            f"  Drop a clean {version.upper()}-region Yu-Gi-Oh! Nightmare Troubadour ROM at:\n"
            f"      {baserom}\n"
            f"\n"
            f"  (Game code: {game_code}; expected SHA-1: "
            f"{BASEROM_SHA1.get(version)}. Use your own dump — we do not ship ROMs.)\n",
            file=sys.stderr,
        )
        exit(1)

    expected = BASEROM_SHA1.get(version)
    if expected is None:
        print(
            f"\nWARNING: no expected SHA-1 recorded for version '{version}'.\n"
            f"  Compute it and paste into BASEROM_SHA1 in tools/configure.py:\n"
            f"      sha1sum {baserom}\n"
            f"  Proceeding without verification.\n",
            file=sys.stderr,
        )
        return baserom

    print(f"Verifying SHA-1 of {baserom}...", file=sys.stderr)
    with baserom.open('rb') as f:
        actual = hashlib.sha1(f.read()).hexdigest()
    if actual.lower() != expected.lower():
        print(
            f"\nERROR: baserom SHA-1 mismatch for {baserom}\n"
            f"  expected: {expected}\n"
            f"  actual:   {actual}\n"
            f"\n"
            f"  Your dump does not match the known-good hash. Common causes:\n"
            f"    - wrong region (we require {game_code} / {version.upper()})\n"
            f"    - trimmed / headered / patched ROM\n"
            f"    - corrupt dump — try re-dumping from cartridge\n",
            file=sys.stderr,
        )
        exit(1)
    print(f"  OK  ({actual})", file=sys.stderr)
    return baserom


# --------------------------------------------------------------------------- #
# Project object
# --------------------------------------------------------------------------- #

class LinkInputs(NamedTuple):
    """What the link step reads besides the objects built from source."""

    script: str
    """Linker script; written by the `lcf` rule."""
    object_list: str
    """Names of all objects to link; written by the `lcf` rule."""
    delink_stamp: str
    """Says that the objects cut from the baserom are there."""


class Project:
    """One region's paths, all relative to the repository root."""

    def __init__(self, region: str):
        self.game_version = region
        self.game_config = config_path / region

        if not self.game_config.is_dir():
            print(
                f"\nWARNING: config/{region}/ not found. Run `dsd init` after extracting\n"
                f"  the baserom, or let `ninja` drive the extract and run configure.py again.\n",
                file=sys.stderr,
            )

        self.game_build = build_path / region
        self.game_extract = extract_path / region

        self.delinks_files = get_config_files(self.game_config, "delinks.txt")
        self.relocs_files = get_config_files(self.game_config, "relocs.txt")
        self.symbols_files = get_config_files(self.game_config, "symbols.txt")

    def dsd_configs(self) -> list[str]:
        return self.delinks_files + self.relocs_files + self.symbols_files

    def arm9_config_yaml(self) -> Path:
        return self.game_config / "arm9" / "config.yaml"

    def baserom(self) -> Path:
        return orig_path / f'baserom_{self.game_version}.nds'

    def build_rom(self) -> str:
        return f"{GAME}_{self.game_version}.nds"

    def baserom_config(self) -> Path:
        return self.game_extract / 'config.yaml'

    def build_rom_config(self) -> Path:
        return self.game_build / "build" / "rom_config.yaml"

    def output_of(self, source_file: Path, suffix: str) -> str:
        """The file built from `source_file`: same place under the build
        folder, with `suffix` in place of the source's last extension."""
        return str((self.game_build / source_file).with_suffix(suffix))

    def source_object_files(self) -> list[str]:
        sources = get_source_files([src_path, libs_path], region=self.game_version)
        return [self.output_of(source_file, ".o") for source_file in sources]

    def link_inputs(self) -> LinkInputs:
        # `dsd lcf` takes no output paths: it always writes these two names.
        return LinkInputs(
            script=str(self.game_build / "arm9.lcf"),
            object_list=str(self.game_build / "objects.txt"),
            delink_stamp=str(self.arm9_delink_stamp()),
        )

    def arm9_delink_stamp(self) -> Path:
        """Declared completion marker for the dsd delink side-effect tree.

        dsd v0.11.0 writes ``delink.yaml`` as an implementation detail but
        does not reliably preserve it as a Ninja output. The stamp is the
        explicit edge output and is touched only after delink succeeds.
        """
        return self.game_build / "delinks" / ".delink.stamp"

    def arm9_o(self) -> Path:
        return self.game_build / "arm9.o"

    def objdiff_report(self) -> Path:
        return self.game_build / "report.json"


# --------------------------------------------------------------------------- #
# Ninja generation
# --------------------------------------------------------------------------- #

def dsd_command(subcommand: str, *options: str) -> str:
    """A command line for the dsd CLI; empty options are left out."""
    return " ".join(filter(None, (DSD, subcommand, *options)))


# Tells dsd which region to work on; each build edge sets the variable.
DSD_REGION = "--config-path $config_path"


def main():
    region = args.version
    if not args.skip_sha1:
        verify_baserom(region)

    project = Project(region)

    # The file is written in one go at the end, so an error half-way
    # leaves the previous build.ninja as it was.
    with io.StringIO() as graph:
        n = ninja_syntax.Writer(graph)

        n.variable("builddir", project.game_build.as_posix())
        n.newline()

        # `generator`: a tool that is there stays, also in a fresh checkout without a
        # Ninja log. After changing a version here, delete the old file.
        n.rule(
            name="download_tool",
            command=f'{PYTHON} tools/download_tool.py $tool $tag --path $path',
            generator=True,
        )
        n.newline()

        if arm7_bios_path.is_file():
            n.variable("arm7_bios_flag", f"--arm7-bios {arm7_bios_path.relative_to(root_path)}")
        else:
            n.variable("arm7_bios_flag", "")
        n.newline()

        n.rule(
            name="extract",
            command=dsd_command(
                "rom extract", "--rom $in", "--output-path $output_path", "$arm7_bios_flag",
            ),
        )
        n.newline()

        # `dsd delink` gives every piece cut from the ROM a 4-aligned `.text`, but
        # some Thumb functions start on a 2-byte boundary. patch_section_align.py
        # lowers the alignment, or the linker would push them apart. The pieces are
        # side effects; the stamp, touched last, is what Ninja sees.
        patch_align = "tools/patch_section_align.py"
        n.rule(
            name="delink",
            command=_wrap_chain_for_windows(
                dsd_command("delink", DSD_REGION) +
                f" && {PYTHON} {patch_align} --dir $delinks_dir"
                f" && {PYTHON} tools/touch_stamp.py $delink_stamp"
            ),
        )
        n.newline()

        # One rule for all compilers: each build edge sets $cc and $lang from the
        # table in tools/compilers.py.
        mwcc_cmd = (f'{WINE_ENV}{WINE} "$cc" {CC_FLAGS} {CC_INCLUDES} $lang'
                    ' -d $game_version -MD -c $in -o $basedir')
        mwcc_implicit = [*RUNNER_DEPS]
        if platform.system != "windows":
            transform_dep = "tools/transform_dep.py"
            # WINE_ENV also prefixes this call: transform_dep.py reads WINEPREFIX to
            # translate the .d file, and it must be the prefix the compile just used.
            mwcc_cmd += f" && {WINE_ENV}{PYTHON} {transform_dep} $basefile.d $basefile.d"
            mwcc_implicit.append(transform_dep)
        n.rule(
            name="mwcc",
            command=mwcc_cmd,
            depfile="$basefile.d",
        )
        n.newline()

        # Hand-written .s files. mwasmarm marks `.text` as 4-aligned and pads its size
        # to a multiple of 4 whatever the source says; patch_section_align.py undoes
        # both, with delinks.txt saying how long the function really is (a last pool
        # word that ends in zeros is no padding).
        patch_align = "tools/patch_section_align.py"
        delinks_args = " ".join(
            f"--delinks {d}" for d in project.delinks_files
        )
        mwasm_cmd = _wrap_chain_for_windows(
            f'{WINE_ENV}{WINE} "{ASM}" {ASM_FLAGS} $asm_flags -o $out $in'
            f' && {PYTHON} {patch_align} --trim-padding $out'
            f' {delinks_args} --source-path $in'
        )
        # The delinks files are read by the patcher at compile
        # time. Adding them to mwasm_implicit makes ninja rebuild
        # the .o whenever delinks.txt changes — important because
        # a TU's slot size in delinks.txt drives the trim-protect
        # decision.
        mwasm_implicit = [ASM, patch_align, *RUNNER_DEPS] + list(project.delinks_files)
        n.rule(
            name="mwasm",
            command=mwasm_cmd,
        )
        n.newline()

        # Two repairs of what `dsd lcf` writes: ALIGNALL(4) becomes ALIGNALL(2) for the
        # main program, which holds the 2-aligned Thumb functions; and `func_X.o` in
        # objects.txt becomes `func_X.thumb.o` and the like, the name arm9.lcf uses.
        patch_lcf = "tools/patch_lcf_arm9_align.py"
        patch_objects = "tools/patch_objects_legacy.py"
        n.rule(
            name="lcf",
            # v0.11+ `dsd lcf` writes to conventional paths under the build dir:
            # build/<ver>/arm9.lcf and build/<ver>/objects.txt. No CLI paths needed.
            command=_wrap_chain_for_windows(
                dsd_command("lcf", "-c $config_path") +
                f" && {PYTHON} {patch_lcf} $lcf_file"
                f" && {PYTHON} {patch_objects}"
                f" --config-dir $config_dir"
                f" --objects $objects_file"
            ),
        )
        n.newline()

        # The link writes arm9.o and, as the linker script says, one flat file per
        # module under build/<region>/build/, which dsd reads.
        mwld_chain = (
            f'{WINE_ENV}{WINE} "{LD}" {LD_FLAGS} @$objects_file '
            f'$lcf_file -o $out'
        )
        # Under Wine one link at a time for the whole machine (tools/wine_link_lock.py).
        if platform.system != "windows":
            mwld_chain = (
                f"{PYTHON} tools/wine_link_lock.py sh -c {shlex.quote(mwld_chain)}"
            )
        n.rule(
            name="mwld",
            command=_wrap_chain_for_windows(mwld_chain),
        )
        n.newline()

        n.rule(
            name="rom_config",
            command=dsd_command("rom config", "--elf $in", "--config $config_path"),
        )
        n.newline()

        # `dsd rom build` packs every file it finds in extract/<region>/files/, so a
        # `.DS_Store` or `Thumbs.db` left there would change the ROM. Runs every time;
        # `restat` keeps the ROM when nothing was removed.
        clean_junk = "tools/clean_macos_junk.py"
        n.rule(
            name="cleanup_macos_junk",
            command=(
                f"{PYTHON} {clean_junk}"
                f" --dir $cleanup_dir"
                f" --stamp $out"
            ),
            restat=True,
        )
        n.newline()

        # `dsd rom build` leaves the secure-area checksum empty and the header checksum
        # wrong; patch_rom_header_crc.py writes both.
        patch_header_crc = "tools/patch_rom_header_crc.py"
        n.rule(
            name="rom_build",
            command=_wrap_chain_for_windows(
                dsd_command("rom build", "--config $in", "--rom $out", "$arm7_bios_flag") +
                f" && {PYTHON} {patch_header_crc}"
                f" --rom $out"
                f" --orig $orig_rom"
            ),
        )
        n.newline()

        n.rule(
            name="objdiff",
            command=dsd_command("objdiff", DSD_REGION, DSD_OBJDIFF_ARGS),
        )
        n.newline()

        # Three repairs of objdiff.json before objdiff-cli counts: leave out units it
        # stops on, resolve relocations on both sides, and mark hand-encoded ARM words
        # as code.
        objdiff_filter = "tools/objdiff_filter_panic_units.py"
        objdiff_resolve = "tools/objdiff_resolve_relocs.py"
        objdiff_mapping = "tools/patch_arm_mapping_symbols.py"
        n.rule(
            name="objdiff_report",
            command=_wrap_chain_for_windows(
                f"{PYTHON} {objdiff_filter} --in objdiff.json"
                f" && {PYTHON} {objdiff_resolve} --in objdiff.json"
                f" && {PYTHON} {objdiff_mapping} --in objdiff.json"
                f" && {OBJDIFF} report generate -o $out"
            ),
        )
        n.newline()

        n.rule(
            name="report_inputs",
            command=f"{PYTHON} tools/report_inputs.py $report",
        )
        n.newline()

        n.rule(
            name="check_modules",
            command=dsd_command("check modules", DSD_REGION, "--fail"),
        )
        n.newline()

        n.rule(
            name="check_symbols",
            command=dsd_command("check symbols", DSD_REGION, "--elf-path $elf_path", "--fail"),
        )
        n.newline()

        n.rule(
            name="sha1",
            command=f"{PYTHON} tools/sha1.py $in -c $sha1_file"
        )
        n.newline()

        n.rule(
            name="progress",
            command=f"{PYTHON} tools/progress.py --version $game_version"
        )
        n.newline()

        n.rule(
            name="heatmap",
            command=f"{PYTHON} tools/generate_heatmap.py --version $game_version --report $in --out $out"
        )
        n.newline()

        add_tool_downloads(n)
        add_extract_build(n, project)
        add_delink_and_lcf_builds(n, project)
        add_mwcc_builds(n, project, mwcc_implicit)
        add_mwasm_builds(n, project, mwasm_implicit)
        add_mwld_and_rom_builds(n, project)
        add_check_builds(n, project)
        add_objdiff_builds(n, project)
        add_progress_build(n, project)
        add_heatmap_build(n, project)

        # Each region has its own file, so that all three can build at the same time;
        # ./build.ninja is a copy of the region configured last. Both keep Ninja's log
        # in build/<region>/, so neither rebuilds what the other has built.
        project.game_build.mkdir(parents=True, exist_ok=True)
        (project.game_build / "build.ninja").write_text(graph.getvalue(), encoding="utf-8")
        if not args.only_region_file:
            build_ninja_path.write_text(graph.getvalue(), encoding="utf-8")


class ToolDownload(NamedTuple):
    """One run of tools/download_tool.py."""

    tool: str
    tag: str
    path: Path | str
    outputs: str | list[str]


def tool_downloads() -> list[ToolDownload]:
    """The tools this host needs and the user did not point us to."""
    downloads = []
    if args.dsd is None:
        downloads.append(ToolDownload("dsd", DSD_VERSION, DSD, DSD))
    downloads.append(ToolDownload("objdiff", OBJDIFF_VERSION, OBJDIFF, OBJDIFF))
    if args.compiler is None:
        # One download holds all compilers.
        bundle = [LD, ASM, *(mwcc_tool(v, "mwccarm.exe") for v in dict.fromkeys(COMPILERS.values()))]
        downloads.append(ToolDownload("mwccarm", "latest", tools_path, bundle))
    # wibo is Linux-only; macOS uses a system-installed `wine`, so no download there.
    if DOWNLOADS_WIBO:
        downloads.append(ToolDownload("wibo", WIBO_VERSION, WINE, WINE))
    return downloads


def add_tool_downloads(n: ninja_syntax.Writer):
    for download in tool_downloads():
        n.build(
            rule="download_tool",
            outputs=download.outputs,
            variables={"tool": download.tool, "tag": download.tag, "path": download.path},
        )
        n.newline()
    # What the ROM needs. gate3.py asks for it before it builds several regions at once, so that
    # no two of them download into the same place.
    needed = [d.outputs for d in tool_downloads() if d.tool != "objdiff"]
    n.build(outputs="downloads", rule="phony",
            inputs=[o for outputs in needed for o in ([outputs] if isinstance(outputs, (str, Path)) else outputs)])
    n.newline()


def add_extract_build(n: ninja_syntax.Writer, project: Project):
    if not args.no_extract:
        n.build(
            inputs=str(project.baserom()),
            implicit=DSD,
            rule="extract",
            outputs=str(project.baserom_config()),
            variables={"output_path": str(project.game_extract)},
        )
        n.newline()


def add_mwld_and_rom_builds(n: ninja_syntax.Writer, project: Project):
    link = project.link_inputs()
    elf_file = str(project.arm9_o())
    # `-map` in LD_FLAGS makes the linker write this file beside arm9.o.
    arm9_map = f"{elf_file}.xMAP"
    n.build(
        inputs=[*project.source_object_files(), *link],
        implicit=[
            LD,
            "tools/wine_link_lock.py",
            *RUNNER_DEPS,
        ],
        rule="mwld",
        outputs=elf_file,
        implicit_outputs=arm9_map,
        variables={
            "target_dir": str(project.game_build),
            "objects_file": link.object_list,
            "lcf_file": link.script,
        },
    )
    n.newline()

    n.build(inputs=elf_file, rule="phony", outputs="arm9")
    n.newline()

    rom_config_file = str(project.build_rom_config())
    n.build(
        inputs=elf_file,
        implicit=[
            DSD,
        ],
        rule="rom_config",
        outputs=rom_config_file,
        variables={
            "config_path": str(project.arm9_config_yaml()),
        },
    )
    n.newline()

    # Its input is a phony target, which is always out of date, so it runs every time.
    cleanup_stamp = str(
        project.game_build / "cleanup_macos_junk.stamp"
    )
    cleanup_dir = str(project.game_extract / "files")
    cleanup_always = f"cleanup_always_{project.game_version}"
    n.build(
        inputs=[],
        rule="phony",
        outputs=cleanup_always,
    )
    n.newline()
    n.build(
        inputs=[cleanup_always],
        implicit=["tools/clean_macos_junk.py"],
        rule="cleanup_macos_junk",
        outputs=cleanup_stamp,
        variables={"cleanup_dir": cleanup_dir},
    )
    n.newline()

    rom_file = project.build_rom()
    orig_rom = str(project.baserom())
    n.build(
        inputs=rom_config_file,
        implicit=[
            DSD,
            cleanup_stamp,
            "tools/patch_rom_header_crc.py",
            orig_rom,
        ],
        rule="rom_build",
        outputs=rom_file,
        variables={"orig_rom": orig_rom},
    )
    n.newline()

    n.build(inputs=rom_file, rule="phony", outputs="rom")
    n.newline()

    sha1_file = str(Path(rom_file).with_suffix(".sha1"))
    n.build(
        inputs=rom_file,
        implicit=[sha1_file],
        rule="sha1",
        variables={"sha1_file": sha1_file},
        outputs="sha1",
    )
    n.newline()
    n.default(["rom", "sha1"])
    n.newline()


def add_mwcc_builds(n: ninja_syntax.Writer, project: Project, mwcc_implicit: list[str]):
    """One build per .c / .cpp file under src/ and libs/; its name picks the compiler
    (tools/compilers.py)."""
    for source_file in get_c_cpp_files(
            [src_path, libs_path], region=project.game_version):
        src_obj_path = project.game_build / source_file
        cc = mwcc_tool(compiler_of(source_file), "mwccarm.exe")
        n.build(
            inputs=str(source_file),
            implicit=[cc, *mwcc_implicit],
            rule="mwcc",
            outputs=str(src_obj_path.with_suffix(".o")),
            variables={
                "game_version": project.game_version,
                "cc": cc,
                "lang": language_flag(source_file),
                "basedir": os.path.dirname(src_obj_path),
                "basefile": str(src_obj_path.with_suffix("")),
            },
        )
        n.newline()


# Matches a TU declaration header in delinks.txt — same shape as
# patch_section_align.py's own `_DELINKS_TU_HEADER_RE` (kept as an
# independent copy rather than an import: this is configure.py's own
# ninja-graph concern — which files ninja should watch — not the
# patcher's concern of what to read once invoked; the two tools stay
# decoupled at the module level). Example matching shape:
#
#     src/main/func_02023478.s:
#         complete
#         .text start:0x02023478 end:0x020234f8
_DELINKS_TU_HEADER_RE = re.compile(
    r"^(?P<path>[^\s:#][^\s:]*\.[csS](?:pp)?):\s*$", re.MULTILINE,
)


def _index_delinks_by_source(delinks_files: list[str]) -> dict[str, str]:
    """Map every TU source path declared across `delinks_files` to the
    ONE delinks.txt that declares it.

    Used to scope each `.s` build edge's implicit deps down to just
    its own module's delinks.txt instead of the whole-project list
    (see `add_mwasm_builds`). Safe to rely on: `patch_section_align.py`
    already documents the invariant this needs — each `.s` file is
    referenced exactly once in exactly one delinks.txt project-wide
    (see its `_lookup_delinks_slot_size` docstring) — so the other
    delinks.txt files' content cannot affect any given TU's build.

    Pure function; does its own I/O reading `delinks_files` once.
    """
    index: dict[str, str] = {}
    for delinks_path in delinks_files:
        try:
            with open(delinks_path, encoding="utf-8") as f:
                text = f.read()
        except OSError:
            continue
        for m in _DELINKS_TU_HEADER_RE.finditer(text):
            index[m.group("path").replace("\\", "/")] = delinks_path
    return index


def add_mwasm_builds(
    n: ninja_syntax.Writer, project: Project, mwasm_implicit: list,
):
    """Emit one `mwasm` build per .s file under src/ + libs/.

    Each file depends on the one delinks.txt that lists it, so editing one module's
    list does not rebuild the .s files of all others. A file that no list names gets
    `mwasm_implicit`, which has them all.
    """
    full_delinks = list(project.delinks_files)
    base_implicit = mwasm_implicit[:len(mwasm_implicit) - len(full_delinks)]
    delinks_index = _index_delinks_by_source(full_delinks)

    source_files = list(get_asm_files(
        [src_path, libs_path], region=project.game_version))
    scoped_count = 0
    for source_file in source_files:
        src_obj_path = project.game_build / source_file
        scoped_delinks = delinks_index.get(str(source_file).replace("\\", "/"))
        if scoped_delinks is not None:
            implicit = base_implicit + [scoped_delinks]
            scoped_count += 1
        else:
            implicit = mwasm_implicit
        n.build(
            inputs=str(source_file),
            implicit=implicit,
            rule="mwasm",
            outputs=str(src_obj_path.with_suffix(".o")),
            variables={
                # Reserved for per-file overrides — e.g. a sub-
                # architecture switch if one TU needs `-proc arm4t`
                # for libc compatibility.
                "asm_flags": "",
            },
        )
        n.newline()

    if source_files:
        print(
            f"mwasm dependency scoping ({project.game_version}): "
            f"{scoped_count}/{len(source_files)} .s files scoped to a "
            f"single delinks.txt "
            f"({len(source_files) - scoped_count} fell back to the "
            f"full {len(full_delinks)}-file list)",
            file=sys.stderr,
        )


# Known regions for per-region source-tree filtering. A path
# `src/<R>/...` where R ∈ KNOWN_REGIONS is treated as
# region-specific source — only included when the current build
# targets region R. Paths under `src/<module>/...` without a
# region prefix (e.g. `src/main/`, `src/overlay002/`) are the EUR
# baseline and only appear in EUR builds.
KNOWN_REGIONS: tuple[str, ...] = ("eur", "usa", "jpn")


def _is_region_source_excluded(path: Path, region: str | None) -> bool:
    """True when `path` is under a per-region source tree that
    doesn't match `region`. Filters cross-region sources out of
    per-region builds.

    Rules:
      - `src/<R>/...` where R ∈ KNOWN_REGIONS  → for region R only
      - `src/<module>/...` (no region prefix)  → EUR baseline,
        only included in EUR builds
      - Anything outside `src/` (e.g. `libs/`) → region-neutral,
        always included
      - `region=None` disables filtering (back-compat for any
        importer that doesn't care about regions).
    """
    if region is None:
        return False
    parts = path.parts
    for i, p in enumerate(parts):
        if p == "libs":  # libs/<name>/src/ is a library's own folder
            return False
        if p == "src" and i + 1 < len(parts):
            sub = parts[i + 1]
            if sub in KNOWN_REGIONS:
                # Explicit region prefix; must match the build region.
                return sub != region
            # No region prefix → EUR-implicit baseline.
            return region != "eur"
    # Outside src/ (libs/, etc.) → never excluded.
    return False


def get_c_cpp_files(dirs: list[Path], region: str | None = None):
    for d in dirs:
        if not d.is_dir():
            continue
        for root, _, files in os.walk(d):
            root = Path(root)
            for file in files:
                if is_cpp(file) or is_c(file):
                    candidate = root / file
                    if _is_region_source_excluded(candidate, region):
                        continue
                    yield candidate


def get_asm_files(dirs: list[Path], region: str | None = None):
    """Walk `dirs` for hand-written .s assembly files. Kept
    separate from get_c_cpp_files so the caller can attach the
    right compile rule per-file."""
    for d in dirs:
        if not d.is_dir():
            continue
        for root, _, files in os.walk(d):
            root = Path(root)
            for file in files:
                if is_asm(file):
                    candidate = root / file
                    if _is_region_source_excluded(candidate, region):
                        continue
                    yield candidate


def get_source_files(dirs: list[Path], region: str | None = None):
    """Every source file that produces a linkable .o — C, C++, or
    hand-written assembly. Order matters for reproducible ninja
    output; yields C/C++ first, then asm.

    `region` filters per-region `src/<R>/` subtrees; see
    `_is_region_source_excluded` for the rule."""
    yield from get_c_cpp_files(dirs, region=region)
    yield from get_asm_files(dirs, region=region)


def is_cpp(name):
    return Path(str(name)).suffix in [".cpp"]


def is_c(name):
    return Path(str(name)).suffix in [".c"]


def is_asm(name):
    return Path(str(name)).suffix in [".s", ".S"]


def add_delink_and_lcf_builds(n: ninja_syntax.Writer, project: Project):
    n.comment("Delink ELF binaries when any delinks.txt file is modified")
    rom_config = str(project.baserom_config())
    link = project.link_inputs()
    n.build(
        inputs=project.dsd_configs() + [rom_config],
        implicit=[DSD, "tools/patch_section_align.py", "tools/touch_stamp.py"],
        rule="delink",
        outputs=link.delink_stamp,
        variables={
            "config_path": str(project.arm9_config_yaml()),
            "delinks_dir": os.path.dirname(link.delink_stamp),
            "delink_stamp": link.delink_stamp,
        },
    )
    n.newline()

    n.build(inputs=link.delink_stamp, rule="phony", outputs="delink")
    n.newline()

    n.build(
        inputs=project.delinks_files + [rom_config],
        implicit=[
            DSD,
            "tools/patch_lcf_arm9_align.py",
            "tools/patch_objects_legacy.py",
        ],
        rule="lcf",
        outputs=[link.script, link.object_list],
        variables={
            "config_path": str(project.arm9_config_yaml()),
            "config_dir": str(project.game_config),
            "lcf_file": link.script,
            "objects_file": link.object_list,
        },
    )
    n.newline()


def add_check_builds(n: ninja_syntax.Writer, project: Project):
    n.build(
        inputs=str(project.arm9_o()),
        rule="check_modules",
        outputs="check_modules",
        variables={"config_path": str(project.arm9_config_yaml())},
    )
    n.newline()

    n.build(
        inputs=str(project.arm9_o()),
        rule="check_symbols",
        outputs="check_symbols",
        variables={
            "config_path": str(project.arm9_config_yaml()),
            "elf_path": str(project.arm9_o()),
        },
    )
    n.newline()

    n.build(
        inputs=["check_modules", "check_symbols"],
        rule="phony",
        outputs="check",
    )
    n.newline()


def add_objdiff_builds(n: ninja_syntax.Writer, project: Project):
    n.build(
        inputs=project.dsd_configs(),
        implicit=DSD,
        rule="objdiff",
        outputs="objdiff.json",
        variables={"config_path": str(project.arm9_config_yaml())},
    )
    n.newline()

    n.build(inputs="objdiff.json", rule="phony", outputs="objdiff")
    n.newline()

    n.build(
        inputs=["objdiff.json"],
        implicit=[
            OBJDIFF,
            "tools/objdiff_filter_panic_units.py",
            "tools/objdiff_resolve_relocs.py",
            "tools/patch_arm_mapping_symbols.py",
        ] + project.source_object_files(),
        rule="objdiff_report",
        outputs=str(project.objdiff_report()),
    )
    n.newline()

    # Always run: ninja has just made sure that the report is current, whatever file changed.
    n.build(inputs=[], rule="phony", outputs="always")
    n.build(
        inputs=[],
        implicit=[str(project.objdiff_report()), "tools/report_inputs.py", "always"],
        rule="report_inputs",
        outputs=f"{project.objdiff_report()}.inputs",
        variables={"report": str(project.objdiff_report())},
    )
    n.build(inputs=f"{project.objdiff_report()}.inputs", rule="phony", outputs="report")
    n.newline()


def add_progress_build(n: ninja_syntax.Writer, project: Project):
    n.build(
        inputs=str(project.objdiff_report()),
        implicit=[f"{project.objdiff_report()}.inputs"],
        rule="progress",
        outputs="progress",
        variables={"game_version": project.game_version},
    )
    n.newline()


def add_heatmap_build(n: ninja_syntax.Writer, project: Project):
    # Per-region SVG path so each region's heatmap coexists in the
    # README without overwriting the others. `ninja heatmap`
    # generates the current configured region; regenerating all
    # three is `for v in eur usa jpn; do python tools/configure.py
    # $v && ninja heatmap; done`.
    heatmap_path = f"assets/progress-heatmap-{project.game_version}.svg"
    n.build(
        inputs=str(project.objdiff_report()),
        implicit=["tools/generate_heatmap.py", f"{project.objdiff_report()}.inputs"],
        rule="heatmap",
        outputs=heatmap_path,
        variables={"game_version": project.game_version},
    )
    n.newline()
    n.build(inputs=heatmap_path, rule="phony", outputs="heatmap")
    n.newline()


def get_config_files(game_config: Path, name: str) -> list[str]:
    if not game_config.is_dir():
        return []
    return [
        f"{root}/{file}"
        for root, _, files in os.walk(game_config)
        for file in files
        if file == name
    ]


if __name__ == "__main__":
    main()
