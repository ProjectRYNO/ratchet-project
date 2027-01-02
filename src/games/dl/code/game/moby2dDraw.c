// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/hud_moby_draw.c and include/vu0.h, include/vu0_fixed.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

static inline void qzero_r(void *p)
{
	register s128 zero __asm__("$0");
	*(s128 *)p = zero;
}

typedef struct matrix {
	/* 0x00 */ s128 rows[4];
} matrix_t;

typedef struct hudMobys {
	/* 0x00 */ s32 mobys[8];
	/* 0x20 */ s32 active;
	/* 0x24 */ s32 x;
	/* 0x28 */ s32 y;
	/* 0x2c */ s32 left;
	/* 0x30 */ s32 right;
	/* 0x34 */ s32 top;
	/* 0x38 */ s32 bottom;
} hudMobys_t;

typedef struct screen {
	/* 0x00 */ s32 width;
	/* 0x04 */ s32 height;
	/* 0x08 */ u8 pad08[8];
	/* 0x10 */ s32 x;
	/* 0x14 */ s32 y;
} screen_t;

typedef struct offsetPacket {
	/* 0x00 */ u8 pad00[0x20];
	/* 0x20 */ s32 x;
	/* 0x24 */ s32 y;
	/* 0x28 */ u8 pad28[8];
} offsetPacket_t;

extern hudMobys_t g_Moby2dCon;
extern u8 OcclVisibility[];
extern matrix_t D_229BE0;
extern s128 hud_moby_lights[] __asm__("DirLights+0x380");
extern s32 scene_monitor_light_color_a[2], scene_monitor_light_color_b[2], scene_monitor_light_dir_a[2], scene_monitor_light_dir_b[2];
extern screen_t Scrn;
extern offsetPacket_t gs_regs_xy_offset;
extern u8 *vu1_bufPtr;

extern void sceVu0UnitMatrix(matrix_t *);
extern void sceVu0RotMatrixZ(matrix_t *, matrix_t *, f32);
extern void sceVu0RotMatrixX(matrix_t *, matrix_t *, f32);
extern void sceVu0RotMatrixY(matrix_t *, matrix_t *, f32);
extern void ComposeCameraMatrix(void);
extern void FastMemCopy16(void *, const void *, s32);
extern void InitMobyClassDists(void);
extern void StashMobyClassDists(void);
extern void RestoreMobyClassDists(void);
extern void DrawMobysSetup(void);
extern void DrawMobyList(s32, s32, s32);
extern void DrawMobysCleanup(void);
extern void VU1_setScissor(s32, s32, s32, s32);

/* Draws the HUD's mobys, when active, with the camera at the origin and the draw window offset
   and scissored to their rectangle, then restores the full screen. */

GAME_SECTION(Moby2dDraw) void Moby2dDraw(void)
{
	if (g_Moby2dCon.active != 0) {
		matrix_t matrix;
		s32 i;

		OcclVisibility[0x7f] |= 0x80;
		sceVu0UnitMatrix(&matrix);
		sceVu0RotMatrixX(&matrix, &matrix, 0.0f);
		sceVu0RotMatrixY(&matrix, &matrix, 0.0f);
		sceVu0RotMatrixZ(&matrix, &matrix, -3.1415927f);
		FastMemCopy16(&D_229BE0, &matrix, 0x40);
		qzero_r((u8 *)&D_229BE0 - 0x20);
		ComposeCameraMatrix();
		hud_moby_lights[0] = *(s128 *)&scene_monitor_light_color_a;
		hud_moby_lights[2] = *(s128 *)&scene_monitor_light_color_b;
		hud_moby_lights[1] = *(s128 *)&scene_monitor_light_dir_a;
		hud_moby_lights[3] = *(s128 *)&scene_monitor_light_dir_b;
		DrawMobysSetup();
		InitMobyClassDists();
		StashMobyClassDists();
		gs_regs_xy_offset.x = Scrn.x - g_Moby2dCon.x;
		gs_regs_xy_offset.y = Scrn.y - g_Moby2dCon.y;
		FastMemCopy16(vu1_bufPtr, &gs_regs_xy_offset, 0x30);
		vu1_bufPtr += 0x30;
		VU1_setScissor(g_Moby2dCon.left, g_Moby2dCon.right, g_Moby2dCon.top, g_Moby2dCon.bottom);
		for (i = 0; i < 8; i++) {
			if (g_Moby2dCon.mobys[i] != 0) {
				DrawMobyList(g_Moby2dCon.mobys[i], 1, 0);
			}
		}
		gs_regs_xy_offset.x = Scrn.x;
		gs_regs_xy_offset.y = Scrn.y;
		FastMemCopy16(vu1_bufPtr, &gs_regs_xy_offset, 0x30);
		vu1_bufPtr += 0x30;
		VU1_setScissor(0, Scrn.width - 1, 0, Scrn.height - 1);
		RestoreMobyClassDists();
		DrawMobysCleanup();
	}
}
