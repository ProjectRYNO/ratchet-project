#include "common.h"
#include "game_section.h"

/* FUN_0044cec8 branches into FUN_0044cfa8, so both share one slot (merged group, D22) */
void FUN_0044cec8(void) __asm__("FUN_0044cec8");































GAME_SECTION(FUN_0044cec8) void FUN_0044cec8(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"	andi $2, $11, 0xf\n"
		"	andi $8, $3, 0xf\n"
		"	beqz $2, .L0044CF70\n"
		"	pnor $12, $0, $0\n"
		"	beqz $8, .L0044CF30\n"
		"	negu $8, $3\n"
		"	mtsab $8, 0x0\n"
		"	subu $11, $11, $2\n"
		"	qfsrv $12, $0, $12\n"
		"	lq $8, 0x0($11)\n"
		"	addiu $11, $11, 0x10\n"
		"	nop\n"
		"	b .L0044CF08\n"
		"	mtsab $2, 0x0\n"
		".L0044CF00:\n"
		"	sq $2, 0x0($1)\n"
		"	addiu $1, $1, 0x10\n"
		".L0044CF08:\n"
		"	por $9, $8, $0\n"
		"	lq $8, 0x0($11)\n"
		"	addiu $11, $11, 0x10\n"
		"	addiu $3, $3, -0x10\n"
		"	bgtz $3, .L0044CF00\n"
		"	qfsrv $2, $8, $9\n"
		"	pand $2, $2, $12\n"
		"	addiu $1, $1, 0x10\n"
		"	jr $31\n"
		"	sq $2, -0x10($1)\n"
		".L0044CF30:\n"
		"	subu $11, $11, $2\n"
		"	mtsab $2, 0x0\n"
		"	lq $8, 0x0($11)\n"
		"	addiu $11, $11, 0x10\n"
		"	addu $3, $1, $3\n"
		"	nop\n"
		".L0044CF48:\n"
		"	por $9, $8, $0\n"
		"	lq $8, 0x0($11)\n"
		"	addiu $11, $11, 0x10\n"
		"	addiu $1, $1, 0x10\n"
		"	qfsrv $2, $8, $9\n"
		"	qmtc2.ni $0, $vf0\n"
		"	bne $1, $3, .L0044CF48\n"
		"	sq $2, -0x10($1)\n"
		"	jr $31\n"
		"	nop\n"
		".L0044CF70:\n"
		"	beqz $8, FUN_0044cfa8\n"
		"	daddu $24, $31, $0\n"
		"	negu $2, $3\n"
		"	subu $3, $3, $8\n"
		"	beqz $3, .L0044CF90\n"
		"	mtsab $2, 0x0\n"
		"	jal FUN_0044cfa8\n"
		"	nop\n"
		".L0044CF90:\n"
		"	lq $2, 0x0($11)\n"
		"	qfsrv $12, $0, $12\n"
		"	addiu $1, $1, 0x10\n"
		"	pand $2, $2, $12\n"
		"	jr $24\n"
		"	sq $2, -0x10($1)\n"
		".globl FUN_0044cfa8\nFUN_0044cfa8:\n"
		"	addu $15, $1, $3\n"
		"	addiu $11, $11, -0x10\n"
		"	addiu $14, $15, 0x10\n"
		"	nop\n"
		".L0044CFB8:\n"
		"	lq $8, 0x10($11)\n"
		"	addiu $1, $1, 0x20\n"
		"	lq $9, 0x20($11)\n"
		"	addiu $11, $11, 0x20\n"
		"	beq $1, $14, .L0044CFE0\n"
		"	sq $8, -0x20($1)\n"
		"	bne $1, $15, .L0044CFB8\n"
		"	sq $9, -0x10($1)\n"
		"	jr $31\n"
		"	addiu $11, $11, 0x10\n"
		".L0044CFE0:\n"
		"	jr $31\n"
		"	addiu $1, $1, -0x10\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(FUN_0044cec8) : : : "memory");
}
