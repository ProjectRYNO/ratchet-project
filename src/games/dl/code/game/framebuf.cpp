// GAME_EXTRA_FLAGS: -fno-sched-spec
/* retail framebuf was built with -fno-sched-spec (matching retail's flags for SetupFS_AA_buffer) */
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

extern fsAABuff aaBuff __asm__("aaBuff");
extern int dispMagH __asm__("D_21DAB0");
extern int dispMagV __asm__("D_21DAB4");
extern int dispWidth __asm__("D_21DAB8");
extern int dispHeight __asm__("D_21DABC");
extern int defaultDispX __asm__("D_21DAC0");
extern int defaultDispY __asm__("D_21DAC4");
extern int defaultDispMagH __asm__("D_21DAC8");
extern int defaultDispMagV __asm__("D_21DACC");
extern int defaultDispWidth __asm__("D_21DAD0");
extern int defaultDispHeight __asm__("D_21DAD4");
extern GSMEM GSmem __asm__("GSmem");
/* aaClearRegs[42] on: the copy of the clear packet; retail reaches it as its own symbol */
extern long aaClearRegsCopy[] __asm__("D_20C540");
extern long gif_clear_screen[] __asm__("gif_clear_screen");
extern long gif_clear_frame_buf[] __asm__("gif_clear_frame_buf");
extern long shadow_init_gs_regs[] __asm__("shadow_init_gs_regs");
extern "C" {
	void sceGsSetDefDispEnv(void *, short, short, short, short, short);
	int sceGsSetDefDrawEnv(void *, short, short, short, short, short);
	void FlushCache(int);
}
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
void SetupFS_AA_buffer(int bx, int by, int sx, int sy, int ofx, int ofy) __asm__("SetupFS_AA_buffer");

/* AA_REG: the 64-bit GS register word at byte offset ofs of a fsAABuff byte block */
#define AA_REG(block, ofs) (*(u64 *)((block) + (ofs)))

/* fb with its 9-bit base pointer field replaced by fbp */
static inline u64 aaWithFbp(u64 fb, u64 fbp)
{
	return (fb & ~0x1ffULL) | (fbp & 0x1ffULL);
}

