// GAME_EXTRA_FLAGS: -ffast-math
#include "common.h"
#include "game_section.h"
#include "ps2driver.h"
#include "../../../draw.h"
#include "../../core/core.h"

void VU1_setScissor(int l, int r, int t, int b) __asm__("VU1_setScissor");
int GetScreenFrustumIndex(int screenIndex) __asm__("GetScreenFrustumIndex");
FrustumDef *GetFrustumDef(int frustumIndex) __asm__("GetFrustumDef");
extern EngineData engine_data;
extern int *gNumLocalHeroes;
int IGE_DRIVER_PS2_iIGEScissoringStackSize GAME_GP_DATA = 0;
extern Scissoring_s IGE_DRIVER_PS2_vIGEScissoringStack[8];

GAME_SECTION(AdjustScissoring) void AdjustScissoring(float *l, float *t, float *r, float *b)
{
	Scissoring_s *pCut = &IGE_DRIVER_PS2_vIGEScissoringStack[IGE_DRIVER_PS2_iIGEScissoringStackSize - 1];

	*l = pCut->l > *l ? pCut->l : *l;
	*t = pCut->t > *t ? pCut->t : *t;
	*r = pCut->r < *r ? pCut->r : *r;
	*b = pCut->b < *b ? pCut->b : *b;
}

GAME_SECTION(RecordScissoring) void RecordScissoring(float l, float t, float r, float b)
{
	Scissoring_s *pCut = &IGE_DRIVER_PS2_vIGEScissoringStack[IGE_DRIVER_PS2_iIGEScissoringStackSize];

	pCut->l = l;
	pCut->t = t;
	pCut->r = r;
	pCut->b = b;
}

GAME_SECTION(ApplyScissoring) void ApplyScissoring(void)
{
	FrustumDef *pFrust;
	Scissoring_s *pCut;
	float l, r, t, b;
	EngineData *data;
	int index;

	data = Engine_GetInstance()->mp_data;
	index = -1;
	if (data != 0) {
		index = data->m_current_canvas;
	}
	pFrust = GetFrustumDef(GetScreenFrustumIndex(index));
	pCut = &IGE_DRIVER_PS2_vIGEScissoringStack[IGE_DRIVER_PS2_iIGEScissoringStackSize];
	l = pCut->l * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X + pFrust->scis_l * IGE_DRIVER_PS2_SCREEN_ORIGINAL_XMAX;
	r = pCut->r * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X + pFrust->scis_l * IGE_DRIVER_PS2_SCREEN_ORIGINAL_XMAX;
	t = pCut->t * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y + pFrust->scis_t * IGE_DRIVER_PS2_SCREEN_ORIGINAL_YMAX;
	b = pCut->b * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y + pFrust->scis_t * IGE_DRIVER_PS2_SCREEN_ORIGINAL_YMAX;
	VU1_setScissor((int)l, (int)r, (int)t, (int)b);
}

GAME_SECTION(ResetScissoring) void ResetScissoring(void)
{
	FrustumDef *pFrust;
	EngineData *data;
	int index;

	data = Engine_GetInstance()->mp_data;
	index = -1;
	if (data != 0) {
		index = data->m_current_canvas;
	}
	pFrust = GetFrustumDef(GetScreenFrustumIndex(index));
	IGE_DRIVER_PS2_iIGEScissoringStackSize = 0;
	if (*gNumLocalHeroes != 0 && bootSettingsWide[0] != 0) {
		RecordScissoring(0.0f, 0.0f, 1.0f, pFrust->size_y);
	} else {
		RecordScissoring(0.0f, 0.0f, pFrust->size_x, pFrust->size_y);
	}
	ApplyScissoring();
}

GAME_SECTION(SetScissoring) void SetScissoring(float l, float t, float r, float b)
{
	float l_ = l;
	float t_ = t;
	float r_ = r;
	float b_ = b;

	if (IGE_DRIVER_PS2_iIGEScissoringStackSize > 0) {
		AdjustScissoring(&l_, &t_, &r_, &b_);
	}
	RecordScissoring(l_, t_, r_, b_);
	ApplyScissoring();
}

GAME_SECTION(PushScissoring) void PushScissoring(float l, float t, float r, float b)
{
	IGE_DRIVER_PS2_iIGEScissoringStackSize = IGE_DRIVER_PS2_iIGEScissoringStackSize + 1;
	SetScissoring(l, t, r, b);
}

GAME_SECTION(PopScissoring) void PopScissoring(void)
{
	IGE_DRIVER_PS2_iIGEScissoringStackSize = IGE_DRIVER_PS2_iIGEScissoringStackSize - 1;
	ApplyScissoring();
}

GAME_SECTION(GetScissoringScreen) void GetScissoringScreen(int &l_, int &r_, int &t_, int &b_)
{
	FrustumDef *pFrust;
	Scissoring_s *pCut;
	EngineData *data;
	int index;

	data = Engine_GetInstance()->mp_data;
	index = -1;
	if (data != 0) {
		index = data->m_current_canvas;
	}
	pFrust = GetFrustumDef(GetScreenFrustumIndex(index));
	pCut = &IGE_DRIVER_PS2_vIGEScissoringStack[IGE_DRIVER_PS2_iIGEScissoringStackSize];
	l_ = (int)(pCut->l * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X + pFrust->scis_l * 512.0f);
	r_ = (int)(pCut->r * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X + pFrust->scis_l * 512.0f);
	t_ = (int)(pCut->t * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y + pFrust->scis_t * 416.0f);
	b_ = (int)(pCut->b * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y + pFrust->scis_t * 416.0f);
}
