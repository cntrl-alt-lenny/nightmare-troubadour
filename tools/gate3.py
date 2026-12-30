#!/usr/bin/env python3
"""
gate3.py: the one command that says whether a change may be merged.

    python tools/gate3.py --log PATH       # the full gate, transcript in PATH
    python tools/gate3.py --scope eur      # one region: ROM and checks, no tests
    python tools/gate3.py --scope tests    # source checks and tests, no ROM
    python tools/gate3.py --clean          # build everything anew

What it does:

  1. looks for a wrong dsd binary, two files that claim one address, and file names in
     delinks.txt that do not fit their compiler suffix;
  2. builds the three games at the same time, each from its own build/<region>/build.ninja,
     and compares their SHA-1 with the original. The old ROM is deleted first, so it is
     always packed anew; ninja links again only when something changed. --clean deletes the
     whole build/<region>/ first, so that nothing old is left;
  3. then, again at the same time: the reference, source, signature and home path checks,
     and the tests, divided over several processes. A
     test that one plain collection finds and no process ran fails the gate.

A region that already passed at this very commit, in a clean tree and with the ROM it built
still there unchanged, is skipped and says SKIP; --clean builds it again.

The output is the real output of every step, region by region. Do not pipe it through
another program, which would replace the exit code: `--log PATH` writes the file. The last
line is always `gate3: GATE EXIT <n>`, the code the gate returns:

    0   every region is byte-identical and all checks and tests passed
    1   a region differs, or a check or a test failed
    2   the gate could not do its work (a tool is missing or broken), or was asked to do nothing

`--invariants` also runs check_match_invariants.py, for information only.
"""
from __future__ import annotations

import argparse
import ast
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import time
import traceback
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
from typing import TextIO

ROOT = Path(__file__).resolve().parent.parent
PY = sys.executable
REGIONS = ["eur", "usa", "jpn"]
DSD_MARKER = "0.11"  # the pinned dsd tag (configure.DSD_VERSION = v0.11.0)
TOOLCHAIN_MARKERS = (
    "mwccarm.exe",
    "mwldarm.exe",
    "mwasmarm.exe",
    "wibo",
    "download_tool.py",
    "permissionerror",
    "permission denied",
    "access is denied",
    "requests.exceptions.",
    "zipfile.badzipfile",
)
PROCESSES = max(2, min(6, os.cpu_count() or 4))  # at the same time; more would need too much memory
TEST_PARTS = 10  # more than PROCESSES, so that no process waits for one long part
SPLIT_BYTES = 30_000  # a test file larger than this is divided by class
SLOW = 5  # tests that start programs count as this many times their size
_LOCAL = threading.local()
_SLOTS = threading.BoundedSemaphore(PROCESSES)
_DOWNLOADS = threading.Lock()


def say(text: str = "", end: str = "\n") -> None:
    """Print, or keep the text for later when this thread works beside others."""
    lines = getattr(_LOCAL, "lines", None)
    if lines is None:
        print(text, end=end, flush=True)
    else:
        lines.append(text + end)


def side_by_side(jobs: list) -> list:
    """Run the jobs at the same time; print the output of each in one piece, in their order."""
    def work(job):
        _LOCAL.lines = []
        try:
            return job(), "".join(_LOCAL.lines), None
        except Exception as exc:  # noqa: BLE001 - raised again below, after its output
            return None, "".join(_LOCAL.lines), exc
        finally:
            _LOCAL.lines = None

    results = []
    with ThreadPoolExecutor(max(1, len(jobs))) as pool:
        for result, output, error in pool.map(work, jobs):
            print(output, end="", flush=True)
            if error is not None:
                raise error
            results.append(result)
    return results


@dataclass(frozen=True)
class CommandResult:
    """The observable result of one gate subprocess."""

    returncode: int
    output: str = ""
    infrastructure: bool = False


@dataclass(frozen=True)
class RegionResult:
    ok: bool
    infrastructure: bool = False
    pass_line: str = ""


