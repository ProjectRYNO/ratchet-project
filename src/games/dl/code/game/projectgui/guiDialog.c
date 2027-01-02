// GAME_EXTRA_FLAGS: -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/ui_message_box_open.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "guiVu.h"

typedef struct guiDialogMessageBoxState {
	/* 0x00 */ u8 is_open;
	/* 0x01 */ u8 pad1[0xf];
	/* 0x10 */ s32 button_count;
	/* 0x14 */ s32 selected_button;
	/* 0x18 */ void (*callback)(s32);
	/* 0x1c */ u8 f1C;
	/* 0x1d */ u8 pad1D[0x13];
	/* 0x30 */ u8 f30;
	/* 0x31 */ u8 pad31[0x1cf];
} guiDialogMessageBoxState_t;

typedef struct guiDialogUiPoint {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
} guiDialogUiPoint_t;

extern guiDialogMessageBoxState_t ui_full_screen_message_box[] __asm__("GuiSupport_CommonData+332");
extern guiDialogMessageBoxState_t ui_player_message_boxes[] __asm__("D_003070D8+328");
extern s32 *gNumLocalHeroes;
extern s32 g_gameType;
extern s32 g_gameRules;
extern guiDialogUiPoint_t D_3D13B8[];
extern f32 D_3D13E0[];
s32 D_21F650 GAME_GP_DATA = 0;

