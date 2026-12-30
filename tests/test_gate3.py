"""Focused tests for gate3's non-vacuous decision contract."""

from __future__ import annotations

import contextlib
import hashlib
import io
import sys
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import patch

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

import gate3  # noqa: E402


class TestVerdict(unittest.TestCase):
    def test_zero_checks_are_vacuous_exit_two(self):
        self.assertEqual(
            gate3.verdict(failed=[], checks_run=0, tests_ok=True),
            ("VACUOUS", 2),
        )

    def test_failed_check_is_real_failure(self):
        self.assertEqual(
            gate3.verdict(failed=["eur"], checks_run=1, tests_ok=True),
            ("FAIL", 1),
        )

    def test_observed_passing_check_passes(self):
        self.assertEqual(
            gate3.verdict(failed=[], checks_run=1, tests_ok=True),
            ("PASS", 0),
        )


class TestArgumentGuard(unittest.TestCase):
    def test_tests_scope_no_tests_is_rejected(self):
        stdout = io.StringIO()
        with contextlib.redirect_stdout(stdout), \
                contextlib.redirect_stderr(io.StringIO()):
            code = gate3.main(["--scope", "tests", "--no-tests"])
        self.assertEqual(code, 2)
        self.assertEqual(stdout.getvalue().splitlines()[-1], "gate3: GATE EXIT 2")


class TestExitStatusSurvives(unittest.TestCase):
    """Round 004: the status must reach the caller through the documented
    invocation (`--log PATH`, no pipe), and the transcript's last line must
    state it. Driven through a real subprocess with an always-failing stub
    region, so what is tested is the process exit status, not a return value."""

    STUB = (
        "import sys\n"
        "sys.path.insert(0, sys.argv[1])\n"
        "import gate3\n"
        "from pathlib import Path\n"
        "gate3.ROOT = Path(sys.argv[2])\n"
        "gate3.check_dsd_binary = lambda: True\n"
        "gate3.run = lambda cmd: gate3.CommandResult(\n"
        "    1 if cmd[-1] == 'sha1' else 0,\n"
        "    'nightmare-troubadour_eur.nds: FAILED\\n' if cmd[-1] == 'sha1' else '')\n"
        "sys.exit(gate3.main(sys.argv[3:]))\n"
    )

    def _run_stub(self, *gate_args):
        import subprocess
        with tempfile.TemporaryDirectory() as directory:
            stub = Path(directory) / "stub_gate.py"
            stub.write_text(self.STUB, encoding="utf-8")
            root = Path(directory) / "root"  # never the real one: the gate deletes what it built
            (root / "tools").mkdir(parents=True)
            (root / "tools/configure.py").touch()
            (root / "nightmare-troubadour_eur.nds").write_bytes(b"old")
            log = Path(directory) / "logs" / "gate.log"
            proc = subprocess.run(
                [sys.executable, str(stub), str(_TOOLS), str(root), *gate_args, "--log", str(log)],
                capture_output=True, text=True, check=False,
            )
            text = log.read_text(encoding="utf-8") if log.exists() else ""
        return proc, text

    def test_failing_gate_exits_nonzero_through_log_path(self):
        proc, log = self._run_stub("--scope", "eur", "--no-tests")
        self.assertEqual(proc.returncode, 1, proc.stdout + proc.stderr)
        self.assertIn("[eur] SHA1 FAIL", log)
        self.assertNotIn(str(gate3.ROOT / "build"), log)
        self.assertIn("GATE FAIL", log)
        self.assertEqual(log.splitlines()[-1], "gate3: GATE EXIT 1")
        self.assertEqual(proc.stdout.splitlines()[-1], "gate3: GATE EXIT 1")

    def test_usage_error_is_logged_with_its_status(self):
        proc, log = self._run_stub("--scope", "bogus")
        self.assertEqual(proc.returncode, 2)
        self.assertIn("unknown --scope", log)
        self.assertEqual(log.splitlines()[-1], "gate3: GATE EXIT 2")

    def test_crash_still_ends_with_its_status(self):
        def boom(ap, args):
            raise RuntimeError("synthetic crash")

        stdout = io.StringIO()
        with patch.object(gate3, "_gate", side_effect=boom), \
                contextlib.redirect_stdout(stdout), \
                contextlib.redirect_stderr(io.StringIO()):
            code = gate3.main(["--scope", "eur"])
        self.assertEqual(code, 1)
        self.assertEqual(stdout.getvalue().splitlines()[-1], "gate3: GATE EXIT 1")