def current_commit_sha() -> str | None:
    """Return HEAD, or None when git cannot identify this checkout."""
    try:
        result = subprocess.run(
            ["git", "rev-parse", "HEAD"], cwd=ROOT,
            capture_output=True, text=True, check=False,
        )
    except OSError:
        return None
    sha = result.stdout.strip()
    return sha if result.returncode == 0 and sha else None


def worktree_clean() -> bool:
    """Resume only from a checkout with no tracked or untracked changes."""
    try:
        result = subprocess.run(
            ["git", "status", "--porcelain"], cwd=ROOT,
            capture_output=True, text=True, check=False,
        )
    except OSError:
        return False
    return result.returncode == 0 and not result.stdout.strip()


def state_path() -> Path:
    return ROOT / "build" / "gate3-state.json"


def load_gate_state() -> dict[str, object] | None:
    """Load a valid resume record; malformed or missing state fails closed."""
    try:
        state = json.loads(state_path().read_text(encoding="utf-8"))
    except (FileNotFoundError, OSError, json.JSONDecodeError):
        return None
    if not isinstance(state, dict) or not isinstance(state.get("sha"), str):
        return None
    regions = state.get("regions")
    if not isinstance(regions, dict):
        return None
    return state


def rom_path(region: str) -> Path:
    return ROOT / f"nightmare-troubadour_{region}.nds"


def rom_hash(region: str) -> str | None:
    """The SHA-1 of the ROM that was built, or None when there is none."""
    try:
        with rom_path(region).open("rb") as stream:
            return hashlib.file_digest(stream, "sha1").hexdigest()
    except OSError:
        return None


def forget_pass(regions: list[str]) -> None:
    """A region that is about to be built has no pass until it earns one again."""
    state = load_gate_state()
    if state is None:
        state_path().unlink(missing_ok=True)
        return
    kept = state["regions"]
    assert isinstance(kept, dict)
    for region in regions:
        kept.pop(region, None)
    state_path().write_text(json.dumps(state, indent=2) + "\n", encoding="utf-8")


def save_gate_state(sha: str, region: str, pass_line: str) -> None:
    """Record one observed region pass as a gitignored build artifact."""
    state = load_gate_state()
    if state is None or state.get("sha") != sha:
        state = {"sha": sha, "regions": {}}
    regions = state["regions"]
    assert isinstance(regions, dict)
    regions[region] = {"sha": sha, "pass": pass_line, "rom": rom_hash(region)}
    state_path().parent.mkdir(parents=True, exist_ok=True)
    state_path().write_text(json.dumps(state, indent=2) + "\n", encoding="utf-8")


def resume_regions(sha: str | None, *, clean: bool) -> dict[str, str]:
    """The regions whose saved pass still holds: same commit, clean tree, and the ROM they
    built is there unchanged."""
    if clean:
        print("gate3: --clean invalidates saved region results; re-running all regions")
        state_path().unlink(missing_ok=True)
        return {}
    if sha is None:
        print("gate3: resume disabled — HEAD could not be identified; re-running all regions")
        return {}
    if not worktree_clean():
        print("gate3: resume disabled — working tree is dirty; re-running all regions")
        return {}
    state = load_gate_state()
    if state is None or state.get("sha") != sha:
        print("gate3: resume disabled — state missing or from another commit; re-running all regions")
        return {}
    regions = state.get("regions", {})
    assert isinstance(regions, dict)
    valid: dict[str, str] = {}
    for region, record in regions.items():
        if region not in REGIONS or not isinstance(record, dict) or record.get("sha") != sha \
                or not isinstance(record.get("pass"), str):
            continue
        if not record.get("rom") or record["rom"] != rom_hash(region):
            print(f"[{region}] its ROM is gone or was changed since it passed; building it again")
            continue
        valid[region] = record["pass"]
    return valid


