#include "common.h"
#include "game_section.h"
#include "mobyutil.h"

typedef struct update639 { // 0x80
	/* 0x00 */ vec4 offset;
	/* 0x10 */ vec4 origpos;
	/* 0x20 */ moby *parent;
	/* 0x24 */ u8 backlight;
	/* 0x25 */ u8 r_start;
	/* 0x26 */ u8 r_peak;
	/* 0x27 */ u8 r_min;
	/* 0x28 */ u8 r_inc;
	/* 0x29 */ u8 r_dec;
	/* 0x2a */ u8 g_start;
	/* 0x2b */ u8 g_peak;
	/* 0x2c */ u8 g_min;
	/* 0x2d */ u8 g_inc;
	/* 0x2e */ u8 g_dec;
	/* 0x2f */ u8 b_start;
	/* 0x30 */ u8 b_peak;
	/* 0x31 */ u8 b_min;
	/* 0x32 */ u8 b_inc;
	/* 0x33 */ u8 b_dec;
	/* 0x34 */ float radius_start;
	/* 0x38 */ float radius_peak;
	/* 0x3c */ float radius_min;
	/* 0x40 */ float radius_inc;
	/* 0x44 */ float radius_dec;
	/* 0x48 */ int lifetime;
	/* 0x4c */ u32 flags;
	/* 0x50 */ int pointlight;
	/* 0x54 */ float r;
	/* 0x58 */ float g;
	/* 0x5c */ float b;
	/* 0x60 */ float radius;
	/* 0x64 */ int mother;
	/* 0x68 */ char r_sustain;
	/* 0x69 */ char g_sustain;
	/* 0x6a */ char b_sustain;
	/* 0x6b */ char radius_sustain;
	/* 0x6c */ u16 r_duty_cycle;
	/* 0x6e */ u16 g_duty_cycle;
	/* 0x70 */ u16 b_duty_cycle;
	/* 0x72 */ u16 radius_duty_cycle;
	/* 0x74 */ s16 r_duty_timer;
	/* 0x76 */ s16 g_duty_timer;
	/* 0x78 */ s16 b_duty_timer;
	/* 0x7a */ s16 radius_duty_timer;
	/* 0x7c */ char r_sustain_timer;
	/* 0x7d */ char g_sustain_timer;
	/* 0x7e */ char b_sustain_timer;
	/* 0x7f */ char radius_sustain_timer;
} update639_t;

extern "C" {
moby *CreateMoby(int, int);
void PostUpdateMoby(moby *);
void MB_SetDefaultLights(moby *);
}

extern "C" GAME_SECTION(SpawnMoby_639) moby *SpawnMoby_639(M639_paramInit *params, vec4 &pos, MobyInstance *parent, vec4 *offset)
{
	moby *pMoby = CreateMoby(639, sizeof(update639_t));
	if (pMoby) {
		pMoby->updateDist = 0xff;
		pMoby->drawn = 1;
		pMoby->modeBits |= 1;
		pMoby->state = 0;
		pMoby->subState = 0;

		update639_t *pVar = (update639_t *)pMoby->pVar;
		pMoby->pos = pos;
		if (offset)
			pVar->offset = *offset;
		else
			pVar->offset = params->offset;
		pVar->parent = parent;
		pMoby->drawDist = params->drawDist;
		pVar->backlight = params->backlight;
		pVar->r_start = params->r_start;
		pVar->r_peak = params->r_peak;
		pVar->r_min = params->r_min;
		pVar->r_inc = params->r_inc;
		pVar->r_dec = params->r_dec;
		pVar->r_sustain = params->r_sustain;
		pVar->r_duty_cycle = params->r_duty_cycle;

		pVar->g_start = params->g_start;
		pVar->g_peak = params->g_peak;
		pVar->g_min = params->g_min;
		pVar->g_inc = params->g_inc;
		pVar->g_dec = params->g_dec;
		pVar->g_sustain = params->g_sustain;
		pVar->g_duty_cycle = params->g_duty_cycle;

		pVar->b_start = params->b_start;
		pVar->b_peak = params->b_peak;
		pVar->b_min = params->b_min;
		pVar->b_inc = params->b_inc;
		pVar->b_dec = params->b_dec;
		pVar->b_sustain = params->b_sustain;
		pVar->b_duty_cycle = params->b_duty_cycle;

		pVar->radius_start = params->radius_start;
		pVar->radius_peak = params->radius_peak;
		pVar->radius_min = params->radius_min;
		pVar->radius_inc = params->radius_inc;
		pVar->radius_dec = params->radius_dec;
		pVar->radius_sustain = params->radius_sustain;
		pVar->radius_duty_cycle = params->radius_duty_cycle;
		pVar->lifetime = params->lifetime;
		pVar->flags = params->flags;
		// Retail stores delay in the first byte of origpos.w at 0x1c.
		((u8 *)&pVar->origpos)[0x0c] = params->delay;
		pVar->mother = -1;
		PostUpdateMoby(pMoby);
		MB_SetDefaultLights(pMoby);
	}
	return pMoby;
}
