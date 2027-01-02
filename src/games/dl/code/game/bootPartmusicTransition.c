// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf0
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * Original decompilation by hdglifezach/openrac-deadlocked, 2c4b3138.
 * src/game/audio/music_start_transition.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

typedef struct bootSoundEntry {
	/* 0x00 */ int offset;
	/* 0x04 */ int size;
} bootSoundEntry_t;
typedef struct bootSoundTable {
	/* 0x00 */ char pad[0xd81c];
	/* 0xd81c */ int base;
	/* 0xd820 */ bootSoundEntry_t entries[1];
} bootSoundTable_t;
typedef struct bootStreamChannel {
	/* 0x00 */ u32 handle;
	/* 0x04 */ short track;
	/* 0x06 */ short volume;
	/* 0x08 */ short flags;
	/* 0x0a */ short state;
	/* 0x0c */ short fade;
	/* 0x0e */ short unknown;
	/* 0x10 */ short crossfade;
	/* 0x12 */ short unknown2;
	/* 0x14 */ int poll_interval;
	/* 0x18 */ int sample_rate;
	/* 0x1c */ char tail[8];
} bootStreamChannel_t;
typedef struct bootStreamState {
	/* 0x00 */ u8 pad[0x74];
	/* 0x74 */ bootStreamChannel_t channel[3];
} bootStreamState_t;
extern u8 Music[];
extern u8 D_001C2040[];
extern int snd_PlayVAGStreamByLocEx_CB(int, int, int, int, int, int, int, int, int, int,
						 void (*)(int, long), u64);
extern void music_StartCB(int, long);

/* Starts transition piece `index` on its own channel, leading into music track `track`; returns
   0 if that channel is busy or the piece has no disc location. */
GAME_SECTION(music_Transition) int music_Transition(int track, int index, int mode, int volume)
{
	bootStreamState_t *stream = (bootStreamState_t *)Music;
	bootSoundTable_t *toc;
	long sector;
	int offset;
	if (stream->channel[2].handle == 0) {
		toc = (bootSoundTable_t *)D_001C2040;
		offset = toc->entries[index].offset;
		if (offset) {
			stream->channel[2].flags = mode;
			stream->channel[2].handle = 0xffffffffU;
			stream->channel[2].track = track;
			stream->channel[2].poll_interval = 10;
			stream->channel[2].sample_rate = 48000;
			stream->channel[2].state = 1;
			stream->channel[2].crossfade = 1;
			stream->channel[2].volume = volume;
			sector = offset + toc->base;
			snd_PlayVAGStreamByLocEx_CB(sector, 0, 0, 0, (short)volume, 0, 1, 0, 0, 32,
						  music_StartCB, (u32)&stream->channel[2]);
		} else {
			return 0;
		}
	} else {
		return 0;
	}
	return 1;
}
