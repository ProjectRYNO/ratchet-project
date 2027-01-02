// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf9 -ffast-math
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/weapons/target_find_aim.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

GAME_SAVE_GPR128_PRIMER(mobyutilMB_autoTarget3DPrimer);

typedef struct mobyautoTarget3DMobyClass {
	/* 0x00 */ u8 pad0[0x46];
	/* 0x46 */ u8 kind;
} mobyautoTarget3DMobyClass_t;

typedef struct mobyautoTarget3DMoby {
	/* 0x00 */ f32 f0;
	/* 0x04 */ u8 pad4[8];
	/* 0x0c */ f32 bounding_radius;
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[3];
	/* 0x24 */ mobyautoTarget3DMobyClass_t *class_data;
	/* 0x28 */ u8 pad28[9];
	/* 0x31 */ u8 f31;
	/* 0x32 */ u8 pad32[2];
	/* 0x34 */ u16 mode_flags;
	/* 0x36 */ u8 pad36[0xbc - 0x36];
	/* 0xbc */ s16 class_id;
	/* 0xbe */ u8 padBE[2];
	/* 0xc0 */ s128 basis[3];
} mobyautoTarget3DMoby_t;

/* An object that may be aimed at, in a list ordered by score. */
typedef struct mobyautoTarget3DCandidate {
	/* 0x00 */ mobyautoTarget3DMoby_t *moby;
	/* 0x04 */ f32 score;
	/* 0x08 */ struct mobyautoTarget3DCandidate *next;
	/* 0x0c */ struct mobyautoTarget3DCandidate **link;
	/* 0x10 */ s128 position;
} mobyautoTarget3DCandidate_t;

typedef struct mobyautoTarget3DHealth {
	/* 0x00 */ u8 pad0[0x14];
	/* 0x14 */ f32 aim_height;
} mobyautoTarget3DHealth_t;

typedef struct mobyautoTarget3DTargetableMethods {
	/* 0x00 */ u8 pad0[0xc];
	/* 0x0c */ s32 (*fC)(mobyautoTarget3DMoby_t *);
	/* 0x10 */ u8 pad10[4];
	/* 0x14 */ s32 (*f14)(mobyautoTarget3DMoby_t *);
} mobyautoTarget3DTargetableMethods_t;

typedef struct mobyautoTarget3DPlayer {
	/* 0x00 */ u8 pad0[0x2f8];
	/* 0x2f8 */ s16 f2F8;
	/* 0x2fa */ u8 pad2FA[0x2f14 - 0x2fa];
	/* 0x2f14 */ s32 team;
} mobyautoTarget3DPlayer_t;

/* What the last line test met. */
typedef struct mobyautoTarget3DHit {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ mobyautoTarget3DMoby_t *moby;
	/* 0x1c */ u8 pad1C[4];
	/* 0x20 */ s128 point;
} mobyautoTarget3DHit_t;

/* The end of a line test. */
typedef struct mobyautoTarget3DPoint {
	/* 0x00 */ s128 q;
} mobyautoTarget3DPoint_t;

extern s32 g_gameType;
extern s32 SphericalWorld;
extern mobyautoTarget3DHit_t CollOutput;
extern mobyautoTarget3DMoby_t *MobyTargetableList[];
extern u8 D_26EFF0[];
extern mobyautoTarget3DPlayer_t *g_Hero[];

extern s32 CollLine_Fix(s128 *, s128 *, s32, void *, s32);
extern f32 FastArcSin(f32);
extern f32 FastArcTan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern void GetMobyBangleStats(mobyautoTarget3DMoby_t *, s32 *, s32 *);
extern mobyautoTarget3DTargetableMethods_t *MobyGetInterface___dupe2(s32, s32, s32);
extern f32 MB_CubicInterpolate(f32, f32, f32, f32, f32);
extern mobyautoTarget3DHealth_t *MB_getTargetVars(mobyautoTarget3DMoby_t *);
extern s32 MB_isCrate(mobyautoTarget3DMoby_t *);
extern s128 MB_FindGravity(s128, s32);
extern s32 GB_VehicleShouldBeTargetedByTeam(void *, s32);

