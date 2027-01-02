"""Legacy six-instruction loop compatibility for SN compiler assembly.

Input is compiler assembly only; no reference ELF, address map, function list,
or original instructions are consulted. Requires the pinned SN GNU assembler
with -EL -G8 -g. Unsupported loops are retained with diagnostics.
This is a compatibility profile, not the modern R5900 hardware erratum fix.
"""
import argparse
import re
from pathlib import Path

BRANCHES = {'b', 'beq', 'bne', 'beqz', 'bnez', 'bgez', 'bltz', 'bgtz', 'blez'}
REG_NAMES = dict(zip(('zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra').split(), range(32)))
REG_NAMES['s8'] = 30

def reg(s):
    if not s.startswith('$'):
        return None
    s = s[1:]
    if s.isdigit() and 0 <= int(s) < 32:
        return int(s)
    return REG_NAMES.get(s)

def number(s):
    try:
        return int(s, 0)
    except ValueError:
        return None

LIKELY_BRANCHES = {'beql', 'bnel', 'beqzl', 'bnezl', 'bgezl', 'bltzl', 'bgtzl', 'blezl'}

GAME_MODE = False

MEMORY_OPS = {'lb', 'lbu', 'lh', 'lhu', 'lw', 'lwu', 'ld', 'sb', 'sh', 'sw', 'sd', 'lwc1', 'swc1', 'l.s', 's.s'}

def single_word(op, args, small_symbols=()):
    a = [x.strip() for x in args.split(',')] if args else []
    if op in {'lb', 'lbu', 'lh', 'lhu', 'lw', 'lwu', 'ld', 'sb', 'sh', 'sw', 'sd'} or (GAME_MODE and op in {'lq', 'sq'}):
        if len(a) != 2 or reg(a[0]) is None:
            return False
        memory = re.fullmatch(r'(-?(?:0x[0-9a-fA-F]+|[0-9]+))\((\$[a-zA-Z0-9]+)\)', a[1])
        # An explicit LO16 relocation uses the displacement of this instruction.
        # Bare symbols may expand into multiple instructions.
        if GAME_MODE:
            low = re.fullmatch(r'%lo\([a-zA-Z_][a-zA-Z_0-9]*\)\((\$[a-zA-Z0-9]+)\)', a[1])
            if low:
                return reg(low[1]) is not None
        if memory:
            return reg(memory[2]) is not None and -32768 <= number(memory[1]) <= 32767
        return a[1] in small_symbols
    if GAME_MODE and op in {'lwc1', 'swc1', 'l.s', 's.s'}:
        if len(a) != 2 or not re.fullmatch(r'\$f([0-9]|[12][0-9]|3[01])', a[0]):
            return False
        memory = re.fullmatch(r'(-?(?:0x[0-9a-fA-F]+|[0-9]+))\((\$[a-zA-Z0-9]+)\)', a[1])
        if memory:
            return reg(memory[2]) is not None and -32768 <= number(memory[1]) <= 32767
        return a[1] in small_symbols
    if GAME_MODE and op in {'add.s', 'sub.s', 'mul.s', 'mov.s', 'neg.s', 'abs.s'}:
        return bool(a) and all(re.fullmatch(r'\$f([0-9]|[12][0-9]|3[01])', x) for x in a)
    if op == 'nop':
        return not a
    if GAME_MODE and op in {'movn', 'movz'}:
        return len(a) == 3 and all(reg(x) is not None for x in a)
    if op == 'move':
        return len(a) == 2 and all(reg(x) is not None for x in a)
    if op == 'jal':
        return len(a) == 1 and bool(re.fullmatch(r'[A-Za-z_.$][\w.$]*', a[0]))
    if op in {'addu', 'subu', 'and', 'or', 'xor', 'slt', 'sltu'}:
        if len(a) != 3 or any(reg(x) is None for x in a[:2]):
            return False
        if reg(a[2]) is not None:
            return True
        n = number(a[2])
        if n is None:
            return False
        # The compiler uses addu for an addiu immediate. Subu negates it.
        if GAME_MODE and ((op in {'slt', 'sltu'} and -32768 <= n <= 32767) or (op in {'and', 'or', 'xor'} and 0 <= n <= 65535)):
            return True
        return (op == 'addu' and -32768 <= n <= 32767) or (op == 'subu' and -32768 <= -n <= 32767)
    if GAME_MODE and op == 'j' and a == ['$31']:
        return True
    if GAME_MODE and op == 'li' and len(a) == 2 and reg(a[0]) is not None and number(a[1]) is not None:
        n = number(a[1])
        if -32768 <= n <= 65535:
            return True
        if (n & 0xFFFF) == 0 and -32768 <= (n >> 16) <= 65535:
            return True
    if GAME_MODE and op in {'sll', 'srl', 'sra', 'dsll', 'dsrl', 'dsra', 'negu', 'not', 'daddu', 'dsubu', 'mult', 'lui'}:
        return True
    if GAME_MODE and op in {'lqc2', 'sqc2'}:
        # VU0 quadword loads and stores: one word for a register base (NAVG_LoadFile's path loop).
        return len(a) == 2 and bool(re.fullmatch(r'\$?vf([0-9]|[12][0-9]|3[01])', a[0])) and \
            bool(re.fullmatch(r'-?(?:0x[0-9a-fA-F]+|[0-9]+)\(\$[a-zA-Z0-9]+\)', a[1]))
    if GAME_MODE and re.fullmatch(r'v(?:add|sub|mul|madd|msub|max|mini|abs|move|mr32|ftoi[0-9]+|itof[0-9]+|opmula|opmsub)[a-z]*(?:\.[xyzw]+)?', op):
        # VU0 macro arithmetic on vf registers and ACC: always one word.
        return bool(a) and all(re.fullmatch(r'\$?vf([0-9]|[12][0-9]|3[01])[xyzw]?|ACC|\$ACC[xyzw]*', x) for x in a)
    if op in {'addiu', 'slti', 'sltiu', 'andi', 'ori', 'xori'}:
        if len(a) != 3 or any(reg(x) is None for x in a[:2]):
            return False
        if GAME_MODE and op == 'addiu' and re.fullmatch(r'%lo\([a-zA-Z_][a-zA-Z_0-9]*\)', a[2]):
            # InitOnce builds the reboot image address in the call delay slot.
            return True
        n = number(a[2])
        return n is not None and ((0 <= n <= 65535) if op in {'andi', 'ori', 'xori'} else (-32768 <= n <= 32767))
    return False

