#!/usr/bin/env python3
"""Verify ASTRM header layouts and bit packing with the game's SN EE compiler."""
from pathlib import Path
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
WIBO = '/opt/wibo-1.2.0'
COMPILER = '/opt/ee-gcc2.95.3-136/bin/ee-gcc.exe'
ASSEMBLER = '/opt/ee-gcc2.95.3-136/lib/gcc-lib/ee/2.95.3/Ps2EeAs.exe'
HEADERS = ('astrm/ee/src/astrm.h', 'astrm/ee/src/gadgetcache.h')
LAYOUTS = {
	'astrmCallback_t': (0x1c, {'fn_complete': 0x00, 'p_cb_data': 0x04, 'p_instance': 0x0c, 'handle': 0x10, 'pad32_0': 0x14}),
	'astrmFlags_t': (0x04, {}),
	'astrmManager_t': (0x14, {'num_streams': 0x00, 'Flags': 0x04, 'core_status': 0x08, 'streams_used': 0x10}),
	'gadgetCacheSlot_t': (0x10, {'unload_timer': 0x04, 'pad32_0': 0x08}),
	'gadgetCacheMgr_t': (0x44, {'load_requests': 0x04, 'pad32_0': 0x08, 'cache_slots': 0x14}),
	'gadgetWadEntry_t': (0x0c, {'moby_class': 0x00, 'sram': 0x04}),
	'gadgetwad_t': (0x248, {'hsize': 0x00, 'sector': 0x04, 'gadgets': 0x08}),
	'streamDevice_e': (0x04, {}),
	'streamHost_t': (0x50, {'offset': 0x00, 'handle': 0x04, 'pad32_1_0': 0x08, 'filename': 0x10}),
	'streamCdDvd_t': (0x50, {'lsn': 0x00, 'offset': 0x04, 'pad32_2_0': 0x08, 'pad32_2_1': 0x10}),
	'streamFileDesc_t': (0x60, {'device': 0x00, 'pad32_0': 0x04, 'Host': 0x10, 'CdDvd': 0x10}),
	'gadgetCacheInitParams_t': (0x80, {'file_desc': 0x00, 'file_length': 0x60, 'buffer_handle': 0x64, 'gadget_reserved_size': 0x68, 'gadget_wad_address': 0x6c, 'num_slots': 0x70, 'pad32_0': 0x74}),
}


def run(command):
	result = subprocess.run(command, cwd=ROOT, text=True, capture_output=True)
	if result.returncode:
		raise RuntimeError(' '.join(command) + '\n' + result.stdout + result.stderr)


def compile_object(source, output):
	assembly = output.with_suffix('.s')
	run([WIBO, COMPILER, '-x', 'c++', '-S', '-G8', '-O2', '-g', '-fopt-stack',
		'-mno-check-zero-division', '-fno-exceptions', '-mvu0-use-vf0-vf31',
		'-I' + str(ROOT / 'code/include'), '-I' + str(ROOT / 'code/game'),
		'-I' + str(ROOT / 'code'), str(source), '-o', str(assembly)])
	run([WIBO, ASSEMBLER, '-G8', '-o', str(output), str(assembly)])


def section_bytes(obj, name):
	data = obj.read_bytes()
	assert data[:6] == b'\x7fELF\x01\x01', 'expected little-endian ELF32'
	shoff = struct.unpack_from('<I', data, 0x20)[0]
	stride, count, names = struct.unpack_from('<HHH', data, 0x2e)
	headers = [struct.unpack_from('<10I', data, shoff + i * stride) for i in range(count)]
	strings = data[headers[names][4]:headers[names][4] + headers[names][5]]
	for header in headers:
		label = strings[header[0]:].split(b'\0', 1)[0].decode()
		if label == name:
			return data[header[4]:header[4] + header[5]]
	raise AssertionError('missing probe section ' + name)


