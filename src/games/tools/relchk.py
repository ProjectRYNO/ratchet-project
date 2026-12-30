#!/usr/bin/env python3
"""relchk.py STAGING.{c,cpp} FUNC [FUNC...] [-v] : check the relocated symbols of functions against retail.

game_test.py masks relocated fields, so two stores of the same value to different globals (or a
call to the wrong function) still compare EXACT. This compiles and assembles the source exactly as
game_test.py does, then checks the symbol of every relocation in .game_FUNC against the symbol that
the retail .s names at the same word (%hi/%lo/%gp_rel operands, jal/j targets).

Symbols are compared by name, or by address when the names differ (D_xxxxxx labels and the config
symbol files), so an alias of the same address passes. Relocations against our own sections
(string literals, jump tables, local .L labels) are only checked for presence.

Several FUNCs share one compile. Each prints one status line, `RELCHK PASS|FAIL|ERROR FUNC: ...`.
Run in the container. Exit 0 = every relocation matches, 1 = mismatch, 2 = could not check (the
worst result over all FUNCs).
"""
import os, re, subprocess, sys, tempfile

TOOLS = '/ProjectRYNO/tools'

def load_game_test():
	# Reuse game_test.py's flags and retail-asm reader (merged slots, GASM) without running its main().
	src = open(TOOLS + '/game_test.py').read()
	src = re.sub(r'\nmain\(\)\s*$', '\n', src)
	ns = {'__name__': 'game_test_lib', '__file__': TOOLS + '/game_test.py'}
	exec(compile(src, TOOLS + '/game_test.py', 'exec'), ns)
	return ns

def sh(cmd):
	return subprocess.run(cmd, shell=True, capture_output=True, text=True)

_addrs = None

def address(name):
	global _addrs
	if _addrs is None:
		_addrs = {}
		cfg = '/ProjectRYNO/dl/config'
		for fn in os.listdir(cfg):
			if not fn.endswith('.txt'):
				continue
			for m in re.finditer(r'^\s*([A-Za-z_][\w.$]*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;', open(os.path.join(cfg, fn), errors='replace').read(), re.M):
				_addrs.setdefault(m[1], int(m[2], 16))
	if name in _addrs:
		return _addrs[name]
	m = re.match(r'^(?:D|func|jtbl|FUN|DAT)_([0-9A-Fa-f]+)$', name)
	if m:
		return int(m[1], 16)
	return None

def split_off(expr):
	# "sym + 0x10" / "sym+16" / "sym" -> (sym, offset)
	m = re.match(r'^\s*([A-Za-z_.$][\w.$]*)\s*(?:([+-])\s*(0x[0-9A-Fa-f]+|\d+))?\s*$', expr)
	if not m:
		return expr.strip(), 0
	off = int(m[3], 0) if m[3] else 0
	return m[1], -off if m[2] == '-' else off

def retail_refs(text):
	# symbol referenced by one retail instruction line, or None
	m = re.search(r'%(?:hi|lo|gp_rel)\(([^()]+)\)', text)
	if m:
		return split_off(m[1])
	m = re.match(r'^(?:jal|j)\s+([A-Za-z_.$][\w.$]*)\s*$', text)
	if m:
		return m[1], 0
	return None

def same(tsym, toff, osym):
	if tsym == osym:
		return True
	ta, oa = address(tsym), address(osym)
	return ta is not None and oa is not None and (ta == oa or ta + toff == oa)