/* The length of a vector. */
static inline f32 length(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt_r(vu0_reduce_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Keep the squared direction separate from the live direction in vf5. */
static inline f32 flatWayLength(s128 v)
{
	s128 saved[2];
	s128 squared;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=&j"(squared) : "j"(v));

	return vu0_read_x(vu0_sqrt_r(vu0_reduce_xyz(squared, vu0_ones()), saved));
}

/* The length of a vector's x and y. */
static inline f32 length_xy(s128 v)
{
	s128 saved[2];

	return vu0_read_x(vu0_sqrt_r(vu0_sum_xy(vu0_square(v)), saved));
}

/* The dot product of two vectors. */
static inline f32 dot(s128 a, s128 b)
{
	s128 saved[1];
	s128 sum[1];

	saved[0] = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), sum);
	return vu0_read_x(saved[0]);
}

static inline f32 dot_at(const s128 *a, const s128 *b)
{
	return dot(*a, *b);
}

/* The same with ACC in a register. */
static inline f32 dot_acc(s128 a, s128 b)
{
	s128 saved[1];
	s32 acc;

	saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
	return vu0_read_x(saved[0]);
}

static inline f32 distance(s128 a, const s128 *b)
{
	return length(vu0_sub_xyz(a, *b));
}

static inline f32 x_at(const s128 *v)
{
	return vu0_lane_x(*v);
}

static inline f32 y_at(const s128 *v)
{
	return vu0_lane_y(*v);
}

/* The kind of an object's class, 0 without one. */
static inline s32 kind_of(mobyautoTarget3DMoby_t *moby)
{
	s32 kind = 0;

	if (moby != 0 && moby->class_data != 0) {
		kind = moby->class_data->kind;
	}
	return kind;
}

/* Whether the object's own hook lets it be aimed at. */
static inline s32 is_offered(mobyautoTarget3DMoby_t *moby)
{
	s32 offered = 0;
	mobyautoTarget3DTargetableMethods_t *hook = MobyGetInterface___dupe2(moby->class_id, 12, 40);

	if (hook != 0 && hook->f14(moby) == 0) {
		offered = hook->fC(moby) == 0;
	}
	return offered;
}

mobyautoTarget3DMoby_t *MB_autoTarget3D(s128 from, s128 way, f32 farYaw, f32 farPitch, f32 range, f32 nearPitch, f32 nearYaw, s32 *count, mobyautoTarget3DMoby_t **found, s32 max,
					mobyautoTarget3DMoby_t **skipped, s32 withKind9, s32 *skippedClasses, s16 onlyShown, s16 upward, s16 withParts, s32 player) GAME_SAVE_GPR128;

/* Aims a gun: collects the objects inside a cone and within range, orders them by angle and distance and returns the
 * best one with a free line to it. Lists up to max of them, the best one first, if the caller gives a place for them. */