def is_infrastructure_failure(cmd: list[str], output: str, returncode: int) -> bool:
    """Classify toolchain/download failures without hiding SHA-1 divergence.

    Compiler, linker, assembler, downloader, and locked-file errors mean the
    build never reached a valid ROM comparison. The SHA-1 script's ordinary
    ``FAILED`` report contains none of these markers and remains a content
    failure.
    """
    del cmd  # The output carries the tool invocation and its diagnostic.
    if returncode == 0:
        return False
    lowered = output.lower()
    return any(marker in lowered for marker in TOOLCHAIN_MARKERS)


def check_dsd_binary() -> bool:
    """Is ./dsd the real dsd? It was once overwritten with objdiff-cli, and the build
    error that followed looked like a difference in the game."""
    dsd = next((c for c in (ROOT / "dsd", ROOT / "dsd.exe") if c.exists()), None)
    if dsd is None:
        print("gate3: ./dsd (or ./dsd.exe) missing — run `python "
              "tools/download_tool.py dsd v0.11.0 --path ./dsd`", file=sys.stderr)
        return False
    try:
        out = subprocess.run([str(dsd), "--version"], cwd=ROOT,
                             capture_output=True, text=True, timeout=15).stdout
    except (subprocess.SubprocessError, OSError) as e:
        print(f"gate3: ./dsd --version failed ({e})", file=sys.stderr)
        return False
    if DSD_MARKER not in out:
        print(f"gate3: ./dsd is the WRONG binary (version {out.strip()!r}, "
              f"expected dsd {DSD_MARKER}.x — likely clobbered with objdiff-cli). "
              f"Restore: `python tools/download_tool.py dsd v0.11.0 --path ./dsd`",
              file=sys.stderr)
        return False
    return True


def run(cmd: list[str], env: dict[str, str] | None = None) -> CommandResult:
    """Run from ROOT, stream output live, and retain it for attribution."""
    say(f"\n$ {' '.join(cmd)}")
    try:
        proc = subprocess.Popen(
            cmd, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            text=True, encoding="utf-8", errors="replace", bufsize=1,
            env=None if env is None else {**os.environ, **env},
        )
    except OSError as exc:
        output = f"{type(exc).__name__}: {exc}"
        say(output)
        return CommandResult(1, output, True)
    lines: list[str] = []
    assert proc.stdout is not None
    for line in proc.stdout:
        say(line, end="")
        lines.append(line)
    returncode = proc.wait()
    output = "".join(lines)
    return CommandResult(
        returncode, output, is_infrastructure_failure(cmd, output, returncode)
    )


def remove_build(region: str) -> None:
    """Delete build/<region>/: every object, also one whose source is gone and that ninja
    therefore no longer knows. The downloaded tools are elsewhere and stay."""
    if region not in REGIONS:
        raise ValueError(region)
    folder = ROOT / "build" / region
    if folder.exists():
        shutil.rmtree(folder)


def gate_region(ver: str, clean: bool, jobs: int = PROCESSES) -> RegionResult:
    say(f"\n{'=' * 20} {ver} {'=' * 20}")
    rom_path(ver).unlink(missing_ok=True)
    if clean:
        try:
            remove_build(ver)
        except OSError as exc:
            say(f"[{ver}] CLEAN-FAIL: {exc}")
            return RegionResult(False, True)
        say(f"[{ver}] build/{ver} deleted")
    configured = run([PY, "tools/configure.py", ver, "--only-region-file"])
    if configured.returncode != 0:
        if configured.infrastructure:
            say(f"[{ver}] INFRASTRUCTURE ERROR")
            return RegionResult(False, True)
        say(f"[{ver}] CONFIGURE-FAIL")
        return RegionResult(False)
    ninja = ("ninja", "-f", f"build/{ver}/build.ninja")
    # The regions share the downloaded tools: one of them fetches what is missing, the others wait.
    with _DOWNLOADS:
        checked = run([*ninja, "downloads"])
    if checked.returncode == 0:
        checked = run([*ninja, "-j", str(jobs), "sha1"])
    if checked.returncode != 0:
        if checked.infrastructure:
            say(f"[{ver}] INFRASTRUCTURE ERROR")
            return RegionResult(False, True)
        say(f"[{ver}] SHA1 FAIL")
        return RegionResult(False)
    pass_line = f"[{ver}] SHA1 PASS"
    say(pass_line)
    return RegionResult(True, pass_line=pass_line)