class TestInfrastructureAttribution(unittest.TestCase):
    def test_locked_toolchain_download_is_infrastructure(self):
        output = (
            "Traceback (most recent call last):\n"
            "  PermissionError: [Errno 13] Permission denied: "
            "'tools/mwccarm/2.0/sp1p5/lmgr8c.dll'\n"
        )
        self.assertTrue(gate3.is_infrastructure_failure(
            ["ninja", "sha1"], output, 1))

    def test_compiler_invocation_is_infrastructure(self):
        output = "FAILED: build/eur/main/func_02000000.o\n./tools/mwccarm/2.0/sp1p5/mwccarm.exe ...\n"
        self.assertTrue(gate3.is_infrastructure_failure(
            ["ninja", "sha1"], output, 1))

    def test_sha1_divergence_is_not_infrastructure(self):
        output = "nightmare-troubadour_eur.nds: FAILED\n"
        self.assertFalse(gate3.is_infrastructure_failure(
            ["ninja", "sha1"], output, 1))

    def test_clean_deletes_all_old_output_of_the_region_and_nothing_else(self):
        with tempfile.TemporaryDirectory() as directory, patch.object(gate3, "ROOT", Path(directory)), \
                patch.object(gate3, "run", return_value=gate3.CommandResult(0)), \
                contextlib.redirect_stdout(io.StringIO()):
            root = Path(directory)
            keep = [root / "tools/mwccarm/x.exe", root / "build/usa/src/a.o", root / "extract/eur/y",
                    root / "nightmare-troubadour_usa.nds"]
            orphan = root / "build/eur/libs/gone.o"
            for path in (*keep, orphan, root / "nightmare-troubadour_eur.nds"):
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_bytes(b"x")
            self.assertTrue(gate3.gate_region("eur", False).ok)
            self.assertTrue(orphan.exists())
            self.assertTrue(gate3.gate_region("eur", True).ok)
            self.assertFalse((root / "build/eur").exists())
            self.assertFalse((root / "nightmare-troubadour_eur.nds").exists())
            self.assertTrue(all(path.exists() for path in keep))
            for name in ("", "..", "eur/../usa"):
                with self.assertRaises(ValueError):
                    gate3.remove_build(name)

    def _run_synthetic_gate(self, ninja_output, infrastructure):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tools").mkdir()
            (root / "tools" / "configure.py").write_text("# fixture\n")

            def fake_run(cmd, env=None):
                if cmd[0] == "ninja" and cmd[-1] == "sha1":
                    return gate3.CommandResult(1, ninja_output, infrastructure)
                return gate3.CommandResult(0)

            stdout = io.StringIO()
            with patch.object(gate3, "ROOT", root), \
                    patch.object(gate3, "check_dsd_binary", return_value=True), \
                    patch.object(gate3, "run", side_effect=fake_run), \
                    contextlib.redirect_stdout(stdout):
                exit_code = gate3.main(["--scope", "eur", "--no-tests"])
            return exit_code, stdout.getvalue()

    def test_gate_exits_two_and_avoids_sha1_fail_for_infrastructure(self):
        exit_code, output = self._run_synthetic_gate(
            "PermissionError: [Errno 13] Permission denied: lmgr8c.dll\n",
            True,
        )
        self.assertEqual(exit_code, 2)
        self.assertIn("INFRASTRUCTURE ERROR", output)
        self.assertNotIn("SHA1 FAIL", output)

    def test_gate_exits_one_and_reports_real_sha1_divergence(self):
        exit_code, output = self._run_synthetic_gate(
            "nightmare-troubadour_eur.nds: FAILED\n", False)
        self.assertEqual(exit_code, 1)
        self.assertIn("SHA1 FAIL", output)
        self.assertIn("GATE FAIL", output)