GAME_SECTION(MB_autoTarget3D) mobyautoTarget3DMoby_t *MB_autoTarget3D(s128 from, s128 aim_direction, f32 max_yaw, f32 max_pitch, f32 range, f32 near_pitch, f32 near_yaw, s32 *count, mobyautoTarget3DMoby_t **found, s32 max_found,
					mobyautoTarget3DMoby_t **ignored_mobys, s32 withKind9, s32 *ignored_classes, s16 onlyShown, s16 use_object_up, s16 withParts, s32 player)
{
	mobyautoTarget3DCandidate_t *tail = 0;
	mobyautoTarget3DMoby_t *best = 0;
	f32 best_score = 999999.0f;
	mobyautoTarget3DCandidate_t *head[1];
	mobyautoTarget3DMoby_t *moby;
	f32 aimYaw, aimPitch;
	s32 used;
	s32 i;

	*count = 0;
	used = 0;
	head[0] = 0;
	if (use_object_up == -1) {
		if (g_gameType == 1) {
			use_object_up = 0;
		} else {
			use_object_up = g_Hero[player]->f2F8;
		}
	}
	if (max_yaw == 0.0f) {
		return 0;
	}
	if (max_pitch == 0.0f) {
		return 0;
	}
	if (range == 0.0f) {
		return 0;
	}
	aimYaw = FastArcTan(x_at(&aim_direction), y_at(&aim_direction));
	aimPitch = FastArcTan(length_xy(aim_direction), vu0_lane_z(aim_direction));
	for (i = 0; (moby = MobyTargetableList[i]) != 0; i++) {
		s32 special, parts, kind9;
		s32 first, second;
		mobyautoTarget3DHealth_t *health;
		s128 place;
		s128 gap;
		f32 far, share, yaw, pitch, limit, score, zero;
		mobyautoTarget3DCandidate_t *entry;

		if (onlyShown != 0 && moby->f31 == 0 && moby->class_id != 0x210d) {
			continue;
		}
		special = 0;
		if (moby->class_id == 0x1a90 || moby->class_id == 0x1ade) {
			special = 1;
		}
		parts = 0;
		kind9 = MB_isCrate(moby);
		if (moby != 0 && moby->class_data != 0 && moby->class_data->kind == 22 && (moby->mode_flags & 0x4000) && moby->f31 != 0) {
			GetMobyBangleStats(moby, &first, &second);
			if (second > 0) {
				special = 1;
				parts = 1;
			}
		}
		if (kind9 != 0 && withKind9 == 0) {
			continue;
		}
		if (parts != 0 && withParts == 0) {
			continue;
		}
		health = MB_getTargetVars(moby);
		if (health == 0 && parts == 0) {
			continue;
		}
		{
			s32 kind = kind_of(moby);

			if (kind == 13) {
				if (GB_VehicleShouldBeTargetedByTeam(moby, g_Hero[player]->team) == 0) {
					continue;
				}
			} else if (kind != 5 && kind9 == 0 && parts == 0) {
				if (is_offered(moby) == 0) {
					continue;
				}
			}
		}
		if (ignored_mobys != 0) {
			s32 j;

			for (j = 0; ignored_mobys[j] != 0; j++) {
				if (moby == ignored_mobys[j]) {
					break;
				}
			}
			if (ignored_mobys[j] != 0) {
				continue;
			}
		}
		if (ignored_classes != 0) {
			s32 j;

			for (j = 0; ignored_classes[j] != -1; j++) {
				if (moby->class_id == ignored_classes[j]) {
					break;
				}
			}
			if (ignored_classes[j] != -1) {
				continue;
			}
		}
		place = moby->position;
		if (health != 0) {
			if (SphericalWorld != 0 || use_object_up != 0) {
				place = vu0_add_xyz(place, vu0_scale_xyz(moby->basis[2], vu0_load_x(health->aim_height)));
			} else {
				place = vu0_add_z(place, vu0_load_x(health->aim_height));
			}
		} else {
			if (SphericalWorld != 0 || use_object_up != 0) {
				place = vu0_add_xyz(place, vu0_scale_xyz(moby->basis[2], vu0_float_x(moby->bounding_radius * 0.0009765625f)));
			} else {
				place = vu0_add_z(place, vu0_float_x(moby->bounding_radius * 0.0009765625f));
			}
		}
		gap = vu0_sub_xyz(place, from);
		far = length(gap);
		if (range < far) {
			continue;
		}
		if (far < 0.1f) {
			continue;
		}
		zero = 0.0f;
		share = MB_CubicInterpolate(-2.0f, zero, 1.0f, zero, far / range);
		pitch = zero;
		yaw = pitch;
		if (max_yaw < 3.1415927f || max_pitch < 3.1415927f) {
			if (SphericalWorld == 0) {
				yaw = FastDiffRots(FastArcTan(vec_x(gap), vec_y(gap)), aimYaw);
				limit = max_yaw;
				if (zero < near_yaw) {
					limit = near_yaw + (limit - near_yaw) * share;
				}
				if (limit <= yaw) {
					continue;
				}
				pitch = FastDiffRots(FastArcTan(length_xy(gap), vec_z(gap)), aimPitch);
				limit = max_pitch;
				if (0.0f < near_pitch) {
					limit = near_pitch + (limit - near_pitch) * share;
				}
				if (limit <= pitch) {
					continue;
				}
			} else {
				s128 up = MB_FindGravity(from, 1);
				f32 gapUp = dot_at(&up, &gap);
				f32 wayUp = dot(up, aim_direction);
				s128 first = vu0_scale_xyz(up, vu0_float_x(gapUp));
				s128 flatGap = vu0_sub_xyz(gap, first);
				s128 rise = vu0_scale_xyz(up, vu0_float_x(wayUp));
				register s128 flatWay __asm__("vf5") = vu0_sub_xyz(aim_direction, rise);
				f32 gapLength, wayLength, both;

				both = dot(flatWay, flatGap);
				if (both < zero) {
					continue;
				}
				gapLength = length(flatGap);
				if (gapLength == 0.0f) {
					continue;
				}
				wayLength = flatWayLength(flatWay);
				if (wayLength == 0.0f) {
					continue;
				}
				yaw = 1.5707964f - FastArcSin(both / (gapLength * wayLength));
				limit = max_yaw;
				if (0.0f < near_yaw) {
					limit = near_yaw + (limit - near_yaw) * share;
				}
				if (limit <= yaw) {
					continue;
				}
				flatGap = vu0_scale_xyz(flatGap, vu0_float_x(wayLength / gapLength));
				flatGap = vu0_add_xyz(flatGap, rise);
				{
					s128 lean = flatGap;
					f32 leanLength = length(lean) * far;

					pitch = 1.5707964f - FastArcSin(dot_acc(lean, gap) / leanLength);
				}
				limit = max_pitch;
				if (0.0f < near_pitch) {
					limit = near_pitch + (limit - near_pitch) * share;
				}
				if (limit <= pitch) {
					continue;
				}
			}
		}
		score = yaw * 3.0f + pitch * (0.2f * far) + far * 0.1f;
		if (kind9 != 0 || special != 0) {
			f32 weight = range * 0.8f;

			score *= weight;
		}
		if (used < 32) {
			entry = &((mobyautoTarget3DCandidate_t *)(D_26EFF0 + 0x40))[used];
			used++;
		} else {
			entry = tail;
			*entry->link = 0;
		}
		entry->position = place;
		entry->moby = moby;
		entry->score = score;
		if (head[0] != 0) {
			mobyautoTarget3DCandidate_t *other = head[0];

			while (other != 0) {
				if (entry->score < other->score) {
					break;
				}
				other = other->next;
			}
			entry->next = other;
			if (other != 0) {
				entry->link = other->link;
				*other->link = entry;
				other->link = &entry->next;
			} else {
				tail->next = entry;
				entry->link = &tail->next;
				tail = entry;
			}
		} else {
			tail = entry;
			head[0] = entry;
			entry->link = head;
			entry->next = 0;
		}
	}
	while (head[0] != 0) {
		mobyautoTarget3DCandidate_t *item = head[0];
		mobyautoTarget3DMoby_t *target = item->moby;

		if (item->score < best_score) {
			s32 hit;
			mobyautoTarget3DPoint_t end;

			end.q = item->position;

			if (item->moby != 0 && item->moby->class_id == 0x2077) {
				f32 size = item->moby->bounding_radius * 0.0009765625f;

				end.q = vu0_sub_xyz(from, item->position);
				end.q = vu0_resize_at(&end.q, size > 1.0f ? size : 1.0f);
				end.q = vu0_add_xyz(end.q, head[0]->position);
			}
			hit = CollLine_Fix(&from, &end.q, 0x1002, target, 0) != 0;
			if (hit != 0) {
				if (target->class_id == 0x2008) {
					if (distance(head[0]->position, &CollOutput.point) < 1.15f || (CollOutput.moby != 0 && CollOutput.moby->class_id == 0x2007)) {
						hit = 0;
					}
				}
				if (hit != 0) {
					head[0] = head[0]->next;
					continue;
				}
			}
			best = target;
			best_score = head[0]->score;
		}
		if (found != 0 && *count < max_found) {
			found[(*count)++] = target;
		}
		head[0] = head[0]->next;
	}
	if (found == 0) {
		return best;
	}
	if (best != 0) {
		s32 j;

		for (j = 0; j < max_found; j++) {
			if (found[j] == best) {
				if (j != 0) {
					mobyautoTarget3DMoby_t *other = found[0];

					found[0] = best;
					found[j] = other;
				}
				break;
			}
		}
		if (j == max_found) {
			found[0] = best;
		}
	}
	if (*count < max_found) {
		found[*count] = 0;
	}
	return best;
}