def divide_tests(ids: list[str], count: int) -> list[list[str]]:
    """The arguments of each pytest process: together they name every one of `ids` once.

    Work is divided by estimated time: whole files, and the classes and functions of large files.
    Every part is named by its exact id. (--deselect would not do: it goes by the beginning of the
    id, so that TestRel would also take away TestRela.)
    """
    sizes: dict[str, dict[str, int]] = {}  # file -> class or function -> size
    weights: dict[str, int] = {}
    for file in {i.split("::")[0] for i in ids}:
        text = (ROOT / file).read_text(encoding="utf-8")
        weight = SLOW if "subprocess" in text else 1
        weights[file] = weight * len(text)
        sizes[file] = {node.name: weight * len(ast.get_source_segment(text, node) or "")
                       for node in ast.parse(text).body if isinstance(node, (ast.ClassDef, ast.FunctionDef))}
    pieces: dict[str, int] = {}
    for test in ids:
        file, name = test.split("::")[:2]
        name = name.split("[")[0]
        if weights[file] > SPLIT_BYTES:
            pieces[f"{file}::{name}"] = sizes[file].get(name, 0)
        else:
            pieces[file] = weights[file]
    parts: list[tuple[int, list[str]]] = [(0, []) for _ in range(max(1, min(count, len(pieces))))]
    for piece, size in sorted(pieces.items(), key=lambda item: (-item[1], item[0])):
        lightest = min(range(len(parts)), key=lambda i: parts[i][0])
        total, listed = parts[lightest]
        parts[lightest] = (total + size, [*listed, piece])
    return [listed for _, listed in parts]


def add_summaries(outputs: list[str]) -> str | None:
    """One pytest summary out of several, or None when one of them has none."""
    total: Counter[str] = Counter()
    for output in outputs:
        lines = [line for line in output.splitlines() if re.search(r"\bin \d+(\.\d+)?s\b", line)]
        counts = re.findall(r"(\d+) ([a-z]+(?: [a-z]+)?)(?=,| in )", lines[-1]) if lines else []
        if not counts:
            return None
        for number, word in counts:
            total[word] += int(number)
    return ", ".join(f"{number} {word}" for word, number in total.items())


def compare_ids(expected: list[str], ran: list[str]) -> list[str]:
    """What is wrong when the tests that ran are not exactly those of the plain collection."""
    wanted, seen = Counter(expected), Counter(ran)
    return ([f"collected but not run: {i}" for i in sorted((wanted - seen).elements())]
            + [f"run but not collected, or run twice: {i}" for i in sorted((seen - wanted).elements())])


def run_tests(invariants: bool) -> bool:
    """pytest over tests/, in several processes; True when every test ran and passed. A process
    that failed shows its whole output. check_match_invariants.py is for information only."""
    start = time.monotonic()
    command = [PY, "-m", "pytest", "-q", "-p", "no:cacheprovider", "-p", "gate3_ids"]
    with tempfile.TemporaryDirectory() as directory:
        folder = Path(directory)

        def pytest(name: str, *arguments: str) -> tuple[CommandResult, list[str]]:
            """The result, and the ids that tools/gate3_ids.py wrote."""
            _LOCAL.lines = []  # shown below, and only when something failed
            ids = folder / f"{name}.ids"
            tools = os.pathsep.join(filter(None, [str(Path(__file__).resolve().parent),
                                                  os.environ.get("PYTHONPATH")]))
            with _SLOTS:
                result = run([*command, *arguments], {"GATE3_IDS": str(ids), "PYTHONPATH": tools})
            return result, ids.read_text(encoding="utf-8").splitlines() if ids.is_file() else []

        with ThreadPoolExecutor(PROCESSES) as pool:
            collection, expected = pool.submit(pytest, "all", "--collect-only", "tests").result()
            if collection.returncode != 0 or not expected:
                say(collection.output)
                say("[pytest] FAIL: the tests could not be collected")
                return False
            parts = divide_tests(expected, TEST_PARTS)
            say(f"\n$ {' '.join(command)} tests   (in {len(parts)} parts, up to {PROCESSES} at a time)")
            jobs = []
            for number, part in enumerate(parts):
                (folder / f"{number}.args").write_text("\n".join(part) + "\n", encoding="utf-8")
                jobs.append(pool.submit(pytest, str(number), f"@{folder / f'{number}.args'}"))
            finished = [job.result() for job in jobs]
    results = [result for result, _ in finished]
    summary = add_summaries([result.output for result in results])
    failed = [result for result in results if result.returncode != 0]
    for result in failed if summary is not None else results:
        say(result.output)
    lost = compare_ids(expected, [i for _, ids in finished for i in ids])
    for line in lost:
        say(f"  {line}")
    say(f"{summary or 'no pytest summary'} in {time.monotonic() - start:.1f}s; "
        f"{len(expected)} tests collected, {len(lost)} lost or run twice")
    tests_ok = summary is not None and "passed" in summary and not failed and not lost
    say("[pytest] " + ("OK" if tests_ok else "FAIL"))
    if invariants:
        code = run([PY, "tools/check_match_invariants.py"]).returncode
        say(f"[invariants] for information, NOT a gate (exit {code})")
    return tests_ok


