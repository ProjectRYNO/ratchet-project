// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/hero/hero_update_item_switch.c and include/vu0.h.
 * Local types, symbols and sections.
 * See ../drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
static inline f32 vu0_read_x(s128 v)
{
	f32 x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}
static inline s128 vu0_mul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}
static inline s128 vu0_sum_xy(s128 v)
{
	s128 sum;
	__asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}
static inline s128 vu0_sub_xyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 vu0_sqrt(s128 sum, s128 *saved)
{
	s128 root;
	s32 q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

typedef struct hero hero_t;
typedef struct moby moby_t;

typedef struct heroOps {
	/* 0x00 */ u8 pad0[0x1c];
	/* 0x1c */ s32 (*same_team)(hero_t *, s32);
	/* 0x20 */ u8 pad20[0x1c];
	/* 0x3c */ s32 (*set_state)(hero_t *, s32, s32, s32, s32);
	/* 0x40 */ u8 pad40[0xc];
	/* 0x4c */ s32 (*player_index)(hero_t *);
} heroOps_t;

typedef struct pVars {
	/* 0x00 */ u8 pad0[0x12];
	/* 0x12 */ u8 f12;
	/* 0x13 */ u8 pad13[0x2d1];
	/* 0x2e4 */ u8 f2E4;
} pVars_t;

typedef struct mobyClass {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ u8 sequence_count;
} mobyClass_t;

struct moby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[3];
	/* 0x24 */ mobyClass_t *moby_class;
	/* 0x28 */ moby_t *next;
	/* 0x2c */ u8 pad2C[0x80];
	/* 0xac */ pVars_t *pvars;
	/* 0xb0 */ u8 padB0[0xc];
	/* 0xbc */ s16 class_id;
};

typedef struct pad {
	/* 0x00 */ u8 pad0[0x1a4];
	/* 0x1a4 */ s32 pressed;
} pad_t;

/* What the hero holds in one place. */
typedef struct heroGadgetSlot {
	/* 0x00 */ moby_t *moby;
	/* 0x04 */ moby_t *second_moby;
	/* 0x08 */ u8 pad8[0x11];
	/* 0x19 */ u8 switch_timer;
	/* 0x1a */ u8 f1A;
	/* 0x1b */ u8 pad1B;
	/* 0x1c */ u8 f1C;
	/* 0x1d */ u8 switch_frames;
	/* 0x1e */ u8 pad1E[2];
	/* 0x20 */ s32 f20;
	/* 0x24 */ s32 f24;
	/* 0x28 */ s32 item;
	/* 0x2c */ u8 pad2C[0x24];
} heroGadgetSlot_t;

typedef struct heroEquipment {
	/* 0x00 */ s32 requested[6];
	/* 0x18 */ s32 wanted[6];
	/* 0x30 */ s32 previous[6];
	/* 0x48 */ s32 restore_previous[6];
	/* 0x60 */ s32 loading_item;
	/* 0x64 */ s32 current_weapon;
} heroEquipment_t;

