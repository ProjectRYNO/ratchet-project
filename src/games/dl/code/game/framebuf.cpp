#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "gameglobals.h"

extern "C" {
	void sceGsResetPath();
	int sceGsResetGraph(short, short, short, short);
	int sceGsPutDispEnv(void *);
}
void SetVideoMode() __asm__("SetVideoMode");
extern fsAABuff *pAAbuff __asm__("pAAbuff");
void PutDispBuffer() __asm__("PutDispBuffer");
extern long aaClearRegs[] __asm__("aaClearRegs");
void SetBackgroundColor(int r, int g, int b) __asm__("SetBackgroundColor");

extern qword *vu1_bufPtr __asm__("vu1_bufPtr");
extern long aaBlurRegs[] __asm__("aaBlurRegs");
void AA_BlurPass() __asm__("AA_BlurPass");
void PutDrawBufferSmall() __asm__("PutDrawBufferSmall");


extern "C" void sceGsPutDrawEnv(void *);
extern unsigned int gs_regs_opaque_copy[] __asm__("gs_regs_opaque_copy");
extern unsigned int gs_regs_alpha_copy[] __asm__("gs_regs_alpha_copy");
extern long aaDisplayRegs[] __asm__("aaDisplayRegs");
extern unsigned int gs_regs_normal[] __asm__("gs_regs_normal");
void PutDrawBufferLarge() __asm__("PutDrawBufferLarge");
void AA_DisplayPass(int) __asm__("AA_DisplayPass");

GAME_SECTION(SetVideoMode) void SetVideoMode()
{
	sceGsResetPath();
	if (bootSettings.PalMode != 0) {
		progressiveScan = 0;
	}
	if (progressiveScan != 0) {
		sceGsResetGraph(0, 0, 0x50, 1);
	} else {
		sceGsResetGraph(0, 1, bootSettings.PalMode == 1 ? 3 : 2, 0);
	}
}

