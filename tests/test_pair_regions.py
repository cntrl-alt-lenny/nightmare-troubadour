"""tools/pair_regions.py on made-up data: the game's files are not needed."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import pair_regions as pr


def test_align_keeps_the_order_and_skips_what_has_no_partner():
    def score(a, b):
        return 1.0 if a == b else 0.0
    assert pr.align(list("abcd"), list("xacd"), score) == [(0, 1), (2, 2), (3, 3)]
    assert pr.align([], ["a"], score) == []


def test_alike_needs_a_comparable_length():
    assert pr.alike([1, 2, 3, 4], [1, 2, 3, 4]) == 1.0
    assert pr.alike([1], [1, 2, 3, 4]) == 0.0
    assert pr.alike([], []) == 0.0
