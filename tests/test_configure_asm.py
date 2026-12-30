"""Unit tests for the parts of tools/configure.py that need no compiler and no ROM:
file classifiers, source discovery, the assembler flags, the compile edge of each
kind of source file, the Windows command wrap and the choice of a Wine runner.

configure.py reads sys.argv when it is imported, so a harmless one is put there first.
"""

from __future__ import annotations

import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

# configure.py parses argv at import. Pin a benign one before import
# so this suite can run regardless of how pytest/unittest invokes it.
_OLD_ARGV = sys.argv
sys.argv = ["configure.py", "eur", "--skip-sha1"]
try:
    import configure  # noqa: E402
finally:
    sys.argv = _OLD_ARGV
from compilers import COMPILERS  # noqa: E402


class TestIsAsm(unittest.TestCase):
    def test_lowercase_s(self):
        self.assertTrue(configure.is_asm("foo.s"))
        self.assertTrue(configure.is_asm(Path("src/foo.s")))

    def test_uppercase_s(self):
        # mwasmarm accepts .S too; pokediamond uses both.
        self.assertTrue(configure.is_asm("foo.S"))

    def test_c_files_rejected(self):
        self.assertFalse(configure.is_asm("foo.c"))
        self.assertFalse(configure.is_asm("foo.cpp"))

    def test_no_extension(self):
        self.assertFalse(configure.is_asm("Makefile"))

    def test_similar_suffixes_rejected(self):
        # Defensive: .sa, .asm, .inc are not our pattern.
        self.assertFalse(configure.is_asm("foo.asm"))
        self.assertFalse(configure.is_asm("foo.inc"))
        self.assertFalse(configure.is_asm("foo.sa"))


