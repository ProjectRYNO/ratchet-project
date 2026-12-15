"""Tests for the ldr-first `uld` expansion."""
import unittest
from uld_order import convert


class UldOrderTests(unittest.TestCase):
    def test_offset(self):
        self.assertEqual(convert('\tuld\t$5,16($17)\n'), '\tldr\t$5,16($17)\n\tldl\t$5,23($17)\n')

    def test_no_offset(self):
        self.assertEqual(convert('\tuld\t$4,($2)\n'), '\tldr\t$4,0($2)\n\tldl\t$4,7($2)\n')

    def test_negative_offset(self):
        self.assertEqual(convert('\tuld\t$4,-8($sp)\n'), '\tldr\t$4,-8($sp)\n\tldl\t$4,-1($sp)\n')

    def test_other_lines_unchanged(self):
        source = '\tld\t$5,16($17)\n\tmove\t$4,$18\n'
        self.assertEqual(convert(source), source)

    def test_rt_equals_base_rejected(self):
        with self.assertRaises(ValueError):
            convert('\tuld\t$5,0($5)\n')

    def test_symbolic_offset_rejected(self):
        with self.assertRaises(ValueError):
            convert('\tuld\t$5,%lo(sym)($5)\n')


if __name__ == '__main__':
    unittest.main()
