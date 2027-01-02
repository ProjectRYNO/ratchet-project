// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf15
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/blob/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd/src/game/ui/hud/loading_screen_draw.c
 * Includes the sine/cosine transfer from OpenRAC include/vu0.h.
 * ProjectRYNO symbols, layouts and section registration. See drawCamera.LICENSE.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#define cameraSinCos(angle, vf15) \
	__extension__({ \
		s128 lanes_; \
		__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
		__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
		VU0_OP("vcallms 0xc60\n\tqmfc2.i %0, $vf15" \
				: "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); \
		lanes_; \
	})

typedef struct loadingView {
	/* 0x000 */ u8 header[0x20];
	/* 0x020 */ s128 position;
	/* 0x030 */ f32 angle[4];
	/* 0x040 */ u8 labels[0xa68 - 0x40];
	/* 0xa68 */ u8 split;
	/* 0xa69 */ u8 overlay;
} loadingView_t;

extern loadingView_t g_TransitionData_Multiplayer;
extern s128 D_229BE0[];
extern s32 Scrn[];
extern s32 g_CurrentFontName;
s32 g_GsTransitionAddress GAME_GP_DATA = 0;
u8 g_UploadTransitionImage GAME_GP_DATA = 0;
u8 *g_RawTransitionImageData GAME_GP_DATA = 0;
s32 TransitionMP_CenterXInit GAME_GP_DATA = 0;
s32 TransitionMP_CenterX GAME_GP_DATA = 0;
s32 TransitionMP_CenterYInit GAME_GP_DATA = 0;
s32 TransitionMP_CenterY GAME_GP_DATA = 0;

extern void FontSet(s32);
extern void ClearDrawBufferLarge(s32);
extern void ResetGsRegisters(void);
extern void VU1_addGSregister(s32, u64, s32);
extern void UploadGSMemLinear(u8 *, s32, s32, s32);
extern void DrawSprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void ComposeCameraMatrix(void);
extern void SetupGifPaging(s32);
extern void DrawScreenOverlay(s32, s32, s32, s32);
extern void TransitionMP_DrawOverlay(void);
extern void TransitionMP_DrawSplashArt(void);
extern void DoGifPaging(void);
extern void TransitionMP_DrawWeaponsAndVehicleIcons(void);
extern void TransitionMP_DrawTextData(void);
extern void TransitionMP_DrawTitleText(void);
extern void Moby2dDraw(void);
extern void VU1_syncChain(s32);
extern void PatchMobyGifs(void);

static inline s128 makeRow(f32 x, f32 y, f32 z)
{
	return WORDS_JOIN_XY_ZW(floatsJoinXy(x, y), floatsJoinZ0(z));
}

static inline void eulerBasis(s128 *m, const f32 *angle)
{
	f32 sc[2];
	s32 vf15;
	f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = cameraSinCos(angle[0], vf15);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = cameraSinCos(angle[1], vf15);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = cameraSinCos(angle[2], vf15);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	m[0] = makeRow(cy * cz, cy * sz, -sy);
	m[1] = makeRow(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
	m[2] = makeRow(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Draws one frame of the loading screen: the backdrop picture, then the scene seen from the loading camera. */
GAME_SECTION(TransitionDraw_Multiplayer) void TransitionDraw_Multiplayer(void)
{
	s32 saved_font = g_CurrentFontName;
	f32 *angle;

	FontSet(0);
	ClearDrawBufferLarge(0);
	ResetGsRegisters();
	VU1_addGSregister(0x47, 0x33001, 0);
	if (g_UploadTransitionImage) {
		g_GsTransitionAddress = 0x300000;
		UploadGSMemLinear(g_RawTransitionImageData + 0x10, 0x300000, 0x200, 0x200);
		g_UploadTransitionImage = 0;
	}
	if (g_GsTransitionAddress) {
		u64 texture = (g_GsTransitionAddress >> 8) | 0x24020000 | 0x8000000640000000ULL;

		DrawSprite(0, 0, 0x200, Scrn[1], 0, 0, 0x200, 0x200, 0x80808080, texture);
	}
	angle = g_TransitionData_Multiplayer.angle;
	eulerBasis(D_229BE0, angle);
	/* The retail bases are the axis and angle arrays, past both positions. */
	*(s128 *)((u32)D_229BE0 - 0x20) = *(s128 *)((u32)angle - 0x10);
	ComposeCameraMatrix();
	if (TransitionMP_CenterXInit == 0) {
		TransitionMP_CenterXInit = 1;
		TransitionMP_CenterX = Scrn[0] >> 1;
	}
	if (TransitionMP_CenterYInit == 0) {
		TransitionMP_CenterYInit = 1;
		TransitionMP_CenterY = Scrn[1] >> 1;
	}
	SetupGifPaging(1);
	if (g_TransitionData_Multiplayer.overlay) {
		DrawScreenOverlay(0, 0, 0, 0x40);
		VU1_addGSregister(0x47, 0x33001, 0);
		TransitionMP_DrawOverlay();
	}
	TransitionMP_DrawSplashArt();
	DoGifPaging();
	if (g_TransitionData_Multiplayer.split) {
		SetupGifPaging(1);
		if (g_TransitionData_Multiplayer.overlay) {
			TransitionMP_DrawWeaponsAndVehicleIcons();
			TransitionMP_DrawTextData();
		}
		TransitionMP_DrawTitleText();
		DoGifPaging();
	}
	Moby2dDraw();
	VU1_syncChain(0x10);
	PatchMobyGifs();
	FontSet(saved_font);
}
