// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2 -ffast-math -g0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/gameplay/moby_resolve_hit.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "motionVector.h"

typedef struct motionMoby motionMoby_t;
typedef struct motionHit motionHit_t;
typedef struct motionVtbl motionVtbl_t;

typedef struct motionFlag {
	/* 0x00 */ u8 f;
} motionFlag_t;

typedef struct motionHandler {
	/* 0x00 */ u8 pad00[0x14];
	/* 0x14 */ motionVtbl_t *vt;
} motionHandler_t;

struct motionVtbl {
	/* 0x00 */ u8 pad00[0x1c];
	/* 0x1c */ s32 (*is_same_team)(motionHandler_t *, s32);
	/* 0x20 */ s32 (*get_team)(motionHandler_t *);
};

struct motionMoby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[3];
	/* 0x24 */ motionMoby_t *f24link;
	/* 0x28 */ u8 pad28[4];
	/* 0x2c */ u8 hit_slot;
	/* 0x2d */ u8 pad2D[0xb8 - 0x2d];
	/* 0xb8 */ motionMoby_t *parent;
	/* 0xbc */ s16 cls;
	/* 0xbe */ u8 padBE[2];
	/* 0xc0 */ s128 fC0;
};

typedef struct motionMobyExt {
	/* 0x00 */ u8 pad00[0x46];
	/* 0x46 */ u8 f46;
} motionMobyExt_t;

struct motionHit {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 vec;
	/* 0x20 */ motionMoby_t *attacker;
	/* 0x24 */ s32 flags;
	/* 0x28 */ u8 type;
	/* 0x29 */ u8 reaction;
	/* 0x2a */ u16 f2A;
	/* 0x2c */ f32 damage;
	/* 0x30 */ s32 f30;
};

typedef struct motionHealth {
	/* 0x00 */ f32 hp;
	/* 0x04 */ s32 maxHp;
	/* 0x08 */ u8 pad08[0x10];
	/* 0x18 */ motionMoby_t *attacker;
	/* 0x1c */ u8 pad1C[8];
	/* 0x24 */ s16 f24;
	/* 0x26 */ u8 pad26[4];
	/* 0x2a */ s16 f2A;
	/* 0x2c */ u16 f2C;
	/* 0x2e */ s16 team;
	/* 0x30 */ u8 pad30[0xd];
	/* 0x3d */ u8 f3D;
	/* 0x3e */ u8 f3E;
	/* 0x3f */ u8 pad3F[4];
	/* 0x43 */ s8 kill_credit_record;
	/* 0x44 */ u8 tracks_kill_credit;
	/* 0x45 */ u8 pad45;
	/* 0x46 */ u8 weapon_slot;
	/* 0x47 */ u8 pad47[0x31];
	/* 0x78 */ s32 damage_mask;
	/* 0x7c */ u8 pad7C[4];
	/* 0x80 */ f32 f80;
	/* 0x84 */ f32 f84;
	/* 0x88 */ f32 f88;
	/* 0x8c */ f32 damage_threshold;
} motionHealth_t;

typedef struct motionState {
	/* 0x00 */ u8 pad00[4];
	/* 0x04 */ s32 f4;
	/* 0x08 */ void *f8;
	/* 0x0c */ f32 fC;
	/* 0x10 */ u8 pad10[1];
	/* 0x11 */ u8 f11;
	/* 0x12 */ u8 pad12[1];
	/* 0x13 */ u8 f13;
	/* 0x14 */ u8 pad14[4];
	/* 0x18 */ s8 f18;
	/* 0x19 */ u8 pad19[0xf];
	/* 0x28 */ f32 f28;
	/* 0x2c */ u8 pad2C[4];
	/* 0x30 */ s32 f30;
	/* 0x34 */ u8 pad34[8];
	/* 0x3c */ f32 f3C;
	/* 0x40 */ f32 same_class_damage_scale;
	/* 0x44 */ u8 pad44[4];
	/* 0x48 */ s32 f48;
	/* 0x4c */ u8 pad4C[0x10];
	/* 0x5c */ u16 f5C;
	/* 0x5e */ u8 pad5E[2];
	/* 0x60 */ u16 f60;
	/* 0x62 */ u16 f62;
	/* 0x64 */ u16 f64;
	/* 0x66 */ u16 f66;
	/* 0x68 */ u16 f68;
	/* 0x6a */ u16 f6A;
	/* 0x6c */ u16 f6C;
	/* 0x6e */ u16 f6E;
} motionState_t;

