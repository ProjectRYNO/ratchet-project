// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/tip_movie_request.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout. See drawCamera.LICENSE.
 */
#include "bootPartVector.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/frontbin/3A87D8.c (D_3A88B8). */
extern s32 GetMovieOffset(s32);
extern s32 g_movie_size;
extern u8 MoviesPlayedRecord[];
extern s32 gMovieQueue[];
extern u8 D_171DF5[];
extern u8 D_001C2040[];
extern void TagMoviesAsPlayed(s32 *);
extern void mode_movieInit___dupe2(s32, s32, s32, s32, s32);
/* Marks an id in a bit set and a popup queue, looks up its entry in a data table and starts the
   request for it; a negative id only clears the request. */
GAME_SECTION(mode_movieInit) void mode_movieInit(s32 id)
{
	u32 *seen_bits;
	s32 table_index;
	s32 v;
	s32 d;
	s32 x;
	s32 arr;
	u8 *q;
	s32 f;
	if (id < 0) {
		g_movie_size = 0;
		return;
	}
	table_index = GetMovieOffset(id);
	seen_bits = (u32 *)(MoviesPlayedRecord + (((u32)id >> 5) << 2));
	*seen_bits |= 1 << (id & 0x1f);
	TagMoviesAsPlayed(gMovieQueue);
	q = D_001C2040;
	arr = (s32)q + 8;
	x = (table_index * 4 + 2) << 2;
	v = *(s32 *)(x + arr);
	d = D_171DF5[0];
	if (gMovieQueue[0]) d = 0;
	f = table_index == 0x18;
	mode_movieInit___dupe2(v + *(s32 *)(q + 4), *(s32 *)(D_001C2040 + x + 0xc), (table_index << 4) + arr, d, f);
}
