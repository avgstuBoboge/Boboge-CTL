"""Run with python3 -m unittest discover -s tests (requires sh and GCC cpp)."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "build"))
from kactlprocessor import code_hash, prefix_hashes


class PrefixTest(unittest.TestCase):
    def test_printed_codes_match_shell(self):
        lines = ["#define N 7", "int x = N;", "", "// skip", r"    char c = '\n';", "\tx++;"]
        expected = prefix_hashes(lines, "hash-cpp")
        self.assertTrue(all(len(h) == 2 for h in expected))
        self.assertEqual(expected[1:4], [expected[1]] * 3)
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "no final newline.cpp"
            path.write_bytes("\n".join(lines).encode())
            cmd = ["sh", "hash-line.sh", "hash-cpp.sh", str(path)]
            cwd = ROOT / "content" / "contest"
            output = subprocess.check_output(cmd, cwd=cwd, text=True)
            self.assertEqual(output, "".join(f"{h} {s}\n" for h, s in zip(expected, lines)))

    def test_first_mismatch(self):
        lines = ["int x = 0;"] + ["x++;"] * 31
        expected = prefix_hashes(lines, "hash-cpp")
        lines[12] = "x--;"
        lines[19] = "x += 2;"
        lo, hi = 0, len(lines)
        while hi - lo > 1:
            mid = (lo + hi) // 2
            if code_hash("\n".join(lines[:mid]), "hash-cpp")[:2] == expected[mid - 1]:
                lo = mid
            else:
                hi = mid
        self.assertEqual(hi, 13)