typedef struct motionMover {
	/* 0x00 */ s32 flags;
	/* 0x04 */ u8 pad04[0x2c];
	/* 0x30 */ u8 f30;
	/* 0x31 */ u8 pad31[0x2b];
	/* 0x5c */ motionMoby_t *f5C;
	/* 0x60 */ u8 pad60[0x1c];
	/* 0x7c */ f32 f7C;
	/* 0x80 */ u8 pad80[0x64];
	/* 0xe4 */ f32 fE4;
	/* 0xe8 */ s32 fE8;
	/* 0xec */ u8 padEC[4];
	/* 0xf0 */ s32 fF0;
	/* 0xf4 */ u8 padF4[4];
	/* 0xf8 */ f32 fF8;
} motionMover_t;

typedef struct motionPlayer {
	/* 0x00 */ u8 pad00[0xa0];
	/* 0xa0 */ s128 pos;
	/* 0xb0 */ u8 padB0[0x2318 - 0xb0];
	/* 0x2318 */ s32 weapon;
	/* 0x231c */ u8 pad231C[0x26e4 - 0x231c];
	/* 0x26e4 */ u8 *inventory;
	/* 0x26e8 */ u8 pad26E8[0x2ef0 - 0x26e8];
	/* 0x2ef0 */ motionMoby_t *moby;
} motionPlayer_t;

typedef struct motionPlayerMain {
	/* 0x00 */ u8 pad00[0xa0];
	/* 0xa0 */ s128 position;
	/* 0xb0 */ u8 pad[0x2318 - 0xb0];
	/* 0x2318 */ s32 weapon;
} motionPlayerMain_t;

typedef struct motionSlot {
	/* 0x00 */ u8 pad00[0x3c];
	/* 0x3c */ motionMoby_t *moby;
} motionSlot_t;

typedef struct motionEntry468 {
	/* 0x00 */ u8 pad00[8];
	/* 0x08 */ f32 damage_scale;
	/* 0x0c */ u8 pad0C[0x18];
} motionEntry468_t;

typedef struct motionRecord {
	/* 0x00 */ s16 pad00[0x13];
	/* 0x26 */ s16 time;
	/* 0x28 */ f32 f28;
	/* 0x2c */ f32 ratio;
	/* 0x30 */ u8 pad30[8];
} motionRecord_t;

typedef struct motionTarget {
	/* 0x00 */ u8 pad00[0x1c];
	/* 0x1c */ u16 f1C;
	/* 0x1e */ s16 f1E;
} motionTarget_t;

typedef struct motionSpawnHook {
	/* 0x00 */ void *(*spawn)(motionMoby_t *, s32, s32);
	/* 0x04 */ void (*update)(void *, s32);
} motionSpawnHook_t;

typedef struct motionDeathHook {
	/* 0x00 */ u8 pad00[0x1c];
	/* 0x1c */ void (*f1C)(s32);
} motionDeathHook_t;

extern s32 worldUpdateTime;
extern s32 TN_difficultyLevel;
extern s32 g_gameType[1];
extern motionPlayerMain_t *MyHero;
f32 D_21F300 GAME_GP_DATA = 2.0f;
extern s32 DEBUG_DamageType;
extern motionSlot_t CollDamage[];
extern motionPlayer_t *g_Hero[];
extern motionEntry468_t TN_difficultyTuning[];

extern motionHealth_t *MB_getTargetVars(void *);
extern motionState_t *MB_getReactVars(void *);
extern motionMover_t *MB_GetMoveVars_2(void *);
extern motionHit_t *_MB_damage(motionMoby_t *, s32, s32);
extern s32 FastDecTimer___dupe2(s16 *);
extern motionHandler_t *GB_GetDamager(void *);
extern s32 GB_GetVehicleForMoby(void *);
extern s32 GetMobySkinBase(s32);
extern motionTarget_t *MB_GetBogeyVars(void *);
extern s16 MB_GetBogeyType(void *);
extern s32 GB_IsMobyAHero(void *);
extern s32 MB_MP_GadgetDamageIndex(void *);
extern s32 MB_GadgetDamageIndex(void *, s32);
extern s32 MB_BundleDamage(void *, s32, f32, s32);
extern s32 sound_MobyPlay___dupe3(s32, s32, void *, void *, s32);
extern motionRecord_t *GetModPostFXDefDirectly(s32);
extern s32 GetActivePostFXMod(u8 *, s32);
extern s16 GetGadgetLevel(u8 *, s32);
extern void *MobyGetInterface___dupe2(s32, s32, s32);
extern void MB_UnlockBogey(void *);
extern f32 MB_GetMoveDamper(void *);
extern void MB_StartColorFlash(void *, s32, s32, s32);
extern s32 MB_SetMoveDamper(void *, f32, s32);
extern void sound_KillByMoby(void *, s32);
extern void SpawnMoby_9479s(void *);
extern void SpawnMoby_3709(void *, s32, s32);
extern void ST_RegisterStatKill(void *, s32);
extern f32 MB_relativeXYComponent(void *, s128, void *);
extern s128 MB_scaleRelativeXY(void *, s128, void *, f32);