def compile_obj(gt, src, d):
	# Same pipeline as game_test.py: gcc -S, rodata sections, loop compat, assemble. Returns an error or None.
	extra = re.findall(r'^// GAME_EXTRA_FLAGS: (.*)$', open(src, errors='replace').read(), re.M)
	extra = ' '.join(x.strip() for x in extra)
	stackargs = '@stackargs' in extra.split()
	extra = ' '.join(x for x in extra.split() if x != '@stackargs')
	language = 'c' if src.endswith('.c') else 'c++'
	r = sh('cd /ProjectRYNO/dl && %s /opt/ee-gcc2.95.3-136/bin/ee-gcc.exe -x %s -S %s %s -DGTEST %s %s -o %s/a.s' % (gt['W'], language, gt['FLAGS'], extra, gt['INC'], src, d))
	if r.returncode:
		return r.stderr[-1800:]
	if stackargs:
		r = sh('python3 %s/stack_args.py %s/a.s %s/a.s' % (TOOLS, d, d))
		if r.returncode:
			return r.stderr[-1800:]
	sh('python3 %s/svo3_rodata_sections.py %s/a.s' % (TOOLS, d))
	if os.environ.get('GAME_LOOP', '1') == '1':
		sh('python3 %s/sound_loop_compat.py --likely %s/a.s %s/b.s' % (TOOLS, d, d))
	else:
		sh('cp %s/a.s %s/b.s' % (d, d))
	AS = gt['AS']
	run = gt['W'] if AS.endswith('.exe') else 'LD_PRELOAD=/opt/ee-gcc2.96/ee296_statshim.so'
	r = sh('cd /ProjectRYNO/dl && %s %s %s -I/ProjectRYNO/dl/code/include -o %s/a.o %s/b.s' % (run, AS, gt['AS_FLAGS'], d, d))
	if r.returncode:
		return r.stderr[-1200:]
	return None

def check(gt, obj, heads, src, fn, verbose):
	# 0 = match, 1 = mismatch, 2 = cannot check. Prints one RELCHK status line first.
	ret = gt['retail'](fn)
	if ret is None:
		print('RELCHK ERROR %s: no retail asm' % fn)
		return 2
	tgt, path = ret
	sec = '.game_' + fn
	if sec not in heads:
		print('RELCHK ERROR %s: section %s not found in %s' % (fn, sec, os.path.basename(src)))
		return 2
	ours = {}
	for line in sh('mips-linux-gnu-objdump -r -j %s %s' % (sec, obj)).stdout.splitlines():
		m = re.match(r'([0-9a-f]{8}) (R_MIPS_\w+)\s+(\S+)', line)
		if m:
			ours[int(m[1], 16) // 4] = (m[2], split_off(m[3])[0])
	bad = []
	checked = 0
	for i, (_, text) in enumerate(tgt):
		t = retail_refs(text)
		o = ours.get(i)
		if t is None and o is None:
			continue
		checked += 1
		if t is None:
			bad.append((i, '(none)', o[1]))
		elif o is None:
			if not t[0].startswith('.L'):
				bad.append((i, t[0], '(none)'))
		elif o[1].startswith('.') or t[0].startswith('.L'):
			pass  # own section / local label: presence is all we can check
		elif not same(t[0], t[1], o[1]):
			bad.append((i, t[0] + ('+0x%x' % t[1] if t[1] else ''), o[1]))
	for i in sorted(o for o in ours if o >= len(tgt)):
		bad.append((i, '(past end)', ours[i][1]))
	if bad:
		print('RELCHK FAIL %s: %d of %d relocations differ' % (fn, len(bad), checked))
		for i, a, b in bad[:20]:
			print('  0x%04x retail %-32s ours %s' % (i * 4, a, b))
		return 1
	print('RELCHK PASS %s: %d relocations match' % (fn, checked))
	if verbose:
		for i in sorted(ours):
			print('  0x%04x %s' % (i * 4, ours[i][1]))
	return 0

def main():
	args = [a for a in sys.argv[1:] if not a.startswith('-')]
	verbose = '-v' in sys.argv
	if len(args) < 2:
		print(__doc__.strip().split(chr(10))[0])
		return 2
	src, fns = os.path.abspath(args[0]), args[1:]
	gt = load_game_test()
	d = tempfile.mkdtemp(prefix='rc')
	try:
		err = compile_obj(gt, src, d)
		if err is not None:
			print(err)
			for fn in fns:
				print('RELCHK ERROR %s: %s does not compile' % (fn, os.path.basename(src)))
			return 2
		obj = d + '/a.o'
		heads = re.findall(r'^\s*\d+ (\S+)', sh('mips-linux-gnu-objdump -h %s' % obj).stdout, re.M)
		codes = [check(gt, obj, heads, src, fn, verbose) for fn in fns]
	finally:
		sh('rm -rf ' + d)
	return max(codes)

try:
	code = main()
except Exception as e:
	print('relchk: %s: %s' % (type(e).__name__, e))
	code = 2
sys.exit(code)
