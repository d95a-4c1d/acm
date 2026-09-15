import subprocess
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parent
SOURCE = ROOT / "a.cpp"


class P1640MultiCaseTest(unittest.TestCase):
    def test_multiple_cases_in_one_input(self):
        """The current program should process every case if multi-test support is added."""
        test_input = """\
2
1 2
1 3
1
1 1
"""
        expected = "2\n1\n"

        with tempfile.TemporaryDirectory() as tmp:
            binary = Path(tmp) / "p1640"
            subprocess.run(
                ["g++", "-std=c++23", "-O2", str(SOURCE), "-o", str(binary)],
                check=True,
            )
            result = subprocess.run(
                [str(binary)], input=test_input, text=True,
                capture_output=True, check=True,
            )

        self.assertEqual(result.stdout, expected)


if __name__ == "__main__":
    unittest.main()