#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline motionMoby_t *getRoot(motionMoby_t *m)
{
	motionMoby_t *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

	return ((p1 = m->parent) != NULL) ?
		   (((p2 = p1->parent) != NULL) ?
			(((p3 = p2->parent) != NULL) ?
			 (((p4 = p3->parent) != NULL) ?
			  (((p5 = p4->parent) != NULL) ?
			   (((p6 = p5->parent) != NULL) ?
				(((p7 = p6->parent) != NULL) ?
				 (((p8 = p7->parent) == NULL) ? p7 : p8)
				: p6)
			   : p5)
			  : p4)
			 : p3)
			: p2)
		   : p1)
		  : m;
}

static inline motionSlot_t *slotOf(s32 i)
{
	return CollDamage + i;
}

static inline motionHit_t *getHit(motionMoby_t *m, s32 mask)
{
	if (m->hit_slot == 0xff || slotOf(m->hit_slot)->moby != m) {
		return 0;
	}
	return _MB_damage(m, mask, 0);
}

static inline s32 isBelow(motionMoby_t *m, motionMover_t *mover, f32 height)
{
	s32 below = 0;

	if (vu0_lane_z(m->pos) < height) {
		below = 1;
	} else if (mover->f30 != 0 && mover->fE4 < height && 0.0f < mover->f7C &&
			   vu0_lane_z(m->pos) < vu0_lane_z(MyHero->position) - 10.0f) {
		below = 1;
	}
	return (u8)below;
}

static inline s32 isFire(motionHit_t *hit)
{
	motionFlag_t fire;

	fire.f = hit != 0 ? (hit->flags & 0x20) != 0 : 0;
	return fire.f;
}

static inline f32 ratio(f32 a, f32 b)
{
	return a / b;
}

static inline motionPlayer_t *findPlayer(motionMoby_t *m, s32 kind)
{
	s32 i;
	motionPlayer_t *p;

	for (i = 0, p = g_Hero[0]; i < 10; p = g_Hero[++i]) {
		if (p != 0 && p->moby == m) {
			break;
		}
	}
	if (p != 0 && GetActivePostFXMod(p->inventory, p->weapon) != kind) {
		p = 0;
	}
	return p;
}

/* Resolves the pending hit on a moby: outputs the damage, the damage blocked as friendly fire,
   the hit direction and the reaction, and starts the status effects the hit flags ask for. */