class TestGetAsmFiles(unittest.TestCase):
    def test_empty_dir_yields_nothing(self):
        with tempfile.TemporaryDirectory() as td:
            out = list(configure.get_asm_files([Path(td)]))
            self.assertEqual(out, [])

    def test_missing_dir_skipped(self):
        # Non-existent dir must not raise.
        out = list(configure.get_asm_files([Path("/definitely/not/here")]))
        self.assertEqual(out, [])

    def test_walks_nested_subdirs(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            (root / "a").mkdir()
            (root / "a" / "b").mkdir()
            (root / "top.s").write_text("")
            (root / "a" / "mid.s").write_text("")
            (root / "a" / "b" / "deep.S").write_text("")
            (root / "unrelated.c").write_text("")
            (root / "readme.md").write_text("")

            names = sorted(p.name for p in configure.get_asm_files([root]))
            self.assertEqual(names, ["deep.S", "mid.s", "top.s"])

    def test_multiple_roots_merged(self):
        with tempfile.TemporaryDirectory() as td:
            a = Path(td) / "a"
            b = Path(td) / "b"
            a.mkdir()
            b.mkdir()
            (a / "one.s").write_text("")
            (b / "two.s").write_text("")

            names = sorted(p.name for p in configure.get_asm_files([a, b]))
            self.assertEqual(names, ["one.s", "two.s"])


class TestGetSourceFiles(unittest.TestCase):
    """get_source_files is the union of get_c_cpp_files + get_asm_files
    in that order — deterministic for reproducible ninja output."""

    def test_includes_both_c_and_asm(self):
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            (root / "a.c").write_text("")
            (root / "b.s").write_text("")
            out = list(configure.get_source_files([root]))
            names = [p.name for p in out]
            self.assertIn("a.c", names)
            self.assertIn("b.s", names)

    def test_c_before_asm_for_determinism(self):
        # Explicit invariant: C/C++ files precede asm files in output.
        # Two rationales:
        #   1. Ninja output stability across runs.
        #   2. A future sha1/hash of the object list should be stable
        #      as long as source membership doesn't change.
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            (root / "code.c").write_text("")
            (root / "thunks.s").write_text("")
            out = list(configure.get_source_files([root]))
            names = [p.name for p in out]
            self.assertLess(names.index("code.c"), names.index("thunks.s"))

    def test_cpp_also_included(self):
        # Regression check: asm addition must not break the existing
        # C++ discovery path.
        with tempfile.TemporaryDirectory() as td:
            root = Path(td)
            (root / "x.cpp").write_text("")
            (root / "y.s").write_text("")
            names = {p.name
                     for p in configure.get_source_files([root])}
            self.assertEqual(names, {"x.cpp", "y.s"})

    def test_empty_yields_empty(self):
        with tempfile.TemporaryDirectory() as td:
            self.assertEqual(
                list(configure.get_source_files([Path(td)])), [],
            )


class TestMwasmRuleDefinitions(unittest.TestCase):
    """Constants used to build the mwasm rule command. Pinning so
    that accidental flag-removals get caught before brief 013
    regresses.

    Flag values verified empirically against mwasmarm 2.0/sp1p5 by
    the decomper (PR #110 feedback):
      - `-proc arm5TE` accepted; `v5te`, `arm5te`, `ARM5TE` rejected
        (case-sensitive valid-list)
      - `-sym on` rejected as unknown option; `-g` is the mwasmarm
        equivalent for debug info
    """

    def test_asm_flags_has_expected_tokens(self):
        self.assertIn("-proc arm5TE", configure.ASM_FLAGS)
        self.assertIn("-msgstyle gcc", configure.ASM_FLAGS)
        self.assertIn("-g", configure.ASM_FLAGS)

    def test_asm_flags_no_longer_has_rejected_tokens(self):
        # Regression guard: the decomper-rejected v1 tokens must
        # stay out. `-sym on` is specifically rejected by mwasmarm;
        # `v5te` is a mwccarm flag that mwasmarm's valid-list
        # doesn't accept.
        self.assertNotIn("-proc v5te", configure.ASM_FLAGS)
        self.assertNotIn("-sym on", configure.ASM_FLAGS)

    def test_asm_points_at_mwasmarm_exe(self):
        # The tool constant must resolve to mwasmarm.exe inside the
        # downloaded mwccarm bundle — nothing else in that bundle is
        # a valid assembler target.
        self.assertTrue(configure.ASM.endswith("mwasmarm.exe"))


class TestCompileEdges(unittest.TestCase):
    """The compiler and language each kind of file gets in the generated graph."""

    def edges(self, *files: str) -> dict[str, dict]:
        writer = mock.Mock()
        with mock.patch.object(configure, "get_c_cpp_files", return_value=[Path(f) for f in files]):
            configure.add_mwcc_builds(writer, configure.Project("eur"), ["dep.py"])
        return {Path(call.kwargs["inputs"]).as_posix(): call.kwargs for call in writer.build.call_args_list}

    def test_the_file_name_picks_the_compiler(self):
        files = {f"src/main/f{i}{suffix}": version for i, (suffix, version) in enumerate(COMPILERS.items())}
        edges = self.edges(*files)
        self.assertEqual(set(edges), set(files))
        for name, version in files.items():
            with self.subTest(name):
                edge = edges[name]
                cc = edge["variables"]["cc"].replace("\\", "/")
                self.assertTrue(cc.endswith(f"mwccarm/{version}/mwccarm.exe"), cc)
                self.assertEqual(edge["rule"], "mwcc")
                # the compiler itself is a dependency: another one means a new compile
                self.assertEqual(edge["implicit"], [edge["variables"]["cc"], "dep.py"])
                self.assertEqual(edge["variables"]["lang"], "-lang=c++" if name.endswith(".cpp") else "-lang=c99")

    def test_outputs_keep_the_routing_suffix(self):
        edge = self.edges("src/main/d.sp1p2.c")["src/main/d.sp1p2.c"]
        self.assertEqual(Path(edge["outputs"]).as_posix(), "build/eur/src/main/d.sp1p2.o")

    def test_delink_completion_uses_real_stamp_not_phantom_yaml(self):
        stamp = str(configure.Project("eur").arm9_delink_stamp()).replace("\\", "/")
        self.assertTrue(stamp.endswith("build/eur/delinks/.delink.stamp"))
        self.assertNotIn("delink.yaml", stamp)


class TestWholeGraph(unittest.TestCase):
    """configure.py run as a program, in a folder of its own, as on Linux and as on Windows."""

    def graph(self, system: str) -> dict[str, tuple[str, list[tuple[str, list[str]]]]]:
        """Rule name to its command and its edges (output, inputs)."""
        tools = Path(configure.__file__).parent
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            shutil.copytree(tools.parent / "config/eur", root / "config/eur")
            (root / "src/main").mkdir(parents=True)
            for name in ("func_1.c", "func_2.thumb.c", "func_3.s"):
                (root / "src/main" / name).write_text("", encoding="utf-8")
            code = (f"import platform, runpy, sys\nplatform.system = lambda: {system!r}\n"
                    f"platform.machine = lambda: 'x86_64'\nsys.path.insert(0, {str(tools)!r})\n"
                    "sys.argv = ['configure.py', 'eur', '--skip-sha1', '--only-region-file']\n"
                    f"runpy.run_path({str(tools / 'configure.py')!r}, run_name='__main__')\n")
            done = subprocess.run([sys.executable, "-c", code], cwd=root, capture_output=True, text=True, check=False)
            self.assertEqual(done.returncode, 0, done.stderr)
            self.assertFalse((root / "build.ninja").exists())
            text = re.sub(r"\$\n\s*", "", (root / "build/eur/build.ninja").read_text(encoding="utf-8"))
        rules = {name: (command, []) for name, command in
                 re.findall(r"^rule (\S+)\n\s+command = (.*)$", text, re.MULTILINE)}
        for output, rule, inputs in re.findall(r"^build (.*?): (\S+)(.*)$", text, re.MULTILINE):
            if rule in rules:
                rules[rule][1].append((output, inputs.split()))
        return rules

    def test_on_linux_every_step_that_runs_wibo_waits_for_it(self):
        rules = self.graph("Linux")
        runners = {name for name, (command, _) in rules.items() if configure.DEFAULT_WIBO_PATH in command}
        self.assertEqual(runners, {"mwcc", "mwasm", "mwld"})
        for name in runners:
            self.assertTrue(rules[name][1])
            for output, inputs in rules[name][1]:
                self.assertIn(configure.DEFAULT_WIBO_PATH, inputs, output)
        self.assertEqual(len(rules["mwcc"][1]), 2)

    def test_on_windows_every_chain_is_wrapped_and_nothing_needs_wibo(self):
        rules = self.graph("Windows")
        chained = {name: command for name, (command, _) in rules.items() if "&&" in command}
        self.assertLessEqual({"delink", "lcf", "mwasm"}, set(chained))
        for name, command in chained.items():
            self.assertTrue(command.startswith('cmd /c "'), name)
        self.assertNotIn("wibo", str(rules))


class TestWrapChainForWindows(unittest.TestCase):
    """Pin the Windows-only shell-chain wrap added in brief 058.

    Ninja on Windows calls `CreateProcess` directly (no `/bin/sh -c`),
    so the `delink` / `lcf` / `mwasm` rule bodies — which chain a tool
    with a Python post-processing step via `&&` — used to die on step
    3 of the build with `dsd.exe error: unexpected argument '&&'
    found`. The fix wraps the chain in `cmd /c "..."` on Windows so
    cmd processes the operator. Linux / macOS rule bodies must stay
    byte-identical to today's (Ninja's POSIX `/bin/sh -c` handles
    `&&` natively).
    """

    def test_windows_wraps_in_cmd_c(self):
        out = configure._wrap_chain_for_windows(
            "a && b", system="windows",
        )
        self.assertEqual(out, 'cmd /c "a && b"')

    def test_linux_passthrough(self):
        # POSIX path must be byte-identical — anything else would
        # change build.ninja for every Linux/macOS contributor.
        out = configure._wrap_chain_for_windows(
            "a && b", system="linux",
        )
        self.assertEqual(out, "a && b")

    def test_macos_passthrough(self):
        out = configure._wrap_chain_for_windows(
            "a && b", system="macos",
        )
        self.assertEqual(out, "a && b")

    def test_inner_double_quotes_preserved(self):
        # mwasm's chain has an inner-quoted ASM path (e.g.
        # `"C:\...\mwasmarm.exe"`). cmd /c's quote-handling rule with
        # >2 quote chars + special chars between them is "strip first
        # and last", which preserves the inner quotes. Pin the
        # generated form so a careless refactor doesn't break that.
        chain = '"C:\\path\\mwasmarm.exe" -o $out $in && python tail.py'
        out = configure._wrap_chain_for_windows(chain, system="windows")
        self.assertEqual(
            out,
            'cmd /c ""C:\\path\\mwasmarm.exe" -o $out $in && python tail.py"',
        )

    def test_ninja_variables_passthrough(self):
        # `$config_path` etc. must reach Ninja literally so it can
        # expand them at build time. The wrap doesn't touch them.
        chain = "dsd delink --config-path $config_path && python tail.py --dir $delinks_dir"
        out = configure._wrap_chain_for_windows(chain, system="windows")
        self.assertIn("$config_path", out)
        self.assertIn("$delinks_dir", out)
        self.assertTrue(out.startswith('cmd /c "'))
        self.assertTrue(out.endswith('"'))

    def test_empty_chain_still_wrapped_on_windows(self):
        # Degenerate but defined: an empty chain still gets cmd /c
        # so the rule shape is uniform. Doesn't matter functionally.
        out = configure._wrap_chain_for_windows("", system="windows")
        self.assertEqual(out, 'cmd /c ""')

    def test_default_system_uses_module_platform(self):
        # When `system` is omitted, the helper falls back to the
        # module-level `platform.system` set at import time. This
        # is the path taken by main(); the test just confirms the
        # default doesn't raise.
        out = configure._wrap_chain_for_windows("a && b")
        self.assertIsInstance(out, str)
        # On the CI runner (Linux) the call must be a passthrough.
        # If a future CI matrix adds Windows, that runner will see
        # the wrapped form — both branches are explicitly covered
        # by the system-injected tests above.


class TestResolveMacosWine(unittest.TestCase):
    """Pin the wine-runner candidate-selection so a wine-stable user's
    setup keeps resolving to `wine` after the GPTK migration brief
    landed, while a fresh GPTK install resolves to `wine64`."""

    def test_wine_stable_only_picks_wine(self):
        # `which` mock: only `wine` resolves on PATH.
        which = lambda name: "/opt/homebrew/bin/wine" if name == "wine" else None
        self.assertEqual(
            configure._resolve_macos_wine(("wine", "wine64"), which=which),
            "wine",
        )

    def test_gptk_only_picks_wine64(self):
        # Fresh-install machine: only `wine64` resolves.
        which = lambda name: (
            "/opt/homebrew/bin/wine64" if name == "wine64" else None
        )
        self.assertEqual(
            configure._resolve_macos_wine(("wine", "wine64"), which=which),
            "wine64",
        )

    def test_both_present_prefers_first_candidate(self):
        # Coexistence (rare, but harmless): both casks installed.
        # First-candidate-wins keeps wine-stable behaviour stable for
        # contributors who haven't yet uninstalled the legacy cask.
        which = lambda name: f"/opt/homebrew/bin/{name}"
        self.assertEqual(
            configure._resolve_macos_wine(("wine", "wine64"), which=which),
            "wine",
        )

    def test_neither_present_falls_back_to_first(self):
        # No wine on PATH at all: emit the first candidate so the
        # build.ninja command surfaces a clear "wine: command not
        # found" at build time instead of a silent empty WINE.
        which = lambda name: None
        self.assertEqual(
            configure._resolve_macos_wine(("wine", "wine64"), which=which),
            "wine",
        )


if __name__ == "__main__":
    unittest.main()