extern void GuiMain_NoInput(s32 i, s32 a, s32 b);
extern s32 sound_CorePlay(u32 index, s32 param_a, s32 param_b);
extern s32 sound_Update(void);
extern s32 GetCurrentCanvas(void);
extern s32 SetCurrentCanvas___dupe2(s32 a);
extern s32 SetText(s32 handle, u32 value);
extern void GuiSupport_ClearButtons(s32 arg0);
extern const char *msg_string(s32 id);
extern void GuiSupport_AddButton(s32 arg0, s32 arg1);
extern s32 GuiMain_GetScreenMode(u32 index);
extern s32 SetScale(u32 id, f32 a, f32 b);
extern s32 SetTextScale2(u32 id, f32 amount);
extern s32 GetTextSizes(s32 handle, float *a, float *b);
extern s32 SetWidgetTextAreaAlignment(u32 id, s32 mask, s32 enabled);
extern s32 SetRectLTRB(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 SetPosition(s32 handle, f32 a, f32 b);
extern void GuiSupport_AttachFrame(s32 arg0, s32 arg1, s32 arg2);
extern void GuiSupport_SetFrameTarget___dupe2(s32 param_a, s32 param_b, s32 source);
extern void GuiSupport_ShowFrame(s32 mode, s32 index);
extern void GuiSupport_AttachCursor(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void GuiSupport_SelectButton(s32 context, s32 row);
extern void GuiSupport_ActivateCursor(s32 arg0, s32 arg1, s32 arg2);
extern void GuiSupport_ShowCursor(s32 kind, s32 index);
extern void GuiSupport_UpdateDialogWidgets(s32 arg0);

/* Opens a message box for a context (4 is shared) with a text, a button set chosen by number and
   a callback, locks the menus, then sizes and places the box and its buttons. An already open
   box is replaced only when force is set. */
GAME_SECTION(FUN_0049e790) void FUN_0049e790(s32 context, const char *text, void (*callback)(s32), s32 buttons, s32 unused, s32 flag, f32 timeout, s32 force)
{
	s32 j;
	guiDialogMessageBoxState_t *box;
	s32 base;
	s32 saved;
	s32 layout;
	s32 i;
	s32 button_count;
	f32 sizex;
	f32 sizey;
	f32 half;
	f32 gap;
	f32 left;
	f32 top;
	f32 right;
	f32 bottom;
	f32 x0;
	f32 y0;
	f32 x1;
	f32 y1;
	f32 clamp;
	f32 w;
	f32 bw;
	f32 bwidth;
	f32 bx0;
	f32 by0;
	f32 bx1;
	f32 width;
	f32 total;
	guiDialogUiPoint_t *pos;

	if (context == 4) {
		box = ui_full_screen_message_box;
		for (i = 0; i < *gNumLocalHeroes; i++) {
			GuiMain_NoInput(i, 3, 4);
		}
	} else {
		box = ui_player_message_boxes + context;
		GuiMain_NoInput(context, 3, 4);
		if (g_gameType == 0 && g_gameRules == 1) {
			GuiMain_NoInput(context == 0, 3, 4);
		}
	}
	if (box->is_open == 0 || force != 0) {
		sound_CorePlay(0xb, 0, 0);
		sound_Update();
		sound_Update();
		saved = GetCurrentCanvas();
		SetCurrentCanvas___dupe2(context);
		box->callback = callback;
		box->f1C = 0;
		box->is_open = 1;
		SetText((context << 6) + 0x130004, (u32)text);
		GuiSupport_ClearButtons(context);
		switch (buttons) {
		case 0:
			break;
		case 1:
			box->f1C = 1;
			break;
		case 2:
		case 6:
			GuiSupport_AddButton(context, (s32)msg_string(0x102d));
			break;
		case 3:
			GuiSupport_AddButton(context, (s32)msg_string(0x14f1));
			GuiSupport_AddButton(context, (s32)msg_string(0x14f0));
			break;
		case 5:
			GuiSupport_AddButton(context, (s32)msg_string(0x1398));
			GuiSupport_AddButton(context, (s32)msg_string(0x3466));
			GuiSupport_AddButton(context, (s32)msg_string(0x3641));
			break;
		case 7:
			GuiSupport_AddButton(context, (s32)msg_string(0x14f0));
			GuiSupport_AddButton(context, (s32)msg_string(0x14f1));
			break;
		}
		base = context << 6;
		layout = GuiMain_GetScreenMode(context);
		SetScale(base + 0x130004, D_3D13E0[layout], 1.0f);
		switch (D_21F650) {
		case 1:
			SetTextScale2(base + 0x130004, 0.048076924f);
			break;
		case 0:
		default:
			SetTextScale2(base + 0x130004, 0.036057692f);
			break;
		}
		D_21F650 = 0;
		GetTextSizes(base + 0x130004, &sizex, &sizey);
		if (sizex < 0.3f) {
			clamp = 0.3f;
		} else {
			clamp = sizex;
		}
		sizex = clamp + 0.01f;
		if (0.0f < timeout) {
			sizey = timeout;
			if (buttons == 6) {
				SetWidgetTextAreaAlignment(base + 0x130004, 0, 0);
			} else {
				SetWidgetTextAreaAlignment(base + 0x130004, 1, 0);
			}
		} else {
			if (0.15f < sizey) {
				clamp = sizey;
			} else {
				clamp = 0.15f;
			}
			sizey = clamp;
			if (buttons == 6) {
				SetWidgetTextAreaAlignment(base + 0x130004, 0, 1);
			} else {
				SetWidgetTextAreaAlignment(base + 0x130004, 1, 1);
			}
		}
		half = 0.5f;
		pos = &D_3D13B8[GuiMain_GetScreenMode(context)];
		gap = 0.0133333f;
		top = pos->y - sizey * half;
		top = top < 0.1f ? 0.1f : top;
		bottom = top + sizey;
		left = pos->x - sizex * half;
		right = pos->x + sizex * half;
		SetRectLTRB(base + 0x130004, left, top, right, bottom);
		button_count = box->button_count;
		if (button_count != 0) {
			if (buttons == 5) {
				width = right - left;
				y0 = bottom + gap;
				w = width - 0.01f;
				w = D_3D13E0[layout] < w ? D_3D13E0[layout] : w;
				box->selected_button = 2;
				x0 = left;
				y1 = y0 + 0.05f;
				if (w + 0.01f < width) {
					x0 = left + (width - (w + 0.01f)) * half;
				}
				x1 = x0 + w;
				for (i = button_count - 1; i >= 0; i--) {
					SetRectLTRB(base + 0x130005 + i * 2, x0, y0, x1, y1);
					SetPosition(base + 0x130006 + i * 2, (x1 + x0) * 0.5f, (y1 + y0) * 0.5f);
					y0 += gap + 0.05f;
					y1 += gap + 0.05f;
				}
				bottom = y0 - gap;
			} else {
				total = (f32)(button_count - 1) * 0.01f;
				box->selected_button = 0;
				bwidth = right - left;
				bx0 = left;
				by0 = bottom + gap + 0.03f;
				bw = (bwidth - total) / (f32)button_count;
				bw = bw < 0.2f ? bw : 0.2f;
				bottom = by0 + 0.05f;
				if (bw * (f32)button_count + total < bwidth) {
					bx0 = left + (bwidth - (bw * (f32)button_count + total)) * half;
				}
				bx1 = bx0 + bw;
				for (j = 0; j < box->button_count; j++) {
					SetRectLTRB(base + 0x130005 + j * 2, bx0, by0, bx1, bottom);
					SetPosition(base + 0x130006 + j * 2, (bx1 + bx0) * half, (bottom + by0) * half);
					bx0 += bw + 0.01f;
					bx1 += bw + 0.01f;
				}
			}
		}
		left -= 0.01f;
		top -= gap;
		right += 0.01f;
		bottom += gap;
		SetRectLTRB(base + 0x130003, left, top, right, bottom);
		GuiSupport_AttachFrame(context, 1, base + 0x130002);
		GuiSupport_SetFrameTarget___dupe2(context, 1, base + 0x130003);
		GuiSupport_ShowFrame(context, 1);
		if (box->button_count > 0) {
			GuiSupport_AttachCursor(context, 3, base + 0x130002, base + 0x130003, 0);
			GuiSupport_SelectButton(context, box->selected_button);
			GuiSupport_ActivateCursor(context, 3, 1);
			GuiSupport_ShowCursor(context, 3);
		}
		GuiSupport_UpdateDialogWidgets(context);
		SetCurrentCanvas___dupe2(saved);
	}
	box->f30 = flag;
}
