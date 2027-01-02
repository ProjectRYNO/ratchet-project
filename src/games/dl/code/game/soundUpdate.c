// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf6
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/audio/sound_update.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

typedef struct soundUpdateSoundDef {
	/* 0x00 */ u8 pad0[0x18];
	/* 0x18 */ u8 loops;
	/* 0x19 */ u8 flags;
	/* 0x1a */ s16 s1A;
	/* 0x1c */ s32 s1C;
} soundUpdateSoundDef_t;

typedef struct soundUpdateSoundMoby {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s128 pos;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[0xc0 - 0x21];
	/* 0xc0 */ s128 mtx[3];
} soundUpdateSoundMoby_t;

typedef struct soundUpdateSoundSlot {
	/* 0x00 */ u32 handle;
	/* 0x04 */ soundUpdateSoundDef_t *info;
	/* 0x08 */ s32 pad08;
	/* 0x0c */ s16 vol;
	/* 0x0e */ u16 occ_index;
	/* 0x10 */ u8 state;
	/* 0x11 */ u8 pad11[2];
	/* 0x13 */ u8 serial;
	/* 0x14 */ s32 s14;
	/* 0x18 */ s32 s18;
	/* 0x1c */ soundUpdateSoundMoby_t *moby;
	/* 0x20 */ s128 pos;
	/* 0x30 */ s128 offs;
	/* 0x40 */ s32 s40;
	/* 0x44 */ u8 pad44[0xc];
	/* 0x50 */ s32 timer;
	/* 0x54 */ s32 flags;
	/* 0x58 */ s16 s58;
	/* 0x5a */ s16 s5A;
	/* 0x5c */ u8 occ_history[36];
} soundUpdateSoundSlot_t;

typedef struct soundUpdateSoundState {
	/* 0x00 */ s32 vol[8];
	/* 0x20 */ s32 prev[8];
	/* 0x40 */ u8 b40;
	/* 0x41 */ u8 b41;
	/* 0x42 */ u8 b42;
	/* 0x43 */ u8 reverb_flags;
	/* 0x44 */ s32 s44;
	/* 0x48 */ s32 ring_i;
	/* 0x4c */ s32 pad4C;
	/* 0x50 */ s128 ring[4];
	/* 0x90 */ s32 tbl90[132];
	/* 0x2a0 */ s32 sA8;
	/* 0x2a4 */ s16 sAC;
	/* 0x2a6 */ s16 sAE;
	/* 0x2a8 */ s32 pad2A8;
	/* 0x2ac */ s32 sB4;
	/* 0x2b0 */ u8 pad2B0[0x10];
	/* 0x2c0 */ soundUpdateSoundSlot_t slots[52];
	/* 0x1cc0 */ s128 vecs[6];
	/* 0x1d20 */ s32 update_flags;
} soundUpdateSoundState_t;

typedef struct soundUpdateHero {
	/* 0x00 */ u8 pad0[0x190];
	/* 0x190 */ s128 velocity;
} soundUpdateHero_t;

typedef struct soundUpdateReverbSettings {
	/* 0x00 */ s32 x0;
	/* 0x04 */ s32 x4;
	/* 0x08 */ s32 x8;
	/* 0x0c */ s32 xC;
	/* 0x10 */ s32 x10;
} soundUpdateReverbSettings_t;

extern soundUpdateSoundState_t Sound;
extern s128 Camera;
extern s128 D_21FCD0;
extern s32 StreamSys;
extern s32 g_gameType;
extern s32 cameraWater[] __asm__("GameCamera+1120");
extern u8 *g_Hero[];
extern f32 NtscPalFrameTimeInSecondsFloat;
extern s32 Level;
extern s32 gameMode;
extern u8 InFrontEnd;
extern s32 D_21EDA0;
extern s32 worldUpdateTime;