GAME_SECTION(SetupFS_AA_buffer) void SetupFS_AA_buffer(int bx, int by, int sx, int sy, int ofx, int ofy)
{
	u64 *reg;
	u64 *p2;
	u64 *p3;
	u64 *p4;
	u64 *p5;
	fsAABuff *aa;
	int i2;
	int i3;
	int i4;
	int i5;
	int addr;

	aaBuff.drawW = bx;
	aaBuff.drawH = by;
	aaBuff.dispPSM = 1;
	aaBuff.zPSM = 0x31;
	aaBuff.dispFBP = GSmem.display >> 13;
	aaBuff.drawFBP = GSmem.draw >> 13;
	aaBuff.zFBP = GSmem.zbuf >> 13;
	pAAbuff = &aaBuff;
	aaBuff.update_context = 0;
	aaBuff.dispW = sx;
	aaBuff.dispH = sy;
	aaBuff.dispOfsX = ofx;
	aaBuff.dispOfsY = ofy;
	aaBuff.drawPSM = 0;
	aaBuff.auxPSM = 0;
	sceGsSetDefDispEnv(&aaBuff, 1, sx, sy, ofx, ofy);
	AA_REG(pAAbuff->disp, 0x10) = aaWithFbp(AA_REG(pAAbuff->disp, 0x10), aaBuff.dispFBP);
	if (progressiveScan) AA_REG(pAAbuff->disp, 0x18) = 0x001bf4ff00834140ULL;
	aa = pAAbuff;
	displayX = AA_REG(aa->disp, 0x18) & 0xfff;
	displayY = (AA_REG(aa->disp, 0x18) >> 12) & 0x7ff;
	dispMagH = (AA_REG(aa->disp, 0x18) >> 23) & 0xf;
	dispMagV = (AA_REG(aa->disp, 0x18) >> 27) & 0x3;
	dispWidth = (AA_REG(aa->disp, 0x18) >> 32) & 0xfff;
	dispHeight = (AA_REG(aa->disp, 0x18) >> 44) & 0x7ff;
	defaultDispX = displayX;
	defaultDispY = displayY;
	defaultDispMagH = dispMagH;
	defaultDispMagV = dispMagV;
	defaultDispWidth = dispWidth;
	defaultDispHeight = dispHeight;
	sceGsSetDefDrawEnv(aa->drawLarge, aaBuff.drawPSM, aaBuff.drawW, aaBuff.drawH, 3, aaBuff.zPSM);
	AA_REG(pAAbuff->drawLarge, 0x0) = aaWithFbp(AA_REG(pAAbuff->drawLarge, 0x0), aaBuff.drawFBP);
	AA_REG(pAAbuff->drawLarge, 0x10) = (u64)aaBuff.zFBP | ((u64)(aaBuff.zPSM & 0xf) << 24);
	*(u128 *)&pAAbuff->giftagDrawLarge = 0;
	*(u64 *)&pAAbuff->giftagDrawLarge = (*(u64 *)&pAAbuff->giftagDrawLarge & ~0x7fffULL) | 8;
	*(u64 *)&pAAbuff->giftagDrawLarge |= 0x8000;
	*(u64 *)&pAAbuff->giftagDrawLarge = (*(u64 *)&pAAbuff->giftagDrawLarge & 0x0fffffffffffffffULL) | 0x1000000000000000ULL;
	((u64 *)&pAAbuff->giftagDrawLarge)[1] = (((u64 *)&pAAbuff->giftagDrawLarge)[1] & ~0xfULL) | 0xe;
	sceGsSetDefDrawEnv(pAAbuff->drawSmall, aaBuff.dispPSM, aaBuff.dispW, aaBuff.dispH, 0, 0);
	AA_REG(pAAbuff->drawSmall, 0x0) = aaWithFbp(AA_REG(pAAbuff->drawSmall, 0x0), aaBuff.dispFBP);
	AA_REG(pAAbuff->drawSmall, 0x10) = 0x100000000ULL;
	*(u128 *)&pAAbuff->giftagDrawSmall = 0;
	*(u64 *)&pAAbuff->giftagDrawSmall = (*(u64 *)&pAAbuff->giftagDrawSmall & ~0x7fffULL) | 8;
	*(u64 *)&pAAbuff->giftagDrawSmall |= 0x8000;
	*(u64 *)&pAAbuff->giftagDrawSmall = (*(u64 *)&pAAbuff->giftagDrawSmall & 0x0fffffffffffffffULL) | 0x1000000000000000ULL;
	((u64 *)&pAAbuff->giftagDrawSmall)[1] = (((u64 *)&pAAbuff->giftagDrawSmall)[1] & ~0xfULL) | 0xe;

	reg = (u64 *)aaDisplayRegs;
	reg[0] = 0x40ab400000000001ULL;
	reg[1] = 0xeeee;
	reg[2] = 0x30000;
	reg[3] = 0x47;
	reg[4] = 5;
	reg[5] = 8;
	reg[6] = 0x100000261ULL;
	reg[7] = 0x14;
	reg[8] = ((u64)pAAbuff->drawFBP << 5) | ((u64)(((unsigned short)pAAbuff->drawW >> 6) & 0x3f) << 14) | ((u64)pAAbuff->drawPSM << 20) | 0xea8000000ULL;
	reg[9] = 6;
	reg[10] = 0x4400000000008010ULL;
	reg[11] = 0x5353;
	if (progressiveScan) {
		int k = 12;
		int x;
		for (x = 0; x < 16;) {
			int next = x + 1;
			int x0;
			int x1;
			reg[k++] = x * pAAbuff->drawW;
			x0 = x * 0x280 + 0x7ff8;
			reg[k++] = (x0 - (pAAbuff->dispW << 3)) | ((u64)(0x7ff8 - (pAAbuff->dispH << 3)) << 16);
			reg[k++] = (next * pAAbuff->drawW) | ((u64)pAAbuff->drawH << 20);
			x1 = next * 0x280 + 0x7ff8;
			reg[k++] = (x1 - (pAAbuff->dispW << 3)) | ((u64)((pAAbuff->dispH << 3) + 0x7ff8) << 16);
			x = next;
		}
	} else {
		int k = 12;
		int x;
		for (x = 0; x < 16;) {
			int next = x + 1;
			int x0;
			int x1;
			reg[k++] = x * pAAbuff->drawW;
			x0 = x * pAAbuff->dispW + 0x7ff8;
			reg[k++] = (x0 - (pAAbuff->dispW << 3)) | ((u64)(0x7ff8 - (pAAbuff->dispH << 3)) << 16);
			reg[k++] = (next * pAAbuff->drawW) | ((u64)pAAbuff->drawH << 20);
			x1 = next * pAAbuff->dispW + 0x7ff8;
			reg[k++] = (x1 - (pAAbuff->dispW << 3)) | ((u64)((pAAbuff->dispH << 3) + 0x7ff8) << 16);
			x = next;
		}
	}
	reg[76] = 0x4400000000008001ULL;
	reg[77] = 0x4410;
	reg[78] = 0x181;
	reg[79] = 0x80000000ULL;
	reg[80] = (0x7ff8 - (pAAbuff->dispW << 3)) | ((u64)(0x7ff8 - (pAAbuff->dispH << 3)) << 16);
	reg[81] = (0x7ff8 - (pAAbuff->dispW << 3)) | ((u64)((pAAbuff->dispH << 3) + 0x7ff8) << 16);
	SetMovieDrawSmallVIFChain(0, 0);

	reg = (u64 *)aaBlurRegs;
	reg[0] = 0x408b400000000001ULL;
	reg[1] = 0xeeee;
	reg[2] = 0x31001;
	reg[3] = 0x47;
	reg[4] = 5;
	reg[5] = 8;
	reg[6] = 0x100000261ULL;
	reg[7] = 0x14;
	reg[8] = ((u64)pAAbuff->drawFBP << 5) | ((u64)(((unsigned short)pAAbuff->drawW >> 6) & 0x3f) << 14) | ((u64)pAAbuff->drawPSM << 20) | 0xea8000000ULL;
	reg[9] = 6;
	reg[10] = 0x4400000000008010ULL;
	reg[11] = 0x5353;
	p2 = reg + 12;
	for (i2 = 0; i2 < 16; i2++) {
		*p2++ = i2 << 9;
		*p2++ = ((i2 << 9) + 0x6ffc) | ((u64)(0x7ffc - (pAAbuff->drawH << 3)) << 16);
		*p2++ = ((i2 + 1) << 9) | ((u64)pAAbuff->drawH << 20);
		*p2++ = (((i2 + 1) << 9) + 0x6ffc) | ((u64)((pAAbuff->drawH << 3) + 0x7ffc) << 16);
	}

	reg = (u64 *)aaClearRegs;
	reg[0] = 0x1000000000000001ULL;
	reg[1] = 0xe;
	reg[2] = 0x30000;
	reg[3] = 0x47;
	reg[4] = 0x2400000000008001ULL;
	reg[5] = 0x10;
	reg[6] = 0x106;
	reg[7] = 0x80000000ULL;
	reg[8] = 0x2400000000008010ULL;
	reg[9] = 0x44;
	p3 = reg + 10;
	for (i3 = 0; i3 < 16; i3++) {
		*p3++ = ((i3 << 9) + 0x6ff8) | ((u64)(0x7ff8 - (pAAbuff->drawH << 3)) << 16);
		*p3++ = (((i3 + 1) << 9) + 0x6ff8) | ((u64)((pAAbuff->drawH << 3) + 0x7ff8) << 16);
	}
	FastMemCopy(aaClearRegsCopy, aaClearRegs, 0x150);

	reg = (u64 *)gif_clear_screen;
	p4 = reg + 8;
	for (i4 = 0; i4 < 16; i4++) {
		*p4++ = ((i4 << 9) + 0x6ff8) | ((u64)(0x7ff8 - (pAAbuff->drawH << 3)) << 16);
		*p4++ = (((i4 + 1) << 9) + 0x6ff8) | ((u64)((pAAbuff->drawH << 3) + 0x7ff8) << 16);
	}

	reg = (u64 *)gif_clear_frame_buf;
	p5 = reg + 8;
	for (i5 = 0; i5 < 16; i5++) {
		if (progressiveScan) {
			*p5++ = (i5 * 0x280 + 0x6bf8) | ((u64)(0x7ff8 - (pAAbuff->dispH << 3)) << 16);
			*p5++ = ((i5 + 1) * 0x280 + 0x6bf8) | ((u64)((pAAbuff->dispH << 3) + 0x7ff8) << 16);
		} else {
			*p5++ = ((i5 << 9) + 0x6ff8) | ((u64)(0x7ff8 - (pAAbuff->dispH << 3)) << 16);
			*p5++ = (((i5 + 1) << 9) + 0x6ff8) | ((u64)((pAAbuff->dispH << 3) + 0x7ff8) << 16);
		}
	}

	addr = GSmem.draw;
	shadow_init_gs_regs[2] = ((long)addr >> 13) | 0xffffff00080000ULL;
	shadow_init_gs_regs[10] = (u64)((addr >> 8) | 0x24020000) | 0x640000000ULL;
	FlushCache(0);
}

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
