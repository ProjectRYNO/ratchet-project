"""SN C++ function-local static data retained in boot BSS."""
import unittest

from svo3_rodata_sections import rewrite


SOURCE = """\
.globl D_221914
.section .sdata,"aw",@progbits
D_221914:
 .word 0
.section .bss
.size __game_static_D_0030EA50_D_221914,32
__game_static_D_0030EA50_D_221914:
 .align 3
 .space 32
.previous
.section .sbss
.size _$tmp_0.193,4
_$tmp_0.193:
 .align 2
 .space 4
.previous
.section .game_example,"ax",@progbits
 lw $4,_$tmp_0.193
 lui $10,%hi(__game_static_D_0030EA50_D_221914)
 sw $9,_$tmp_0.193
 sw $9,%lo(__game_static_D_0030EA50_D_221914)($10)
 .stabs "ids:V1352",40,0,585,__game_static_D_0030EA50_D_221914
"""


class GameStaticStorage(unittest.TestCase):
    def test_retains_only_named_storage(self):
        out = rewrite(SOURCE)
        self.assertNotIn('.bss', out)
        self.assertNotIn('.sbss', out)
        self.assertNotIn('.stabs', out)
        self.assertIn(' lw $4,D_221914\n lui $10,%hi(D_0030EA50)\n'
                      ' sw $9,D_221914\n sw $9,%lo(D_0030EA50)($10)', out)
        self.assertEqual(out, rewrite(out))

    def test_ordinary_local_is_untouched(self):
        asm = SOURCE.replace('__game_static_D_0030EA50_D_221914', 'ids.192')
        self.assertEqual(asm, rewrite(asm))

    def test_unrecognized_storage_fails(self):
        for asm in (SOURCE.replace('.space 32', '.space 16'),
                    SOURCE.replace('.space 4', '.space 8'),
                    SOURCE.replace('.word 0', '.word 1'), SOURCE + SOURCE):
            with self.subTest(asm=asm):
                with self.assertRaises(ValueError):
                    rewrite(asm)


if __name__ == '__main__':
    unittest.main()