extern s32 snd_FlushSoundCommands(void);
extern void sound_setVolumes(void);
extern void Update___dupe54(void *, f32);
extern void snd_SetReverbEx(s32, s32, s32, s32, s32);
extern s32 snd_AutoReverb(s32, s32, s32, s32);
extern void sound_CamOfs(s128 *, s128 *);
extern soundUpdateHero_t *GB_GetLocalHeroFromSlot(s32);
extern void snd_SetMasterVolume(s32, s32);
extern void snd_SetMasterVolumeDucker(s32, soundUpdateReverbSettings_t *);
extern void FastMemSet(void *, s32, s32);
extern s32 FastDecTimer(s32 *);
extern s32 sound_GetFade___dupe2(soundUpdateSoundSlot_t *, s128 *, s128 *, s32);
extern s32 sound_Occl(soundUpdateSoundSlot_t *, s128 *, s128 *);
extern s32 sound_GetPan(soundUpdateSoundSlot_t *, s128 *);
extern s32 FastCountChars(u8 *, s32);
extern void snd_StopSound(s32);
extern void snd_SoundIsStillPlaying_CB(s32, void *, void *);
extern s32 snd_GetDopplerPitchMod(s32);
extern void snd_SetSoundParams_CB(s32, s32, s32, s32, s32, s32, void *, void *);
extern void snd_PlaySoundVolPanPMPB_CB(s32, s32, s32, s32, s32, s32, void *, void *);
extern void sound_FreshenCB(s32, s64);
extern void sound_PlayCB(s32, s64);
extern void music_Update(void);
extern void Process(void);
extern void Process___dupe2(void);

static inline s32 is_less(f32 a, f32 b)
{
	s32 r = a < b;
	return (u8)r;
}

/* The root of a squared length. */
static inline f32 sqrt_len(s128 sum)
{
	s128 saved[2];
	s128 root = vu0_sqrt(sum, saved);

	return vu0_read_x(root);
}

static inline void copy(s128 *d, s128 *a)
{
	*d = *a;
}

static inline void turn(s128 *d, s128 *a, s128 *m)
{
	*d = vu0_turn(*a, m);
}

static inline void add_ab(s128 *d, s128 *a, s128 *b)
{
	*d = vu0_add_xyz(*a, *b);
}

static inline void lower_one(s128 *d)
{
	*d = vu0_sub_z(*d, vu0_lit_x(1.0f));
}

static inline void raise_one(s128 *d)
{
	*d = vu0_add_z(*d, vu0_lit_x(1.0f));
}

static inline void sub_ab(s128 *d, s128 *a, s128 *b)
{
	*d = vu0_sub_xyz(*a, *b);
}

static inline s128 div_by(s128 v, f32 f)
{
	return vu0_scale_here(v, vu0_float_here(1.0f / f));
}

static inline s128 sum3(s128 v)
{
	s128 ones = vu0_ones();
	s32 acc;

	return vu0_sum_acc(v, ones, acc);
}

static inline s128 sum4(s128 a, s128 b)
{
	s128 v = vu0_mul(a, b);
	s128 ones = vu0_ones();
	s32 acc;

	return vu0_sum_acc(v, ones, acc);
}

static inline f32 dot_xyz(s128 a, s128 b)
{
	s128 part[1], saved = sum4(a, b);
	part[0] = saved;
	return vu0_read_x(saved);
}

static inline void reverb(s32 core, s32 a, s32 b, s32 c, s32 d, s32 e)
{
	soundUpdateReverbSettings_t r;
	r.x0 = a;
	r.x4 = b;
	r.x8 = c;
	r.xC = d;
	r.x10 = e;
	snd_SetMasterVolumeDucker(core, &r);
}

static inline s32 is_wet(void)
{
	if (cameraWater[0] != 0) {
		return 1;
	}
	return 0;
}

static inline s64 level_muted(void)
{
	s32 muted = 0;
	if (Level == 0 || Level >= 0x28) {
		muted = 1;
	}
	return muted;
}

/* Whether a flag of the word is set. */
static inline s32 has_flag(s32 flags, s32 bit)
{
	s32 on = (flags & bit) != 0;
	return (u8)on;
}

/* Per-frame sound update: sets reverb and group volumes, estimates the listener velocity, then
   updates each of the 52 voices' position, volume, occlusion and pitch and sends the commands to
   the driver. */