def branch_word(op, args):
    a = [x.strip() for x in args.split(',')]
    if not a or not re.fullmatch(r'[A-Za-z_.$][\w.$]*', a[-1]):
        return None
    if op == 'b' and len(a) == 1:
        return 0x10000000, a[-1]
    if op in {'beq', 'bne'} and len(a) == 3 and all(reg(x) is not None for x in a[:2]):
        return ((4 if op == 'beq' else 5) << 26) | (reg(a[0]) << 21) | (reg(a[1]) << 16), a[-1]
    if op in {'beql', 'bnel'} and len(a) == 3 and all(reg(x) is not None for x in a[:2]):
        return ((20 if op == 'beql' else 21) << 26) | (reg(a[0]) << 21) | (reg(a[1]) << 16), a[-1]
    if op in {'beqzl', 'bnezl', 'bgezl', 'bltzl', 'bgtzl', 'blezl'} and len(a) == 2 and reg(a[0]) is not None:
        base = {'beqzl': 20 << 26, 'bnezl': 21 << 26, 'bgezl': (1 << 26) | (3 << 16), 'bltzl': (1 << 26) | (2 << 16), 'bgtzl': 23 << 26, 'blezl': 22 << 26}[op]
        return base | (reg(a[0]) << 21), a[-1]
    if op in {'beqz', 'bnez', 'bgez', 'bltz', 'bgtz', 'blez'} and len(a) == 2 and reg(a[0]) is not None:
        base = {'beqz': 4 << 26, 'bnez': 5 << 26, 'bgez': (1 << 26) | (1 << 16), 'bltz': 1 << 26, 'bgtz': 7 << 26, 'blez': 6 << 26}[op]
        return base | (reg(a[0]) << 21), a[-1]
    return None

