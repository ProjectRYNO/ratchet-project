#include "common.h"
#include "game_section.h"
#include "gameglobals.h"

extern qword *vu1_bufPtr __asm__("vu1_bufPtr");
extern SCRN Scrn __asm__("Scrn");
extern fsAABuff aaBuff __asm__("aaBuff");
void VU1_addGSregister(unsigned int, unsigned long, bool) __asm__("VU1_addGSregister");
void ShadowClearStencil() __asm__("ShadowClearStencil");
extern GSMEM GSmem __asm__("GSmem");
void ShadowDrawStencil(int colour, int alpha) __asm__("ShadowDrawStencil");

/* screen pixels to GS 12.4 coordinates, centred on 0x8000 */
static inline int toGs(int v) { return (v << 4) + 0x8000; }

GAME_SECTION(ShadowClearStencil) void ShadowClearStencil()
{
	int blocks = Scrn.size_x >> 5;
	int left;
	int top;
	int bottom;
	int x;
	int n;
	unsigned long *reg;

	VU1_addGSregister(0x42, 100, false);
	(*vu1_bufPtr)[0] = (blocks + 5) | 0x10000000;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = (blocks + 5) | 0x50000000;
	vu1_bufPtr++;
	reg = (unsigned long *)vu1_bufPtr;
	reg[0] = 0x1000000000000001UL;
	reg[1] = 0xe;
	reg[2] = 0x35001;
	reg[3] = 0x47;
	reg[4] = 0x2400000000008001UL;
	reg[5] = 0x10;
	reg[6] = 0x146;
	reg[7] = 0x80808080UL;
	reg[8] = (unsigned long)(blocks | 0x8000) | 0x2400000000000000UL;
	reg[9] = 0x44;
	left = toGs(Scrn.center_x) - aaBuff.drawW * 8 - Scrn.size_x * 8;
	top = toGs(Scrn.center_y) - aaBuff.drawH * 8 - Scrn.size_y * 8;
	bottom = toGs(Scrn.center_y) - aaBuff.drawH * 8 + Scrn.size_y * 8;
	x = 0;
	n = 10;
	if (x < blocks) {
		/* guarded do-while: a for loop gets its counter reversed, which retail does not have */
		do {
			reg[n++] = (long)(left + x * 0x200) | ((long)top << 16);
			reg[n++] = (long)(left + x * 0x200 + 0x200) | ((long)bottom << 16);
			x++;
		} while (x < blocks);
	}
	vu1_bufPtr += blocks + 5;
}

GAME_SECTION(ShadowDrawStencil) void ShadowDrawStencil(int colour, int alpha)
{
	int blocks = Scrn.size_x >> 5;
	unsigned long *reg;
	int left;
	int top;
	int bottom;
	int i;
	int x;

	(*vu1_bufPtr)[0] = (blocks + 6) | 0x10000000;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = (blocks + 6) | 0x50000000;
	vu1_bufPtr++;
	reg = (unsigned long *)vu1_bufPtr;
	reg[0] = 0x10a3400000000004UL;
	reg[1] = 0xe;
	reg[2] = (GSmem.draw >> 13) | 0x80000;
	reg[3] = 0x4c;
	reg[4] = ((long)alpha << 32) | 100;
	reg[5] = 0x42;
	reg[6] = 0x35801;
	reg[7] = 0x47;
	reg[8] = (unsigned int)((colour & 0xffffff) | 0x80000000);
	reg[9] = 1;
	reg[10] = (unsigned long)(blocks | 0x8000) | 0x2400000000000000UL;
	reg[11] = 0x44;
	left = toGs(Scrn.center_x) - aaBuff.drawW * 8 - Scrn.size_x * 8;
	top = toGs(Scrn.center_y) - aaBuff.drawH * 8 - Scrn.size_y * 8;
	bottom = toGs(Scrn.center_y) - aaBuff.drawH * 8 + Scrn.size_y * 8;
	i = 12;
	x = 0;
	if (x < blocks) {
		do {
			reg[i++] = (long)(left + x * 0x200) | ((long)top << 16);
			reg[i++] = (long)(left + x * 0x200 + 0x200) | ((long)bottom << 16);
			x++;
		} while (x < blocks);
	}
	vu1_bufPtr = (qword *)(reg + i);
	(*vu1_bufPtr)[0] = 0x10000003;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0x13000000;
	(*vu1_bufPtr)[3] = 0x50000003;
	vu1_bufPtr++;
	reg = (unsigned long *)vu1_bufPtr;
	reg[0] = 0x1000000000008002UL;
	reg[1] = 0xe;
	reg[2] = 0x5360b;
	reg[3] = 0x47;
	reg[4] = 0x8000000044UL;
	reg[5] = 0x42;
	vu1_bufPtr += 3;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/shadow", DrawShadow);