def run_checkers(regions: list[str], *, source_lint: bool) -> dict[str, int]:
    """Run the reference, fake-match, call and signature checks; return name -> exit code.

    The reference check needs the built regions. The lint always reads the
    source and, with built regions, the built objects too. Exit 0 is a pass,
    1 a finding, anything else (2: missing inputs) is an infrastructure error.
    """
    versions = [word for ver in regions for word in ("--version", ver)]
    commands = {}
    if regions:
        commands["references"] = ["tools/check_references.py", *versions]
    if source_lint:
        commands["home-paths"] = ["tools/check_home_paths.py"]
        commands["fake-matches"] = ["tools/check_fake_matches.py", *versions]
        commands["call-mismatches"] = ["tools/check_call_mismatches.py", "--check", *versions]
        commands["signatures"] = ["tools/check_signatures.py", "--version", "eur"]
    if "eur" in regions:
        commands["signature-table"] = ["tools/check_signatures.py", "--version", "eur", "--table"]

    def one(name: str) -> int:
        with _SLOTS:
            code = run([PY, *commands[name]]).returncode
        say(f"[{name}] exit {code}")
        return code

    return dict(zip(commands, side_by_side([lambda n=name: one(n) for name in commands]), strict=True))


def verdict(*, failed: list[str], checks_run: int, tests_ok: bool,
            infrastructure: bool = False,
            checkers: dict[str, int] | None = None) -> tuple[str, int]:
    """Return the gate label and exit code from observable checks.

    A zero-check invocation is not a successful gate: it is a caller error
    that must be surfaced distinctly from a real build or test failure. A
    checker exiting 1 is a finding (FAIL); any other non-zero exit is an
    infrastructure error, never a pass.
    """
    checkers = checkers or {}
    if checks_run == 0:
        return "VACUOUS", 2
    if infrastructure or any(code not in (0, 1) for code in checkers.values()):
        return "INFRASTRUCTURE", 2
    if failed or not tests_ok or any(code == 1 for code in checkers.values()):
        return "FAIL", 1
    return "PASS", 0


class _Tee:
    """A text stream that writes to the terminal stream and the log file."""

    def __init__(self, stream: TextIO, log: TextIO) -> None:
        self._stream = stream
        self._log = log

    def write(self, text: str) -> int:
        self._stream.write(text)
        self._log.write(text)
        return len(text)

    def flush(self) -> None:
        self._stream.flush()
        self._log.flush()

    def __getattr__(self, name: str) -> object:
        return getattr(self._stream, name)


def exit_line(code: int) -> str:
    """The transcript's last line: the status the process returns."""
    return f"gate3: GATE EXIT {code}"