def adapt(source, likely=False):
    # The pinned GNU assembler uses -G8. Only sized externs without offsets
    # can be proven to expand to a single GP-relative memory instruction.
    extern_small = {name for name, size in re.findall(
        r'^\s*\.extern\s+([A-Za-z_.$][\w.$]*)\s*,\s*(\d+)\s*$', source, re.M)
        if 0 < int(size) <= 8}
    small_symbols = {name for name, size in re.findall(
        r'^\s*\.extern\s+([A-Za-z_.$][\w.$]*)\s*,\s*(\d+)\s*$', source, re.M)
        if 0 < int(size) <= 8}
    if GAME_MODE:
        cur = None
        for ln in source.splitlines():
            s = ln.strip()
            if s.startswith(('.section', '.text', '.data', '.bss', '.rdata', '.sdata')):
                cur = s
            m = re.fullmatch(r'([A-Za-z_.$][\w.$]*):', s)
            if m and cur and '.sdata' in cur:
                small_symbols.add(m[1])
    lines = source.splitlines()
    parsed = []
    # Inline asm (#APP ... #NO_APP) is hand-written code that retail never compiled: it gets no
    # legacy padding, but its short backward loops are emitted as fixed branch words so the
    # assembler's short-loop fix cannot insert nops either.
    in_app = []
    app = False
    for line in lines:
        t = line.strip()
        if t == '#APP':
            app = True
        elif t == '#NO_APP':
            app = False
        in_app.append(app)
    reorder = True
    section = 0
    labels = {}
    for i, line in enumerate(lines):
        s = line.split('#', 1)[0].strip()
        if s.startswith(('.section ', '.section\t', '.text', '.data', '.bss')):
            section += 1
        if re.fullmatch(r'\.set\s+noreorder', s):
            reorder = False
        elif re.fullmatch(r'\.set\s+reorder', s):
            reorder = True
        if s.endswith(':'):
            labels[(section, s[:-1])] = i
        parts = s.split(None, 1)
        parsed.append((s, parts[0] if parts else '', parts[1] if len(parts) > 1 else '', reorder, section))
    edits = {}
    diagnostics = []
    for i, (s, op, args, reorder, section) in enumerate(parsed):
        if op not in BRANCHES and not (likely and op in LIKELY_BRANCHES):
            continue
        if in_app[i]:
            encoded = branch_word(op, args) if op in BRANCHES or op in LIKELY_BRANCHES else None
            if encoded is None:
                continue
            word, target = encoded
            start = labels.get((section, target))
            if start is None or start >= i or not in_app[start]:
                continue
            branch = f'\t.word 0x{word:08x} | ((({target} - . - 4) / 4) & 0xffff)'
            edits[i] = ['\t.set noreorder', branch, '\tnop', '\t.set reorder'] if reorder else [branch]
            diagnostics.append(f'line {i+1}: {target}: inline asm loop kept as written')
            continue
        encoded = branch_word(op, args)
        if encoded is None:
            diagnostics.append(f'line {i+1}: unsupported branch operands; unchanged')
            continue
        word, target = encoded
        start = labels.get((section, target))
        if start is None or start >= i:
            continue
        count = 0
        reason = None
        for j in range(start+1, i):
            text, instr, operands, mode, _ = parsed[j]
            if not text or text.endswith(':') or re.fullmatch(r'\.set\s+(?:no)?(?:reorder|macro)', text):
                continue
            if GAME_MODE and text.startswith(('.stabn', '.stabs', '.p2align 2')):
                continue
            if GAME_MODE and (instr in BRANCHES or instr in LIKELY_BRANCHES):
                # in reorder mode the assembler appends a delay nop (it does not fill the slot)
                count += 1 + int(mode)
                continue
            if GAME_MODE and mode and instr in MEMORY_OPS and operands.split(',')[-1].strip() in extern_small:
                # The compiler writes its .extern lines after the code, so in macro mode the SN assembler
                # has not seen the size yet and expands the access to lui + the access (mode_sceneUnInit).
                # Only the delay slots of nomacro blocks become gp-relative.
                count += 2
                continue
            if not single_word(instr, operands, small_symbols):
                reason = f'unsupported instruction/directive {instr}'
                break
            # In reorder mode the assembler adds a delay slot to a return,
            # just as it does to a call. Only game mode accepts j $31 here.
            implicit_delay = mode and (instr == 'jal' or (GAME_MODE and instr == 'j' and operands.strip() == '$31'))
            count += 1 + int(implicit_delay)
        if reason is None and not reorder:
            # An explicit delay instruction must exist and be exactly one word.
            j = i+1
            while j < len(parsed) and (not parsed[j][0] or re.fullmatch(r'\.set\s+(?:no)?macro', parsed[j][0])):
                j += 1
            if j >= len(parsed) or parsed[j][4] != section or parsed[j][3] or not single_word(parsed[j][1], parsed[j][2], small_symbols) or parsed[j][1] == 'jal':
                reason = 'unproven explicit branch delay instruction'
        if reason is not None:
            diagnostics.append(f'line {i+1}: {target}: {reason}; unchanged')
            continue
        count += 2  # branch itself and its explicit or assembler-generated delay
        if count > 6:
            continue
        padding = 6-count
        prefix = ['\tnop'] * padding
        # The label-relative expression is assembled from compiler control flow.
        # It prevents GNU as from silently changing a six-word legacy loop to seven.
        branch = f'\t.word 0x{word:08x} | ((({target} - . - 4) / 4) & 0xffff)'
        if reorder:
            edits[i] = prefix + ['\t.set noreorder', branch, '\tnop', '\t.set reorder']
        else:
            edits[i] = prefix + [branch]
        diagnostics.append(f'line {i+1}: {target}: normalized {count} to 6 instructions')
    output = '\n'.join('\n'.join(edits.get(i, [line])) for i, line in enumerate(lines)) + '\n'
    return output, diagnostics

