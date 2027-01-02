// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/menus/weapon_mod_menu_init.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

typedef struct menuModsWeaponModMenu {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 dirty_flags;
	/* 0x0c */ s32 selected_weapon;
	/* 0x10 */ s32 selected_tab;
	/* 0x14 */ s32 f14;
	/* 0x18 */ s32 f18;
	/* 0x1c */ u8 pad1C[0x48];
	/* 0x64 */ s32 f64;
	/* 0x68 */ s32 f68;
	/* 0x6c */ s32 f6C;
	/* 0x70 */ u8 pad70[4];
} menuModsWeaponModMenu_t; /* 0x74 */

typedef struct menuModsState004C1640 {
	/* 0x00 */ u8 pad0[0x26e4];
	/* 0x26e4 */ void *f26E4;
} menuModsState004C1640_t;

typedef struct menuModsHero {
	/* 0x00 */ u8 pad0[0x2318];
	/* 0x2318 */ s32 held_item;
	/* 0x231c */ u8 pad231C[0xbe4];
	/* 0x2f00 */ void **f2F00;
} menuModsHero_t;

typedef struct menuModsWeaponModWeaponWidgets {
	/* 0x00 */ s32 icon_element;
	/* 0x04 */ s32 f4;
	/* 0x08 */ s32 omega_element;
} menuModsWeaponModWeaponWidgets_t; /* 0xc */

typedef struct menuModsWeaponModWidgets {
	/* 0x00 */ s32 f0;
	/* 0x04 */ s32 f4;
} menuModsWeaponModWidgets_t;

extern menuModsWeaponModMenu_t D_30B7F8[];
extern void* MenuWeapon_Screen;
extern void* MenuWeapon_Edit;
extern u8 weaponImages[] __asm__("D_001C2040+47736");
extern s32 g_gameType;
extern s32 g_gameRules;
extern menuModsHero_t* MyHero;
extern menuModsHero_t* g_Hero[];
extern s32* gNumLocalHeroes;
extern menuModsWeaponModWeaponWidgets_t D_3D2180[10];
extern menuModsWeaponModWidgets_t D_3D2298[10];
extern menuModsWeaponModWidgets_t D_3D22E0[8];
extern s32 D_3D2320[8];

u8 D_21F978 GAME_GP_DATA = 1;
f32 D_21F97C GAME_GP_DATA = 0;
f32 D_21F980 GAME_GP_DATA = 0;
f32 D_21F984 GAME_GP_DATA = 0;
f32 D_21F988 GAME_GP_DATA = 0;
f32 D_21F98C GAME_GP_DATA = 0;
f32 D_21F990 GAME_GP_DATA = 0;

s32 GetCurrentCanvas(void);
menuModsState004C1640_t* GB_GetLocalHeroFromSlot(s32);
void MenuWeapon_CreateWidgets(void);
void* Element(void*, s32);
void SetTexture2(void*, s32);
s32 PIB_GetImage(void*, s32);
s32 SetRectangleDataSource(void*, s32);
void SetVisibility(void*, s32);
s32 GuiMain_GetSlotWeapon(s32);
s32 HasGadget(void*, s32);
s32 GuiMain_GetCurrentGadget(s32);
void GetBoundingRectangle(void*, f32*, f32*, s32*, s32*);
void SetPosition(void*, f32, f32);
void* GetGadgetDef(s32, s32);
s32 GetActivePostFXMod(void*, s32);
s32 GuiMain_GetOmegaColor(s32);
void SetColor(void*, s32);
void MenuWeapon_UpdateAlphaList(void);
s32 HasMod(void*, s32);
void* GetModPostFXDefDirectly(s32);
void GetScale(void*, f32*, f32*);
s32 NumModTotal(void*, s32);
void* GetModBasicDefDirectly(s32);
void MenuWeapon_DeselectButton(void);
void GuiSupport_SetFrameTarget___dupe2(s32, s32, void*);
void GuiSupport_ShowFrames(s32, s32);
void GuiSupport_AttachCursor();
void MenuWeapon_SelectWeapon(void);
void MenuWeapon_SelectButton(void);
void GuiSupport_ShowCursors(s32, s32);
void SetScale(void *, f32, f32);

