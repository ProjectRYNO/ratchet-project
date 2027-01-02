// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/ui/menus/star_map_fill_list.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "../guiVu.h"

typedef struct menuPlanetsChallengeProgress {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ u8 status_flags;
	/* 0x09 */ u8 pad9[3];
} menuPlanetsChallengeProgress_t;

typedef struct menuPlanetsLevelProgress {
	/* 0x00 */ menuPlanetsChallengeProgress_t e[64];
	/* 0x300 */ u8 x300;
	/* 0x301 */ u8 pad301[3];
} menuPlanetsLevelProgress_t;

typedef struct menuPlanetsArenaListEntry {
	/* 0x00 */ u8 locked;
	/* 0x01 */ u8 completed;
	/* 0x02 */ u8 is_new;
	/* 0x03 */ u8 pad3;
	/* 0x04 */ s32 id;
	/* 0x08 */ s32 done;
} menuPlanetsArenaListEntry_t;

typedef struct menuPlanetsListRow {
	/* 0x00 */ s32 x0;
	/* 0x04 */ s32 element_root;
	/* 0x08 */ u8 pad8[0x10];
} menuPlanetsListRow_t;

typedef struct menuPlanetsList {
	/* 0x00 */ u8 pad0[0x34];
	/* 0x34 */ menuPlanetsListRow_t *rows;
	/* 0x38 */ u8 pad38[0x18];
	/* 0x50 */ s32 count;
	/* 0x54 */ s32 selected;
	/* 0x58 */ u32 flags;
} menuPlanetsList_t;

typedef struct menuPlanetsStarMapMenu {
	/* 0x00 */ u8 pad0[4];
	/* 0x04 */ s32 redraw_flags;
	/* 0x08 */ u8 pad8[0x1e4];
	/* 0x1ec */ menuPlanetsList_t list;
	/* 0x248 */ u8 pad248[0x10];
} menuPlanetsStarMapMenu_t;

typedef struct menuPlanetsChallengeDef {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ s32 x14;
} menuPlanetsChallengeDef_t;

extern menuPlanetsStarMapMenu_t D_0030B358[];
extern menuPlanetsArenaListEntry_t D_0030B5B0[];
extern menuPlanetsLevelProgress_t mf_levelStats[];
extern s32 MenuPlanet_Screen;
s32 g_focusIndex GAME_GP_DATA = 0;
u8 g_fromOtherScreen GAME_GP_DATA = 0;
u8 g_fromPlanetScreen GAME_GP_DATA = 0;
u8 g_fromMissionScreen GAME_GP_DATA = 0;
u8 g_planetToSkillsScreen GAME_GP_DATA = 0;

static inline menuPlanetsLevelProgress_t *row(s32 lv)
{
	return &mf_levelStats[(lv - 1) % 20];
}

static inline void setfl(menuPlanetsStarMapMenu_t *p)
{
	p->redraw_flags = (p->redraw_flags | 5) & ~2;
}

