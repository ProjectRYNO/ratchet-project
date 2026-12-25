#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "mathfunc_inline.h"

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

void DrawShadow(void *list, int iShadowColor, int iShadowAlpha, int bClearStencil, int bConvex) __asm__("DrawShadow");
void ShadowSetupMatrices() __asm__("ShadowSetupMatrices");
void ShadowSetupVectors(void *prim) __asm__("ShadowSetupVectors");
int ShadowCreatePillVolume(void *pill) __asm__("ShadowCreatePillVolume");
void ShadowProjectPoints(vec4 &plane, int NumPoints) __asm__("ShadowProjectPoints");
s128 ShadowProjectPointsClipped(vec4 &plane, int NumPoints) __asm__("ShadowProjectPointsClipped");
int FastBsphereCheck(vec4 &bSphere, float draw_dist) __asm__("FastBsphereCheck");
unsigned int ShadowTransformPointsWorldToFrustum(int NumPoints) __asm__("ShadowTransformPointsWorldToFrustum");
void ShadowTransformPointsFrustumToScreenWithBFC(int NumPoints) __asm__("ShadowTransformPointsFrustumToScreenWithBFC");
void ShadowTransformPointsWorldToScreenWithBFC(int NumPoints) __asm__("ShadowTransformPointsWorldToScreenWithBFC");
void ShadowBackfaceCullingClipped(int NumPoints) __asm__("ShadowBackfaceCullingClipped");
void ShadowBackfaceCullingTB() __asm__("ShadowBackfaceCullingTB");
void ShadowDrawVolume(int sense, int NumPoints, int colour, int notConvex) __asm__("ShadowDrawVolume");
void ShadowDrawVolumeClipped(int sense, int NumPoints, int colour, int notConvex) __asm__("ShadowDrawVolumeClipped");
void ShadowCapVolume(int colour, int NumPoints, int notConvex) __asm__("ShadowCapVolume");
extern unsigned long shadow_init_gs_regs[] __asm__("shadow_init_gs_regs");
extern unsigned long shadow_init_gs_regs2[] __asm__("D_3D9CC0");
extern unsigned char CheatsActivated[] __asm__("CheatsActivated");
extern int ShadowColorTable[2] __asm__("D_21FC98");
extern vec4 ShadowScreenTL __asm__("ShadowScreenTL");
extern vec4 ShadowPlane __asm__("ShadowPlane");

/* Not byte-exact yet: 218 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(DrawShadow) void DrawShadow(void *list, int iShadowColor, int iShadowAlpha, int bClearStencil, int bConvex)
{
	int *prim = (int *)list;
	int *pill;
	int front;
	int back;
	int notConvex;
	qword *tag;
	int count;
	if (bClearStencil) ShadowClearStencil();
	(*vu1_bufPtr)[0] = 0x30000007;
	(*vu1_bufPtr)[1] = (int)shadow_init_gs_regs;
	(*vu1_bufPtr)[2] = 0x13000000;
	(*vu1_bufPtr)[3] = 0x50000007;
	vu1_bufPtr++;
	(*vu1_bufPtr)[0] = 0x30000003;
	(*vu1_bufPtr)[1] = (int)shadow_init_gs_regs2;
	(*vu1_bufPtr)[2] = 0x13000000;
	(*vu1_bufPtr)[3] = 0x50000003;
	{
		float x = (float)(aaBuff.drawW >> 1) - 2047.5f;
		float y = (float)(aaBuff.drawH >> 1) - 2047.5f;
		int bx;
		int by;
		s128 t;
		register s128 v __asm__("vf1");
		s128 zw = wordsMergeLowFree(0, 0);
		tag = vu1_bufPtr + 1;
		vu1_bufPtr = tag;
		vu1_bufPtr = tag + 1;
		FLOAT_BITS_REG(by, y);
		FLOAT_BITS_REG(bx, x);
		v = ShadowScreenTL.v;
		t = vecFromBitsFree(wordsJoinLowFree(zw, wordsMergeLowFree(by, bx)));
		VU0_OP("vmove.xy %0, %1" : "+j"(v) : "j"(t));
		ShadowScreenTL.v = v;
	}
	if (CheatsActivated[1]) {
		front = 0;
		back = 1;
	} else {
		front = 1;
		back = 0;
	}
	ShadowSetupMatrices();
	notConvex = bConvex == 0;
	pill = prim;
	while (prim[0]) {
		int i;
		pill += 12;
		ShadowSetupVectors(prim);
		for (i = 0; i < prim[0]; i++) {
			int must_clip = prim[1];
			int n = ShadowCreatePillVolume(pill);
			unsigned int clip;
			pill += 12;
			if (n < 4) continue;
			if (must_clip) {
				vec4 bsphere;
				int r;
				bsphere.v = ShadowProjectPointsClipped(ShadowPlane, n);
				r = FastBsphereCheck(bsphere, 1e20f);
				if (r == -1) continue;
				if (r == 1) must_clip = 0;
			} else {
				ShadowProjectPoints(ShadowPlane, n);
			}
			clip = 0;
			if (must_clip) {
				clip = ShadowTransformPointsWorldToFrustum(n);
				if (clip & 0xc00) continue;
				if ((clip & 0x3c0) && !(clip & 0x20)) continue;
				clip &= 0x3f;
				if (clip == 0) ShadowTransformPointsFrustumToScreenWithBFC(n);
			} else {
				ShadowTransformPointsWorldToScreenWithBFC(n);
			}
			if (clip) {
				int nc = bConvex == 0;
				n--;
				ShadowBackfaceCullingClipped(n);
				ShadowDrawVolumeClipped(front, n, ShadowColorTable[0], nc);
				if (clip & 0x20) ShadowCapVolume(ShadowColorTable[0], n, nc);
				ShadowDrawVolumeClipped(back, n, ShadowColorTable[1], nc);
			} else {
				ShadowBackfaceCullingTB();
				n--;
				ShadowDrawVolume(front, n, ShadowColorTable[0], notConvex);
				ShadowDrawVolume(back, n, ShadowColorTable[1], notConvex);
			}
		}
		prim = pill;
	}
	count = ((char *)vu1_bufPtr - (char *)tag >> 4) - 1;
	if (count > 0) {
		(*tag)[0] = count | 0x10000000;
		(*tag)[3] = count | 0x50000000;
		(*tag)[2] = 0;
	} else {
		vu1_bufPtr = tag;
	}
	ShadowDrawStencil(iShadowColor, iShadowAlpha);
}
