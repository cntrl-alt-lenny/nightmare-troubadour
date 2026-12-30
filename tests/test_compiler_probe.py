"""Small compiler comparisons, without the game or a compiler."""
import contextlib
import io
import struct
import sys
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import compiler_probe as probe  # noqa: E402


def test_mask_preserves_the_instruction():
    def masked(word, thumb=False):
        return probe.mask_words(struct.pack("<I", word), thumb, [0])

    assert masked(0x0B000000) != masked(0xEB000000)
    assert masked(0xEB000001) == masked(0xEB000000)
    assert masked(0xEA000001) != masked(0xEB000001)
    assert masked(0xFA000001) == masked(0xFB000002) == masked(0xEB000002)
    assert masked(0xF800F000, True) == masked(0xE800F000, True)
    assert masked(0xF800F000, True) == masked(0xF812F123, True)


def test_linker_can_switch_to_thumb():
    def body(call):
        return struct.pack("<III", 0xE92D4010, call, 0xE8BD8010)

    obj = probe.ObjFunc("caller", body(0xEBFFFFFE), {4: (28, "target", -8)})
    assert probe.key_of(obj, False) == probe.mask_words(body(0xFB000012), False, [])
    assert probe.key_of(obj, False) != probe.mask_words(body(0x0B000012), False, [])


def test_failed_other_is_no_evidence(tmp_path, capsys):
    directory = tmp_path / "docs/compiler-probes"
    directory.mkdir(parents=True)
    (directory / "example.c").write_text("/* func_02000000 main 0x02000000 */\n#ifdef OTHER\n#error broken\n#endif\n")
    f = probe.Func("func_02000000", "main", 0x02000000, 4, False)
    o = probe.ObjFunc(f.name, bytes(4), {})
    with patch.object(probe, "ROOT", tmp_path), patch.object(probe, "OLD", ["1.2/base"]), \
            patch.object(probe, "game"), patch.object(probe, "original_index", return_value={(0,): [f]}), \
            patch.object(probe, "object_functions", return_value={f.name: o}), \
            patch.object(probe, "compile_c", side_effect=[(b"object", ""), (b"", "deliberate failure")]):
        result = probe.probes()
        assert "OTHER: failed: deliberate failure" in capsys.readouterr().out
        assert result == 1


def test_map_reports_contradictions_and_missing_evidence():
    zero = dict.fromkeys(probe.ALL, 0)
    for counts, expected in [(zero, "no evidence"), (zero | {"1.2/b56": 5}, "contradiction"),
                             (zero | {"1.2/sp2": 1}, "contradiction")]:
        row = ("main", 0, 4, "example", 1, 0, 0, counts)
        with patch.object(probe, "table", return_value=[row]), contextlib.redirect_stdout(io.StringIO()) as output:
            probe.print_map({})
        fields = output.getvalue().splitlines()[-1].split("\t")
        assert fields[3:5] == ["unknown", expected], fields
