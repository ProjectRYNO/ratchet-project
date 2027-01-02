"""Synthetic loop-profile tests; optional assembly uses the pinned SN GNU as."""
import argparse
import io
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch
import sound_loop_compat as loop_profile
from sound_loop_compat import adapt, branch_word, single_word

ASSEMBLE = False
PREFIX = '.text\n.globl sample\nsample:\n'


class LoopProfileTests(unittest.TestCase):
    def transform(self, body):
        return adapt(PREFIX+body)[0]

    def unchanged(self, body):
        source = PREFIX+body
        output, _ = adapt(source)
        self.assertEqual(output, source)

    def test_game_call_delay_lo16(self):
        op = '$4,$16,%lo(image)'
        body = '.Lboot:\n.set noreorder\n jal reboot\n addiu ' + op + '\n.set reorder\n beq $2,$0,.Lboot\n'
        with patch.object(loop_profile, 'GAME_MODE', False):
            self.assertFalse(single_word('addiu', op))
        with patch.object(loop_profile, 'GAME_MODE', True):
            self.assertTrue(single_word('addiu', op))
            self.assertFalse(single_word('addiu', '$4,$16,%lo(image)+4'))
            self.assertFalse(single_word('ori', op))
            self.assertEqual(self.transform(body).count('\tnop\n'), 3)

    def test_game_lo16_delay_slot(self):
        operand = '$3,%lo(state)($16)'
        body = '.set noreorder\n.Lagain:\n addiu $2,$2,-1\n bgez $2,.Lagain\n sw ' + operand + '\n.set reorder\n'
        with patch.object(loop_profile, 'GAME_MODE', False):
            self.assertFalse(single_word('sw', operand))
            self.unchanged(body)
        with patch.object(loop_profile, 'GAME_MODE', True):
            self.assertTrue(single_word('sw', operand))
            self.assertFalse(single_word('sw', '$3,%lo(state)($32)'))
            self.assertFalse(single_word('sw', '$3,%hi(state)($16)'))
            self.assertFalse(single_word('sw', '$3,state($16)'))
            output, _ = adapt(PREFIX + body, True)
            self.assertEqual(output.count('\tnop\n'), 3)
            self.assertEqual(output.count(operand), 1)

    def test_game_loop_after_return(self):
        # A backward branch can target an earlier return. The assembler
        # supplies the return delay slot only under .set reorder.
        tail = '.set noreorder\n blez $8,.Lreturn\n lui $2,47\n.set reorder\n'
        implicit = '.Lreturn:\n j $31\n.p2align 2\n.Lnext:\n' + tail
        explicit = '.set noreorder\n.Lreturn:\n j $31\n move $2,$4\n' + tail
        with patch.object(loop_profile, 'GAME_MODE', True):
            for body in (implicit, explicit):
                with self.subTest(body=body):
                    output, _ = adapt(PREFIX + body, True)
                    self.assertEqual(output.count('\tnop\n'), 2)
                    self.assertIn('0x19000000', output)
                    self.assertIn('(.Lreturn - . - 4)', output)
        with patch.object(loop_profile, 'GAME_MODE', False):
            self.unchanged(implicit)

    def test_empty_loop(self):
        output = self.transform('.Lagain:\n b .Lagain\n')
        self.assertEqual(output.count('\tnop\n'), 5)
        self.assertIn('0x10000000', output)
        self.assertIn('(.Lagain - . - 4)', output)

    def test_conditional_explicit_delay_is_preserved(self):
        output = self.transform('.set noreorder\n.Lagain:\n bne $2,$3,.Lagain\n addiu $2,$2,-1\n.set reorder\n')
        self.assertIn('0x14430000', output)
        self.assertEqual(output.count('addiu $2,$2,-1'), 1)
        self.assertEqual(output.count('\tnop\n'), 4)

    def test_call_loop(self):
        output = self.transform('.Lagain:\n jal tick\n bnez $2,.Lagain\n')
        self.assertEqual(output.count('jal tick'), 1)
        self.assertEqual(output.count('\tnop\n'), 3)

    def test_sized_gp_delay(self):
        output = self.transform('.extern completion,4\n.Lagain:\n jal tick\n.set noreorder\n beq $2,$0,.Lagain\n lw $2,completion\n.set reorder\n')
        self.assertIn('0x10400000', output)
        self.assertEqual(output.count('lw $2,completion'), 1)

    def test_sufficient_length(self):
        self.unchanged('.Lagain:\n jal first\n jal second\n jal third\n bnez $2,.Lagain\n')

    def test_unknown_macro(self):
        self.unchanged('.Lagain:\n li $2,0x12345678\n bnez $2,.Lagain\n')

    def test_oversized_immediate(self):
        self.unchanged('.Lagain:\n addu $2,$2,65536\n bnez $2,.Lagain\n')

    def test_alignment_in_loop(self):
        self.unchanged('.Lagain:\n .p2align 4\n b .Lagain\n')

    def test_unknown_delay_macro(self):
        self.unchanged('.set noreorder\n.Lagain:\n bne $2,$3,.Lagain\n lw $2,unsized\n.set reorder\n')

    def test_branch_likely(self):
        self.unchanged('.Lagain:\n bnel $2,$3,.Lagain\n nop\n')

    def test_forward_branch(self):
        self.unchanged(' b .Lexit\n nop\n.Lexit:\n nop\n')

    def test_section_boundary(self):
        self.unchanged('.Lagain:\n.section .other,"ax"\n b .Lagain\n')

    def test_nested_branch_is_not_rewritten(self):
        self.unchanged('.Lagain:\n beqz $2,.Lexit\n b .Lagain\n.Lexit:\n nop\n')

    def test_rename_invariance(self):
        body = '.Lagain:\n jal tick\n bnez $2,.Lagain\n'
        self.assertEqual(self.transform(body).replace('.Lagain', '.Lrenamed'),
                         self.transform(body.replace('.Lagain', '.Lrenamed')))

    def test_idempotence(self):
        output = self.transform('.Lagain:\n jal tick\n bnez $2,.Lagain\n')
        self.assertEqual(adapt(output)[0], output)

    def test_operand_guards(self):
        self.assertFalse(single_word('lw', '$2,32768($3)'))
        self.assertFalse(single_word('subu', '$2,$2,-32768'))
        self.assertFalse(single_word('ori', '$2,$2,65536'))
        self.assertIsNone(branch_word('beq', '$2,100,.Lagain'))
        self.assertEqual(branch_word('bltz', '$s0,.Lagain')[0], 0x06000000)

    def test_game_conditional_move_delay(self):
        for op in ('movn', 'movz'):
            with self.subTest(op=op), patch.object(loop_profile, 'GAME_MODE', True):
                body = '.set noreorder\n.Lagain:\n lb $2,0($3)\n addiu $16,$16,-1\n addiu $3,$3,16\n bgez $16,.Lagain\n ' + op + ' $17,$19,$2\n.set reorder\n'
                output = self.transform(body)
                self.assertEqual(output.count('\tnop\n'), 1)
                self.assertIn('0x06010000', output)
                self.assertEqual(output.count(op + ' $17,$19,$2'), 1)
                self.assertEqual(adapt(output)[0], output)

    def test_game_conditional_move_body(self):
        for op in ('movn', 'movz'):
            with self.subTest(op=op), patch.object(loop_profile, 'GAME_MODE', True):
                output = self.transform('.Lagain:\n ' + op + ' $17,$19,$2\n bnez $16,.Lagain\n')
                self.assertEqual(output.count('\tnop\n'), 4)
                self.assertEqual(output.count(op + ' $17,$19,$2'), 1)
                self.assertIn('0x16000000', output)

    def test_game_conditional_move_operand_guards(self):
        for op in ('movn', 'movz'):
            with self.subTest(op=op), patch.object(loop_profile, 'GAME_MODE', True):
                self.assertTrue(single_word(op, '$17,$19,$2'))
                self.assertTrue(single_word(op, '$s1,$s3,$v0'))
                for operands in ('$17,$19,1', '$17,$19', '$17,$19,$2,$3', '$32,$19,$2', '$f1,$19,$2', '$17,$f1,$2', '$17,$19,$f1'):
                    self.assertFalse(single_word(op, operands), operands)
                self.unchanged('.set noreorder\n.Lagain:\n bnez $16,.Lagain\n ' + op + ' $17,$19,1\n.set reorder\n')

    def test_sound_conditional_move_remains_unsupported(self):
        for op in ('movn', 'movz'):
            with self.subTest(op=op), patch.object(loop_profile, 'GAME_MODE', False):
                self.assertFalse(single_word(op, '$17,$19,$2'))
                self.unchanged('.set noreorder\n.Lagain:\n bnez $16,.Lagain\n ' + op + ' $17,$19,$2\n.set reorder\n')

    def test_assembled_game_conditional_move_vectors(self):
        if not ASSEMBLE:
            self.skipTest('use --assemble in the build container for SN assembler vectors')
        from elftools.elf.elffile import ELFFile
        with tempfile.TemporaryDirectory(prefix='game-move-loops-') as directory:
            source, obj = Path(directory)/'fixture.s', Path(directory)/'fixture.o'
            for op, last_word in (('movn', 0x0262880b), ('movz', 0x0262880a)):
                with self.subTest(op=op), patch.object(loop_profile, 'GAME_MODE', True):
                    body = '.set noreorder\n.Lagain:\n lb $2,0($3)\n addiu $16,$16,-1\n addiu $3,$3,16\n bgez $16,.Lagain\n ' + op + ' $17,$19,$2\n.set reorder\n'
                    source.write_text(self.transform(body))
                    subprocess.run(['/opt/wibo-1.2.0', '/opt/ee-gcc2.95.3-136/lib/gcc-lib/ee/2.95.3/Ps2EeAs.exe',
                                    '-G8', str(source), '-o', str(obj)], check=True, capture_output=True)
                    elf = ELFFile(io.BytesIO(obj.read_bytes()))
                    data = elf.get_section_by_name('.text').data()
                    expected = [0x80620000, 0x2610ffff, 0x24630010, 0, 0x0601fffb, last_word]
                    self.assertEqual(data[:24], b''.join(w.to_bytes(4, 'little') for w in expected))
                    self.assertFalse(any(data[24:]), 'unexpected extra instructions')

    def test_assembled_vectors(self):
        if not ASSEMBLE:
            self.skipTest('use --assemble in the build container for SN assembler vectors')
        from elftools.elf.elffile import ELFFile
        vectors = [
            ('.Lagain:\n addiu $2,$2,-1\n addiu $3,$3,1\n addiu $4,$4,1\n addiu $5,$5,1\n bnez $2,.Lagain\n', [0x2442ffff,0x24630001,0x24840001,0x24a50001,0x1440fffb,0]),
            ('.Lagain:\n b .Lagain\n', [0,0,0,0,0x1000fffb,0]),
            ('.set noreorder\n.Lagain:\n bne $2,$3,.Lagain\n addiu $2,$2,-1\n.set reorder\n', [0,0,0,0,0x1443fffb,0x2442ffff]),
            ('.Lagain:\n jal tick\n bnez $2,.Lagain\n', [0x0c000000,0,0,0,0x1440fffb,0]),
            ('.extern completion,4\n.Lagain:\n jal tick\n.set noreorder\n beq $2,$0,.Lagain\n lw $2,completion\n.set reorder\n', [0x0c000000,0,0,0,0x1040fffb,0x8f820000]),
        ]
        with tempfile.TemporaryDirectory(prefix='sound-loops-') as directory:
            source, obj = Path(directory)/'fixture.s', Path(directory)/'fixture.o'
            for body, expected in vectors:
                with self.subTest(body=body):
                    source.write_text(self.transform(body))
                    subprocess.run(['/opt/wibo-1.2.0', '/opt/ee-gcc2.95.3-136/lib/gcc-lib/ee/2.95.3/as.exe',
                                    '-EL', '-G8', '-g', str(source), '-o', str(obj)], check=True, capture_output=True)
                    elf = ELFFile(io.BytesIO(obj.read_bytes()))
                    data = elf.get_section_by_name('.text').data()
                    self.assertEqual(data[:24], b''.join(w.to_bytes(4, 'little') for w in expected))
                    self.assertFalse(any(data[24:]), 'unexpected extra instructions')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--assemble', action='store_true')
    args = parser.parse_args()
    ASSEMBLE = args.assemble
    unittest.main(argv=[__file__])