struct hero {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ heroOps_t *ops;
	/* 0x18 */ u8 pad18[0x88];
	/* 0xa0 */ s128 pos;
	/* 0xb0 */ u8 padB0[0x2c0];
	/* 0x370 */ s32 state_frames;
	/* 0x374 */ u8 pad374[0x44];
	/* 0x3b8 */ s16 item_switch_cooldown;
	/* 0x3ba */ u8 pad3BA[0x236];
	/* 0x5f0 */ s32 auto_aim_target;
	/* 0x5f4 */ s16 strafe_timer;
	/* 0x5f6 */ u8 pad5F6[0x127a];
	/* 0x1870 */ s32 look_timer;
	/* 0x1874 */ u8 pad1874[0x1dc];
	/* 0x1a50 */ u16 view_flags;
	/* 0x1a52 */ u8 pad1A52[0x3e];
	/* 0x1a90 */ f32 aim_distance;
	/* 0x1a94 */ u8 pad1A94[0x85c];
	/* 0x22f0 */ heroGadgetSlot_t slots[4];
	/* 0x2430 */ u8 pad2430[0x80];
	/* 0x24b0 */ s32 chosen_items[5];
	/* 0x24c4 */ u8 pad24C4[0x108];
	/* 0x25cc */ s32 state;
	/* 0x25d0 */ u8 pad25D0[4];
	/* 0x25d4 */ s32 state_type;
	/* 0x25d8 */ u8 pad25D8[0x82];
	/* 0x265a */ u8 is_firing;
	/* 0x265b */ u8 pad265B[9];
	/* 0x2664 */ u8 item_switch_blocked;
	/* 0x2665 */ u8 pad2665;
	/* 0x2666 */ u8 wrench_forced;
	/* 0x2667 */ u8 pad2667[4];
	/* 0x266b */ u8 wrench_requested;
	/* 0x266c */ u8 stowed_for_hook;
	/* 0x266d */ u8 local;
	/* 0x266e */ u8 pad266E[6];
	/* 0x2674 */ heroEquipment_t equip;
	/* 0x26dc */ u8 pad26DC[8];
	/* 0x26e4 */ s32 inventory;
	/* 0x26e8 */ u8 pad26E8[0x600];
	/* 0x2ce8 */ f32 view_camera_yaw;
	/* 0x2cec */ u8 pad2CEC[4];
	/* 0x2cf0 */ s128 view_camera_basis;
	/* 0x2d00 */ u8 pad2D00[0x120];
	/* 0x2e20 */ f32 health;
	/* 0x2e24 */ u8 pad2E24[0xaf];
	/* 0x2ed3 */ u8 f2ED3;
	/* 0x2ed4 */ u8 pad2ED4[0xc];
	/* 0x2ee0 */ s32 f2EE0;
	/* 0x2ee4 */ u8 pad2EE4[4];
	/* 0x2ee8 */ s32 carried_moby;
	/* 0x2eec */ u8 pad2EEC[8];
	/* 0x2ef4 */ s32 vehicle;
	/* 0x2ef8 */ u8 pad2EF8[8];
	/* 0x2f00 */ pad_t *pad;
	/* 0x2f04 */ u8 pad2F04[0xc];
	/* 0x2f10 */ s32 player;
	/* 0x2f14 */ u8 pad2F14[0xb0];
	/* 0x2fc4 */ u8 f2FC4;
};

typedef struct weaponDef {
	/* 0x00 */ u8 pad0[0x20];
	/* 0x20 */ s16 kind;
	/* 0x22 */ u8 pad22[0x1e];
	/* 0x40 */ s16 f40;
} weaponDef_t;

typedef struct options {
	/* 0x00 */ u8 pad0[0xa8];
	/* 0xa8 */ u8 fA8[4];
} options_t;

typedef struct playerProgress {
	/* 0x00 */ u8 pad0[0x27];
	/* 0x27 */ u8 chosen_item[4];
} playerProgress_t;

extern options_t bootSettings;
extern playerProgress_t HeroSave;
extern s32 Level;
extern s32 g_gameType;
extern s32 mf_activeMissionIndex;
extern u8 D_220BAC;
extern moby_t *MobyInstanceChain;
extern s32 LevelChunk[];

extern void Load___dupe2(u32, s32);
extern s32 IsLoaded(s32);
extern s32 FastDecTimer___dupe4(u8 *);
extern void DeleteMoby(s32);
extern s32 MB_randRangeInt(s32, s32);
extern void MB_transAnim(moby_t *, s32, s32, f32);
extern s32 PadRingBitsOn(s32, s32, s32 *, pad_t *);
extern void GUI_SetGadgetLock(s32, s32);
extern void GUI_SetMainGadget(s32, s32, s32);
extern void GUI_SwapMainGadget(s32, s32);
extern void GUI_UnequipGadget(s32);
extern void GUI_UpdateAvailableGadgets(void);
extern s32 HudAmmo_IsQuickSelectInUse(s32);
extern s32 HudAmmo_GetMainGadget(s32);
extern void sound_KillByMoby(moby_t *, s32);
extern hero_t *GB_GetSingleHero(void);
extern void ClearIdleTweakVals(hero_t *);
extern s32 GetAutoTargetMoby(hero_t *, f32, f32, s128 *, f32, f32, s32, s32);
extern void EndFiringAnim(hero_t *);
extern weaponDef_t *GetGadgetDef(s32, s32);
extern s32 HasGadget(s32, s32);