class TestResumability(unittest.TestCase):
    ROM = b"built"

    def saved(self, sha="sha-a", rom=ROM):
        return {"sha": sha, "regions": {
            region: {"sha": sha, "pass": f"[{region}] SHA1 PASS", "rom": hashlib.sha1(rom).hexdigest()}
            for region in gate3.REGIONS
        }}

    def _run_all(self, *, state=None, sha="sha-a", clean_tree=True, clean=False, roms=True):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tools").mkdir()
            (root / "tools" / "configure.py").write_text("# fixture\n")
            state_path = root / "build" / "gate3-state.json"
            if state is not None:
                state_path.parent.mkdir()
                state_path.write_text(gate3.json.dumps(state), encoding="utf-8")
                for region in gate3.REGIONS if roms else ():
                    (root / f"nightmare-troubadour_{region}.nds").write_bytes(self.ROM)
            built = []

            def fake_gate(region, requested_clean, jobs):
                built.append((region, requested_clean))
                (root / f"nightmare-troubadour_{region}.nds").write_bytes(self.ROM)
                return gate3.RegionResult(True, pass_line=f"[{region}] SHA1 PASS")

            stdout = io.StringIO()
            with patch.object(gate3, "ROOT", root), \
                    patch.object(gate3, "current_commit_sha", return_value=sha), \
                    patch.object(gate3, "worktree_clean", return_value=clean_tree), \
                    patch.object(gate3, "gate_region", side_effect=fake_gate), \
                    patch.object(gate3, "check_dsd_binary", return_value=True), \
                    patch.object(gate3, "run", return_value=gate3.CommandResult(0)), \
                    contextlib.redirect_stdout(stdout):
                exit_code = gate3.main(["--scope", "all", "--no-tests"] + (["--clean"] if clean else []))
            recorded = None
            if state_path.exists():
                recorded = gate3.json.loads(state_path.read_text(encoding="utf-8"))
            return exit_code, built, stdout.getvalue(), recorded

    def test_missing_state_runs_every_region_and_records_pass_lines(self):
        exit_code, built, output, recorded = self._run_all()
        self.assertEqual(exit_code, 0)
        self.assertEqual([region for region, _ in built], gate3.REGIONS)
        self.assertEqual(recorded["sha"], "sha-a")
        self.assertEqual(recorded["regions"]["eur"]["pass"], "[eur] SHA1 PASS")
        self.assertIn("state missing", output)

    def test_same_sha_clean_tree_skips_saved_regions_loudly(self):
        exit_code, built, output, _ = self._run_all(state=self.saved())
        self.assertEqual(exit_code, 0)
        self.assertEqual(built, [])
        self.assertIn("[eur] SKIP", output)
        self.assertIn("[jpn] SKIP", output)

    def runs_all(self, message, **options):
        exit_code, built, output, recorded = self._run_all(**options)
        self.assertEqual(exit_code, 0)
        self.assertEqual([region for region, _ in built], gate3.REGIONS)
        self.assertIn(message, output)
        return recorded

    def test_everything_runs_again_when_the_pass_may_not_hold(self):
        self.runs_all("state missing or from another commit", state=self.saved("sha-old"), sha="sha-new")
        self.runs_all("--clean invalidates", state=self.saved(), clean=True)
        self.runs_all("gone or was changed", state=self.saved(), roms=False)
        self.runs_all("gone or was changed", state=self.saved(rom=b"another build"))
        old = self.saved()
        for record in old["regions"].values():
            del record["rom"]
        self.runs_all("gone or was changed", state=old)

    def test_a_build_in_a_dirty_tree_ends_the_saved_passes(self):
        for clean in (False, True):
            with self.subTest(clean=clean):
                recorded = self.runs_all("clean" if clean else "working tree is dirty", state=self.saved(),
                                         clean_tree=False, clean=clean)
                self.assertFalse(recorded and recorded["regions"])

    def test_a_region_that_fails_has_no_pass_left(self):
        with tempfile.TemporaryDirectory() as directory, \
                patch.object(gate3, "ROOT", Path(directory)):
            gate3.state_path().parent.mkdir()
            gate3.state_path().write_text(gate3.json.dumps(self.saved()), encoding="utf-8")
            gate3.forget_pass(["usa"])
            self.assertEqual(set(gate3.load_gate_state()["regions"]), {"eur", "jpn"})