def main(argv: list[str] | None = None) -> int:
    """Run the gate; always end the transcript with the status returned.

    Every path out of the gate, including an argument error and an uncaught
    exception, prints `exit_line(code)` last and returns that same code, both
    to the terminal and, with `--log`, to the log file.
    """
    ap = build_parser()
    try:
        args = ap.parse_args(argv)
    except SystemExit as exc:  # a usage error, before any log could be opened
        code = exc.code if isinstance(exc.code, int) else 2
        print(exit_line(code), flush=True)
        return code
    log: TextIO | None = None
    saved = sys.stdout, sys.stderr
    if args.log:
        try:
            log_path = Path(args.log)
            log_path.parent.mkdir(parents=True, exist_ok=True)
            log = open(log_path, "w", encoding="utf-8", errors="replace")
        except OSError as exc:
            print(f"gate3: cannot open --log {args.log!r}: {exc}", file=sys.stderr)
            print(exit_line(2), flush=True)
            return 2
        sys.stdout, sys.stderr = _Tee(saved[0], log), _Tee(saved[1], log)
    try:
        try:
            code = _gate(ap, args)
        except SystemExit as exc:
            code = exc.code if isinstance(exc.code, int) else (0 if exc.code is None else 1)
        except KeyboardInterrupt:
            print("gate3: interrupted", file=sys.stderr, flush=True)
            code = 130
        except Exception:  # noqa: BLE001 - the status line must still be written
            traceback.print_exc()
            code = 1
        sys.stderr.flush()
        print(exit_line(code), flush=True)
        return code
    finally:
        sys.stdout, sys.stderr = saved
        if log is not None:
            log.close()


def build_parser() -> argparse.ArgumentParser:
    ap = argparse.ArgumentParser(
        description="Build all three games, compare them with the originals, run every check and test."
    )
    ap.add_argument(
        "--scope", default="all",
        help="all (default: 3 regions, checks, tests) | eur|usa|jpn (one region "
             "and its checks) | tests (source checks and tests, no ROM)",
    )
    ap.add_argument(
        "--clean", action="store_true",
        help="delete build/<region>/ and the built ROM first, and ignore saved results "
             "(downloaded tools stay)",
    )
    ap.add_argument("--no-tests", action="store_true",
                    help="skip the pytest step")
    ap.add_argument("--invariants", action="store_true",
                    help="also run tools/check_match_invariants.py, for information only")
    ap.add_argument("--log", metavar="PATH",
                    help="also write the whole transcript to PATH (use this "
                         "instead of piping through tee, which loses the exit status)")
    return ap


