"""A pytest plugin for tools/gate3.py: write down the id of every test.

With `--collect-only` it writes the ids that were collected, otherwise the ids of the tests that
came to an end. gate3.py compares the two, so a test that no process ran fails the gate.
"""
from __future__ import annotations

import os
from pathlib import Path

VARIABLE = "GATE3_IDS"
_IDS: list[str] = []


def pytest_collection_finish(session) -> None:
    if session.config.option.collectonly:
        _IDS.extend(item.nodeid for item in session.items)


def pytest_runtest_logfinish(nodeid: str) -> None:
    _IDS.append(nodeid)


def pytest_sessionfinish() -> None:
    Path(os.environ[VARIABLE]).write_text("".join(f"{i}\n" for i in _IDS), encoding="utf-8")