GAME_SECTION(sound_Update) s32 sound_Update(void)
{
	s128 probe;
	s128 to_listener;
	s32 i;
	s32 underwater = 0;
	s128 velocity;
	f32 water;
	soundUpdateSoundSlot_t *slots;

	if (g_gameType != 1) {
		underwater = is_wet();
	}
	water = 0.0f;
	if (underwater) {
		water = *(f32 *)(g_Hero[0] + 0x2e0);
	}
	slots = Sound.slots;
	snd_FlushSoundCommands();
	sound_setVolumes();
	Update___dupe54(&StreamSys, NtscPalFrameTimeInSecondsFloat);
	{
		u8 reverb_flags = Sound.reverb_flags;
		if (reverb_flags & 8) {
			snd_SetReverbEx(2, 0, 0, 0, 0);
		} else if (reverb_flags & 0x13) {
			snd_SetReverbEx(2, Sound.b40, Sound.sB4, Sound.b41, Sound.b42);
		} else if (reverb_flags & 4) {
			snd_AutoReverb(2, Sound.sB4, 0xc, 3);
		}
	}
	Sound.reverb_flags = 0;
	if (!(g_gameType != 0 && level_muted()) && (gameMode == 0 || gameMode == 2) && InFrontEnd == 0) {
		sound_CamOfs(&probe, 0);
	}
	{
		s32 j, k, n, h;
		f32 base;
		soundUpdateHero_t *hero;
		s128 delta;
		n = 0;
		velocity = 0;
		h = Sound.ring_i + 1;
		h %= 4;
		Sound.ring_i = h;
		Sound.ring[h] = Camera;
		base = 0.0f;
		hero = GB_GetLocalHeroFromSlot(0);
		if (hero != 0) {
			base = sqrt_len(vu0_dot_xyz(hero->velocity, hero->velocity));
		}
		j = Sound.ring_i;
		k = (j + 3) % 4;
		while (k != Sound.ring_i) {
			f32 len;
			s128 from = Sound.ring[k];
			delta = vu0_sub_xyz(Sound.ring[j], from);
			len = sqrt_len(sum3(vu0_square(delta)));
			if (!is_less(len, base + 1.0f)) {
				break;
			}
			j = k;
			velocity = vu0_add_xyz(velocity, delta);
			k = (j + 3) % 4;
			n++;
		}
		if (n >= 2) {
			velocity = div_by(velocity, n);
		}
	}
	if (D_21EDA0 != 0 || Sound.sAC > 0) {
		f32 div = 1.0f;
		f32 v = Sound.vol[0];
		s32 r;
		if (D_21EDA0 == 0) {
			if (Sound.sAC == 2) {
				Sound.sAC = 3;
				Sound.sAE = 30;
			}
		} else if (Sound.sAC == 0) {
			if (D_21EDA0 == 2) {
				Sound.sAC = 2;
			} else {
				Sound.sAC = 1;
				Sound.sAE = 30;
			}
		}
		Sound.sAE--;
		switch (Sound.sAC) {
		case 3:
			div = Sound.sAE / 30.0f * 3.0f + 1.0f;
			if (Sound.sAE <= 0) {
				Sound.sAC = 0;
			}
			break;
		case 1:
			div = (1.0f - Sound.sAE / 30.0f) * 3.0f + 1.0f;
			if (Sound.sAE <= 0) {
				Sound.sAC = 2;
			}
			break;
		case 2:
			div = 4.0f;
			break;
		}
		v /= div;
		r = v;
		snd_SetMasterVolume(0, r);
		snd_SetMasterVolume(3, r);
	} else if (gameMode == 2) {
		Sound.vol[1] = 0;
		snd_SetMasterVolume(1, 0);
		Sound.vol[0] >>= 1;
		snd_SetMasterVolume(0, Sound.vol[0]);
		Sound.vol[3] >>= 1;
		snd_SetMasterVolume(3, Sound.vol[3]);
	} else {
		if (has_flag(Sound.update_flags, 2)) {
			s32 v = Sound.vol[1];
			if (underwater) {
				v = v * 3 / 5;
			}
			Sound.vol[1] = v;
			snd_SetMasterVolume(1, v);
		}
		if (has_flag(Sound.update_flags, 1)) {
			snd_SetMasterVolume(0, Sound.vol[0]);
		}
		if (has_flag(Sound.update_flags, 8)) {
			snd_SetMasterVolume(3, Sound.vol[3]);
		}
	}
	if (has_flag(Sound.update_flags, 0x10)) {
		snd_SetMasterVolume(4, Sound.vol[4]);
	}
	if (has_flag(Sound.update_flags, 4)) {
		if (Sound.vol[2] < 5) {
			snd_SetMasterVolumeDucker(0, 0);
			snd_SetMasterVolumeDucker(1, 0);
		} else {
			reverb(0, 6, 0x3b, 0x6666, 0x8000, 0x8000);
			reverb(1, 7, 0x3b, 0x8ccc, 0x8000, 0x8000);
		}
		snd_SetMasterVolume(7, Sound.vol[2]);
		snd_SetMasterVolume(6, Sound.vol[2]);
		snd_SetMasterVolume(8, Sound.vol[2]);
	}
	if (has_flag(Sound.update_flags, 0x20)) {
		snd_SetMasterVolume(5, Sound.vol[5]);
	}

	{
		s32 flags[52];
		s32 vols[52];
		f32 approach[52];
		FastMemSet(flags, 0, 0xd0);
		FastMemSet(vols, 0, 0xd0);
		FastMemSet(approach, 0, 0xd0);

		for (i = 0; i < 52; i++) {
			soundUpdateSoundMoby_t *m;
			s32 moby_gone;
			if (slots[i].state != 7) {
				if (slots[i].handle == 0) {
					continue;
				}
				if (slots[i].handle == 0xffffffff) {
					continue;
				}
			}
			m = slots[i].moby;
			moby_gone = 0;
			if (m != 0 && (m->state == 0xfe || slots[i].moby->state == 0xfd)) {
				moby_gone = 1;
			}
			if (moby_gone) {
				slots[i].moby = 0;
			}
			if (FastDecTimer(&slots[i].timer) == 0) {
				continue;
			}
			if (slots[i].state == 4 || (slots[i].state != 6 && moby_gone && slots[i].info->loops != 0)) {
				flags[i] = 0x20;
				continue;
			}
			if (gameMode == 0 || gameMode == 2 || gameMode == 6 || gameMode == 4 || gameMode == 9 || slots[i].state == 7) {
				s32 r;
				s128 delta;
				s128 offset;
				s128 from;
				s128 toward;
				if (slots[i].flags & 0x100) {
					copy(&slots[i].pos, &Camera);
				}
				if (slots[i].moby != 0 && !has_flag(slots[i].flags, 8)) {
					if (has_flag(slots[i].flags, 0x40)) {
						s128 p;
						turn(&p, &slots[i].offs, m->mtx);
						add_ab(&p, &p, &m->pos);
						sub_ab(&delta, &p, &slots[i].pos);
						copy(&slots[i].pos, &p);
					} else {
						lower_one(&slots[i].pos);
						sub_ab(&delta, &slots[i].moby->pos, &slots[i].pos);
						copy(&slots[i].pos, &slots[i].moby->pos);
						raise_one(&slots[i].pos);
					}
				} else {
					delta = D_21FCD0;
				}
				from = slots[i].pos;
				toward = vu0_sub_xyz(Camera, from);
				to_listener = toward;
				sub_ab(&offset, &delta, &velocity);
				vu0_normalize(&to_listener);
				toward = to_listener;
				approach[i] = dot_xyz(toward, offset);
				if (!has_flag(slots[i].flags, 0x10)) {
					r = sound_GetFade___dupe2(&slots[i], &slots[i].pos, 0, 0);
					vols[i] = r * slots[i].vol / 1024;
					if (!has_flag(slots[i].info->flags, 2)) {
						flags[i] |= 8;
					}
				} else {
					vols[i] = slots[i].vol;
					r = 0x400;
					if (has_flag(slots[i].flags, 0x200)) {
						flags[i] |= 8;
					}
				}
				if (underwater && !has_flag(slots[i].info->flags, 4) && is_less(water, *((f32 *)&slots[i].pos + 2))) {
					vols[i] /= 2;
				}
				flags[i] |= 1;
				if (r < 0x20 && vols[i] < 0x20 && has_flag(slots[i].flags, 4)) {
					flags[i] = 0x20;
					continue;
				}
				if (((u8)slots[i].flags ^ 1) & 1) {
					flags[i] |= 2;
					if (!has_flag(slots[i].flags, 0x20) && !has_flag(slots[i].info->flags, 0x10)) {
						flags[i] |= 4;
					}
				}
			} else {
				flags[i] = 0x10;
			}
		}

		for (i = 0; i < 52; i++) {
			if (g_gameType == 1 || !(flags[i] & 8)) {
				continue;
			}
			if (slots[i].state == 7) {
				s32 j, k, m, n;
				if ((gameMode != 0 && gameMode != 2) || InFrontEnd != 0) {
					continue;
				}
				n = 0;
				if (worldUpdateTime != Sound.sA8) {
					for (j = 0; j < 6; j++) {
						sound_CamOfs(&Sound.vecs[j], 0);
					}
					Sound.sA8 = worldUpdateTime;
				}
				for (k = 0, j = 0; k < 36; j++, k += 6) {
					slots[i].occ_history[k] = sound_Occl(&slots[i], &Sound.vecs[j], 0);
					for (m = 1; m < 6; m++) {
						slots[i].occ_history[k + m] = slots[i].occ_history[k];
					}
					if (slots[i].occ_history[k] != 0) {
						n += 6;
					}
				}
				if (n >= 36) {
					vols[i] = 0;
				} else if (n >= 19) {
					vols[i] = (36 - n) * vols[i] / 18;
				}
			} else {
				s32 c;
				if ((gameMode == 0 || gameMode == 2) && InFrontEnd == 0) {
					s32 t2;
					slots[i].occ_index = (slots[i].occ_index + 1) % 36;
					t2 = (i ^ worldUpdateTime) & 1;
					if (!has_flag(slots[i].flags, 4)) {
						t2 = (i & 3) == (worldUpdateTime & 3);
					}
					if (t2) {
						slots[i].occ_history[slots[i].occ_index] = sound_Occl(&slots[i], &probe, 0);
					} else {
						slots[i].occ_history[slots[i].occ_index] = slots[i].occ_history[(slots[i].occ_index + 35) % 36];
					}
				}
				c = FastCountChars(slots[i].occ_history, 36);
				if (c >= 36) {
					vols[i] = 0;
				} else if (c >= 19) {
					vols[i] = (36 - c) * vols[i] / 18;
				}
			}
		}

		for (i = 0; i < 52; i++) {
			s32 h;
			if (flags[i] == 0) {
				continue;
			}
			h = slots[i].handle;
			slots[i].handle = 0xffffffff;
			if (flags[i] & 0x20) {
				if (slots[i].state == 7) {
					slots[i].moby = 0;
					slots[i].s40 = 0;
					slots[i].state = 0;
					continue;
				}
				snd_StopSound(h);
				slots[i].state = 6;
				snd_SoundIsStillPlaying_CB(h, sound_FreshenCB, &Sound.slots[i]);
				Sound.slots[i].s5A = Sound.slots[i].serial;
			} else if (flags[i] & 0x10) {
				snd_SoundIsStillPlaying_CB(h, sound_FreshenCB, &Sound.slots[i]);
				Sound.slots[i].s5A = Sound.slots[i].serial;
			} else {
				s32 pan = 0;
				s32 pitch = 0;
				s32 s14 = slots[i].s14;
				s32 mode = 1;
				if ((flags[i] & 2) && !(slots[i].flags & 0x100)) {
					pan = sound_GetPan(&slots[i], &slots[i].pos);
					mode = 7;
				}
				if (flags[i] & 4) {
					f32 dd;
					mode |= 8;
					dd = approach[i];
					if (has_flag(slots[i].flags, 2)) {
						dd *= 500.0f;
					} else {
						dd *= 300.0f;
					}
					pitch = snd_GetDopplerPitchMod((s32)dd);
				}
				if (s14 != 0) {
					mode |= 0x10;
				}
				if (slots[i].s18 != 0) {
					pitch += slots[i].s18;
					mode |= 8;
				}
				if (underwater && !has_flag(slots[i].info->flags, 8)) {
					mode |= 8;
					pitch -= 0x5f4;
				}
				if (slots[i].state != 7) {
					snd_SetSoundParams_CB(h, mode, vols[i] > 0x400 ? 0x400 : vols[i], pan, pitch, s14, sound_FreshenCB, &Sound.slots[i]);
					Sound.slots[i].s5A = Sound.slots[i].serial;
				} else {
					soundUpdateSoundDef_t *info = slots[i].info;
					s32 c;
					if (info == 0 || (c = Sound.tbl90[info->s1C]) == -1 || c == 0) {
						slots[i].moby = 0;
						slots[i].s40 = 0;
						slots[i].state = 0;
					} else {
						slots[i].state = 1;
						snd_PlaySoundVolPanPMPB_CB(Sound.tbl90[info->s1C], info->s1A, vols[i] > 0x400 ? 0x400 : vols[i], pan, pitch, s14,
									  sound_PlayCB, &Sound.slots[i]);
					}
				}
			}
		}
	}
	music_Update();
	Process();
	Process___dupe2();
	snd_FlushSoundCommands();
	Sound.s44 = 0;
	Sound.update_flags = 0;
	return 0;
}
