// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/blob/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd/src/game/ui/hud/loading_screen_icons_draw.c
 * ProjectRYNO symbols, layouts and section registration. See drawCamera.LICENSE.
 */
#include "common.h"
#include "types.h"
#include "game_section.h"
float D_220FFC GAME_GP_DATA = 0.125f;
float incX GAME_GP_DATA = 64.0f;
float incY GAME_GP_DATA = 64.0f;
float D_221048 GAME_GP_DATA = 1.0f;
extern s32 Scrn[];
extern const s32 D_3D4E78[], D_221050[];
extern void *memcpy(void *, const void *, u32);
extern u64 GetEffectTex(s32, s32);
extern void DrawSprite___dupe2(f32, f32, f32, f32, s32, s32, s32, s32, u64, u64);
extern s8 g_LocalGameOptions[];
extern char D_355A00[][32];

extern s32 mpIsWeaponEnabled(u32);
extern void FontPrintScaled(f32, f32, u64, const char *, f32, s32);

/* Draws two headed groups of icons: a 2 by 4 grid showing those whose unlock bit is set, and a 2
   by 2 grid showing those whose `g_LocalGameOptions` byte is positive. */
GAME_SECTION(TransitionMP_DrawWeaponsAndVehicleIcons) void TransitionMP_DrawWeaponsAndVehicleIcons(void)
{
	s32 images[2][4];
	s32 i, j, k;
	f32 w, h, dx, dy, x, y, row, left;

	incX = D_220FFC * (f32)Scrn[0];
	incY = D_220FFC * (f32)Scrn[1];
	w = (f32)Scrn[0] * 0.045f;
	h = (f32)Scrn[1] * 0.045f;
	y = incY * 5.75f;
	memcpy(images, D_3D4E78, sizeof(images));
	{
		u8 unlocked[2][4] = {
			{ mpIsWeaponEnabled(2), mpIsWeaponEnabled(3), mpIsWeaponEnabled(4), mpIsWeaponEnabled(5) },
			{ mpIsWeaponEnabled(6), mpIsWeaponEnabled(7), mpIsWeaponEnabled(8), mpIsWeaponEnabled(15) }
		};

		FontPrintScaled(100.0f, y, (s32)0x80808080, D_355A00[0], D_221048, -1);
		y += h;
		dx = incX * 0.125f;
		dy = incY * 0.125f;
		for (i = 0; i < 2; i++) {
			x = 100.0f;
			row = y + (f32)i * (dy + h);
			for (j = 0; j < 4; j++) {
				if (unlocked[i][j]) {
					DrawSprite___dupe2(x, row, w, h, 0, 0, 32, 32, 0x80d6cbbeULL, GetEffectTex(images[i][j], 1));
				}
				x += dx + w;
			}
		}
		{
			s32 icons[2][2];
			memcpy(icons, D_221050, sizeof(icons));
			{
				u8 owned[2][2] = {
					{ g_LocalGameOptions[2] > 0, g_LocalGameOptions[0] > 0 },
					{ g_LocalGameOptions[1] > 0, g_LocalGameOptions[3] > 0 }
				};

				left = incX * 4.75f;
				y = incY * 5.75f;
				FontPrintScaled(left, y, (s32)0x80808080, D_355A00[1], D_221048, -1);
				y += h;
				for (k = 0; k < 2; k++) {
					x = left + dx;
					row = y + (f32)k * (dy + h);
					for (j = 0; j < 2; j++) {
						if (owned[k][j]) {
							DrawSprite___dupe2(x, row, w, h, 0, 0, 32, 32, 0x80d6cbbeULL, GetEffectTex(icons[k][j], 1));
						}
						x += dx + w;
					}
				}
			}
		}
	}
}
