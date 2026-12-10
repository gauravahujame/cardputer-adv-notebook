import pathlib
import subprocess
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class KeyboardNavigationTest(unittest.TestCase):
    def test_adv_arrow_mapping_and_same_count_key_changes(self):
        with tempfile.TemporaryDirectory() as temp:
            binary = pathlib.Path(temp) / "keyboard_navigation"
            subprocess.run([
                "c++", "-std=c++17", "-I", str(ROOT / "src"),
                str(ROOT / "tests" / "keyboard_navigation.cpp"), "-o", str(binary),
            ], check=True)
            subprocess.run([str(binary)], check=True)
