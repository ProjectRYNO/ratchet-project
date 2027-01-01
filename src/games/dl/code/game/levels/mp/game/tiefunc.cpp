// Level image mp, .text piece game/tiefunc at 0x00592a60 (0x5130 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "types.h"
// Wait loops for scratchpad DMA (D22 hand-written assembly). Each spins while CHCR.STR (0x100) is set,
// reading CHCR at base - 0x3000 (fromSPR, 0x1000d000) or base - 0x2c00 (toSPR, 0x1000d400), and returns with
// $31 set to 0x70000000 (the scratchpad base).
void tieWaitFromSpr(u32 *pDmaBase) __asm__("func_00593D64");
void tieWaitToSpr(u32 *pDmaBase) __asm__("func_00595118");
void tieWaitFromSprB(u32 *pDmaBase) __asm__("func_00595140");
void tieWaitToSprB(u32 *pDmaBase) __asm__("func_00595BA4");
void tieWaitFromSprC(u32 *pDmaBase) __asm__("func_00595BCC");
void tieWaitToSprC(u32 *pDmaBase) __asm__("func_005979F0");

SAME_AS_BOOT(ResetTieLightingCache, ResetTieLightingCache);
SHARED(func_00592BA8, func_00592BA8);
SHARED(func_00592C00, func_00592C00);
SHARED(func_00592CA0, func_00592CA0);
SHARED(func_00592D28, func_00592D28);
SHARED(func_00592D98, func_00592D98);
SHARED(func_00592E10, func_00592E10);
GAME_SECTION(func_00593D64) void tieWaitFromSpr(u32 *pDmaBase)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $1, -0x3000($4)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tandi $1, $1, 0x100\n"
		"\tnop\n"
		"\tbnez $1, func_00593D64\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tlui $31, (0x70000000 >> 16)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_00593D64) : : : "memory");
}

SHARED(func_00593D90, func_00593D90);
SHARED(func_00594688, func_00594688);
GAME_SECTION(func_00595118) void tieWaitToSpr(u32 *pDmaBase)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $1, -0x2c00($4)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tandi $1, $1, 0x100\n"
		"\tnop\n"
		"\tbnez $1, func_00595118\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tlui $31, (0x70000000 >> 16)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_00595118) : : : "memory");
}

GAME_SECTION(func_00595140) void tieWaitFromSprB(u32 *pDmaBase)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $1, -0x3000($4)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tandi $1, $1, 0x100\n"
		"\tnop\n"
		"\tbnez $1, func_00595140\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tlui $31, (0x70000000 >> 16)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_00595140) : : : "memory");
}

SHARED(func_00595168, func_00595168);
GAME_SECTION(func_00595BA4) void tieWaitToSprB(u32 *pDmaBase)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $1, -0x2c00($4)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tandi $1, $1, 0x100\n"
		"\tnop\n"
		"\tbnez $1, func_00595BA4\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tlui $31, (0x70000000 >> 16)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_00595BA4) : : : "memory");
}

GAME_SECTION(func_00595BCC) void tieWaitFromSprC(u32 *pDmaBase)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $1, -0x3000($4)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tandi $1, $1, 0x100\n"
		"\tnop\n"
		"\tbnez $1, func_00595BCC\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tlui $31, (0x70000000 >> 16)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_00595BCC) : : : "memory");
}

SHARED(func_00595BF8, func_00595BF8);
SHARED(func_00595EB8, func_00595EB8);
SHARED(func_00596600, func_00596600);
SHARED(func_00596628, func_00596628);
SHARED(func_00596748, func_00596748);
SHARED(func_00596780, func_00596780);
GAME_SECTION(func_005979F0) void tieWaitToSprC(u32 *pDmaBase)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $1, -0x2c00($4)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tandi $1, $1, 0x100\n"
		"\tnop\n"
		"\tbnez $1, func_005979F0\n"
		"\tnop\n"
		"\tjr $31\n"
		"\tlui $31, (0x70000000 >> 16)\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_005979F0) : : : "memory");
}