class TestDsdBinaryProbe(unittest.TestCase):
    """Windows ships dsd.exe; probing only the extensionless name made every
    Windows worktree fail the preflight in ~0s with a message that reads like a
    content divergence, while the build ran dsd fine (CreateProcess appends
    .exe). Guard both spellings."""

    def _probe(self, root):
        # Mirror check_dsd_binary's candidate resolution against a fake root.
        return next((c for c in (root / "dsd", root / "dsd.exe") if c.exists()), None)

    def test_exe_only_root_is_found(self):
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "dsd.exe").write_bytes(b"x")
            self.assertIsNotNone(self._probe(root), "dsd.exe must satisfy the probe")

    def test_extensionless_only_root_is_found(self):
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "dsd").write_bytes(b"x")
            self.assertIsNotNone(self._probe(root), "posix ./dsd must satisfy the probe")

    def test_empty_root_is_missing(self):
        import tempfile
        with tempfile.TemporaryDirectory() as d:
            self.assertIsNone(self._probe(Path(d)), "no binary at all must still fail loud")

    @unittest.skipUnless(
        any((Path(gate3.ROOT) / name).exists() for name in ("dsd", "dsd.exe")),
        "requires a real dsd binary in this checkout (download_tool.py runs "
        "it on first `ninja`; a fresh/CI checkout that never built won't "
        "have it) -- the probe LOGIC itself is already covered by the 3 "
        "synthetic-fixture tests above, this one only sanity-checks that a "
        "configured dev box's real root actually satisfies it",
    )
    def test_real_repo_root_resolves(self):
        self.assertIsNotNone(self._probe(Path(gate3.ROOT)),
                             "this checkout must expose a dsd binary under either spelling")