GAME_SECTION(MB_ProcessDamage_2___dupe2) void MB_ProcessDamage_2___dupe2(motionMoby_t *moby, f32 *damage, f32 *friendly_damage, s128 *hit_direction, u8 *reaction, motionHit_t *hit)
{
	motionRecord_t rec;
	motionHealth_t *health;
	motionState_t *state;
	motionMover_t *mover;
	motionMoby_t *root;
	motionMoby_t *attackRoot;
	s32 sameTeam;

	health = MB_getTargetVars(moby);
	state = MB_getReactVars(moby);
	mover = MB_GetMoveVars_2(moby);
	*damage = 0.0f;
	*friendly_damage = 0.0f;
	*reaction = 0;
	{ register s128 zero __asm__("$0"); *hit_direction = zero; }
	if (health != 0) {
		if (health->hp <= 0.0f) {
			return;
		}
		if (health->attacker != 0) {
			if (health->attacker->state == 0xfe) {
				health->attacker = 0;
				health->f24 = 0;
			} else if (health->attacker->state == 0xfd) {
				health->attacker = 0;
				health->f24 = 0;
			}
		}
		if (health->f24 > 0) {
			if (health->f24++ >= 0x79) {
				health->attacker = 0;
				health->f24 = 0;
			}
		}
		if (health->f3E != 0) {
			health->f3E--;
		}
	}
	if (hit == 0) {
		hit = getHit(moby, health->damage_mask);
		moby->hit_slot = 0xff;
		if (mover != 0 && mover->f5C != 0) {
			motionHit_t *other = getHit(mover->f5C, health->damage_mask);

			mover->f5C->hit_slot = 0xff;
			if (other != 0 && (hit == 0 || hit->damage < other->damage)) {
				hit = other;
			}
		}
	}
	if (health != 0 && !FastDecTimer___dupe2(&health->f2A) && hit != 0 && hit->damage <= health->damage_threshold) {
		hit = 0;
	}
	if (mover != 0 && health != 0 && state != 0) {
		if ((mover->fF0 != 0 || 0.0f < mover->fF8) && state->f11 != 0 && state->f30 != 0 && mover->fE8 >= 0 &&
			((state->f30 >> mover->fE8) & 1)) {
			hit = 0;
			*damage = health->maxHp;
		}
		if (isBelow(moby, mover, state->f28)) {
			hit = 0;
			*damage = health->maxHp;
		}
	}
	if (hit != 0) {
		*damage = hit->damage;
		*reaction = hit->reaction;
		if (hit->type == 10) {
			*damage = 0.0f;
		} else if (health != 0 && health->f2A != 0) {
			*damage = hit->damage - health->damage_threshold;
		}
		if (hit->flags & 0x200) {
			*reaction = 0;
		}
		if (hit->attacker != 0) {
			s32 yes = 1;

			sameTeam = 0;
			root = getRoot(moby);
			attackRoot = getRoot(hit->attacker);
			if (g_gameType[0] == yes) {
				motionHandler_t *mine = GB_GetDamager(moby);
				s32 team = 10;
				motionHandler_t *theirs = GB_GetDamager(hit->attacker);

				if (mine != 0) {
					team = mine->vt->get_team(mine);
				} else {
					motionHealth_t *h = MB_getTargetVars(root);

					if (h != 0) {
						team = h->team;
					}
				}
				if (theirs != 0) {
					sameTeam = theirs->vt->is_same_team(theirs, team);
				} else {
					s32 other = 10;
					s32 same;
					motionHealth_t *h = MB_getTargetVars(getRoot(hit->attacker));

					if (h != 0) {
						other = h->team;
					}
					same = 0;
					if (other != 10) {
						same = other == team;
					}
					sameTeam = same;
				}
			} else {
				motionHealth_t *a = MB_getTargetVars(root);
				motionHealth_t *b = MB_getTargetVars(attackRoot);

				if (a != 0 && b != 0) {
					s32 flagA = (a->f2C & 7) != 0;
					s32 flagB = (b->f2C & 7) != 0;

					if (attackRoot->cls == 0x243c && GB_GetVehicleForMoby(moby)) {
						flagB = 0;
					}
					if (flagA && flagB) {
						sameTeam = yes;
						if (a->team != b->team) {
							sameTeam = 0;
						}
					}
				}
			}
			if (attackRoot->cls == 0x268b) {
				s32 cls = GetMobySkinBase(root->cls);

				if (cls == 0x2051 || cls == 0x99c || cls == 0x23ff) {
					*damage = 1000.0f;
				}
			}
			if (sameTeam) {
				*friendly_damage = *damage;
				*damage = 0.0f;
				*reaction = 0;
			} else {
				motionTarget_t *t = MB_GetBogeyVars(attackRoot);

				if (t != 0 && (t->f1C & 0x1000) && !(MB_GetBogeyType(moby) & 7)) {
					*damage += *damage;
				}
			}
			if (state != 0) {
				if (worldUpdateTime - state->f4 < 0x79 ||
					(!GB_IsMobyAHero(attackRoot) && attackRoot->cls != 0x268b && worldUpdateTime - state->f4 < 0x12d &&
					 *damage < health->hp)) {
					*reaction = 0;
				}
			}
			if (health != 0) {
				if (health->attacker != hit->attacker) {
					health->attacker = hit->attacker;
					if (g_gameType[0] == 1) {
						health->weapon_slot = MB_MP_GadgetDamageIndex(hit->attacker);
					} else {
						health->weapon_slot = MB_GadgetDamageIndex(hit->attacker, 0);
					}
					health->f24 = 1;
				} else if (hit->type == 9) {
					if (health->f24 < 0x3c) {
						*damage = 0.0f;
					} else {
						health->f24 = 1;
					}
				} else {
					if (health->f24 < 10) {
						*damage = 0.0f;
					} else {
						health->f24 = yes;
					}
				}
				if (health->tracks_kill_credit != 0) {
					if ((attackRoot != 0 && attackRoot->cls == 0x268b) || health->weapon_slot == 0xc8) {
						health->kill_credit_record = MB_BundleDamage(moby, MyHero->weapon, *damage, health->kill_credit_record);
					} else if (health->weapon_slot < 0x14) {
						health->kill_credit_record = MB_BundleDamage(moby, health->weapon_slot, *damage, health->kill_credit_record);
					}
				}
			}
		}
		if (moby->f24link != 0 && ((motionMobyExt_t *)moby->f24link)->f46 == 5) {
			*damage *= TN_difficultyTuning[TN_difficultyLevel].damage_scale;
		}
		if (state != 0) {
			if (state->same_class_damage_scale != 0.0f && hit->attacker != 0 && moby->cls == hit->attacker->cls) {
				*damage *= state->same_class_damage_scale;
			}
		}
		if (state != 0) {
			s32 cut;

			if (state->f13 != 0) {
				*damage *= state->f3C;
			}
			cut = *reaction;
			if (state->f18 < cut) {
				cut = state->f18;
			}
			*reaction -= cut;
		}
		if (hit->f30 & 1) {
			*hit_direction = hit->vec;
		} else {
			s128 flat = vu0_scale_xyz(moby->fC0, vu0_const_x(0xbf800000));

			*hit_direction = flat;
			*hit_direction = vu0_set_zw(flat, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3f800000, 0x45afdf66)));
		}
		if (moby->cls == 0x20b5 && hit->attacker != 0 && hit->attacker->cls == 0x268b) {
			*damage *= 0.5f;
		}
		if ((0.0f < *damage || (0.0f < *friendly_damage && (hit->flags & 0x20000))) && state != 0 &&
			!(mover != 0 && (mover->flags & 0x8000))) {
			hit->flags |= DEBUG_DamageType;
			hit->flags &= health->damage_mask;
			if (hit->flags & 0x20) {
				state->f5C |= 0x10;
				state->f68 = MAX(state->f68, 6);
			}
			if (hit->flags & 0x8000) {
				state->f5C |= 2;
				rec = *GetModPostFXDefDirectly(1);
				state->f62 = MAX(state->f62, rec.time);
			}
			if ((hit->flags & 0x40) && state->f64 == 0) {
				f32 knock;
				s32 one = 1;

				state->f5C |= 0x84;
				state->f64 = 0xb4;
				state->f6E = MAX(state->f6E, 0x14);
				if (g_gameType[0] == one) {
					sound_MobyPlay___dupe3(0x40, 0, moby, 0, 0x251c);
				} else {
					sound_MobyPlay___dupe3(0x2d, 0, moby, 0, 0x23f7);
				}
				knock = D_21F300;
				if (hit->attacker != 0) {
					motionMoby_t *m = getRoot(hit->attacker);

					if (GB_IsMobyAHero(m)) {
						motionPlayer_t *p = findPlayer(m, 8);

						if (p != 0) {
							knock = (f32)GetGadgetLevel(p->inventory, p->weapon) * 2.0f;
							knock = MAX(MIN(knock, 20.0f), 1.0f);
						}
					}
				}
				D_21F300 = knock;
			}
			if ((hit->flags & 0x80) &&
				(mover != 0 || moby->cls == 0x2722 || moby->cls == 0x2730 || moby->cls == 0x2008 || moby->cls == 0x2608 ||
				 MobyGetInterface___dupe2(moby->cls, 6, 0xd0) != 0)) {
				state->f5C |= 0x20;
				rec = *GetModPostFXDefDirectly(7);
				state->f6A = MAX(state->f6A, rec.time + 0x12);
				state->fC = 12.0f;
				if (hit->attacker != 0) {
					motionMoby_t *m = getRoot(hit->attacker);

					if (GB_IsMobyAHero(m)) {
						motionPlayer_t *p = findPlayer(m, 7);

						if (p != 0) {
							s32 level = GetGadgetLevel(p->inventory, p->weapon);

							if (level < 10) {
								f32 v = (f32)(level + 1);

								state->fC = ratio((v + v) * (f32)rec.time, 60.0f);
							} else {
								state->fC = ratio(((f32)(level - 9) * 0.222222f + 20.0f) * (f32)rec.time, 60.0f);
							}
						}
					}
				}
			}
			if ((hit->flags & 0x100) && mover != 0) {
				u8 full;

				rec = *GetModPostFXDefDirectly(6);
				health->f88 += *damage;
				full = 0;
				if ((f32)health->maxHp * rec.ratio <= health->f88) {
					full = 1;
				}
				if (full) {
					motionTarget_t *t;
					motionSpawnHook_t *hook;

					state->f5C |= 0x40;
					state->f6C = MAX(state->f6C, rec.time);
					t = MB_GetBogeyVars(moby);
					if (t != 0) {
						t->f1C |= 0x1000;
						if (t->f1E <= 0) {
							MB_UnlockBogey(moby);
						}
					}
					hook = MobyGetInterface___dupe2(0x26a9, 0, 8);
					if (hook != 0) {
						if (state->f8 == 0) {
							motionMoby_t *obj = moby;

							if (mover != 0 && mover->f5C != 0) {
								obj = mover->f5C;
							}
							state->f8 = hook->spawn(obj, state->f6C, health->f3D);
						} else {
							hook->update(state->f8, state->f6C);
						}
					}
				}
			}
			if (hit->flags & 0x2000000) {
				state->f5C |= 0x100;
			}
			if (hit->flags & 0x10000) {
				state->f5C |= 8;
				state->f66 = MAX(state->f66, 0x3c);
			}
			if (hit->flags & 0x20000) {
				state->f5C |= 4;
				rec = *GetModPostFXDefDirectly(2);
				state->f64 = MAX(state->f64, rec.time);
			}
			if ((hit->flags & 0x800000) && mover != 0) {
				f32 zero;
				s32 alive;
				s32 burst;

				state->f5C |= 1;
				zero = 0.0f;
				alive = 1;
				rec = *GetModPostFXDefDirectly(3);
				state->f60 = MAX(state->f60, rec.time);
				health->f84 += *damage;
				if (!(MB_GetMoveDamper(moby) == zero)) {
					alive = 0;
				}
				burst = 0;
				if ((f32)health->maxHp * rec.ratio <= health->f84) {
					burst = state->f48 != 6;
				}
				MB_StartColorFlash(moby, 5, 0x80804000, 0);
				if (burst) {
					MB_SetMoveDamper(moby, zero, state->f60);
					sound_KillByMoby(moby, 0);
					if (!alive) {
						SpawnMoby_9479s(moby);
					}
				} else {
					MB_SetMoveDamper(moby, rec.f28, state->f60);
				}
			}
			if ((hit->flags & 0x400) && health != 0) {
				if (mover != 0 && state != 0 && state->f48 != 6) {
					health->f80 += *damage;
					rec = *GetModPostFXDefDirectly(5);
					if ((f32)health->maxHp * rec.ratio <= health->f80) {
						motionDeathHook_t *death;

						health->hp = MAX(health->hp - *damage, 0.1f);
						health->f80 = 0.0f;
						*damage = 0.0f;
						sound_KillByMoby(moby, 0);
						SpawnMoby_3709(moby, rec.time, -1);
						death = MobyGetInterface___dupe2(0x2682, 0, 0x28);
						if (death != 0 && death->f1C != 0) {
							death->f1C(moby->cls);
						}
						ST_RegisterStatKill(moby, 0);
					}
				}
			}
		}
	}
	if (health != 0) {
		if (health->hp <= 1.0f && 0.0f < *damage) {
			*damage = MAX(*damage, 1.0f);
		}
	}
	if (health != 0) {
		if (hit != 0 && (hit->flags & 0x10)) {
			motionMoby_t *att;

			health->f3E = 10;
			att = hit->attacker;
			if ((att != 0 && att->state != 0xfe && att->state != 0xfd && att->cls == 0x10a9) || hit->f2A == 0x10a9) {
				health->f2A = 0x5a;
			}
		}
	}
	if (health != 0) {
		if (state != 0 && 0.0f < *damage && health->weapon_slot < 0x14 && health->weapon_slot == 1) {
			f32 len = MB_relativeXYComponent(moby, *hit_direction, 0);
			s128 d = vu0_sub_xyz(moby->pos, g_Hero[0]->pos);

			*hit_direction = d;
			*hit_direction = MB_scaleRelativeXY(moby, d, 0, len);
		}
	}
	if (health != 0) {
		if (hit != 0) {
			health->damage_threshold = hit->damage;
		}
	}
	if (*damage >= health->hp) {
		ST_RegisterStatKill(moby, isFire(hit));
	}
}
