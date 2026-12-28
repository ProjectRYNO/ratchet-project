#ifndef IGE_PS2DRIVER_H
#define IGE_PS2DRIVER_H

#include "../../ige.h"
#include "../../../vector.h"

struct Scissoring_s { // 0x10
	/* 0x0 */ float l;
	/* 0x4 */ float t;
	/* 0x8 */ float r;
	/* 0xc */ float b;
};

typedef enum {
	NTSC_SCREEN = 0,
	PAL_SCREEN = 1,
	SCREEN_TYPES_MAX = 2
} eScreenTypes;

struct DrawParams { // 0x2c
	/* 0x00 */ int iUsing;
	/* 0x04 */ int iIcon;
	/* 0x08 */ void *pImage;
	/* 0x0c */ float fShadowX;
	/* 0x10 */ float fShadowY;
	/* 0x14 */ unsigned int iShadowColor;
	/* 0x18 */ unsigned int vColors[4];
	/* 0x28 */ float fFade;
};

extern float IGE_DRIVER_PS2_WIDGET_XSCALE_ADJUST;
extern float IGE_DRIVER_PS2_WIDGET_YSCALE_ADJUST;
extern float IGE_DRIVER_PS2_WIDGET_XPOS_ADJUST;
extern float IGE_DRIVER_PS2_WIDGET_YPOS_ADJUST;
extern float IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
extern float IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
extern float IGE_DRIVER_PS2_FONT_NORMAL_PARAMETRIC_FONTPRINT_OFFSET;
extern float IGE_DRIVER_PS2_SCREEN_XMAX;
extern float IGE_DRIVER_PS2_SCREEN_YMAX;
extern float IGE_DRIVER_PS2_SCREEN_ORIGINAL_XMAX;
extern float IGE_DRIVER_PS2_SCREEN_ORIGINAL_YMAX;
extern float IGE_DRIVER_PS2_SCREEN_CURRENT_TO_ORIGINAL_XMAX_RATIO;
extern float IGE_DRIVER_PS2_SCREEN_CURRENT_TO_ORIGINAL_YMAX_RATIO;
extern float IGE_DRIVER_PS2_CANVAS_XMAX;
extern float IGE_DRIVER_PS2_CANVAS_YMAX;

// driver/ps2driver/hardware.cpp
void AdjustScissoring(float *l, float *t, float *r, float *b) __asm__("AdjustScissoring");
void RecordScissoring(float l, float t, float r, float b) __asm__("RecordScissoring");
void ApplyScissoring(void) __asm__("ApplyScissoring");
void ResetScissoring(void) __asm__("ResetScissoring");
void SetScissoring(float l, float t, float r, float b) __asm__("SetScissoring");
void PushScissoring(float l, float t, float r, float b) __asm__("PushScissoring");
void PopScissoring(void) __asm__("PopScissoring");
void GetScissoringScreen(int &l_, int &r_, int &t_, int &b_) __asm__("GetScissoringScreen");

// driver/ps2driver/ScreenDefs.cpp
void InitIgeDriver(eScreenTypes screenTypes) __asm__("InitIgeDriver");
void UpdateCurrentToOriginalMaxPixelRatios(void) __asm__("UpdateCurrentToOriginalMaxPixelRatios");
void UpdateScreenSizes(void) __asm__("UpdateScreenSizes");
void SetWidgetScaleAdjusts(float x, float y) __asm__("SetWidgetScaleAdjusts");
void SetCanvasSizes(float x, float y) __asm__("SetCanvasSizes");

// driver/ps2driver/renderstate.cpp
void TurnZBufferOff(void) __asm__("TurnZBufferOff");
void GetEngineReadyToRender(void) __asm__("GetEngineReadyToRender");
void PostEngineRender(void) __asm__("PostEngineRender");
void SetupTextureUploadTag(void) __asm__("SetupTextureUploadTag");
void DoTextureUploads(void) __asm__("DoTextureUploads");

// driver/ps2driver/rectangles.cpp
void DrawQuad(vec2 *vPoints, DrawParams *pParams) __asm__("DrawQuad___dupe5");

#endif
