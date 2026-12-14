#!/usr/bin/env python3
"""Regression test: disasm.py and progress.py honour $EXE at runtime.

The tools are run (not grepped) with EXE pointing at a marker path. pefile and
capstone are replaced by stubs, so this needs neither package nor the game exe:
disasm.py's first pefile.PE(...) call records the path it was given and stops
the script, and progress.py's module-level EXE is read directly.

Run: python -m unittest tools/test_exe_env.py
"""
import importlib.util
import os
import runpy
import sys
import types
import unittest
from pathlib import Path
from unittest import mock

TOOLS = Path(__file__).resolve().parent
MARKER = "/nonexistent/lbtvg-test/marker.exe"


class _Stop(Exception):
    """Raised by the fake pefile.PE to end disasm.py right after the exe is opened."""


def _stub_modules(seen):
    pefile = types.ModuleType("pefile")

    class PE:
        def __init__(self, path, *args, **kwargs):
            seen.append(path)
            raise _Stop()

    pefile.PE = PE
    capstone = types.ModuleType("capstone")
    capstone.Cs = capstone.CS_ARCH_X86 = capstone.CS_MODE_32 = None
    return {"pefile": pefile, "capstone": capstone}


class ExeEnvTest(unittest.TestCase):
    def setUp(self):
        self._old = os.environ.get("EXE")
        os.environ["EXE"] = MARKER

    def tearDown(self):
        if self._old is None:
            os.environ.pop("EXE", None)
        else:
            os.environ["EXE"] = self._old

    def test_disasm_opens_exe_from_environment(self):
        seen = []
        with mock.patch.dict(sys.modules, _stub_modules(seen)):
            try:
                runpy.run_path(str(TOOLS / "disasm.py"), run_name="disasm_under_test")
            except _Stop:
                pass
        self.assertEqual(seen, [MARKER], "disasm.py does not read the exe path from $EXE")

    def test_progress_reads_exe_from_environment(self):
        spec = importlib.util.spec_from_file_location("progress_under_test", TOOLS / "progress.py")
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        self.assertEqual(module.EXE, Path(MARKER), "progress.py does not read the exe path from $EXE")


if __name__ == "__main__":
    unittest.main()
