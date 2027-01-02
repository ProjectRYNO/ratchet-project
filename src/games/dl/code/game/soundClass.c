// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/audio/sound_play_class_on_moby.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

extern s32 sound_CreateHandle(s32);
extern s32 sound_Play(void *, s32, void *, void *, s32);
extern char Sound[];
extern char MobyClassPtrs[];
extern u8 MobyClassLookup[];

/* Plays a sound from another class's sound list on a moby and returns the handle, or -1 when the
   class or sound does not exist. */
GAME_SECTION(sound_MobyPlay___dupe2) s32 sound_MobyPlay___dupe2(s32 sound_index, s32 flags, s32 moby, s32 class_id)
{
	char *moby_class;
	char *sounds;
	s32 voice_index;
	char *voice;

	if (moby == 0) {
		return -1;
	}
	if (class_id < 0) {
		return -1;
	}
	if (MobyClassLookup[class_id] == 0xff) {
		return -1;
	}
	moby_class = *(char **)(MobyClassPtrs + (MobyClassLookup[class_id] << 2));
	if (moby_class == 0) {
		return -1;
	}
	sounds = *(char **)(moby_class + 0x28);
	if (sounds == 0) {
		return -1;
	}
	if (sound_index >= *(u8 *)(moby_class + 0xd)) {
		return -1;
	}
	voice_index = sound_Play(sounds + (sound_index << 5), flags, (void *)moby, 0, 0x400);
	if (voice_index >= 0) {
		voice = Sound + (voice_index << 7);
		*(s32 *)(voice + 0x2dc) = moby;
		*(s16 *)(voice + 0x2ca) = sound_index;
		*(s32 *)(voice + 0x308) = class_id;
	}
	return sound_CreateHandle(voice_index);
}
