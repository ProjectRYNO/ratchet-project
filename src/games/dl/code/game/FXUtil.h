#ifndef FXUTIL_H
#define FXUTIL_H

#include "vector.h"

/* Contrail types from the prototype (dltypes.txt). The one-byte enum fields are kept as u8,
   since a C++ enum is four bytes. */
struct FXU_ContrailDataPoint_t { // 0x10
	/* 0x00 */ vec3 vPos;
	/* 0x0c */ float fDistToPrevPos;
};

struct FXU_ContrailStyle_t { // 0x60
	/* 0x00 */ float fMaxLength;
	/* 0x04 */ float fMaxDistBetweenPoints;
	/* 0x08 */ float fAddPointSideDistThreshold;
	/* 0x0c */ float fAddPointDotProductThreshold;
	/* 0x10 */ int iStartColor;
	/* 0x14 */ float fStartWidth;
	/* 0x18 */ int iEndColor;
	/* 0x1c */ float fEndWidth;
	/* 0x20 */ u8 texture; /* FX_TEXTURE_ENUM */
	/* 0x21 */ u8 blendMode; /* FX_BlendModes_e */
	/* 0x22 */ u8 centerFadStyle; /* FXU_LerpStyle_e */
	/* 0x23 */ u8 endFadeStyle; /* FXU_LerpStyle_e */
	/* 0x24 */ char bSAlongTrail;
	/* 0x25 */ char bMoveTextureWithHead;
	/* 0x26 */ char bColorizeByDistFromEnd;
	/* 0x27 */ char bWidthByDistFromEnd;
	/* 0x28 */ float fTextureAdvancePerMeter;
	/* 0x2c */ float fTextureScrollPerFrame;
	/* 0x30 */ float fContractSpeed;
	/* 0x34 */ int iOptionalDataPointFadeFrames;
	/* 0x38 */ float fOptionalDataPointFadeWidthMod;
	/* 0x3c */ int iCenterColor;
	/* 0x40 */ float fCenterWidth;
	/* 0x44 */ float fMaxCenterDistBack;
	/* 0x48 */ float fMaxCenterFracBack;
	/* 0x4c */ float fAddPointSideDistThresholdSquared;
	/* 0x50 */ float fDataPointFadeFramesFactor;
	/* 0x54 */ int iPad[3];
};

struct FXU_ContrailInstance_t { // 0x50
	/* 0x00 */ FXU_ContrailStyle_t *pStyle;
	/* 0x04 */ FXU_ContrailDataPoint_t *pDataPoints;
	/* 0x08 */ unsigned char *pcDataPointFades;
	/* 0x0c */ int iNumDataPoints;
	/* 0x10 */ int iNumContrailPoints;
	/* 0x14 */ int iLastAddedPoint;
	/* 0x18 */ float fHeadTextureOfs;
	/* 0x1c */ int iPad[1];
	/* 0x20 */ float fTotalLength;
	/* 0x24 */ float fCenterBackOfs;
	/* 0x28 */ float fFrontFracFactor;
	/* 0x2c */ float fEndFracFactor;
	/* 0x30 */ vec4 vLastUpdatePos;
	/* 0x40 */ vec4 vCenterLineDir;
};

enum FXU_Drawn_e {
	FXU_DRAWN_NO = -1,
	FXU_DRAWN_PARTIAL = 0,
	FXU_DRAWN_FULL = 1
};

FXU_Drawn_e IsDrawOK(void *self, vec4 &vPos, float fDrawDist, float fRadius) __asm__("IsDrawOK");
void Contrail_Init(void *self, vec4 vInitPos, FXU_ContrailInstance_t *pTrail, FXU_ContrailStyle_t *pStyle, FXU_ContrailDataPoint_t *pDataPoints, int iNumDataPoints, unsigned char *pcDataPointFades) __asm__("Contrail_Init");

#endif