/* Builds the weapon mod screen for the current context: loads its images, lays out the ten
   weapon slots and the two sets of eight mods, and preselects the weapon the hero holds. */
GAME_SECTION(FUN_004c1640) void FUN_004c1640(void)
{
	f32 x;
	f32 y;
	s32 sp8;
	s32 context;
	s32 held_weapon;
	menuModsWeaponModMenu_t* menu;
	menuModsState004C1640_t* hero;
	s32 i;
	s32 m;
	s32 a;
	s32 j;
	s32 k;
	void *w;
	s32 s3;
	s32 s4;
	s32 s1;

	context = GetCurrentCanvas();
	held_weapon = -1;
	menu = &D_30B7F8[context];
	hero = GB_GetLocalHeroFromSlot(context);

	menu->f0 = 0;
	menu->selected_tab = 0;
	menu->f14 = 0;
	menu->f18 = 0;
	menu->selected_weapon = 0;
	menu->f64 = 0;
	MenuWeapon_CreateWidgets();
	SetTexture2(Element(&MenuWeapon_Screen, 0x1d), 1);

	menu->f68 = PIB_GetImage(weaponImages + 8, -1);
	SetTexture2(Element(&MenuWeapon_Screen, 0x22), 1);
	SetRectangleDataSource(Element(&MenuWeapon_Screen, 0x22), menu->f68);

	menu->f6C = PIB_GetImage(weaponImages, -1);
	SetTexture2(Element(&MenuWeapon_Screen, 0x21), 1);
	SetRectangleDataSource(Element(&MenuWeapon_Screen, 0x21), menu->f6C);

	if (g_gameType == 0) {
		if (g_gameRules == 0) {
			held_weapon = MyHero->held_item;
		} else if (g_gameRules == 1) {
			{
				menuModsHero_t** p = g_Hero;
				menuModsHero_t* obj = *p;
				for (j = 0; j < 10; j++) {
					if (obj != NULL && ((s32)obj->f2F00[0x1a0 / 4] & 0x40)) {
						held_weapon = obj->held_item;
					}
					/* Retail preloads the next slot even on the final iteration. */
					obj = *++p;
				}
			}
		}
	}

	for (a = 0; a < *gNumLocalHeroes; a++) {
		SetVisibility(Element(&MenuWeapon_Screen, a + 0xdc), 0);
	}

	menu->selected_weapon = -1;
	for (s3 = 0; s3 < 10; s3++) {
		s4 = GuiMain_GetSlotWeapon(s3);
		SetVisibility(Element(&MenuWeapon_Screen, D_3D2180[s3].omega_element), 0);
		if (HasGadget(hero->f26E4, s4) != 0) {
			if (menu->selected_weapon < 0) {
				menu->selected_weapon = s3;
			}
			if (s4 == held_weapon && s4 >= 0) {
				menu->selected_weapon = s3;
			}
			for (s1 = 0; s1 < *gNumLocalHeroes; s1++) {
				if (s4 == GuiMain_GetCurrentGadget(s1)) {
					GetBoundingRectangle(Element(&MenuWeapon_Screen, D_3D2180[s3].icon_element), &x, &y, &sp8, &sp8);
					SetPosition(Element(&MenuWeapon_Screen, s1 + 0xdc), x, y);
					SetVisibility(Element(&MenuWeapon_Screen, s1 + 0xdc), 1);
				}
			}
			SetVisibility(Element(&MenuWeapon_Screen, D_3D2180[s3].icon_element), 1);
			SetTexture2(Element(&MenuWeapon_Screen, D_3D2180[s3].icon_element), *(u16*)((u8*)GetGadgetDef(s4, 0) + 0x36));
			SetTexture2(Element(&MenuWeapon_Screen, D_3D2180[s3].omega_element), 0x7581);
			{
				s32 ret = GetActivePostFXMod(hero->f26E4, s4);
				if (ret != 0) {
					SetVisibility(Element(&MenuWeapon_Screen, D_3D2180[s3].omega_element), 1);
					SetColor(Element(&MenuWeapon_Screen, D_3D2180[s3].omega_element), GuiMain_GetOmegaColor(ret));
				}
			}
		} else {
			SetVisibility(Element(&MenuWeapon_Screen, D_3D2180[s3].icon_element), 0);
		}
	}

	MenuWeapon_UpdateAlphaList();
	for (i = 1; i < 9; i++) {
		if (HasMod(hero->f26E4, i) != 0) {
			SetTexture2(Element(&MenuWeapon_Edit, D_3D2298[i].f0), *(u16*)((u8*)GetModPostFXDefDirectly(i) + 0x14));
		} else {
			SetTexture2(Element(&MenuWeapon_Edit, D_3D2298[i].f0), 0x754b);
			SetColor(Element(&MenuWeapon_Edit, D_3D2298[i].f0), 0x80404040);
		}
	}

	if (D_21F978 != 0) {
		D_21F978 = 0;
		GetScale(Element(&MenuWeapon_Edit, D_3D22E0[0].f0), &D_21F97C, &D_21F980);
		GetScale(Element(&MenuWeapon_Edit, D_3D2320[0]), &D_21F98C, &D_21F990);
		D_21F98C *= 0.75f;
		D_21F990 *= 0.75f;
		D_21F984 = D_21F97C * 0.75f;
		D_21F988 = D_21F980 * 0.75f;
	}

	for (m = 0; m < 8; m++) {
		SetScale(Element(&MenuWeapon_Edit, D_3D2320[m]), D_21F98C, D_21F990);
		if (NumModTotal(hero->f26E4, m + 1) != 0) {
			SetScale(Element(&MenuWeapon_Edit, D_3D22E0[m].f0), D_21F984, D_21F988);
			SetVisibility(Element(&MenuWeapon_Edit, D_3D2320[m]), 1);
			SetTexture2(Element(&MenuWeapon_Edit, D_3D22E0[m].f0), *(u16*)((u8*)GetModBasicDefDirectly(m + 1) + 0x1c));
		} else {
			SetScale(Element(&MenuWeapon_Edit, D_3D22E0[m].f0), D_21F97C, D_21F980);
			SetVisibility(Element(&MenuWeapon_Edit, D_3D2320[m]), 0);
			SetColor(Element(&MenuWeapon_Edit, D_3D22E0[m].f0), 0x80404040);
			SetTexture2(Element(&MenuWeapon_Edit, D_3D22E0[m].f0), 0x754b);
		}
	}

	for (a = 0; a < 3; a++) {
		menu->selected_tab = a;
		MenuWeapon_DeselectButton();
	}
	menu->selected_tab = 0;

	GuiSupport_SetFrameTarget___dupe2(context, 0, Element(&MenuWeapon_Screen, 0x23));
	GuiSupport_ShowFrames(context, 1);
	w = MenuWeapon_Screen;
	GuiSupport_AttachCursor(context, 0, w, Element(&MenuWeapon_Screen, 0x23), 0);
	w = MenuWeapon_Screen;
	GuiSupport_AttachCursor(context, 1, w, Element(&MenuWeapon_Screen, 0x23), 0);
	GuiSupport_AttachCursor(context, 2, Element(&MenuWeapon_Edit, 0x29), Element(&MenuWeapon_Edit, 0x2b), 0);
	GuiSupport_AttachCursor(context, 3, Element(&MenuWeapon_Edit, 0x29), Element(&MenuWeapon_Edit, 0x2b), 0);
	MenuWeapon_SelectWeapon();
	MenuWeapon_SelectButton();
	GuiSupport_ShowCursors(context, 2);
	menu->dirty_flags = 0xff;
}