def check_section(obj, name, expected):
	actual = section_bytes(obj, name)
	assert actual[:len(expected)] == expected, name + ': compiled layout/packing differs'
	padding = actual[len(expected):]
	assert len(padding) < 16 and not any(padding), name + ': unexpected data after probe'


def main():
	checks = [('sizeof(void *)', 4), ('sizeof(u64)', 8), ('sizeof(s64)', 8),
		('sizeof(astrmSoundCompleteProc_t)', 4), ('sizeof(datablock)', 8)]
	for name, (size, fields) in LAYOUTS.items():
		checks.append(('sizeof(%s)' % name, size))
		for member, offset in fields.items():
			checks.append(('(u32)&((%s *)0)->%s' % (name, member), offset))
	lines = ['#include "%s"' % header for header in HEADERS]
	lines += ['u32 layout_values[] __attribute__((section(".layout_values"))) = {']
	lines += ['\t%s,' % expression for expression, _ in checks]
	lines += ['};']
	callback_vectors = [(0, 0, 0), (1, 0, 0), (0, 1, 0), (0, 2, 0), (1, 3, 0x1fffffff)]
	lines += ['astrmCallback_t callback_vectors[] __attribute__((section(".layout_callbacks"))) = {']
	lines += ['\t{0, 0, %d, %d, %d, 0, 0, {0, 0}},' % vector for vector in callback_vectors]
	lines += ['};']
	flag_vectors = [(0, 0), (1, 0), (0, 1), (1, 0x7fffffff)]
	lines += ['astrmFlags_t flag_vectors[] __attribute__((section(".layout_flags"))) = {']
	lines += ['\t{%d, %d},' % vector for vector in flag_vectors]
	lines += ['};']
	slot_vectors = [(0, 0, 0, 0), (1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0),
		(0, 0, 0, 1), (-128, -8, -32768, -8), (127, 7, 32767, 7), (-1, -1, -1, -1)]
	lines += ['gadgetCacheSlot_t slot_vectors[] __attribute__((section(".layout_slots"))) = {']
	lines += ['\t{%d, %d, %d, %d, 0, {0, 0}},' % vector for vector in slot_vectors]
	lines += ['};']
	lines += ['gadgetCacheMgr_t manager_vectors[] __attribute__((section(".layout_managers"))) = {']
	lines += ['\t{%d, %d, {0, 0}, {0, 0, 0}, {{0}, {0}, {0}}},' % vector for vector in flag_vectors]
	lines += ['};']
	with tempfile.TemporaryDirectory(prefix='astrm-layouts-') as directory:
		tmp = Path(directory)
		source = tmp / 'layouts.cpp'
		obj = tmp / 'layouts.o'
		source.write_text('\n'.join(lines) + '\n')
		compile_object(source, obj)
		check_section(obj, '.layout_values', b''.join(struct.pack('<I', value) for _, value in checks))
		check_section(obj, '.layout_callbacks', b''.join(struct.pack('<7I', 0, 0, used | stage << 1 | pad << 3, 0, 0, 0, 0) for used, stage, pad in callback_vectors))
		check_section(obj, '.layout_flags', b''.join(struct.pack('<I', used | pad << 1) for used, pad in flag_vectors))
		check_section(obj, '.layout_slots', b''.join(struct.pack('<4I', (state & 0xff) | (index & 0xf) << 8 | (moby & 0xffff) << 12 | (player & 0xf) << 28, 0, 0, 0) for state, index, moby, player in slot_vectors))
		check_section(obj, '.layout_managers', b''.join(struct.pack('<17I', used | pad << 1, *([0] * 16)) for used, pad in flag_vectors))
		for header in HEADERS:
			source.write_text('#include "%s"\n#include "%s"\n' % (header, header))
			compile_object(source, obj)
	print('PASS: %d SN EE size/offset/ABI checks across %d types; both headers include independently' % (len(checks), len(LAYOUTS)))
	print('PASS: 21 compiled bitfield packing vectors (callback, flags, signed cache slot, cache manager)')


if __name__ == '__main__':
	main()
