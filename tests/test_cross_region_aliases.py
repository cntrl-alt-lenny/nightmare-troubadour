"""Tests for the generated cross-region data-alias fallback guard."""

from __future__ import annotations

import re
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from cross_region_aliases import (  # noqa: E402
    derive_aliases,
    load_entries,
)
import port_to_region  # noqa: E402
from port_to_region import (  # noqa: E402
    Resolution,
    SymbolRef,
    resolve_symbol,
)


BLOCKED = ("main", 0x02102C64)


@mock.patch.object(port_to_region, "CROSS_REGION_ALIAS_ADDRESSES", frozenset({BLOCKED}))
class CrossRegionAliasGuardTests(unittest.TestCase):
    def test_committed_blocklist_matches_reproducible_derivation(self):
        self.assertEqual(load_entries(), derive_aliases(ROOT))

    def test_derivation_finds_an_address_that_means_another_object(self):
        with tempfile.TemporaryDirectory() as tmp:
            for region, second in (("eur", 0x02100010), ("usa", 0x02100020), ("jpn", 0x02100020)):
                arm9 = Path(tmp) / "config" / region / "arm9"
                arm9.mkdir(parents=True)
                (arm9 / "symbols.txt").write_text(
                    "gFirst kind:bss addr:0x02100000\n"
                    f"gSecond kind:bss addr:{second:#010x}\n"
                    "gThird kind:bss addr:0x02100040\n", encoding="utf-8")
                (arm9 / "delinks.txt").write_text(
                    "    .bss start:0x02100000 end:0x02100080 kind:bss align:32\n\n"
                    "src/main/data.s:\n    .bss start:0x02100000 end:0x02100080\n", encoding="utf-8")
            derived = derive_aliases(Path(tmp))
        _assert_alias_shape(derived)
        self.assertEqual([row["name"] for row in derived], ["gFirst"])

    def test_alias_shape_rejects_empty_snapshot(self):
        with self.assertRaises(AssertionError):
            _assert_alias_shape([])

    def test_blocked_exact_address_fallback_refuses_loudly(self):
        module, address = BLOCKED
        ref = SymbolRef(
            text=f"data_{address:08x}", kind="data", module=module, addr=address,
        )
        result = resolve_symbol(
            ref, "usa", {}, {},
            {module: {address: "wrong_target_object"}},
            find_siblings_fn=None,
        )
        self.assertEqual(result, Resolution(
            eur_ref=ref,
            target_name=None,
            confidence="NONE",
            notes=f"refused: cross-region alias at 0x{address:08x}",
        ))

    def test_primary_reloc_pairing_bypasses_blocklist(self):
        module, address = BLOCKED
        mapped_address = address + 0x10
        ref = SymbolRef(
            text=f"data_{address:08x}", kind="data", module=module, addr=address,
        )
        result = resolve_symbol(
            ref, "usa", {}, {},
            {module: {mapped_address: "reloc_paired_object"}},
            find_siblings_fn=None,
            data_addr_map={(module, address): (module, mapped_address)},
        )
        self.assertEqual(result.confidence, "EXACT_ADDR")
        self.assertEqual(result.target_name, "reloc_paired_object")
        self.assertIn("parallel-reloc map", result.notes)

    def test_blocked_d3_fallback_refuses_before_shift_resolution(self):
        module, address = BLOCKED
        ref = SymbolRef(
            text=f"data_{address:08x}", kind="data", module=module, addr=address,
        )
        result = resolve_symbol(
            ref, "usa", {}, {},
            {module: {address + 0x10: "would_be_wrong_d3_object"}},
            find_siblings_fn=None,
            data_addr_map={
                (module, 0x1000): (module, 0x1010),
                (module, 0x2000): (module, 0x2010),
            },
        )
        self.assertEqual(result.confidence, "NONE")
        self.assertEqual(
            result.notes,
            f"refused: cross-region alias at 0x{address:08x}",
        )


def _assert_alias_shape(rows):
    required = {"module", "name", "addr"}
    assert rows
    assert all(
        required <= row.keys()
        and row["module"]
        and row["name"]
        and re.fullmatch(r"0x[0-9a-f]{8}", row["addr"], re.IGNORECASE)
        for row in rows
    )


if __name__ == "__main__":
    unittest.main()
