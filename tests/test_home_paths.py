"""The offline check covers tracked files of any kind and keeps the path out of its report."""
import sys
from pathlib import Path
from unittest.mock import patch

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import check_home_paths as check  # noqa: E402


@pytest.mark.parametrize("prefix", ["/c/", "/cygdrive/c/", "//wsl$/Linux/",
                                    "\\\\wsl$\\Linux\\", "\\\\wsl.localhost\\Linux\\", "-I/"])
def test_shell_paths(prefix):
    folder = "Users" if prefix.endswith("c/") else "home"
    slash = prefix[-1]
    assert check.HOME.search((prefix + folder + slash + "sample").encode())


def test_placeholder_and_deleted_file(tmp_path):
    file = tmp_path / "notes"
    with patch.object(check, "ROOT", tmp_path), patch.object(check.subprocess, "check_output", return_value=b"notes\0"):
        file.write_bytes(b"C:/" + b"Users/<you>/src")
        assert check.main() == 0
        file.unlink()
        assert check.main() == 0


def test_home_paths(tmp_path):
    file = tmp_path / "notes with spaces.dat"
    with patch.object(check, "ROOT", tmp_path), patch.object(check.subprocess, "check_output", return_value=file.name.encode() + b"\0"):
        file.write_bytes(b"../gx/src\nhttps://example.org/users\n")
        assert check.main() == 0
        for prefix in ("C:/", "d:\\", "E:\\\\", "/", "/mnt/c/"):
            slash = prefix[2:] if "\\" in prefix else "/"
            path = prefix + "Users" + slash + "sample" + slash + "src"
            file.write_bytes(b"data\0\n" + path.encode())
            assert check.main() == 1, prefix
        for folder in ("home", "Users", "root"):
            file.write_bytes(("/" + folder + "/sample/src").encode())
            assert check.main() == 1, folder
