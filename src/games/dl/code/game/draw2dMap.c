// GAME_EXTRA_FLAGS: -fno-gcse
#include "common.h"
#include "game_section.h"
#include "types.h"

typedef struct mapPoint {
	/* 0x00 */ float x;
	/* 0x04 */ float y;
} mapPoint_t;

typedef struct mapCorner {
	/* 0x00 */ float x;
	/* 0x04 */ float y;
	/* 0x08 */ float z;
	/* 0x0c */ float w;
} __attribute__((aligned(16))) mapCorner_t;

typedef struct mapScreen {
	/* 0x00 */ int size[2];
	/* 0x08 */ int center[2];
	/* 0x10 */ int ofs_x;
	/* 0x14 */ int ofs_y;
} mapScreen_t;

typedef int qword[4];
extern qword *vu1_bufPtr;
extern mapScreen_t Scrn;
extern int g_ActiveDrawFrustum;
extern void GetScissoringScreen(int *, int *, int *, int *);
extern void GetScreenFrustumCoords(int, int *, int *, int *, int *);
extern void CalcMapUvs(const s128 *, const s128 *, mapPoint_t *);
u32 Draw2DZ __asm__("D_21EC20") GAME_GP_DATA = 0xffffff;

GAME_SECTION(DrawQuadMap) void DrawQuadMap(mapPoint_t *vPoints, u32 *vColors, u64 iTex0)
{
	int sl, sr, st, sb;
	int fx0, fy0, fx1, fy1;

	GetScissoringScreen(&sl, &sr, &st, &sb);
	GetScreenFrustumCoords(g_ActiveDrawFrustum, &fx0, &fy0, &fx1, &fy1);
	sl -= fx0;
	sr -= fx0;
	st -= fy0;
	sb -= fy0;
	{
		mapPoint_t s_uvs[4];
		mapCorner_t m[4] = {
			{vPoints[0].x, vPoints[0].y, 1.0f},
			{vPoints[1].x, vPoints[1].y, 1.0f},
			{vPoints[2].x, vPoints[2].y, 1.0f},
			{vPoints[3].x, vPoints[3].y, 1.0f}
		};
		mapCorner_t s[4] = {
			{sl, st, 1.0f},
			{sr, st, 1.0f},
			{sl, sb, 1.0f},
			{sr, sb, 1.0f}
		};
		int rgba;
		u64 *pInitial, *q;
		int x, sw, nStrips, i, count;
		float ut, vt, ub, vb;
		float frac, fn, dut, dvt, dub, dvb;

		CalcMapUvs((const s128 *)m, (const s128 *)s, s_uvs);
		rgba = vColors[0];
		pInitial = (u64 *)(vu1_bufPtr + 1);
		q = pInitial;
		*q++ = 0x3400000000000001;
		*q++ = 0x16;
		*q++ = iTex0;
		*q++ = rgba | 0x3f80000000000000;
		*q++ = 0x54;
		*q++ = 0;
		sw = sr - sl;
		nStrips = sw >> 5;
		x = sl;
		ut = s_uvs[0].x;
		vt = s_uvs[0].y;
		ub = s_uvs[2].x;
		vb = s_uvs[2].y;
		frac = (float)(nStrips << 5) / (float)sw;
		fn = nStrips;
		dut = (s_uvs[1].x - s_uvs[0].x) * frac / fn;
		dvt = (s_uvs[1].y - s_uvs[0].y) * frac / fn;
		dub = (s_uvs[3].x - s_uvs[2].x) * frac / fn;
		dvb = (s_uvs[3].y - s_uvs[2].y) * frac / fn;
		count = (nStrips + 1) * 2;
		if (sw & 0x1f)
			count += 2;
		q[1] = 0x52;
		*q = count | 0x2400000000000000;
		q += 2;
		for (i = 0; i <= nStrips; ++i) {
			int sx = x * 16;
			((float *)q)[0] = ut;
			((float *)q)[1] = vt;
			x += 0x20;
			q++;
			ut += dut;
			vt += dvt;
			*q++ = (long)(sx + Scrn.ofs_x - 8) | (long)(st * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
			((float *)q)[0] = ub;
			((float *)q)[1] = vb;
			q++;
			ub += dub;
			vb += dvb;
			*q++ = (long)(sx + Scrn.ofs_x - 8) | (long)(sb * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		}
		if (sw & 0x1f) {
			((float *)q)[0] = s_uvs[1].x;
			((float *)q)[1] = s_uvs[1].y;
			q++;
			*q++ = (long)(sr * 16 + Scrn.ofs_x - 8) | (long)(st * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
			((float *)q)[0] = s_uvs[3].x;
			((float *)q)[1] = s_uvs[3].y;
			q++;
			*q++ = (long)(sr * 16 + Scrn.ofs_x - 8) | (long)(sb * 16 + Scrn.ofs_y - 8) << 16 | (u64)Draw2DZ << 32;
		}
		*q++ = 0x1000000000008001;
		*q++ = 0xe;
		*q++ = 0;
		*q++ = 0x3f;
		{
			u32 size = (u32)((char *)q - (char *)pInitial) >> 4;
			(*vu1_bufPtr)[0] = size | 0x10000000;
			(*vu1_bufPtr)[1] = 0;
			(*vu1_bufPtr)[2] = 0;
			(*vu1_bufPtr)[3] = size | 0x50000000;
			vu1_bufPtr += size + 1;
		}
	}
}
