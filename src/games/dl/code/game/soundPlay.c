// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/audio/sound_voice_start.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

typedef struct soundPlaySoundDef {
	/* 0x00 */ f32 near;
	/* 0x04 */ f32 far;
	/* 0x08 */ u8 pad08[4];
	/* 0x0c */ s32 volume;
	/* 0x10 */ s32 low;
	/* 0x14 */ s32 high;
	/* 0x18 */ u8 loops;
	/* 0x19 */ u8 flags;
	/* 0x1a */ s16 kind;
} soundPlaySoundDef_t;

typedef struct soundPlayVoice {
	/* 0x00 */ u32 handle;
	/* 0x04 */ soundPlaySoundDef_t *sound;
	/* 0x08 */ s16 sound_kind;
	/* 0x0a */ s16 fA;
	/* 0x0c */ s16 volume;
	/* 0x0e */ s16 fE;
	/* 0x10 */ u8 state;
	/* 0x11 */ u8 pad11[2];
	/* 0x13 */ u8 serial;
	/* 0x14 */ s32 pitch;
	/* 0x18 */ s32 f18;
	/* 0x1c */ s32 moby;
	/* 0x20 */ s128 pos;
	/* 0x30 */ s128 offset;
	/* 0x40 */ s32 f40;
	/* 0x44 */ u8 pad44[8];
	/* 0x4c */ f32 f4C;
	/* 0x50 */ s32 timer;
	/* 0x54 */ u32 flags;
	/* 0x58 */ u8 pad58[0x28];
} soundPlayVoice_t;

typedef struct soundPlayBank {
	/* 0x00 */ u8 pad000[0x2c0];
	/* 0x2c0 */ soundPlayVoice_t voices[52];
} soundPlayBank_t;

typedef struct soundPlayMoby {
	/* 0x00 */ u8 pad00[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 pad20[0xb8 - 0x20];
	/* 0xb8 */ struct soundPlayMoby *parent;
} soundPlayMoby_t;

typedef struct soundPlayHero {
	/* 0x00 */ u32 id;
	/* 0x04 */ u8 pad4[0x266d - 0x4];
	/* 0x266d */ u8 is_local;
} soundPlayHero_t;

typedef struct soundPlayCamera {
	/* 0x00 */ s128 pos;
	/* 0x10 */ u8 pad10[0x460];
} soundPlayCamera_t;

extern soundPlayBank_t Sound;
extern s32 D_21DD88;
extern s32 screenMode;
extern s32 g_gameType;
u8 gsUniqueId GAME_GP_DATA = 0;
/* Clamp maxVolume to 0x400 when set. */
s32 D_21FCE0 GAME_GP_DATA = 0;
extern s32 kGidObjectTypeShift;
extern u32 kGidObjectTypeMask;
extern soundPlayCamera_t GameCamera[];

extern s32 MB_rand(s32);
extern s32 sound_GetFade(const void *, s32, f32, f32, f32);
extern s32 sound_GetFade___dupe2(soundPlayVoice_t *, s128 *, s128 *, s32);
extern s32 sound_GetFreeChannel(soundPlayMoby_t *);
extern soundPlayHero_t *GetObject___dupe3(soundPlayMoby_t *);
extern s32 IsFPSModeActive(soundPlayHero_t *);

/* The distance between two points. */
static inline f32 distance(const s128 *a, const s128 *b)
{
	s128 saved[2];
	s128 way = vu0_sub_xyz(*a, *b);

	return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* The player that a moby hangs on, or none. */
static inline soundPlayHero_t *hero_of(soundPlayMoby_t *moby)
{
	soundPlayHero_t *hero = GetObject___dupe3(moby);
	soundPlayHero_t *found = 0;

	if (hero != 0) {
		found = (hero->id & kGidObjectTypeMask) >> kGidObjectTypeShift ? 0 : hero;
	}
	return found;
}

/* Takes a free voice for a sound and queues it to start, at a moby (one unit up), at a position, or without one.
   Returns the voice's index, or -1 if none is free, if it would be too quiet to hear, or if the sound loops and flag 4
   does not say so. */
GAME_SECTION(sound_Play) s32 sound_Play(soundPlaySoundDef_t *sound, u32 flags, soundPlayMoby_t *moby, s128 *position, s32 volume)
{
	s32 heard = 0;
	s32 once = sound->loops == 0;
	s32 index;
	s32 pitch;

	if (!(flags & 4) ? (once ^ 1) != 0 : once) {
		return -1;
	}
	index = sound_GetFreeChannel(moby);
	if (index >= 0) {
		if (D_21FCE0 != 0) {
			sound->volume = sound->volume > 0x400 ? 0x400 : sound->volume;
		}
		Sound.voices[index].timer = 0;
		Sound.voices[index].sound = sound;
		Sound.voices[index].sound_kind = sound->kind;
		Sound.voices[index].fA = -1;
		Sound.voices[index].volume = volume;
		Sound.voices[index].moby = 0;
		Sound.voices[index].f40 = 0;
		Sound.voices[index].f4C = -1.0f;
		Sound.voices[index].offset = 0;
		if (position != 0 || moby != 0) {
			if (moby != 0) {
				Sound.voices[index].pos = moby->pos;
				Sound.voices[index].pos = vu0_add_z(Sound.voices[index].pos, vu0_const_x(0x3f800000));
			} else {
				Sound.voices[index].pos = *position;
			}
		} else {
			flags |= 0x11;
			qzero_r(&Sound.voices[index].pos);
		}
		if ((sound->flags & 0x40) && moby != 0 && moby->parent != 0) {
			soundPlayHero_t *hero = hero_of(moby->parent);

			if (hero != 0 && (g_gameType != 1 || hero->is_local != 0) && IsFPSModeActive(hero)) {
				Sound.voices[index].flags |= 0x100;
			}
		}
		if (!(flags & 0x10)) {
			if (screenMode != 0) {
				s32 i;
				s32 limit;

				for (i = 0; i < screenMode + 1; i++) {
					f32 far = distance(&Sound.voices[index].pos, &GameCamera[i].pos);
					soundPlaySoundDef_t *s = Sound.voices[index].sound;

					heard += sound_GetFade(s, 1, far, s->near, s->far);
				}
				limit = 0x400 - D_21DD88;
				if (limit < heard) {
					heard = limit;
				}
			} else {
				heard = sound_GetFade___dupe2(&Sound.voices[index], &Sound.voices[index].pos, 0, 0);
			}
		} else {
			heard = volume;
		}
		if (heard < 0x20) {
			return -1;
		}
		Sound.voices[index].flags = flags;
		Sound.voices[index].state = 7;
		Sound.voices[index].fE = 0;
		if (sound->high != sound->low) {
			pitch = MB_rand(sound->high - sound->low) + sound->low;
		} else {
			pitch = sound->high;
		}
		Sound.voices[index].f18 = 0;
		Sound.voices[index].pitch = pitch;
		Sound.voices[index].handle = 0xffffffff;
		Sound.voices[index].serial = gsUniqueId++;
	} else {
		index = -1;
	}
	return index;
}
