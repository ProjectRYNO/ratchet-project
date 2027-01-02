// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/hud/ui_windows_create.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "guiVu.h"

extern s32 CreateFrameContainer(s32);

extern s32 SetVisibility(u32, s32);
extern s32 SetFrameContainerClipping(u32, s32);
extern s32 SetFrameContainerControlFlags(u32, s32, s32);
extern s32 Create_WidgetRectangle_(u32);
extern s32 SetScale(u32, f32, f32);
extern s32 SetRotation(u32, f32);
extern s32 AddFrameToContainer(u32, s32);
extern s32 SetColor(s32, u32);
extern s32 SetDropShadow(u32, s32);
extern s32 GetDigeRam(void);
extern s32 CreateScreen(s32, s32, s32, s32, s32, s32);

/* The handle of widget n in row i of a slot's panel. */
static inline s32 widget(s32 slot, s32 i, s32 n)
{
	return ((u32)slot << 12) + (i << 8) + n + 0x110000;
}

/* The handle in a slot's panel for the base handle n. */
static inline s32 panel(s32 slot, s32 n)
{
	return ((u32)slot << 12) + n;
}

/* Builds the two rows of a slot's panel below the parent: a frame of four turned corner pieces, eight tinted labels
   and two icons in each row. */
GAME_SECTION(GuiSupport_CreatePlayerFrames) void GuiSupport_CreatePlayerFrames(s32 parent, s32 slot)
{
	s32 i;

	CreateFrameContainer(panel(slot, 0x110001));
	for (i = 0; i < 2; i++) {
		CreateFrameContainer(widget(slot, i, 2));
		SetVisibility(widget(slot, i, 2), 0);
		CreateFrameContainer(widget(slot, i, 3));
		SetFrameContainerClipping(widget(slot, i, 3), 1);
		SetFrameContainerControlFlags(widget(slot, i, 3), 8, 1);
		CreateFrameContainer(widget(slot, i, 4));
		SetFrameContainerControlFlags(widget(slot, i, 4), 2, 1);
		Create_WidgetRectangle_(widget(slot, i, 5));
		SetScale(widget(slot, i, 5), 0.02f, 0.02f * 5.0f);
		SetRotation(widget(slot, i, 5), -0.785398f);
		AddFrameToContainer(widget(slot, i, 4), widget(slot, i, 5));
		Create_WidgetRectangle_(widget(slot, i, 6));
		SetScale(widget(slot, i, 6), 0.02f, 0.02f * 5.0f);
		SetRotation(widget(slot, i, 6), 0.785398f);
		AddFrameToContainer(widget(slot, i, 4), widget(slot, i, 6));
		Create_WidgetRectangle_(widget(slot, i, 7));
		SetScale(widget(slot, i, 7), 0.02f, 0.02f * 5.0f);
		SetRotation(widget(slot, i, 7), 0.785398f);
		AddFrameToContainer(widget(slot, i, 4), widget(slot, i, 7));
		Create_WidgetRectangle_(widget(slot, i, 8));
		SetScale(widget(slot, i, 8), 0.02f, 0.02f * 5.0f);
		SetRotation(widget(slot, i, 8), -0.785398f);
		AddFrameToContainer(widget(slot, i, 4), widget(slot, i, 8));
		AddFrameToContainer(widget(slot, i, 3), widget(slot, i, 4));
		Create_WidgetRectangle_(widget(slot, i, 9));
		AddFrameToContainer(widget(slot, i, 3), widget(slot, i, 9));
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 3));
		Create_WidgetRectangle_(widget(slot, i, 0xc));
		SetDropShadow(widget(slot, i, 0xc), 1);
		SetColor(widget(slot, i, 0xc), 0x80808080);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0xc));
		Create_WidgetRectangle_(widget(slot, i, 0xd));
		SetDropShadow(widget(slot, i, 0xd), 1);
		SetColor(widget(slot, i, 0xd), 0x80808080);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0xd));
		Create_WidgetRectangle_(widget(slot, i, 0xa));
		SetDropShadow(widget(slot, i, 0xa), 1);
		SetColor(widget(slot, i, 0xa), 0x80808080);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0xa));
		Create_WidgetRectangle_(widget(slot, i, 0xb));
		SetDropShadow(widget(slot, i, 0xb), 1);
		SetColor(widget(slot, i, 0xb), 0x80808080);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0xb));
		Create_WidgetRectangle_(widget(slot, i, 0x10));
		SetColor(widget(slot, i, 0x10), 0x8009098e);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0x10));
		Create_WidgetRectangle_(widget(slot, i, 0x11));
		SetColor(widget(slot, i, 0x11), 0x8009098e);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0x11));
		Create_WidgetRectangle_(widget(slot, i, 0xe));
		SetColor(widget(slot, i, 0xe), 0x8009098e);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0xe));
		Create_WidgetRectangle_(widget(slot, i, 0xf));
		SetColor(widget(slot, i, 0xf), 0x8009098e);
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0xf));
		CreateScreen(GetDigeRam(), 0, 0, 1, 0, widget(slot, i, 0x12));
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0x12));
		CreateScreen(GetDigeRam(), 0, 1, 1, 0, widget(slot, i, 0x33));
		AddFrameToContainer(widget(slot, i, 2), widget(slot, i, 0x33));
		AddFrameToContainer(panel(slot, 0x110001), widget(slot, i, 2));
	}
	AddFrameToContainer(parent, panel(slot, 0x110001));
}