/* The distance between two points on the ground plane. */
static inline f32 distance_xy(s128 a, s128 b)
{
	s128 saved[2];
	s128 way = vu0_sub_xyz(a, b);

	way = vu0_mul(way, way);
	way = vu0_sum_xy(way);
	return vu0_read_x(vu0_sqrt(way, saved));
}

/* The ground-plane distance from a moby to the hero, or to the hero returned by `GB_GetSingleHero`
   when none is given. */
static inline f32 distance_to(hero_t *hero, moby_t *moby)
{
	if (hero == 0) {
		hero = GB_GetSingleHero();
	}
	return distance_xy(moby->pos, hero->pos);
}

/* The address of a slot's entry in a per-slot list. */
static inline s32 *at(s32 *entries, s32 slot)
{
	return entries + slot;
}

/* Takes up the item that the player or the game asks for in one of the hero's places: the wrench and the other fixed
 * items by the buttons and the rules of the match, the item held before, or the one requested. Once its class is
 * loaded the change begins: the old item is put away and the hero's reach is set for the new one. */
void HandleGadgetSwitching(hero_t *hero, s32 slot) __asm__("FUN_00516c30");
GAME_SECTION(FUN_00516c30) void HandleGadgetSwitching(hero_t *hero, s32 slot)
{
	s32 previous_choice = hero->chosen_items[slot];
	s32 changed;
	s32 was_requested;
	s32 allowed;

	if ((Level == 1 || Level == 0x15) && mf_activeMissionIndex < 8 && LevelChunk[0] == 0 && slot == 0 &&
		hero->slots[0].item == 1) {
		return;
	}
	if (slot == 0 && hero->wrench_forced != 0 && hero->slots[0].item != 1) {
		hero->wrench_requested = 1;
		hero->stowed_for_hook = 0;
	}
	if (hero->local != 0 && slot == 0 && hero->slots[0].item == 1 && hero->equip.previous[0] == 0) {
		if (HudAmmo_GetMainGadget(hero->ops->player_index(hero)) != 0) {
			hero->chosen_items[0] = HudAmmo_GetMainGadget(hero->ops->player_index(hero));
		}
	}
	if (hero->item_switch_blocked != 0 && slot == 0 && (hero->wrench_requested == 0 || hero->slots[0].item == 1)) {
		hero->wrench_requested = 0;
		return;
	}
	changed = 0;
	allowed = 1;
	if (g_gameType == 1 && HasGadget(hero->inventory, 0xd) != 0) {
		if (D_220BAC != 0) {
			if (PadRingBitsOn(0x80, 3, 0, hero->pad) != 0 && slot == 0 && hero->slots[0].item != 0xd) {
				moby_t *moby;
				s32 near = 0;

				for (moby = MobyInstanceChain; moby != 0; moby = moby->next) {
					if (moby->class_id == 0x2075 && (moby->pvars->f2E4 == 0xa || hero->ops->same_team(hero, moby->pvars->f2E4) == 0)) {
						if (distance_to(hero, moby) <= 8.0f) {
							near = 1;
						}
					}
				}
				if (near != 0) {
					hero->equip.wanted[slot] = 0xd;
					if (hero->local != 0) {
						GUI_SetMainGadget(hero->ops->player_index(hero), 0xd, 0);
					}
					changed = 1;
					if (hero->state == 0x91) {
						hero->ops->set_state(hero, 0, 1, 0, 1);
					}
					allowed = 0;
				}
			}
		} else {
			s32 pressed;
			s32 button = 0x20;

			if (bootSettings.fA8[hero->player] == 0) {
				button = 2;
			}
			if (hero->f2EE0 != 0 && hero->item_switch_cooldown < 0xa) {
				hero->item_switch_cooldown = 0xa;
			}
			if (hero->health > 0.0f &&
				(PadRingBitsOn(button, 0xa, &pressed, hero->pad) != 0 ||
				 (PadRingBitsOn(0x10, 0xa, &pressed, hero->pad) != 0 && hero->slots[0].item == 0xd)) &&
				slot == 0 && hero->state != 0x14 && hero->item_switch_cooldown == 0 &&
				!(hero->slots[0].item == 5 && (hero->state == 1 || hero->state == 0x1d)) &&
				!(hero->local != 0 && HudAmmo_IsQuickSelectInUse(hero->ops->player_index(hero)) != 0)) {
				if (hero->slots[0].item == 0xd) {
					if (hero->local != 0) {
						GUI_UnequipGadget(hero->ops->player_index(hero));
					}
					changed = 1;
					hero->item_switch_cooldown += 0xa;
				} else {
					if (hero->slots[0].item != 0 && hero->slots[0].item != 0xd) {
						hero->equip.previous[0] = hero->slots[0].item;
					}
					hero->equip.wanted[slot] = 0xd;
					if (hero->local != 0) {
						GUI_SetMainGadget(hero->ops->player_index(hero), 0xd, 0);
					}
					changed = 1;
					if (hero->state == 0x91) {
						hero->ops->set_state(hero, 0, 1, 0, 1);
					}
					hero->item_switch_cooldown += 0xa;
				}
			}
			if (hero->slots[0].item == 0xd) {
				if (hero->slots[0].moby->pvars->f12 != 0) {
					s128 direction = hero->view_camera_basis;

					hero->auto_aim_target = GetAutoTargetMoby(hero, 8.0f, hero->view_camera_yaw, &direction, 90.0f, 90.0f, 0x11, 1);
					hero->strafe_timer = 1;
				}
			} else {
				hero->auto_aim_target = 0;
				hero->strafe_timer = 0;
			}
		}
	}
	if (allowed != 0) {
		if ((PadRingBitsOn(0x80, 3, 0, hero->pad) != 0 || hero->wrench_requested != 0) && slot == 0 &&
			hero->slots[0].item != 1 && hero->stowed_for_hook == 0 && hero->f2ED3 == 0) {
			if (hero->wrench_requested != 0) {
				if (hero->slots[0].item != 0 && hero->slots[0].item != 0xd) {
					hero->equip.previous[0] = hero->slots[0].item;
				}
			}
			hero->equip.wanted[slot] = 1;
			changed = 1;
			if (hero->local != 0 && g_gameType != 1) {
				GUI_UnequipGadget(hero->ops->player_index(hero));
			}
			GUI_UpdateAvailableGadgets();
		}
	}
	if (g_gameType != 1) {
		if (slot == 0 && hero->state_type == 0xf) {
			GUI_SetGadgetLock(hero->ops->player_index(hero), 1);
			if (hero->slots[0].item != 2) {
				hero->equip.wanted[0] = 2;
				hero->equip.previous[0] = hero->slots[0].item;
				changed = 1;
				GUI_SetMainGadget(hero->ops->player_index(hero), 2, 0);
			}
			hero->f2FC4 = 1;
		}
		if (slot == 0 && hero->state_type != 0xf && hero->slots[0].item == 2 && hero->vehicle == 0 && hero->equip.previous[0] != 0 &&
			hero->stowed_for_hook == 0) {
			hero->equip.wanted[0] = hero->equip.previous[0];
			changed = 1;
			hero->equip.previous[0] = 0;
		}
	}
	if (slot == 0 && hero->stowed_for_hook == 0 && hero->slots[0].item == 0xe && hero->equip.previous[0] != 0 && hero->equip.wanted[0] == 0) {
		changed = 1;
		hero->equip.wanted[0] = hero->equip.previous[0];
		if (hero->equip.previous[0] == 0xe) {
			hero->equip.wanted[0] = 1;
		}
	}
	hero->f2ED3 = 0;
	if (slot == 0 && hero->stowed_for_hook == 0 && hero->slots[0].item == 0xe && hero->equip.previous[0] != 0 && hero->equip.wanted[0] == 0) {
		changed = 1;
		hero->equip.wanted[0] = hero->equip.previous[0];
		if (hero->equip.previous[0] == 0xe) {
			hero->equip.wanted[0] = 1;
		}
	}
	if (slot == 0) {
		if (hero->stowed_for_hook != 0 && hero->slots[0].item != 0xe && hero->equip.wanted[0] != 0xe && hero->state_type != 0x14) {
			if (hero->slots[0].item != 0 && hero->slots[0].item != 0xd) {
				hero->equip.previous[0] = hero->slots[0].item;
			}
			changed = 1;
			hero->equip.wanted[0] = 0xe;
		}
		if (hero->stowed_for_hook == 0 && hero->f2FC4 == 0 && hero->slots[0].item != 0xd &&
			(((hero->pad->pressed & 0x20) != 0 && hero->equip.wanted[0] != 0xd) || (hero->pad->pressed & 8) != 0) &&
			hero->wrench_forced == 0 && !(hero->state == 0x13 && hero->state_frames < 8) && hero->state != 0x14) {
			s32 item = hero->chosen_items[slot];

			if (hero->slots[0].item != item && item != 0 && hero->f2EE0 == 0) {
				changed = 1;
				hero->equip.wanted[slot] = item;
				GUI_UpdateAvailableGadgets();
			}
		}
	}
	if (*at(hero->equip.restore_previous, slot) != 0) {
		s32 item;

		*at(hero->equip.restore_previous, slot) = 0;
		item = *at(hero->equip.previous, slot);
		if (item != 0 && item != ((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].item &&
			(item == 0x14 || item == 1 || HasGadget(hero->inventory, item) != 0)) {
			s32 next = *at(hero->equip.previous, slot);
			s32 asis = next;

			if (next == 0x14) {
				next = 0;
			}
			if (asis != 1) {
				hero->chosen_items[slot] = next;
			}
			hero->equip.wanted[slot] = next;
			*at(hero->equip.previous, slot) = 0;
			if (hero->local != 0) {
				GUI_SetMainGadget(hero->ops->player_index(hero), next, 0);
			}
			if (slot == 0) {
				GetGadgetDef(hero->equip.wanted[0], 0)->f40 = 0x20;
			}
			changed = 1;
		}
	}
	was_requested = 0;
	if (*at(hero->equip.requested, slot) != 0 && hero->f2EE0 == 0) {
		if (*at(hero->equip.requested, slot) != *at(hero->equip.wanted, slot)) {
			s32 item;
			s32 kept;

			/* FAKEMATCH: a dead local. The disc still has the li of this test's 1 but not its branch: flow deletes the
			 * dead assignments, jump2 then the branch around nothing, and the labels end cse's block, so the item is
			 * read again below. */
			if (slot == 1 && hero->equip.previous[slot] == 0) {
				kept = *at(hero->equip.requested, slot);
				if (kept == 0x14) {
					kept = 0;
				}
			}
			item = *at(hero->equip.requested, slot);
			if (item == 0x14) {
				*at(hero->equip.wanted, slot) = 0;
				hero->chosen_items[slot] = 0;
			} else if (g_gameType != 1 || hero->state != 0x15) {
				*at(hero->equip.wanted, slot) = item;
				if (item != 1) {
					hero->chosen_items[slot] = item;
				}
				if (slot == 0) {
					GetGadgetDef(hero->equip.wanted[0], 0)->f40 = 0x20;
				}
			}
			changed = 1;
			was_requested = 1;
		} else {
			*at(hero->equip.requested, slot) = 0;
		}
	}
	if (slot == 0 && hero->carried_moby != 0 &&
		(changed != 0 || (hero->equip.requested[0] != 0 && hero->equip.requested[0] != hero->equip.wanted[0])) && hero->equip.wanted[0] != 0xe &&
		hero->equip.wanted[0] != 1) {
		hero->equip.wanted[0] = 0;
		changed = 0;
		hero->equip.loading_item = 0;
		hero->equip.requested[0] = 0;
	}
	if (((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].f1C == 2) {
		changed = 0;
	}
	if (((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].f1C == 1) {
		if (((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_timer == 0) {
			((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_timer = ((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_frames;
		}
	}
	if (FastDecTimer___dupe4(&((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].switch_timer) == 0) {
		s32 kept;

		/* FAKEMATCH: a dead local again. The disc still loads f266C here, but the branch on it is gone: flow deletes the
		 * dead assignments and jump2 the branch around nothing, behind the last pass that could delete the load. */
		if (hero->stowed_for_hook != 0 && slot == 0) {
			kept = hero->equip.previous[slot];
			if (kept == 0x14) {
				kept = 0;
			}
		}
		if (hero->equip.wanted[slot] != 0xd) {
			changed = 0;
		}
	}
	if (slot == 0) {
		if (changed != 0) {
			if (hero->slots[0].moby != 0 && hero->slots[0].moby->state != 0xfe && hero->slots[0].moby->state != 0xfd) {
				sound_KillByMoby(hero->slots[0].moby, 1);
			}
			changed = 0;
			hero->equip.loading_item = hero->equip.wanted[slot];
		}
		if (hero->equip.loading_item != 0) {
			s32 kind = GetGadgetDef(hero->equip.loading_item, 0)->kind;

			if (IsLoaded(kind) == 0) {
				Load___dupe2(kind, hero->player);
			} else {
				changed = 1;
				hero->equip.wanted[slot] = hero->equip.loading_item;
				hero->equip.loading_item = 0;
			}
		}
	}
	if (changed != 0) {
		((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].f20 = 3;
		ClearIdleTweakVals(hero);
		hero->look_timer = MB_randRangeInt(0x32, 0x5a);
		if (hero->is_firing != 0) {
			EndFiringAnim(hero);
		}
		if (slot == 0) {
			if (hero->local != 0) {
				if (hero->equip.wanted[0] == 0xd && HudAmmo_GetMainGadget(hero->ops->player_index(hero)) != 0xd) {
					hero->equip.current_weapon = HudAmmo_GetMainGadget(hero->ops->player_index(hero));
					GUI_SwapMainGadget(hero->ops->player_index(hero), hero->equip.wanted[0]);
				} else if (((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].item == 0xd && HudAmmo_GetMainGadget(hero->ops->player_index(hero)) == 0xd) {
					GUI_SwapMainGadget(hero->ops->player_index(hero), hero->equip.current_weapon);
				}
			}
			if (((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].item == 6 && ((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].moby != 0 && ((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].moby->class_id == 0x2094) {
				s32 *held = (s32 *)((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].moby->pvars;

				if (held != 0 && *held != 0) {
					DeleteMoby(*held);
					*held = 0;
				}
			}
			switch (hero->equip.wanted[slot]) {
			case 5:
				hero->aim_distance = 207.0f;
				break;
			case 4:
				hero->aim_distance = 120.0f;
				break;
			case 2:
				hero->aim_distance = 35.0f;
				break;
			case 3:
				hero->aim_distance = 30.0f;
				break;
			case 1:
			case 14:
				hero->aim_distance = 0.0f;
				break;
			default:
				hero->aim_distance = 20.0f;
				break;
			}
			hero->view_flags &= ~0x20;
		}
		((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].f1A = 0;
		*at(hero->equip.requested, slot) = 0;
		hero->wrench_requested = 0;
		hero->stowed_for_hook = 0;
		if (((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].moby != 0 && ((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].moby->moby_class->sequence_count >= 3) {
			MB_transAnim(((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].moby, 2, 2, 0.0f);
		}
		if (((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].second_moby != 0 && slot != 3 && ((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].second_moby->moby_class->sequence_count >= 3) {
			MB_transAnim(((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].second_moby, 2, 2, 0.0f);
		}
		((hero_t *)(slot * 0x50 + (u8 *)hero))->slots[0].f24 = 3;
	} else if (was_requested != 0) {
		hero->equip.wanted[slot] = 0;
	}
	if (g_gameType != 1 && slot == 0) {
		if (previous_choice != hero->chosen_items[0] && hero->chosen_items[0] != 0) {
			HeroSave.chosen_item[hero->player] = hero->chosen_items[0];
		}
	}
}