extern s32 GetCurrentCanvas(void);
extern void Clear(void *);
extern s32 MenuPlanet_SetupPlanetTourneyList(void);
extern s32 ConvertMissionIndex(s32, s32);
extern void *GetMissionDef(s32);
extern s32 MenuPlanet_GetTournamentLocked(s32);
extern s32 MenuPlanet_GetTournamentComplete(s32);
extern s32 MenuPlanet_GetTournamentNew(s32);
extern s32 IsGameInChallengeMode(void);
extern void Insert(void *, s32, s32);
extern s32 MenuPlanet_GetStatusIcon(u8 *, s32);
extern s32 MenuPlanet_GetStatusColor(u8 *, s32);
extern s32 Element(s32 *, s32);
extern s32 SetVisibility(s32, s32);
extern s32 SetTexture2(s32, s32);
extern s32 SetColor(s32, s32);
extern void SetTextAreaAutoScrollControl(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 SetDropShadow(u32, s32);
extern s32 SetTextAreaScrollSpeeds(u32, s32, s32, f32);
extern void SetFocus(menuPlanetsList_t *, s32);
extern s32 MenuPlanet_GetPlanetFocus(void);

// Adapted from the PAL implementation in src/pal/overlays/l01_dreadzone_station/ui/cup_list_build.c.
// Rebuilds the per-entry flags of `D_0030B5B0` (one 12-byte entry per arena slot, count = `MenuPlanet_SetupPlanetTourneyList`()),
// fills the list at `D_0030B358`[`GetCurrentCanvas`()].list, then refreshes widget 0x13 of `MenuPlanet_Screen`
// and restores the list selection from `g_focusIndex` / the pending flags g_fromOtherScreen..g_planetToSkillsScreen.
GAME_SECTION(MenuPlanet_UpdatePlanets) void MenuPlanet_UpdatePlanets(void)
{
	menuPlanetsStarMapMenu_t *menu;
	s32 count;
	s32 i;
	s32 f;

	i = 0;
	menu = &D_0030B358[GetCurrentCanvas()];
	Clear(&menu->list);
	count = MenuPlanet_SetupPlanetTourneyList();
	for (; i < count; i++) {
		s32 off = i * 12;
		s32 is_cup = D_0030B5B0[i].done;
		s32 id;
		s32 *pid = &D_0030B5B0[i].id;

		id = *pid;

		if (is_cup == 0) {
			menuPlanetsArenaListEntry_t *e = &D_0030B5B0[i];
			s32 a, b;
			s32 one;

			one = 0;

			b = row(id)->x300;
			b = ((b >> 1) & 1) ^ 1;
			a = row(id)->x300;
			a >>= 3;
			a &= 1;
			f = row(id)->x300;
			f >>= 2;
			f &= 1;
			f ^= 1;
			e->is_new = f;
			e->completed = a;
			e->locked = b;
			one = 1;
			if (id == one || id == 0x15) {
				s32 j;
				for (j = 0; j < 8; j++) {
					menuPlanetsChallengeDef_t *p = GetMissionDef(ConvertMissionIndex(id, j));
					s32 g = ((menuPlanetsChallengeProgress_t *)((id - 1) % 20 * 0x304 + j * 12 + (u8 *)mf_levelStats))->status_flags;
					if (((g >> 1) & 1) && p->x14 == 0 && !((g >> 2) & 1)) {
						D_0030B5B0[i].is_new = 1;
						break;
					}
				}
			}
		} else {
			menuPlanetsArenaListEntry_t *e;
			s32 t;
			off += (s32)D_0030B5B0;
			e = (menuPlanetsArenaListEntry_t *)off;
			e->locked = MenuPlanet_GetTournamentLocked(id);
			e->completed = MenuPlanet_GetTournamentComplete(id);
			if (*pid == 0 && (t = row(14)->x300, (t >> 3) & 1)) {
				e->is_new = 1;
			} else {
				D_0030B5B0[i].is_new = MenuPlanet_GetTournamentNew(id);
			}
		}
		if (((id != 0xe || (row(14)->x300 & 1)) && (id != 0x22 || (row(34)->x300 & 1)))
			|| IsGameInChallengeMode() != 0) {
			menuPlanetsList_t *l = &menu->list;
			menuPlanetsArenaListEntry_t *e = &D_0030B5B0[i];
			menuPlanetsListRow_t *it;
			s32 k;

			Insert(l, (s32)e, -1);
			k = l->count - 1;
			if (k < 0 && (k = l->selected) < 0) {
				it = 0;
			} else {
				it = &l->rows[k];
			}
			if (e->locked) goto on;
			if (e->completed) goto on;
			if (e->is_new) {
				s32 h;
			on:
				h = MenuPlanet_GetStatusIcon((u8 *)e, 0);
				if (h != 0) {
					s32 *q = &it->element_root;
					s32 t;
					SetVisibility(Element(q, 2), 1);
					SetTexture2(Element(q, 2), h);
					t = Element(q, 2);
					SetColor(t, MenuPlanet_GetStatusColor((u8 *)e, 0));
				} else {
					SetVisibility(Element(&it->element_root, 2), 0);
				}
			} else {
				SetVisibility(Element(&it->element_root, 2), 0);
			}
		}
	}
	SetTextAreaAutoScrollControl(Element(&MenuPlanet_Screen, 0x13), 1, 1, 1, 0, 0, 0, 0, 0);
	SetDropShadow(Element(&MenuPlanet_Screen, 0x13), 1);
	SetTextAreaScrollSpeeds(Element(&MenuPlanet_Screen, 0x13), 0xb4, 10, 0.00031f);
	if (g_fromOtherScreen != 0) {
		if (g_fromPlanetScreen != 0) {
			g_fromOtherScreen = 0;
			g_fromPlanetScreen = 0;
			SetFocus(&menu->list, g_focusIndex);
		} else if (g_fromMissionScreen != 0) {
			SetFocus(&menu->list, MenuPlanet_GetPlanetFocus());
			g_fromMissionScreen = 0;
		}
	} else {
		s32 v = MenuPlanet_GetPlanetFocus();
		SetFocus(&menu->list, v);
	}
	if (g_planetToSkillsScreen != 0) {
		g_planetToSkillsScreen = 0;
		SetFocus(&menu->list, g_focusIndex);
	}
	setfl(menu);
}
