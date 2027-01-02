// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/ui_box_draw.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "guiVu.h"

typedef struct guiCursorUiBoxRect {
	/* 0x00 */ f32 blend;
	/* 0x04 */ f32 delta_x;
	/* 0x08 */ f32 delta_y;
	/* 0x0c */ f32 delta_width;
	/* 0x10 */ f32 delta_height;
	/* 0x14 */ f32 x;
	/* 0x18 */ f32 y;
	/* 0x1c */ f32 width;
	/* 0x20 */ f32 height;
	/* 0x24 */ f32 f24;
	/* 0x28 */ f32 fade;
	/* 0x2c */ f32 f2C;
	/* 0x30 */ f32 corner_fade;
} guiCursorUiBoxRect_t; /* 0x34 */

extern guiCursorUiBoxRect_t ui_full_screen_boxes[] __asm__("GuiSupport_CommonData+4");
extern guiCursorUiBoxRect_t D_003070D8[];
extern u8 GuiSupport_CommonData[];

extern s32 GetCurrentCanvas(void);
extern void SetCurrentCanvas___dupe2(s32);
extern void SetVisibility(s32, s32);
extern void SetPosition(s32, f32, f32);
extern void SetScale(s32, f32, f32);
extern void SetColor(s32, u32);
extern u32 GuiMain_GetTeamColor(s32, s32);
extern void SetVertexColors(s32, u32, u32, u32, u32);

/* Places and colors the GUI elements of one box from its animated rectangle and fade, including
   the two corner pieces when enabled. */
GAME_SECTION(GuiSupport_UpdateCursorWidgets) void GuiSupport_UpdateCursorWidgets(s32 context, s32 box_index)
{
	guiCursorUiBoxRect_t *box;
	s32 saved_context;
	u32 *colorPtr;
	s32 s4;
	s32 s0;
	u32 c0;
	u32 c1;
	u32 c2;
	f32 f24;
	f32 f25;
	f32 f26;
	f32 f27;
	f32 f22;
	f32 f23;
	f32 f20;
	f32 f21;
	f32 f7;
	if (context == 4)
	{
		box = &ui_full_screen_boxes[box_index];
	}
	else
	{
		box = (guiCursorUiBoxRect_t *) ((((u8 *) D_003070D8) + (context << 9)) + (box_index * 0x34));
	}
	saved_context = GetCurrentCanvas();
	SetCurrentCanvas___dupe2((GuiSupport_CommonData[0]) ? (4) : (context));
	s4 = (0x100001 + (context << 6)) + (box_index << 3);
	SetVisibility(s4 + 1, box->fade > 0.0f);
	if (box->fade > 0.0f)
	{
		f32 f0 = box->blend;
		f32 dz = box->delta_width * f0;
		f32 dw;
		f32 dx;
		f32 dy;
		f7 = (1.0f - box->fade) * 0.1f;
		dw = box->delta_height * f0;
		dx = box->delta_x * f0;
		dy = box->delta_y * f0;
		f24 = (box->width + dz) + f7;
		f25 = (box->height + dw) + (f7 * 1.33333f);
		f26 = box->x + dx;
		f27 = box->y + dy;
		if (box->corner_fade > 0.0f)
		{
			u32 col;
			f32 f1 = box->corner_fade * 0.0f;
			f24 += f1;
			f25 += f1 * 1.33333f;
			col = (s32) ((box->fade * box->corner_fade) * 128.0f);
			colorPtr = &col;
			col = (col << 24) | 0xd0d0d0;
			SetVisibility(s4 + 3, 1);
			SetPosition(s4 + 3, f26, f27);
			SetScale(s4 + 3, f24 + 0.008f, f25 + 0.008f);
			SetColor(s4 + 3, col);
			f22 = 0.01f - ((1.0f - box->corner_fade) * 0.1f);
			f23 = f22 * 1.33333f;
			col = (s32) ((box->fade * box->corner_fade) * 128.0f);
			col = (col << 24) | 0xd0d0d0;
			SetVisibility(s4 + 4, 1);
			f20 = f24 * 0.5f;
			f21 = f25 * 0.5f;
			SetPosition(s4 + 4, (f26 - f20) + f22, (f27 - f21) + f23);
			SetColor(s4 + 4, *colorPtr);
			SetVisibility(s4 + 5, 1);
			SetPosition(s4 + 5, (f26 + f20) - f22, (f27 + f21) - f23);
			SetColor(s4 + 5, col);
		}
		else
		{
			SetVisibility(s4 + 3, 0);
			SetVisibility(s4 + 4, 0);
			SetVisibility(s4 + 5, 0);
		}
		c0 = GuiMain_GetTeamColor(1, 0);
		c0 = (((s32) (((f32) (c0 >> 24)) * (box->fade * 0.75f))) << 24) | (c0 & 0xffffff);
		c1 = GuiMain_GetTeamColor(1, 1);
		c1 = (((s32) (((f32) (c1 >> 24)) * (box->fade * 0.75f))) << 24) | (c1 & 0xffffff);
		c2 = GuiMain_GetTeamColor(1, 2);
		c2 = (((s32) (((f32) (c2 >> 24)) * (box->fade * 0.75f))) << 24) | (c2 & 0xffffff);
		s0 = ((0x100001 + (context << 6)) + (box_index << 3)) + 2;
		SetPosition(s0, f26, f27);
		SetScale(s0, f24, f25);
		SetColor(s0, c0);
		SetVertexColors(s0, c2, c0, c0, c1);
	}
	SetCurrentCanvas___dupe2(saved_context);
}