JUNK_ASM(func_004586E0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern long aaMovieDisplayRegs[] __asm__("aaMovieDisplayRegs");
void SetMovieDrawSmallVIFChain(bool override, bool wide) __asm__("SetMovieDrawSmallVIFChain");
/* Not byte-exact yet: 113 instruction words differ from retail (scheduling only: GCC hoists both branches' row values above the progressiveScan test, which retail keeps in each branch, and orders the register constants differently). */
GAME_SECTION(SetMovieDrawSmallVIFChain) void SetMovieDrawSmallVIFChain(bool override, bool wide)
{
	long *reg = aaMovieDisplayRegs;
	int height;
	int x;
	long y0;
	long y1;
	reg[0] = 0x308b400000000001;
	reg[1] = 0xeee;
	reg[2] = 0x30000;
	reg[4] = 0x100000261;
	reg[5] = 0x14;
	reg[3] = 0x47;
	reg[7] = 6;
	reg[8] = 0x4400000000008010;
	reg[6] = (long)pAAbuff->drawFBP << 5 | (long)(((unsigned short)pAAbuff->drawW >> 6) & 0x3f) << 14 | (long)pAAbuff->drawPSM << 20 | 0xea8000000;
	reg[9] = 0x5353;
	if (!override) wide = bootSettings.Wide != 0;
	height = pAAbuff->dispH;
	if (!wide) height = height * 0x73 / 0xa0;
	reg += 10;
	y0 = (long)(0x7ff8 - height * 8) << 16;
	y1 = (long)(height * 8 + 0x7ff8) << 16;
	x = 0;
	do {
		if (progressiveScan) {
			*reg++ = x * pAAbuff->drawW;
			*reg++ = (x * 0x280 + 0x6bf8) | y0;
			*reg++ = ((x + 1) * pAAbuff->drawW) | 0x1a000000;
			*reg++ = ((x + 1) * 0x280 + 0x6bf8) | y1;
		} else {
			*reg++ = x * pAAbuff->drawW;
			*reg++ = (x * 0x200 + 0x6ff8) | y0;
			*reg++ = ((x + 1) * pAAbuff->drawW) | 0x1a000000;
			*reg++ = ((x + 1) * 0x200 + 0x6ff8) | y1;
		}
		x++;
	} while (x < 16);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/framebuf", SetupFS_AA_buffer);

GAME_SECTION(SetBackgroundColor) void SetBackgroundColor(int r, int g, int b)
{
	aaClearRegs[7] = (long)r | ((long)g << 8) | ((long)b << 16) | 0x80000000L;
}

JUNK_ASM(func_00459400,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(PutDispBuffer) void PutDispBuffer()
{
	sceGsPutDispEnv(pAAbuff);
}

GAME_SECTION(PutDrawBufferLarge) void PutDrawBufferLarge()
{
	if (vu1_bufPtr != 0) {
		(*vu1_bufPtr)[0] = 0x30000009;
		(*vu1_bufPtr)[1] = (unsigned int)&pAAbuff->giftagDrawLarge & 0xfffffff;
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = 0x50000009;
		vu1_bufPtr = vu1_bufPtr + 1;
	} else {
		sceGsPutDrawEnv(&pAAbuff->giftagDrawLarge);
	}
}

extern SCRN Scrn __asm__("Scrn");
extern fsAABuff aaBuff __asm__("aaBuff");

void ClearDrawBufferLarge(int black) __asm__("ClearDrawBufferLarge");
/* Not byte-exact yet: 74 instruction words differ from retail (register allocation and scheduling; one strip loop induction variable instead of two). */
GAME_SECTION(ClearDrawBufferLarge) void ClearDrawBufferLarge(int black)
{
	u64 *p_dword;
	int nstrips;
	int left;
	int top;
	int bottom;
	int nqwords;
	int x;
	int ofs;
	long n;
	qword *buf = vu1_bufPtr;

	if (vu1_bufPtr != 0) {
		if (Scrn.size_x == aaBuff.drawW && Scrn.size_y == aaBuff.drawH) {
			(*vu1_bufPtr)[0] = 0x30000015;
			/* The black clear registers follow the 42 normal ones. */
			(*vu1_bufPtr)[1] = black ? (int)&aaClearRegs[42] : (int)aaClearRegs;
			(*vu1_bufPtr)[2] = 0;
			(*vu1_bufPtr)[3] = 0x50000015;
			vu1_bufPtr = vu1_bufPtr + 1;
			return;
		}
		((u64 *)buf)[2] = 0x1083400000000002;
		((u64 *)buf)[3] = 0xe;
		((u64 *)buf)[4] = 0x30000;
		((u64 *)buf)[5] = 0x47;
		p_dword = (u64 *)(buf + 3);
		*p_dword++ = black ? 0 : (u64)(unsigned int)aaClearRegs[7];
		*p_dword++ = 1;
		nstrips = Scrn.size_x >> 5;
		/* A long bound keeps GCC from reversing the strip loop; retail counts up with slt. */
		n = nstrips;
		*p_dword++ = (long)nstrips | 0x8000 | 0x2400000000000000;
		*p_dword++ = 0x44;
		/* The 0x8000 screen offset sits in a register in retail, so it is not folded. */
		ofs = 0x8000;
		top = Scrn.center_y * 16 + ofs - aaBuff.drawH * 8;
		left = Scrn.center_x * 16 + ofs - aaBuff.drawW * 8 - Scrn.size_x * 8;
		bottom = top + Scrn.size_y * 8;
		top = top - Scrn.size_y * 8;
		for (x = 0; x < n; x++) {
			*p_dword++ = (long)left | ((long)top << 16);
			*p_dword++ = (long)(left + 0x200) | ((long)bottom << 16);
			left += 0x200;
		}
		nqwords = (((int)p_dword - (int)vu1_bufPtr) >> 4) - 1;
		(*vu1_bufPtr)[0] = nqwords | 0x10000000;
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = nqwords | 0x50000000;
		vu1_bufPtr = (qword *)p_dword;
	}
}

GAME_SECTION(PutDrawBufferSmall) void PutDrawBufferSmall()
{
	(*vu1_bufPtr)[0] = 0x30000009;
	(*vu1_bufPtr)[1] = (unsigned int)&pAAbuff->giftagDrawSmall & 0xfffffff;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000009;
	vu1_bufPtr = vu1_bufPtr + 1;
}

JUNK_ASM(func_00459750,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

GAME_SECTION(AA_BlurPass) void AA_BlurPass()
{
	(*vu1_bufPtr)[0] = 0x30000026;
	(*vu1_bufPtr)[1] = (int)aaBlurRegs;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000026;
	vu1_bufPtr = vu1_bufPtr + 1;
}

GAME_SECTION(AA_DisplayPass) void AA_DisplayPass(int opaque)
{
	(*vu1_bufPtr)[0] = 0x30000002;
	if (opaque) {
		(*vu1_bufPtr)[1] = (int)gs_regs_opaque_copy;
	} else {
		(*vu1_bufPtr)[1] = (int)gs_regs_alpha_copy;
	}
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000002;
	vu1_bufPtr++;
	(*vu1_bufPtr)[0] = 0x30000029;
	(*vu1_bufPtr)[1] = (int)aaDisplayRegs;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000029;
	vu1_bufPtr++;
	(*vu1_bufPtr)[0] = 0x30000003;
	(*vu1_bufPtr)[1] = (int)gs_regs_normal;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000003;
	vu1_bufPtr++;
}

JUNK_ASM(func_004598D8,
	"\tsw $6, 0x8c($2)\n"
	"\tnop\n");