def repair_discard_stabs(source):
    """GAME_ASM_TAIL moves the compiler's unreachable epilogue into a discarded
    `.discard_game_*` section. With -g the compiler still closes the function with
    stabs such as `.stabs "",36,0,0,$LscopeN-func`, whose label difference now spans
    two sections and cannot be assembled. End such expressions at a label placed where
    the function's real code ends instead. Only debug records change; code does not."""
    lines = source.split('\n')
    out = []
    discard = None
    moved = {}
    for line in lines:
        s = line.split('#', 1)[0].strip()
        m = re.match(r'\.section\s+\.discard_game_(\w+)', s)
        if m:
            discard = '$Lgame_end_' + m[1]
            out.append(discard + ':')
        elif s.startswith(('.section', '.text', '.data', '.bss', '.rdata')):
            discard = None
        label = re.fullmatch(r'(\$?[A-Za-z_.][\w.$]*):', s)
        if label and discard:
            moved[label[1]] = discard
        out.append(line)
    if not moved:
        return source
    pattern = re.compile(r'(?<![\w.$])(' + '|'.join(re.escape(k) for k in moved) + r')(?=\s*-)')
    for i, line in enumerate(out):
        if line.lstrip().startswith(('.stabs', '.stabn')):
            out[i] = pattern.sub(lambda m: moved[m[1]], line)
    return '\n'.join(out)

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--verbose', action='store_true')
    parser.add_argument('--likely', action='store_true', help='also normalize branch-likely loops (game objects)')
    args = parser.parse_args()
    global GAME_MODE
    GAME_MODE = args.likely
    output, diagnostics = adapt(args.input.read_text(), args.likely)
    output = repair_discard_stabs(output)
    args.output.write_text(output)
    print('Legacy loop profile: %d short loops normalized' %
          sum('normalized ' in item for item in diagnostics))
    if args.verbose:
        for diagnostic in diagnostics:
            print(diagnostic)

if __name__ == '__main__':
    main()
