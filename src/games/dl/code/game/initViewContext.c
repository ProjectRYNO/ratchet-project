// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf3
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/screen_info_setup.c and include/vu0.h.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"
#define vu0_pair_const_q(lo_word, hi_word)                               \
	__extension__({                                                      \
		s128 pair_;                                                     \
		s32 hi_, lo_;                                                    \
		__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1"            \
				: "=r"(hi_), "=r"(lo_), "=r"(pair_)                      \
				: "i"(hi_word), "i"(lo_word));                           \
		pair_;                                                           \
	})

static inline s128 vu0_set_xy(s128 v, s128 xy)
{
	__asm__("vmove.xy %0, %1" : "+j"(v) : "j"(xy));
	return v;
}

typedef struct display {
	/* 0x00 */ u8 pad0[0x150];
	/* 0x150 */ s16 width;
	/* 0x152 */ s16 height;
} display_t;

typedef struct screen {
	/* 0x00 */ s32 width;
	/* 0x04 */ s32 height;
	/* 0x08 */ s32 halfWidth;
	/* 0x0c */ s32 halfHeight;
	/* 0x10 */ s32 left;
	/* 0x14 */ s32 top;
	/* 0x18 */ s32 right;
	/* 0x1c */ s32 bottom;
} screen_t;

typedef struct viewRenderParams {
	/* 0x00 */ u8 pad0[0xa0];
	/* 0xa0 */ f32 near_clip;
	/* 0xa4 */ f32 far_clip;
	/* 0xa8 */ u8 padA8[8];
	/* 0xb0 */ f32 field_of_view;
	/* 0xb4 */ u8 padB4[0xec];
	/* 0x1a0 */ s128 f1A0;
	/* 0x1b0 */ u8 pad1B0[0x60];
	/* 0x210 */ f32 half_width;
	/* 0x214 */ f32 half_height;
	/* 0x218 */ f32 f218;
	/* 0x21c */ f32 f21C;
	/* 0x220 */ u8 pad220[8];
	/* 0x228 */ f32 near_fog_distance;
	/* 0x22c */ f32 far_fog_distance;
	/* 0x230 */ u8 pad230[8];
	/* 0x238 */ f32 near_fog_intensity;
	/* 0x23c */ f32 far_fog_intensity;
	/* 0x240 */ s32 scissor_left;
	/* 0x244 */ s32 scissor_right;
	/* 0x248 */ s32 scissor_top;
	/* 0x24c */ s32 scissor_bottom;
	/* 0x250 */ u8 pad250[0x18];
	/* 0x268 */ s32 f268;
} viewRenderParams_t;

extern display_t aaBuff;
extern screen_t Scrn;
extern viewRenderParams_t VC;
extern void CalcAdditionalScrnInfo(void);

/* Joins the halves of a vector. */
static inline s128 join(s128 xy, s128 zw)
{
	return wordsJoinXyZwOrZero(xy, zw);
}

/* Sets the screen's size and edges and the view's limits from the display's size. */
GAME_SECTION(InitViewContext) void InitViewContext(void)
{
	s16 width = aaBuff.width;
	s16 height = aaBuff.height;
	s32 halfWidth = width >> 1;
	s32 halfHeight = height >> 1;

	Scrn.width = width;
	Scrn.height = height;
	Scrn.halfWidth = halfWidth;
	Scrn.halfHeight = halfHeight;
	Scrn.left = (2048 - halfWidth) << 4;
	Scrn.top = (2048 - halfHeight) << 4;
	Scrn.right = (halfWidth + 2048) << 4;
	Scrn.bottom = (halfHeight + 2048) << 4;
	CalcAdditionalScrnInfo();
	VC.near_clip = 32.0f;
	VC.far_clip = 1048576.0f;
	VC.field_of_view = 0.62f;
	VC.f1A0 = vu0_set_xy(VC.f1A0, join(vu0_pair_const_q(0x45000000, 0x45000000), vu0_pair_const_q(0, 0)));
	VC.half_width = (f32)aaBuff.width * 0.5f;
	VC.half_height = (f32)aaBuff.height * 0.5f;
	VC.f218 = VC.half_width * 4.0f;
	VC.f21C = VC.half_height * 4.0f;
	VC.near_fog_distance = 0.0f;
	VC.far_fog_distance = 524288.0f;
	VC.near_fog_intensity = 255.0f;
	VC.far_fog_intensity = 0.0f;
	VC.scissor_left = 0;
	VC.scissor_right = Scrn.width - 1;
	VC.scissor_top = 0;
	VC.scissor_bottom = Scrn.height - 1;
	VC.f268 = 0;
}