// D22 hand-written assembly. Walks the 0x20-byte light records from D_223108 to D_22310C. For each one
// within range of *pPos (record w = radius), stores the record index to *pOut++ and writes value into the
// first free nibble of the record's halfword at 0x1a. Stops at pEnd and returns the new pOut.
GAME_SECTION(func_00597A18) u16 *tieGatherLights(u16 *pOut, u16 *pEnd, int value, void *pPos)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlw $1, -0x2877($28)\n"
		"\tlw $2, -0x2873($28)\n"
		"\taddi $3, $0, -0x1\n"
		"\tlqc2 $vf21, 0x0($7)\n"
		"\taddi $1, $1, -0x20\n"
		"\tvaddw.xyz $vf23, $vf0, $vf0w\n"
		"\tori $10, $0, 0xffff\n"
		"\tori $11, $0, 0xfff0\n"
		"\tori $12, $0, 0xff00\n"
		"\tori $13, $0, 0xf000\n"
		".globl func_00597A40\nfunc_00597A40:\n"
		"\tlqc2 $vf22, 0x20($1)\n"
		"\taddi $1, $1, 0x20\n"
		"\tbeq $1, $2, func_00597B88\n"
		"\tlhu $7, 0x1a($1)\n"
		"\tvsub.xyz $vf24, $vf21, $vf22\n"
		"\taddi $3, $3, 0x1\n"
		"\tvadd.w $vf25, $vf21, $vf22\n"
		"\tnop\n"
		"\tvmul.xyz $vf24, $vf24, $vf24\n"
		"\tnop\n"
		"\tvmul.w $vf25, $vf25, $vf25\n"
		"\tnop\n"
		"\tpref 0x00, 0x40($1)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\t.word 0x4a98c03c\n"
		"\tnop\n"
		"\t.word 0x4a98b8be\n"
		"\tnop\n"
		"\tvmsubw.y $vf24, $vf23, $vf25w\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tqmfc2.ni $9, $vf24\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tbgez $9, func_00597A40\n"
		"\tand $8, $7, $10\n"
		"\tbeq $8, $10, .L00597AF0\n"
		"\tand $8, $7, $11\n"
		"\tbeq $8, $11, .L00597B10\n"
		"\tand $8, $7, $12\n"
		"\tbeq $8, $12, .L00597B38\n"
		"\tand $8, $7, $13\n"
		"\tbeq $8, $13, .L00597B60\n"
		"\tnop\n"
		"\tj func_00597A40\n"
		"\tnop\n"
		".L00597AF0:\n"
		"\tandi $7, $7, 0xfff0\n"
		"\tsh $3, 0x0($4)\n"
		"\taddi $4, $4, 0x2\n"
		"\tor $7, $7, $6\n"
		"\tbne $4, $5, func_00597A40\n"
		"\tsh $7, 0x1a($1)\n"
		"\tj func_00597B88\n"
		"\tnop\n"
		".L00597B10:\n"
		"\tandi $7, $7, 0xff0f\n"
		"\tsh $3, 0x0($4)\n"
		"\taddi $4, $4, 0x2\n"
		"\tsll $8, $6, 4\n"
		"\tor $7, $7, $8\n"
		"\tnop\n"
		"\tbne $4, $5, func_00597A40\n"
		"\tsh $7, 0x1a($1)\n"
		"\tj func_00597B88\n"
		"\tnop\n"
		".L00597B38:\n"
		"\tandi $7, $7, 0xf0ff\n"
		"\tsh $3, 0x0($4)\n"
		"\taddi $4, $4, 0x2\n"
		"\tsll $8, $6, 8\n"
		"\tor $7, $7, $8\n"
		"\tnop\n"
		"\tbne $4, $5, func_00597A40\n"
		"\tsh $7, 0x1a($1)\n"
		"\tj func_00597B88\n"
		"\tnop\n"
		".L00597B60:\n"
		"\tandi $7, $7, 0xfff\n"
		"\tsh $3, 0x0($4)\n"
		"\taddi $4, $4, 0x2\n"
		"\tsll $8, $6, 12\n"
		"\tor $7, $7, $8\n"
		"\tnop\n"
		"\tbne $4, $5, func_00597A40\n"
		"\tsh $7, 0x1a($1)\n"
		"\tj func_00597B88\n"
		"\tnop\n"
		".globl func_00597B88\nfunc_00597B88:\n"
		"\tjr $31\n"
		"\tdaddu $2, $4, $0\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(func_00597A18) : : : "memory");
	return 0;
}