def _gate(ap: argparse.ArgumentParser, args: argparse.Namespace) -> int:
    if args.scope.lower() == "tests" and args.no_tests:
        ap.error(
            "GATE VACUOUS: --scope tests --no-tests would execute zero checks"
        )

    if not (ROOT / "tools" / "configure.py").exists():
        print("gate3: tools/configure.py not found - run from the repo root.",
              file=sys.stderr)
        return 2

    scope = args.scope.lower()
    if scope == "tests":
        regions: list[str] = []
    elif scope in REGIONS:
        regions = [scope]
    elif scope == "all":
        regions = list(REGIONS)
    else:
        print(f"gate3: unknown --scope {args.scope!r} "
              f"(expected all|eur|usa|jpn|tests)", file=sys.stderr)
        return 2

    # Preflight (only when we're about to build): a duplicate delink makes
    # `dsd lcf` abort "overlaps with previous file" mid-build; catch it first.
    if regions:
        print(f"\n{'=' * 20} preflight: dsd binary {'=' * 20}", flush=True)
        if not check_dsd_binary():
            print("\n==================== GATE FAIL ====================", flush=True)
            print("  ./dsd is missing or the wrong binary (see above) — not a "
                  "content divergence; restore dsd and re-run", flush=True)
            return 2
    if regions and (ROOT / "tools" / "check_delink_dupes.py").exists():
        print(f"\n{'=' * 20} preflight: delink dupes {'=' * 20}", flush=True)
        dupes = run([PY, "tools/check_delink_dupes.py"])
        if dupes.returncode != 0:
            print("\n==================== GATE FAIL ====================", flush=True)
            print("  duplicate delink (see above) - fix before gating", flush=True)
            return 2 if dupes.infrastructure else 1
    if regions and (ROOT / "tools" / "fix_delink_suffixes.py").exists():
        print(f"\n{'=' * 20} preflight: delink suffixes {'=' * 20}", flush=True)
        suffixes = run([PY, "tools/fix_delink_suffixes.py"])
        if suffixes.returncode != 0:
            print("\n==================== GATE FAIL ====================", flush=True)
            print("  routed delink header mismatch (see above) - run "
                  "`python tools/fix_delink_suffixes.py --fix`", flush=True)
            return 2 if suffixes.infrastructure else 1

    if scope == "all":
        saved = resume_regions(current_commit_sha(), clean=args.clean)
        before = current_commit_sha()
        todo = [ver for ver in regions if ver not in saved]
        forget_pass(todo)
        built = side_by_side([
            lambda ver=ver: gate_region(ver, args.clean, max(1, PROCESSES // len(todo))) for ver in todo
        ])
        region_results: list[RegionResult] = []
        for ver in regions:
            if ver in saved:
                print(f"[{ver}] SKIP — already verified at this commit: {saved[ver]}", flush=True)
                region_results.append(RegionResult(True, pass_line=saved[ver]))
                continue
            result = built.pop(0)
            region_results.append(result)
            if result.ok and result.pass_line and worktree_clean():
                sha = current_commit_sha()
                if sha is not None and sha == before:
                    save_gate_state(sha, ver, result.pass_line)
    else:
        forget_pass(regions)
        region_results = [gate_region(ver, args.clean) for ver in regions]
    failed = [ver for ver, result in zip(regions, region_results, strict=True)
              if not result.ok]
    infrastructure = any(result.infrastructure for result in region_results)

    # The checks read what the regions above built; a failed build has nothing to read.
    # The tests expect ./build.ninja to be there, for eur.
    tests_ran = not args.no_tests and scope in ("all", "tests")
    if tests_ran and regions:
        print(f"\n{'=' * 20} eur config for the tests {'=' * 20}", flush=True)
        configured = run([PY, "tools/configure.py", "eur"])
        if configured.returncode != 0:
            print("\n==================== GATE FAIL ====================", flush=True)
            print(f"  configure for the tests failed (exit {configured.returncode}); no check or test ran", flush=True)
            return 2 if configured.infrastructure else 1
    roms = {ver: rom_hash(ver) for ver in regions}
    print(f"\n{'=' * 20} checks and tests {'=' * 20}", flush=True)
    with ThreadPoolExecutor(1) as pool:
        def quietly() -> tuple[bool, str]:
            _LOCAL.lines = []
            return run_tests(args.invariants), "".join(_LOCAL.lines)

        testing = pool.submit(quietly) if tests_ran else None
        checkers = {} if failed else run_checkers(regions, source_lint=True)
        tests_ok, output = testing.result() if testing else (True, "")
        print(output, end="", flush=True)

    touched = [ver for ver in regions if rom_hash(ver) != roms[ver]]
    label, exit_code = verdict(
        failed=failed,
        checks_run=len(regions) + int(tests_ran) + len(checkers),
        tests_ok=tests_ok and not touched,
        infrastructure=infrastructure,
        checkers=checkers,
    )
    print(f"\n{'=' * 20} GATE {label} {'=' * 20}", flush=True)
    if failed and infrastructure:
        print(f"  infrastructure error in: {', '.join(failed)}", flush=True)
    elif failed:
        print(f"  diverging region(s): {', '.join(failed)}", flush=True)
    for name, code in checkers.items():
        if code != 0:
            print(f"  {name} check did not pass (exit {code})", flush=True)
    if not tests_ok:
        print("  tests failed", flush=True)
    for ver in touched:
        print(f"  a check or a test changed the built ROM of {ver}", flush=True)
    return exit_code


if __name__ == "__main__":
    sys.exit(main())