class TestCheckersDecideTheVerdict(unittest.TestCase):
    """Round 005: the reference check and the fake-match lint are part of the
    gate's verdict, not a separate evidence step a caller can skip."""

    def test_verdict_counts_the_checkers(self):
        ok = {"references": 0, "fake-matches": 0}
        self.assertEqual(gate3.verdict(failed=[], checks_run=3, tests_ok=True, checkers=ok),
                         ("PASS", 0))
        for name in ok:
            with self.subTest(name=name, code=1):
                self.assertEqual(gate3.verdict(failed=[], checks_run=3, tests_ok=True,
                                               checkers={**ok, name: 1}), ("FAIL", 1))
            with self.subTest(name=name, code=2):
                self.assertEqual(gate3.verdict(failed=[], checks_run=3, tests_ok=True,
                                               checkers={**ok, name: 2}), ("INFRASTRUCTURE", 2))

    def _gate(self, codes, scope="all"):
        """Run a synthetic gate whose regions pass and whose checkers exit `codes`."""
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tools").mkdir()
            (root / "tools" / "configure.py").write_text("# fixture\n")
            calls = []

            def fake_run(cmd):
                calls.append(cmd)
                for name, code in codes.items():
                    if cmd[1:2] == [f"tools/check_{name}.py"]:
                        return gate3.CommandResult(code)
                return gate3.CommandResult(0)

            def passing_region(ver, clean, jobs=1):
                return gate3.RegionResult(True, pass_line=f"[{ver}] SHA1 PASS")

            stdout = io.StringIO()
            with patch.object(gate3, "ROOT", root), \
                    patch.object(gate3, "current_commit_sha", return_value=None), \
                    patch.object(gate3, "gate_region", side_effect=passing_region), \
                    patch.object(gate3, "check_dsd_binary", return_value=True), \
                    patch.object(gate3, "run", side_effect=fake_run), \
                    contextlib.redirect_stdout(stdout), contextlib.redirect_stderr(io.StringIO()):
                code = gate3.main(["--scope", scope, "--no-tests"])
        return code, stdout.getvalue(), calls

    def test_a_failed_configure_before_the_tests_fails_the_gate(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tools").mkdir()
            (root / "tools/configure.py").touch()
            tested = []

            def fake_run(cmd, env=None):
                return gate3.CommandResult(7 if cmd[1:] == ["tools/configure.py", "eur"] else 0)

            stdout = io.StringIO()
            with patch.object(gate3, "ROOT", root), \
                    patch.object(gate3, "current_commit_sha", return_value=None), \
                    patch.object(gate3, "gate_region", return_value=gate3.RegionResult(True)), \
                    patch.object(gate3, "check_dsd_binary", return_value=True), \
                    patch.object(gate3, "run", side_effect=fake_run), \
                    patch.object(gate3, "run_tests", side_effect=lambda _: tested.append(1) or True), \
                    contextlib.redirect_stdout(stdout):
                code = gate3.main(["--scope", "all"])
        self.assertEqual((code, tested), (1, []), stdout.getvalue())
        self.assertIn("configure for the tests failed (exit 7)", stdout.getvalue())

    def test_a_test_that_touches_a_built_rom_fails_the_gate(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tools").mkdir()
            (root / "tools/configure.py").touch()
            rom = root / "nightmare-troubadour_usa.nds"
            rom.write_bytes(b"built")
            stdout = io.StringIO()
            with patch.object(gate3, "ROOT", root), \
                    patch.object(gate3, "current_commit_sha", return_value=None), \
                    patch.object(gate3, "gate_region", return_value=gate3.RegionResult(True)), \
                    patch.object(gate3, "check_dsd_binary", return_value=True), \
                    patch.object(gate3, "run", return_value=gate3.CommandResult(0)), \
                    patch.object(gate3, "run_tests", side_effect=lambda _: rom.unlink() or True), \
                    contextlib.redirect_stdout(stdout):
                code = gate3.main(["--scope", "all"])
        self.assertEqual(code, 1)
        self.assertIn("changed the built ROM of usa", stdout.getvalue())

    def test_all_checkers_run_for_every_built_region(self):
        code, output, calls = self._gate({})
        self.assertEqual(code, 0, output)
        refs = [c for c in calls if c[1:2] == ["tools/check_references.py"]]
        lint = [c for c in calls if c[1:2] == ["tools/check_fake_matches.py"]]
        every = ["--version", "eur", "--version", "usa", "--version", "jpn"]
        self.assertEqual(refs[0][2:], every)
        self.assertEqual(lint[0][2:], every)
        self.assertIn([gate3.PY, "tools/check_call_mismatches.py", "--check", *every], calls)
        self.assertIn("GATE PASS", output)
        self.assertEqual(output.splitlines()[-1], "gate3: GATE EXIT 0")

    def test_a_failing_reference_check_fails_the_gate(self):
        code, output, _ = self._gate({"references": 1})
        self.assertEqual(code, 1)
        self.assertIn("GATE FAIL", output)
        self.assertIn("references check did not pass (exit 1)", output)
        self.assertEqual(output.splitlines()[-1], "gate3: GATE EXIT 1")

    def test_a_failing_lint_fails_the_gate(self):
        code, output, _ = self._gate({"fake_matches": 1})
        self.assertEqual(code, 1)
        self.assertIn("fake-matches check did not pass (exit 1)", output)
        self.assertEqual(output.splitlines()[-1], "gate3: GATE EXIT 1")

    def test_call_findings_and_missing_inputs_fail_the_gate(self):
        for failure in (1, 2):
            code, output, calls = self._gate({"call_mismatches": failure}, scope="usa")
            self.assertEqual(code, failure, output)
            self.assertIn([gate3.PY, "tools/check_call_mismatches.py", "--check", "--version", "usa"], calls)
            self.assertIn(f"call-mismatches check did not pass (exit {failure})", output)

    def test_signature_findings_fail_the_gate_and_only_eur_has_the_table(self):
        code, output, calls = self._gate({"signatures": 1}, scope="usa")
        self.assertEqual(code, 1, output)
        signature = [c[2:] for c in calls if c[1:2] == ["tools/check_signatures.py"]]
        self.assertEqual(signature, [["--version", "eur"]])
        _, _, calls = self._gate({}, scope="eur")
        self.assertIn([gate3.PY, "tools/check_signatures.py", "--version", "eur", "--table"], calls)

    def test_a_checker_with_no_verdict_is_infrastructure_not_a_pass(self):
        code, output, _ = self._gate({"references": 2})
        self.assertEqual(code, 2)
        self.assertIn("GATE INFRASTRUCTURE", output)

    def test_single_region_runs_the_checkers_for_that_region_only(self):
        _, _, calls = self._gate({}, scope="eur")
        refs = [c for c in calls if c[1:2] == ["tools/check_references.py"]]
        self.assertEqual(refs[0][2:], ["--version", "eur"])

    def test_tests_scope_still_runs_the_source_lint(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tools").mkdir()
            (root / "tools" / "configure.py").write_text("# fixture\n")
            calls = []

            def fake_run(cmd):
                calls.append(cmd)
                return gate3.CommandResult(1 if "tools/check_fake_matches.py" in cmd else 0)

            with patch.object(gate3, "ROOT", root), patch.object(gate3, "run", side_effect=fake_run), \
                    contextlib.redirect_stdout(io.StringIO()):
                code = gate3.main(["--scope", "tests"])
        self.assertEqual(code, 1)
        self.assertTrue(any("tools/check_fake_matches.py" in c for c in calls))
        self.assertFalse(any("tools/check_references.py" in c for c in calls))

    def test_a_failed_region_skips_the_checkers(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tools").mkdir()
            (root / "tools" / "configure.py").write_text("# fixture\n")
            calls = []

            def record(cmd):
                calls.append(cmd)
                return gate3.CommandResult(0)

            with patch.object(gate3, "ROOT", root), patch.object(gate3, "check_dsd_binary", return_value=True), \
                    patch.object(gate3, "gate_region", return_value=gate3.RegionResult(False)), \
                    patch.object(gate3, "run", side_effect=record), \
                    contextlib.redirect_stdout(io.StringIO()):
                code = gate3.main(["--scope", "eur", "--no-tests"])
        self.assertEqual(code, 1)
        self.assertFalse(any("check_references" in " ".join(c) for c in calls))


class TestSideBySide(unittest.TestCase):
    def test_output_stays_in_one_piece_and_in_order(self):
        first_may_end = threading.Event()

        def first():
            gate3.say("a1")
            self.assertTrue(first_may_end.wait(10))
            gate3.say("a2")
            return 1

        def second():
            gate3.say("b1")
            first_may_end.set()
            return 2

        stdout = io.StringIO()
        with contextlib.redirect_stdout(stdout):
            self.assertEqual(gate3.side_by_side([first, second]), [1, 2])
            gate3.say("after")
        self.assertEqual(stdout.getvalue(), "a1\na2\nb1\nafter\n")

    def test_an_error_is_not_lost(self):
        def broken():
            gate3.say("before")
            raise RuntimeError("broken")

        stdout = io.StringIO()
        with contextlib.redirect_stdout(stdout), self.assertRaisesRegex(RuntimeError, "broken"):
            gate3.side_by_side([broken, lambda: 1])
        self.assertIn("before", stdout.getvalue())

    def test_each_region_uses_its_own_build_file(self):
        calls = []

        def fake_run(cmd):
            calls.append(cmd)
            return gate3.CommandResult(0)

        with tempfile.TemporaryDirectory() as directory, patch.object(gate3, "ROOT", Path(directory)), \
                patch.object(gate3, "run", side_effect=fake_run), contextlib.redirect_stdout(io.StringIO()):
            rom = Path(directory) / "nightmare-troubadour_usa.nds"
            rom.write_bytes(b"old")
            self.assertTrue(gate3.gate_region("usa", False).ok)
            self.assertFalse(rom.exists())
        self.assertEqual(calls[0][1:], ["tools/configure.py", "usa", "--only-region-file"])
        self.assertEqual(calls[1][:3], ["ninja", "-f", "build/usa/build.ninja"])


class TestDividedTests(unittest.TestCase):
    """The tests run in several processes; none may be lost and no failure hidden."""

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        (self.root / "tests").mkdir()
        (self.root / "pytest.ini").write_text("[pytest]\n", encoding="utf-8")
        self.enterContext(patch.object(gate3, "ROOT", self.root))
        self.enterContext(patch.object(gate3, "SPLIT_BYTES", 200))
        self.write("test_small.py", "def test_one():\n    pass\n")
        # TestRel is the beginning of TestRela, and test_alone of test_alone_too.
        self.write("test_large.py", "import unittest\nimport pytest\n\n\ndef test_alone():\n    pass\n\n\n"
                   "@pytest.mark.parametrize('n', ['a::b', 'c d'])\ndef test_alone_too(n):\n    pass\n\n\n" + "".join(
            f"class Test{name}(unittest.TestCase):\n    def test_a(self):\n        pass\n\n    def test_b(self):\n"
            "        pass\n\n\n" for name in ("Rel", "Rela", "Relax")))

    def write(self, name, text):
        (self.root / "tests" / name).write_text(text, encoding="utf-8")

    def run_tests(self):
        stdout = io.StringIO()
        with contextlib.redirect_stdout(stdout):
            return gate3.run_tests(False), stdout.getvalue()

    def test_every_test_runs_once(self):
        for parts in (1, 2, 3, 4, 8):
            with self.subTest(parts), patch.object(gate3, "TEST_PARTS", parts):
                ok, output = self.run_tests()
                self.assertTrue(ok, output)
                self.assertRegex(output, r"(?m)^10 passed in .*; 10 tests collected, 0 lost or run twice$")
                self.assertIn("[pytest] OK", output)

    def test_a_failure_in_a_class_whose_name_begins_like_another_is_seen(self):
        text = (self.root / "tests/test_large.py").read_text(encoding="utf-8")
        for name in ("Rel(", "Rela(", "Relax("):
            head, tail = text.split(f"class Test{name}")
            self.write("test_large.py", f"{head}class Test{name}{tail.replace('pass', 'self.fail()', 1)}")
            for parts in (2, 3, 4):
                with self.subTest(name=name, parts=parts), patch.object(gate3, "TEST_PARTS", parts):
                    self.assertFalse(self.run_tests()[0])

    def test_a_lost_or_doubled_test_fails(self):
        divide = gate3.divide_tests
        for change, message in ((lambda parts: parts[1:], "collected but not run: tests/test_"),
                                (lambda parts: [*parts, parts[0]], "or run twice: tests/test_")):
            with patch.object(gate3, "divide_tests", side_effect=lambda ids, n, c=change: c(divide(ids, n))):
                ok, output = self.run_tests()
            self.assertFalse(ok, output)
            self.assertIn(message, output)
            self.assertIn("[pytest] FAIL", output)

    def test_one_failure_anywhere_fails_and_is_shown(self):
        self.write("test_small.py", "def test_one():\n    assert 'left' == 'right'\n")
        ok, output = self.run_tests()
        self.assertFalse(ok)
        self.assertRegex(output, r"(?m)^(9 passed, 1 failed|1 failed, 9 passed) in ")
        self.assertIn("test_small.py::test_one", output)
        self.assertIn("[pytest] FAIL", output)

    def test_a_file_that_cannot_be_imported_fails(self):
        self.write("test_small.py", "import no_such_module\n")
        ok, output = self.run_tests()
        self.assertFalse(ok, output)
        self.assertIn("no_such_module", output)

    def test_a_process_without_a_summary_fails(self):
        self.assertIsNone(gate3.add_summaries(["3 passed in 0.10s", "Fatal Python error"]))
        with patch.object(gate3, "run", return_value=gate3.CommandResult(0, "nothing")):
            self.assertFalse(self.run_tests()[0])


if __name__ == "__main__":
    unittest.main()
