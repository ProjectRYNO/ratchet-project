// GAME_EXTRA_FLAGS: -ffast-math
#include "common.h"
#include "game_section.h"
#include "ps2driver.h"

struct QuadColors { // 0x10
	unsigned int c[4];
};

extern QuadColors IGE_defaultQuadColors __asm__("D_220B08");
extern unsigned long g_emergency_texture __asm__("g_emergency_texture");

void ScalePoints(vec2 *vPoints, int iCount, float fScaleX, float fScaleY) __asm__("ScalePoints");
void TranslatePoints(vec2 *vPoints, int iCount, float fTransX, float fTransY) __asm__("TranslatePoints");
void DrawQuadMap(vec2 *vPoints, unsigned int *vColors, u64 iTex0) __asm__("DrawQuadMap");
void DrawQuad(vec2 *vPoints, unsigned int iColor, u64 iTex0) __asm__("DrawQuad___dupe2");
void DrawQuad(vec2 *vPoints, unsigned int *vColors, u64 iTex0) __asm__("DrawQuad");
unsigned char *GetMultiplayerMap(void) __asm__("GetMultiplayerMap");
unsigned long QueuePifLoad(void *pPif) __asm__("QueuePifLoad");
void PIB_ReloadBuffer(void *pBuffer) __asm__("PIB_ReloadBuffer");
unsigned long GetFrameTex(int index) __asm__("GetFrameTex");

#define FadeColor(c, a) (((int)(((c) >> 24) * (a)) << 24) | ((c) & 0xFFFFFF))

GAME_SECTION(DrawQuad___dupe5) void DrawQuad(vec2 *vPoints, DrawParams *pParams)
{
	vec2 vPointsTmp[4];
	unsigned int vColors[4];
	unsigned long iTex0;
	bool bMap;
	unsigned int iShadowColor;
	float fOffsX;
	float fOffsY;
	float fTransX;
	float fTransY;
	void *pPif;

	*(QuadColors *)vColors = IGE_defaultQuadColors;
	iTex0 = 0;
	if ((pParams->iUsing & 2) && pParams->fFade <= 0.001f)
		return;
	bMap = 0;
	vPointsTmp[0] = vPoints[0];
	vPointsTmp[1] = vPoints[1];
	vPointsTmp[2] = vPoints[2];
	vPointsTmp[3] = vPoints[3];
	ScalePoints(vPointsTmp, 4, IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X, IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y);
	if (pParams != 0) {
		if (pParams->iUsing & 1) {
			pPif = pParams->pImage;
			if (pPif != 0) {
				bMap = (unsigned char *)pParams->pImage == GetMultiplayerMap();
				iTex0 = QueuePifLoad(pPif);
				if (iTex0 == g_emergency_texture) {
					PIB_ReloadBuffer(pParams->pImage);
					iTex0 = QueuePifLoad(pPif);
					if (iTex0 == g_emergency_texture)
						return;
				}
			} else if (pParams->iIcon) {
				iTex0 = GetFrameTex(pParams->iIcon);
			}
		}
		if (pParams->iUsing & 8) {
			vColors[0] = pParams->vColors[0];
			vColors[1] = pParams->vColors[1];
			vColors[2] = pParams->vColors[2];
			vColors[3] = pParams->vColors[3];
		}
		iShadowColor = pParams->iShadowColor;
		if ((pParams->iUsing & 2) && pParams->fFade < 0.999f) {
			pParams->fFade = pParams->fFade < 1.0f ? pParams->fFade : 1.0f;
			pParams->fFade = pParams->fFade > 0.0f ? pParams->fFade : 0.0f;
			vColors[0] = FadeColor(vColors[0], pParams->fFade);
			vColors[1] = FadeColor(vColors[1], pParams->fFade);
			vColors[2] = FadeColor(vColors[2], pParams->fFade);
			vColors[3] = FadeColor(vColors[3], pParams->fFade);
			iShadowColor = FadeColor(iShadowColor, pParams->fFade);
		}
		if ((pParams->iUsing & 4) && (iShadowColor >> 24) != 0) {
			fOffsX = pParams->fShadowX * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_X;
			fOffsY = pParams->fShadowY * IGE_DRIVER_PS2_CANVAS_TO_SCREEN_Y;
			fTransX = fOffsX;
			fTransY = fOffsY;
			TranslatePoints(vPointsTmp, 4, fTransX, fTransY);
			DrawQuad(vPointsTmp, iShadowColor, iTex0);
			TranslatePoints(vPointsTmp, 4, -fTransX, -fTransY);
		}
	}
	if (bMap)
		DrawQuadMap(vPointsTmp, vColors, iTex0);
	else
		DrawQuad(vPointsTmp, vColors, iTex0);
}
