#include "common.h"
#include "game_section.h"
#include "mathutil.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "FXUtil.h"
#include "fastfunc.h"



struct FXU_CubicPoint {
	/* 0x00 */ int iCoreRGBA;
	/* 0x04 */ int iGlowRGBA;
	/* 0x08 */ u8 bFadeEnd;
	/* 0x09 */ unsigned char style;
	/* 0x0a */ unsigned char count;
	/* 0x0b */ unsigned char bDisabled;
	/* 0x0c */ int iNumSkipPoints;
	/* 0x10 */ vec4 pos;
	/* 0x20 */ vec4 vTangent;
	/* 0x30 */ vec4 vTangentOccQuat;
};
struct FXU_CubicLineSet_t {
	/* 0x00 */ int iCycleFrames;
	/* 0x04 */ int iCycleOffset;
	/* 0x08 */ int fadeType;
	/* 0x0c */ int (*LineReinitCallback)(FXU_CubicLineSet_t &lineSet, int iLine);
	/* 0x10 */ FXU_CubicPoint *lines[0x20];
	/* 0x90 */ float fFadeTypeScale;
	/* 0x94 */ float fFadeScale;
	/* 0x98 */ float fFadeShift;
	/* 0x9c */ float fFadeMinValue;
	/* 0xa0 */ float fFadeMaxValue;
	/* 0xa4 */ int count;
	/* 0xa8 */ int iSetInitFrame;
	/* 0xac */ int bDeactivating;
	/* 0xb0 */ int iMinStartSkipPoints;
	/* 0xb4 */ int iMaxStartSkipPoints;
	/* 0xb8 */ int iMinEndSkipPoints;
	/* 0xbc */ int iMaxEndSkipPoints;
};
void CubicLineSet_SetEndPointPos(void *, FXU_CubicLineSet_t &, int, vec4 &) __asm__("CubicLineSet_SetEndPointPos");
void CubicLineSet_SetStyle(void *, FXU_CubicLineSet_t &, void *, int) __asm__("CubicLineSet_SetStyle");
struct MobyAttachInterface {
	/* 0x00 */ int (*attach)(void *, vec4 &, vec4 &, int, int, int);
};
MobyAttachInterface *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
int AttachPointToJoint(void *, void *, vec4 &, vec4 &, unsigned char, short, int) __asm__("AttachPointToJoint");


extern int worldUpdateTime __asm__("worldUpdateTime");
void CubicLine_Init(void *, FXU_CubicPoint *, int, void *, int) __asm__("CubicLine_Init");
void CubicLine_Draw(void *, FXU_CubicPoint *, int, void *, float) __asm__("CubicLine_Draw");
float CalcCycleFade(void *, float, int) __asm__("CalcCycleFade");
void CubicLineSet_Init(void *, FXU_CubicLineSet_t &, int, void *, int, bool) __asm__("CubicLineSet_Init");
void CubicLineSet_Draw(void *, FXU_CubicLineSet_t &, void *) __asm__("CubicLineSet_Draw");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
void CubicLine_Update(void *, FXU_CubicPoint *, int) __asm__("CubicLine_Update");
void CubicLineSet_Update(void *, FXU_CubicLineSet_t &, void *) __asm__("CubicLineSet_Update");

int FastTweenColor(int, int, float) __asm__("FastTweenColor");
float MB_randRange(float, float) __asm__("MB_randRange");
void CubicLineSet_InitAsLightning(void *, FXU_CubicLineSet_t &, int, int, int, int, int) __asm__("CubicLineSet_InitAsLightning");
float FastSin(float) __asm__("FastSin");
float FastCos(float) __asm__("FastCos");


struct FXU_CubicLineStatic_t {
	/* 0x00 */ int iNumPoints;
	/* 0x04 */ int coreBlendMode;
	/* 0x08 */ int coreTexture;
	/* 0x0c */ float fCoreTexturePerPoint;
	/* 0x10 */ float fCoreTextureOfs;
	/* 0x14 */ int iCoreScrollFrames;
	/* 0x18 */ int glowBlendMode;
	/* 0x1c */ int glowTexture;
	/* 0x20 */ float fGlowTexturePerPoint;
	/* 0x24 */ float fGlowTextureOfs;
	/* 0x28 */ int iGlowScrollFrames;
	/* 0x2c */ float fTangentOccRateMin;
	/* 0x30 */ float fTangentOccRateMax;
	/* 0x34 */ float fTangentOccAmpMin;
	/* 0x38 */ float fTangentOccAmpMax;
	/* 0x3c */ float fPointRandomOfs;
	/* 0x40 */ float fCoreWidthMin;
	/* 0x44 */ float fCoreWidthMax;
	/* 0x48 */ float fGlowScaleMin;
	/* 0x4c */ float fGlowScaleMax;
	/* 0x50 */ float fAlphaScaleMin;
	/* 0x54 */ float fAlphaScaleMax;
	/* 0x58 */ int iPad[2];
};
FXU_CubicLineStatic_t *CubicLineStylesTable[3] __asm__("D_21EC58") GAME_GP_DATA = {0};
void MB_randVector(vec4 &, float, float) __asm__("MB_randVector");
float MB_randRot() __asm__("MB_randRot");
extern MathUtilities MU __asm__("D_222010");

GAME_SECTION(CalcCycleFade) float CalcCycleFade(void *self, float fCycleFrac, int fadeType)
{
	float fAlpha = 0.0f;

	if (fCycleFrac < 0.0f || 1.0f < fCycleFrac) {
		fCycleFrac -= (float)(int)fCycleFrac;
		if (fCycleFrac < 0.0f) {
			fCycleFrac += 1.0f;
		}
	}
	switch (fadeType) {
	case 0:
		fAlpha = 1.0f;
		break;
	case 1:
		fAlpha = fCycleFrac;
		break;
	case 2:
		fAlpha = 1.0f - fCycleFrac;
		break;
	case 3:
		fAlpha = FastSin((fCycleFrac - 0.5f) * 2.0f * 3.1415927f) * 0.5f + 0.5f;
		break;
	case 4:
		fAlpha = FastCos((fCycleFrac - 0.5f) * 2.0f * 3.1415927f) * 0.5f + 0.5f;
		break;
	case 5:
		if (fCycleFrac < 0.5f) {
			fAlpha = 1.0f;
		} else {
			fAlpha = 0.0f;
		}
		break;
	case 6:
		if (fCycleFrac < 0.5f) {
			fAlpha = fCycleFrac * 2.0f;
		} else {
			fAlpha = (0.5f - (fCycleFrac - 0.5f)) * 2.0f;
		}
		break;
	case 7:
		if (0.5f < fCycleFrac) {
			fAlpha = 0.0f;
		} else if (fCycleFrac < 0.25f) {
			fAlpha = fCycleFrac * 4.0f;
		} else {
			fAlpha = (0.25f - (fCycleFrac - 0.25f)) * 4.0f;
		}
		break;
	case 8:
		if (fCycleFrac < 0.5f) {
			fAlpha = 0.0f;
		} else if (fCycleFrac < 0.75f) {
			fAlpha = (fCycleFrac - 0.5f) * 4.0f;
		} else {
			fAlpha = (0.25f - (fCycleFrac - 0.75f)) * 4.0f;
		}
		break;
	}
	return fAlpha;
}

JUNK_ASM(func_0044F930,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n");



JUNK_ASM(func_00450210,
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x230\n"
	"\tnop\n");

void DrawAlphaMaskPoly(void) __asm__("DrawAlphaMaskPoly");
GAME_SECTION(DrawAlphaMaskPoly) void DrawAlphaMaskPoly(void)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddiu $29, $29, -0x2b0\n"
		"\tlui $2, %%hi(Camera)\n"
		"\tsd $17, 0x240($29)\n"
		"\taddiu $2, $2, %%lo(Camera)\n"
		"\tsd $18, 0x248($29)\n"
		"\tvmaxw.xyzw $vf3, $vf0, $vf0w\n"
		"\tsd $19, 0x250($29)\n"
		"\tvmove.xyzw $vf5, $vf3\n"
		"\tsd $20, 0x258($29)\n"
		"\tdaddu $18, $6, $0\n"
		"\tswc1 $f24, 0x2a0($29)\n"
		"\tdaddu $20, $7, $0\n"
		"\tswc1 $f23, 0x298($29)\n"
		"\tdaddu $17, $8, $0\n"
		"\tswc1 $f22, 0x290($29)\n"
		"\tmov.s $f23, $f12\n"
		"\tswc1 $f21, 0x288($29)\n"
		"\tmov.s $f22, $f13\n"
		"\tswc1 $f20, 0x280($29)\n"
		"\tmov.s $f24, $f16\n"
		"\tsq $16, 0x230($29)\n"
		"\tmov.s $f20, $f15\n"
		"\tsd $21, 0x260($29)\n"
		"\tmov.s $f21, $f17\n"
		"\tsd $22, 0x268($29)\n"
		"\tdaddu $19, $9, $0\n"
		"\tsd $31, 0x270($29)\n"
		"\taddiu $3, $29, 0x160\n"
		"\tlqc2 $vf1, 0x0($2)\n"
		"\tlqc2 $vf6, 0x0($5)\n"
		"\tvsub.xyz $vf1, $vf1, $vf6\n"
		"\tlqc2 $vf4, 0x40($2)\n"
		"\tvmul.xyzw $vf2, $vf1, $vf1\n"
		"\tsqc2 $vf1, 0x160($29)\n"
		"\tvadday.x ACC, $vf2, $vf2y\n"
		"\tvmaddz.x $vf3, $vf3, $vf2z\n"
		"\tqmfc2.ni $2, $vf3\n"
		"\tnop\n"
		"\tnop\n"
		"\tvrsqrt Q, $vf0w, $vf3x\n"
		"\tbeqz $2, .L004502DC\n"
		"\tsqc2 $vf3, 0x70($29)\n"
		"\tvwaitq\n"
		"\tlqc2 $vf1, 0x0($3)\n"
		"\tvmulq.xyz $vf1, $vf1, Q\n"
		"\tb .L004502E8\n"
		"\tsqc2 $vf1, 0x0($3)\n"
		".L004502DC:\n"
		"\tvsub.xyz $vf1, $vf0, $vf0\n"
		"\tsqc2 $vf1, 0x160($29)\n"
		"\tsqc2 $vf1, 0x80($29)\n"
		".L004502E8:\n"
		"\tlqc2 $vf3, 0x160($29)\n"
		"\taddiu $3, $29, 0x170\n"
		"\tvopmula.xyz ACC, $vf4, $vf3\n"
		"\tvmove.xyzw $vf1, $vf3\n"
		"\tvopmsub.xyz $vf1, $vf1, $vf4\n"
		"\tvmul.xyzw $vf2, $vf1, $vf1\n"
		"\tsqc2 $vf1, 0x170($29)\n"
		"\tvadday.x ACC, $vf2, $vf2y\n"
		"\tvmaddz.x $vf2, $vf5, $vf2z\n"
		"\tqmfc2.ni $2, $vf2\n"
		"\tsqc2 $vf2, 0x70($29)\n"
		"\tnop\n"
		"\tnop\n"
		"\tvrsqrt Q, $vf0w, $vf2x\n"
		"\tbeqz $2, .L0045033C\n"
		"\tnop\n"
		"\tvwaitq\n"
		"\tlqc2 $vf1, 0x0($3)\n"
		"\tvmulq.xyz $vf1, $vf1, Q\n"
		"\tb .L00450348\n"
		"\tsqc2 $vf1, 0x0($3)\n"
		".L0045033C:\n"
		"\tvsub.xyz $vf1, $vf0, $vf0\n"
		"\tsqc2 $vf1, 0x170($29)\n"
		"\tsqc2 $vf1, 0x80($29)\n"
		".L00450348:\n"
		"\tlqc2 $vf1, 0x170($29)\n"
		"\tdaddu $4, $29, $0\n"
		"\tvopmula.xyz ACC, $vf3, $vf1\n"
		"\tlui $1, (0xbec90fdb >> 16)\n"
		"\tori $1, $1, (0xbec90fdb & 0xffff)\n"
		"\tmtc1 $1, $f12\n"
		"\tsqc2 $vf3, 0x30($29)\n"
		"\tsqc2 $vf1, 0x40($29)\n"
		"\tvopmsub.xyz $vf1, $vf1, $vf3\n"
		"\tsqc2 $vf6, 0x60($29)\n"
		"\tjal SetRotX___dupe2\n"
		"\tsqc2 $vf1, 0x50($29)\n"
		"\tmtc1 $0, $f0\n"
		"\tnop\n"
		"\tc.eq.s $f20, $f0\n"
		"\tnop\n"
		"\tbc1t .L00450430\n"
		"\tdaddu $3, $0, $0\n"
		"\tlui $1, (0x3f000000 >> 16)\n"
		"\tmtc1 $1, $f0\n"
		"\tvsub.xyzw $vf1, $vf0, $vf0\n"
		"\tlqc2 $vf3, 0x30($29)\n"
		"\tmul.s $f0, $f20, $f0\n"
		"\tlqc2 $vf4, 0x40($29)\n"
		"\tmfc1 $2, $f0\n"
		"\tlqc2 $vf2, 0x50($29)\n"
		"\tqmtc2.ni $2, $vf15\n"
		"\tsqc2 $vf0, 0xc0($29)\n"
		"\tvcallms 0xc60\n"
		"\tbeqz $3, .L004503DC\n"
		"\taddi $4, $3, -0x1\n"
		"\tbeqz $4, .L004503D4\n"
		"\tnop\n"
		"\tb .L004503E0\n"
		"\tvaddx.z $vf1, $vf1, $vf15x\n"
		".L004503D4:\n"
		"\tb .L004503E0\n"
		"\tvaddx.y $vf1, $vf1, $vf15x\n"
		".L004503DC:\n"
		"\tvaddx.x $vf1, $vf1, $vf15x\n"
		".L004503E0:\n"
		"\tvsuby.w $vf1, $vf1, $vf15y\n"
		"\tvmove.xyzw $vf15, $vf1\n"
		"\tqmtc2.ni $4, $vf21\n"
		"\tvcallms 0xd28\n"
		"\tvnop\n"
		"\tvmulax.xyzw ACC, $vf3, $vf27x\n"
		"\tsqc2 $vf27, 0x90($29)\n"
		"\tvmadday.xyzw ACC, $vf4, $vf27y\n"
		"\tsqc2 $vf28, 0xa0($29)\n"
		"\tvmaddz.xyzw $vf1, $vf2, $vf27z\n"
		"\tsqc2 $vf29, 0xb0($29)\n"
		"\tvmulax.xyzw ACC, $vf3, $vf28x\n"
		"\tsqc2 $vf1, 0x30($29)\n"
		"\tvmadday.xyzw ACC, $vf4, $vf28y\n"
		"\tvmaddz.xyzw $vf1, $vf2, $vf28z\n"
		"\tvmulax.xyzw ACC, $vf3, $vf29x\n"
		"\tsqc2 $vf1, 0x40($29)\n"
		"\tvmadday.xyzw ACC, $vf4, $vf29y\n"
		"\tvmaddz.xyzw $vf2, $vf2, $vf29z\n"
		"\tsqc2 $vf2, 0x50($29)\n"
		".L00450430:\n"
		"\tlui $1, (0x3f800000 >> 16)\n"
		"\tmtc1 $1, $f0\n"
		"\tmov.s $f12, $f24\n"
		"\tmfc1 $6, $f21\n"
		"\tnop\n"
		"\tnop\n"
		"\tdiv.s $f0, $f0, $f22\n"
		"\tdaddu $2, $6, $0\n"
		"\tlui $1, (0x3f000000 >> 16)\n"
		"\tmtc1 $1, $f1\n"
		"\tqmtc2.ni $2, $vf2\n"
		"\tmfc1 $7, $f23\n"
		"\tlui $3, (0x3f800000 >> 16)\n"
		"\tlui $2, (0x3f800000 >> 16)\n"
		"\tpextlw $4, $3, $2\n"
		"\tdaddu $7, $7, $0\n"
		"\tlui $3, (0xbf800000 >> 16)\n"
		"\tlui $2, (0x3f800000 >> 16)\n"
		"\tpextlw $16, $3, $2\n"
		"\tqmtc2.ni $7, $vf5\n"
		"\tpcpyld $16, $4, $16\n"
		"\taddiu $7, $0, 0x0\n"
		"\taddiu $6, $0, 0x0\n"
		"\tpextlw $5, $7, $6\n"
		"\tlqc2 $vf1, 0x30($29)\n"
		"\tmul.s $f0, $f0, $f1\n"
		"\tlui $6, (0x3f000000 >> 16)\n"
		"\taddiu $2, $0, 0x0\n"
		"\tpextlw $3, $6, $2\n"
		"\tvmulx.xyz $vf1, $vf1, $vf2x\n"
		"\tlqc2 $vf3, 0x40($29)\n"
		"\tlqc2 $vf2, 0x60($29)\n"
		"\tvmulx.xyz $vf3, $vf3, $vf5x\n"
		"\tmfc1 $2, $f0\n"
		"\tvadd.xyz $vf2, $vf2, $vf1\n"
		"\tdaddu $2, $2, $0\n"
		"\tlqc2 $vf4, 0x50($29)\n"
		"\tsq $2, 0x200($29)\n"
		"\tvmulx.xyz $vf4, $vf4, $vf5x\n"
		"\tlui $7, (0x3f800000 >> 16)\n"
		"\tlui $6, (0x3f000000 >> 16)\n"
		"\tpextlw $2, $7, $6\n"
		"\tsqc2 $vf2, 0x60($29)\n"
		"\tpcpyld $7, $4, $5\n"
		"\tpcpyld $6, $2, $3\n"
		"\tqmtc2.ni $6, $vf11\n"
		"\taddiu $4, $29, 0x70\n"
		"\tqmtc2.ni $7, $vf8\n"
		"\tsqc2 $vf3, 0x40($29)\n"
		"\tsqc2 $vf4, 0x50($29)\n"
		"\tsqc2 $vf8, 0x210($29)\n"
		"\tjal SetRotX\n"
		"\tsqc2 $vf11, 0x220($29)\n"
		"\tlqc2 $vf8, 0x210($29)\n"
		"\tlui $2, (0x80808080 >> 16)\n"
		"\tlqc2 $vf1, 0x30($29)\n"
		"\tori $2, $2, (0x80808080 & 0xffff)\n"
		"\tlqc2 $vf2, 0x40($29)\n"
		"\tvmulax.xyzw ACC, $vf1, $vf8x\n"
		"\tlqc2 $vf11, 0x220($29)\n"
		"\tvmadday.xyzw ACC, $vf2, $vf8y\n"
		"\tlqc2 $vf3, 0x50($29)\n"
		"\tlui $5, (0x80808080 >> 16)\n"
		"\tlqc2 $vf5, 0x60($29)\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf8z\n"
		"\tlqc2 $vf10, 0x200($29)\n"
		"\tvmaddw.xyzw $vf6, $vf5, $vf8w\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\tlw $4, %%lo(FXReg)($4)\n"
		"\tvmove.xyzw $vf4, $vf8\n"
		"\tlui $6, %%hi(D_221278)\n"
		"\tlw $6, %%lo(D_221278)($6)\n"
		"\tvmulx.xyz $vf4, $vf4, $vf10x\n"
		"\tlui $3, %%hi(D_221274)\n"
		"\tlw $3, %%lo(D_221274)($3)\n"
		"\tqmtc2.ni $16, $vf12\n"
		"\tsqc2 $vf11, 0xa0($29)\n"
		"\taddiu $8, $6, 0x100\n"
		"\tsqc2 $vf1, 0xd0($29)\n"
		"\taddiu $7, $3, 0x80\n"
		"\tsqc2 $vf2, 0xe0($29)\n"
		"\taddiu $12, $29, 0x1a0\n"
		"\tsqc2 $vf3, 0xf0($29)\n"
		"\taddiu $11, $29, 0x1b0\n"
		"\tsqc2 $vf5, 0x100($29)\n"
		"\taddiu $10, $29, 0x1c0\n"
		"\tsqc2 $vf6, 0x150($29)\n"
		"\taddiu $9, $29, 0x1d0\n"
		"\tsqc2 $vf6, 0x0($4)\n"
		"\taddiu $13, $29, 0x1e0\n"
		"\tvmove.xyzw $vf1, $vf4\n"
		"\tsw $2, 0x0($3)\n"
		"\tsw $17, 0x80($3)\n"
		"\tvadd.xyz $vf1, $vf1, $vf11\n"
		"\tsqc2 $vf1, 0x180($29)\n"
		"\taddiu $14, $29, 0x1f0\n"
		"\tldl $15, 0x18b($29)\n"
		"\tldr $15, 0x184($29)\n"
		"\tsdl $15, 0x7($6)\n"
		"\tsdr $15, 0x0($6)\n"
		"\tvmove.xyzw $vf9, $vf11\n"
		"\taddiu $4, $4, 0x10\n"
		"\taddiu $8, $8, 0x8\n"
		"\tlqc2 $vf1, 0x70($29)\n"
		"\taddiu $3, $3, 0x4\n"
		"\tlqc2 $vf2, 0x80($29)\n"
		"\tvmulax.xyzw ACC, $vf1, $vf4x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf4y\n"
		"\tlqc2 $vf3, 0x90($29)\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf4z\n"
		"\tlqc2 $vf1, 0xa0($29)\n"
		"\tvmaddw.xyzw $vf1, $vf1, $vf4w\n"
		"\taddiu $7, $7, 0x4\n"
		"\tsqc2 $vf1, 0x190($29)\n"
		"\tori $5, $5, (0x80808080 & 0xffff)\n"
		"\tsqc2 $vf1, 0xb0($29)\n"
		"\taddiu $2, $0, 0x6\n"
		"\tldl $15, 0x19b($29)\n"
		"\tldr $15, 0x194($29)\n"
		"\tsdl $15, 0x107($6)\n"
		"\tsdr $15, 0x100($6)\n"
		"\taddiu $6, $6, 0x8\n"
		"\tlqc2 $vf1, 0x0($29)\n"
		"\tvmulax.xyzw ACC, $vf1, $vf8x\n"
		"\tlqc2 $vf2, 0x10($29)\n"
		"\tvmadday.xyzw ACC, $vf2, $vf8y\n"
		"\tlqc2 $vf1, 0x20($29)\n"
		"\tvmaddaz.xyzw ACC, $vf1, $vf8z\n"
		"\tvmaddw.xyzw $vf8, $vf0, $vf8w\n"
		"\tlqc2 $vf5, 0x30($29)\n"
		".L00450638:\n"
		"\taddiu $2, $2, -0x1\n"
		"\tlqc2 $vf1, 0x40($29)\n"
		"\tvmulax.xyzw ACC, $vf5, $vf8x\n"
		"\tlqc2 $vf2, 0x50($29)\n"
		"\tvmadday.xyzw ACC, $vf1, $vf8y\n"
		"\tlqc2 $vf3, 0x60($29)\n"
		"\tvmaddaz.xyzw ACC, $vf2, $vf8z\n"
		"\tvmaddw.xyzw $vf6, $vf3, $vf8w\n"
		"\tsqc2 $vf5, 0xb0($29)\n"
		"\tsqc2 $vf1, 0xc0($29)\n"
		"\tsqc2 $vf2, 0xd0($29)\n"
		"\tsqc2 $vf3, 0xe0($29)\n"
		"\tsqc2 $vf6, 0x130($29)\n"
		"\tvmove.xyzw $vf4, $vf8\n"
		"\tsqc2 $vf6, 0x0($4)\n"
		"\tvmulx.xyz $vf4, $vf4, $vf10x\n"
		"\tsw $5, 0x0($3)\n"
		"\tvmove.xyzw $vf1, $vf4\n"
		"\tsw $17, 0x0($7)\n"
		"\tvadd.xyz $vf1, $vf1, $vf9\n"
		"\tsqc2 $vf1, 0x1a0($29)\n"
		"\taddiu $4, $4, 0x10\n"
		"\tldl $15, 0xb($12)\n"
		"\tldr $15, 0x4($12)\n"
		"\tsdl $15, 0x7($6)\n"
		"\tsdr $15, 0x0($6)\n"
		"\tvmove.xyzw $vf3, $vf8\n"
		"\tvmul.xyz $vf3, $vf3, $vf12\n"
		"\taddiu $3, $3, 0x4\n"
		"\tlqc2 $vf2, 0x70($29)\n"
		"\taddiu $7, $7, 0x4\n"
		"\tlqc2 $vf1, 0x80($29)\n"
		"\tvmulax.xyzw ACC, $vf2, $vf4x\n"
		"\tlqc2 $vf2, 0x90($29)\n"
		"\tvmadday.xyzw ACC, $vf1, $vf4y\n"
		"\tvmaddaz.xyzw ACC, $vf2, $vf4z\n"
		"\tlqc2 $vf1, 0xa0($29)\n"
		"\tvmaddw.xyzw $vf1, $vf1, $vf4w\n"
		"\tvmove.xyzw $vf6, $vf3\n"
		"\tsqc2 $vf1, 0xb0($29)\n"
		"\tvmulx.xyz $vf6, $vf6, $vf10x\n"
		"\tsqc2 $vf1, 0x1b0($29)\n"
		"\taddiu $6, $6, 0x8\n"
		"\tldl $15, 0xb($11)\n"
		"\tldr $15, 0x4($11)\n"
		"\tsdl $15, 0x7($8)\n"
		"\tsdr $15, 0x0($8)\n"
		"\tvmove.xyzw $vf7, $vf6\n"
		"\tvadd.xyz $vf7, $vf7, $vf9\n"
		"\taddiu $8, $8, 0x8\n"
		"\tlqc2 $vf5, 0x30($29)\n"
		"\tlqc2 $vf4, 0x40($29)\n"
		"\tvmulax.xyzw ACC, $vf5, $vf3x\n"
		"\tlqc2 $vf2, 0x50($29)\n"
		"\tvmadday.xyzw ACC, $vf4, $vf3y\n"
		"\tlqc2 $vf1, 0x60($29)\n"
		"\tvmaddaz.xyzw ACC, $vf2, $vf3z\n"
		"\tvmaddw.xyzw $vf3, $vf1, $vf3w\n"
		"\tsqc2 $vf5, 0xb0($29)\n"
		"\tsqc2 $vf2, 0xd0($29)\n"
		"\tsqc2 $vf1, 0xe0($29)\n"
		"\tsqc2 $vf3, 0x130($29)\n"
		"\tsqc2 $vf4, 0xc0($29)\n"
		"\tsqc2 $vf3, 0x0($4)\n"
		"\tsw $5, 0x0($3)\n"
		"\taddiu $4, $4, 0x10\n"
		"\tsw $17, 0x0($7)\n"
		"\taddiu $3, $3, 0x4\n"
		"\tsqc2 $vf7, 0x1c0($29)\n"
		"\taddiu $7, $7, 0x4\n"
		"\tldl $15, 0xb($10)\n"
		"\tldr $15, 0x4($10)\n"
		"\tsdl $15, 0x7($6)\n"
		"\tsdr $15, 0x0($6)\n"
		"\taddiu $6, $6, 0x8\n"
		"\tlqc2 $vf1, 0x70($29)\n"
		"\tlqc2 $vf2, 0x80($29)\n"
		"\tvmulax.xyzw ACC, $vf1, $vf6x\n"
		"\tvmadday.xyzw ACC, $vf2, $vf6y\n"
		"\tlqc2 $vf3, 0x90($29)\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf6z\n"
		"\tlqc2 $vf1, 0xa0($29)\n"
		"\tvmaddw.xyzw $vf1, $vf1, $vf6w\n"
		"\tsqc2 $vf1, 0x1d0($29)\n"
		"\tsqc2 $vf1, 0xb0($29)\n"
		"\tldl $15, 0xb($9)\n"
		"\tldr $15, 0x4($9)\n"
		"\tsdl $15, 0x7($8)\n"
		"\tsdr $15, 0x0($8)\n"
		"\taddiu $8, $8, 0x8\n"
		"\tlqc2 $vf1, 0x0($29)\n"
		"\tvmulax.xyzw ACC, $vf1, $vf8x\n"
		"\tlqc2 $vf2, 0x10($29)\n"
		"\tvmadday.xyzw ACC, $vf2, $vf8y\n"
		"\tlqc2 $vf1, 0x20($29)\n"
		"\tvmaddaz.xyzw ACC, $vf1, $vf8z\n"
		"\tvmaddw.xyzw $vf8, $vf0, $vf8w\n"
		"\tbgez $2, .L00450638\n"
		"\tlqc2 $vf5, 0x30($29)\n"
		"\tlqc2 $vf4, 0x30($29)\n"
		"\tlui $2, (0x80808080 >> 16)\n"
		"\tlqc2 $vf1, 0x40($29)\n"
		"\tvmulax.xyzw ACC, $vf4, $vf8x\n"
		"\tlqc2 $vf2, 0x50($29)\n"
		"\tvmadday.xyzw ACC, $vf1, $vf8y\n"
		"\tlqc2 $vf3, 0x60($29)\n"
		"\tvmaddaz.xyzw ACC, $vf2, $vf8z\n"
		"\tsqc2 $vf4, 0xb0($29)\n"
		"\tvmaddw.xyzw $vf5, $vf3, $vf8w\n"
		"\tsqc2 $vf1, 0xc0($29)\n"
		"\tori $2, $2, (0x80808080 & 0xffff)\n"
		"\tlqc2 $vf1, 0x200($29)\n"
		"\tdaddu $5, $18, $0\n"
		"\tsqc2 $vf2, 0xd0($29)\n"
		"\tsqc2 $vf3, 0xe0($29)\n"
		"\tsqc2 $vf5, 0x130($29)\n"
		"\tvmove.xyzw $vf4, $vf8\n"
		"\tsqc2 $vf5, 0x0($4)\n"
		"\tvmulx.xyz $vf4, $vf4, $vf1x\n"
		"\tsw $2, 0x0($3)\n"
		"\tvmove.xyzw $vf1, $vf4\n"
		"\tsw $17, 0x0($7)\n"
		"\tvadd.xyz $vf1, $vf1, $vf11\n"
		"\tsqc2 $vf1, 0x1e0($29)\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\taddiu $4, $4, %%lo(FXReg)\n"
		"\tldl $2, 0xb($13)\n"
		"\tldr $2, 0x4($13)\n"
		"\tsdl $2, 0x7($6)\n"
		"\tsdr $2, 0x0($6)\n"
		"\tlqc2 $vf1, 0x70($29)\n"
		"\tvmulax.xyzw ACC, $vf1, $vf4x\n"
		"\tlqc2 $vf2, 0x80($29)\n"
		"\tlqc2 $vf3, 0x90($29)\n"
		"\tvmadday.xyzw ACC, $vf2, $vf4y\n"
		"\tlqc2 $vf1, 0xa0($29)\n"
		"\tvmaddaz.xyzw ACC, $vf3, $vf4z\n"
		"\tvmaddw.xyzw $vf1, $vf1, $vf4w\n"
		"\tsqc2 $vf1, 0x1f0($29)\n"
		"\tsqc2 $vf1, 0xb0($29)\n"
		"\tldl $15, 0xb($14)\n"
		"\tldr $15, 0x4($14)\n"
		"\tsdl $15, 0x7($8)\n"
		"\tsdr $15, 0x0($8)\n"
		"\tjal SetTexture\n"
		"\tnop\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\taddiu $4, $4, %%lo(FXReg)\n"
		"\taddiu $5, $0, 0x8\n"
		"\taddiu $6, $0, 0x2\n"
		"\tjal SetBlendMode\n"
		"\taddiu $7, $0, 0x1\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\taddiu $4, $4, %%lo(FXReg)\n"
		"\taddiu $5, $0, 0x10\n"
		"\taddiu $6, $0, 0x1\n"
		"\tjal DrawStrip\n"
		"\taddiu $7, $0, 0x1\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\taddiu $4, $4, %%lo(FXReg)\n"
		"\tjal SetTexture\n"
		"\tdaddu $5, $20, $0\n"
		"\tbeqz $19, .L004508E4\n"
		"\taddiu $5, $0, 0xa\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\taddiu $4, $4, %%lo(FXReg)\n"
		"\taddiu $6, $0, 0x1\n"
		"\tjal SetBlendMode\n"
		"\taddiu $7, $0, 0x1\n"
		"\tb .L004508FC\n"
		"\tnop\n"
		".L004508E4:\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\taddiu $4, $4, %%lo(FXReg)\n"
		"\taddiu $5, $0, 0x9\n"
		"\taddiu $6, $0, 0x1\n"
		"\tjal SetBlendMode\n"
		"\taddiu $7, $0, 0x1\n"
		".L004508FC:\n"
		"\tlui $7, %%hi(D_221274)\n"
		"\tlw $7, %%lo(D_221274)($7)\n"
		"\tlui $4, %%hi(FXReg)\n"
		"\taddiu $4, $4, %%lo(FXReg)\n"
		"\tlui $8, %%hi(D_221278)\n"
		"\tlw $8, %%lo(D_221278)($8)\n"
		"\taddiu $5, $0, 0x10\n"
		"\tlui $6, %%hi(FXReg)\n"
		"\tlw $6, %%lo(FXReg)($6)\n"
		"\taddiu $7, $7, 0x80\n"
		"\taddiu $8, $8, 0x100\n"
		"\taddiu $9, $0, 0x1\n"
		"\tjal DrawStrip___dupe2\n"
		"\taddiu $10, $0, 0x1\n"
		"\tlq $16, 0x230($29)\n"
		"\tld $17, 0x240($29)\n"
		"\tld $18, 0x248($29)\n"
		"\tld $19, 0x250($29)\n"
		"\tld $20, 0x258($29)\n"
		"\tld $21, 0x260($29)\n"
		"\tld $22, 0x268($29)\n"
		"\tld $31, 0x270($29)\n"
		"\tlwc1 $f24, 0x2a0($29)\n"
		"\tlwc1 $f23, 0x298($29)\n"
		"\tlwc1 $f22, 0x290($29)\n"
		"\tlwc1 $f21, 0x288($29)\n"
		"\tlwc1 $f20, 0x280($29)\n"
		"\tjr $31\n"
		"\taddiu $29, $29, 0x2b0\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(DrawAlphaMaskPoly) : : : "memory");
}

typedef struct fxStripSt {
	/* 0x00 */ float s;
	/* 0x04 */ float t;
} fxStripSt_t;

extern fxStripSt_t *FXRegStripST __asm__("D_221278");
extern int FXReg __asm__("FXReg");
extern vec4 *FXRegStripXYZ __asm__("FXReg");
extern int *FXRegStripRGBA __asm__("D_221274");
extern char *D_221278[2] __asm__("D_221278");
void SetTexture(void *, int) __asm__("SetTexture");
void SetBlendMode(int *, int, int, int) __asm__("SetBlendMode");
void DrawStrip(void *, int, vec4 *, int *, fxStripSt_t *, int, int) __asm__("DrawStrip___dupe2");
void CalcWorldSpaceUV(vec4 vec, fxStripSt_t &st) __asm__("CalcWorldSpaceUV");
void PipelinedCalcWorldSpaceUV(void *pIn, void *pOut, int count) __asm__("PipelinedCalcWorldSpaceUV");
void mtx3SetRotX(mtx3 &m, float angle) __asm__("SetRotX___dupe2");
float Lerp(float a, float b, float t) __asm__("Lerp___dupe2");

/* Use the VU0 sine/cosine routine. The vf15 output feeds the microprogram call. */
static inline s128 fxuSinCos(float angle)
{
	int vf15;
	s128 lanes;
	FLOAT_BITS_REG(lanes, angle);
	VU0_OP("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes) : "vf15");
	VU0_OP("vcallms %3\n\tqmfc2.i %0, $vf15" : "=r"(lanes), "=h"(vf15) : "h"(vf15), "i"(VU0_SIN_COS) : "vf15", "lo");
	return lanes;
}
static inline s128 fxuJoin(s128 xy, s128 zw)
{
	return wordsJoinLowLoHi(zw, xy);
}

/* Compose the rotation rows in local space. */
static inline void fxuEulerRows(s128 *m, const vec4f &r)
{
	float sc[2];
	float sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = fxuSinCos(r.x);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = fxuSinCos(r.y);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = fxuSinCos(r.z);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	m[0] = fxuJoin(floatsJoinXy(cy * cz, cy * sz), floatsJoinZ0(-sy));
	m[1] = fxuJoin(floatsJoinXy(cz * sxsy - cx * sz, cx * cz + sxsy * sz), floatsJoinZ0(cy * sx));
	m[2] = fxuJoin(floatsJoinXy(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), floatsJoinZ0(cx * cy));
}

/* Keep each row in the caller so SN GCC can schedule the accumulator chain. */
#define fxuTurn3(v, x, y, z, acc) __extension__({ \
	s128 row; \
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
	VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(row) : "l"(acc), "j"(z), "j"(v)); \
	row; \
})

static inline s128 fxuTurn4(s128 v, s128 x, s128 y, s128 z, s128 w)
{
	int acc;
	s128 result;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));
	VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(result) : "l"(acc), "j"(w), "j"(v));
	return result;
}

static inline s128 fxuTurnKeepW(s128 v, s128 x, s128 y, s128 z)
{
	int acc;
	s128 result;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v));
	VU0_OP("vmaddw.xyzw %0, $vf0, %2w" : "=j"(result) : "l"(acc), "j"(v));
	return result;
}

/* v.x = other.x */
static inline s128 fxuSetX(s128 v, s128 other)
{
	VU0_OP("vaddx.x %0, vf0, %1x" : "+j"(v) : "j"(other));
	return v;
}

/* Transform a point, including the translation row. */
static inline s128 fxuMulPoint(const mtx4 &m, const vec4 &v)
{
	s128 res[1];
	res[0] = fxuTurn4(v.v, m.m_v0.v, m.m_v1.v, m.m_v2.v, m.m_v3.v);
	return res[0];
}

static inline int fxuMin(int a, int b)
{
	return b < a ? b : a;
}

void DrawPinchDistort(void *self, mtx4 matrix, int iSectors, float fPinchFactor, float fRot, int iEdgeRGBA, int iCenterRGBA, int iMaskEdgeRGBA, int iMaskCenterRGBA, int maskTex, int bufferTex) __asm__("DrawPinchDistort") GAME_SAVE_GPR128;
GAME_SAVE_GPR128_PRIMER(FXUtil_SaveGpr128Primer);

/* Draw a masked disc around the transformed x axis, then blend in the buffer texture. */
GAME_SECTION(DrawPinchDistort) void DrawPinchDistort(void *self, mtx4 matrix, int iSectors, float fPinchFactor, float fRot, int iEdgeRGBA, int iCenterRGBA, int iMaskEdgeRGBA, int iMaskCenterRGBA, int maskTex, int bufferTex)
{
	int iMaxSectors = fxuMin(iSectors, 0x40);
	int iNumStripVerts;
	int iMaskOfs = 0x84;
	vec4 vLocalRot;
	vec4 *pOutputVerts;
	mtx3 localMat;
	mtx4 finalMat;
	fxStripSt_t centerST;
	fxStripSt_t midpointST;
	fxStripSt_t *pOutputST;
	vec4 vLocalPoint;
	vec4 vCenter;
	int acc;

	if (iMaxSectors < 3)
		return;

	{
		s128 rot;
		VU0_OP("qmtc2.ni $0, %0" : "=j"(rot));
		vLocalRot.v = rot;
		{
			register s128 lanes __asm__("$3");
			FLOAT_BITS_REG(lanes, fRot);
			register s64 bits __asm__("$2") = (s64)lanes;
			register s128 a __asm__("vf3");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(a) : "r"(bits));
			rot = fxuSetX(rot, a);
		}
		vLocalRot.v = rot;
	}

	/* The scratch buffer holds the vertices followed by the projected texture coordinates. */
	register int n __asm__("$3");
	n = iMaxSectors * 2;
	n++;
	register u32 off __asm__("$2") = n * sizeof(vec4);
	iNumStripVerts = n;
	pOutputVerts = (vec4 *)D_221278[1];
	pOutputST = (fxStripSt_t *)((char *)pOutputVerts + off);

	fxuEulerRows(&localMat.m_v0.v, (vec4f &)vLocalRot);
	finalMat.m_v3 = matrix.m_v3;
	finalMat.m_v0.v = fxuTurn3(localMat.m_v0.v, matrix.m_v0.v, matrix.m_v1.v, matrix.m_v2.v, acc);
	vCenter.v = vecAdd3Free(matrix.m_v3.v, finalMat.m_v0.v);
	finalMat.m_v1.v = fxuTurn3(localMat.m_v1.v, matrix.m_v0.v, matrix.m_v1.v, matrix.m_v2.v, acc);
	finalMat.m_v2.v = fxuTurn3(localMat.m_v2.v, matrix.m_v0.v, matrix.m_v1.v, matrix.m_v2.v, acc);
	CalcWorldSpaceUV(vCenter, centerST);
	{
		s128 xy;
		int low, high;
		WORDS_CONST_PAIR(xy, low, high, 0, 0x3f800000);
		vLocalPoint.v = wordsJoinLowFree(xy, xy);
	}
	mtx3 ringProgressMat;
	mtx3SetRotX(ringProgressMat, -6.2831855f / (float)iMaxSectors);
	{
		int i;
		for (i = 0; i <= iMaxSectors; i++) {
			pOutputVerts[i].v = fxuMulPoint(finalMat, vLocalPoint);
			vLocalPoint.v = fxuTurnKeepW(vLocalPoint.v, ringProgressMat.m_v0.v, ringProgressMat.m_v1.v, ringProgressMat.m_v2.v);
		}
	}
	PipelinedCalcWorldSpaceUV(pOutputVerts, pOutputST, iMaxSectors + 1);
	{
		vec4 *pVert;
		int *pColor;
		int *pMaskColor;
		fxStripSt_t *pPinchST;
		fxStripSt_t *pMaskST;
		int i;

		pVert = FXRegStripXYZ;
		pColor = FXRegStripRGBA;
		pMaskColor = pColor + iMaskOfs;
		pPinchST = FXRegStripST;
		pMaskST = pPinchST + iMaskOfs;
		for (i = 0; i <= iMaxSectors; i++) {
			pVert[0].v = vCenter.v;
			pVert[1].v = pOutputVerts[i].v;
			pColor[0] = iCenterRGBA;
			pColor[1] = iEdgeRGBA;
			pPinchST[1] = pOutputST[i];
			if (i == 0) {
				pPinchST[0].s = centerST.s;
				pPinchST[0].t = centerST.t;
			} else {
				midpointST.s = (pPinchST[-1].s + pPinchST[1].s) * 0.5f;
				midpointST.t = (pPinchST[-1].t + pPinchST[1].t) * 0.5f;
				pPinchST[0].s = Lerp(centerST.s, midpointST.s, fPinchFactor);
				pPinchST[0].t = Lerp(centerST.t, midpointST.t, fPinchFactor);
			}
			pMaskColor[0] = iMaskCenterRGBA;
			pMaskColor[1] = iMaskEdgeRGBA;
			pMaskST[0].s = 0.5f;
			pMaskST[0].t = 1.0f;
			pMaskST[1].s = (float)(i & 1);
			pMaskST[1].t = 0.0f;
			pVert += 2;
			pColor += 2;
			pMaskColor += 2;
			pMaskST += 2;
			pPinchST += 2;
		}
	}

	SetTexture(&FXReg, maskTex);
	SetBlendMode(&FXReg, 8, 4, 1);
	DrawStrip(&FXReg, iNumStripVerts, FXRegStripXYZ + 1, &FXRegStripRGBA[iMaskOfs + 1], &FXRegStripST[iMaskOfs + 1], 1, 1);
	SetTexture(&FXReg, bufferTex);
	SetBlendMode(&FXReg, 10, 2, 1);
	DrawStrip(&FXReg, iNumStripVerts, FXRegStripXYZ + 1, FXRegStripRGBA + 1, FXRegStripST + 1, 1, 1);
}

#undef fxuTurn3

extern float fShellCircleCos[11] __asm__("D_3D0340");
extern float fShellCircleSin[11] __asm__("D_3D0370");

static inline void mtx4MulPoint(vec4 &out, const mtx4 &m, s128 pos)
{
	s128 m0 = m.m_v0.v;
	s128 m1 = m.m_v1.v;
	s128 m2 = m.m_v2.v;
	VU0_ASM("vmulax.xyzw ACC, %0, %1x" : : "j"(m0), "j"(pos));
	s128 m3 = m.m_v3.v;
	VU0_ASM("vmadday.xyzw ACC, %0, %1y" : : "j"(m1), "j"(pos));
	VU0_ASM("vmaddaz.xyzw ACC, %0, %1z" : : "j"(m2), "j"(pos));
	VU0_OP("vmaddw.xyzw %0, %0, %1w" : "+j"(m3) : "j"(pos));
	out.v = m3;
}

void FXU_SetupRingStripVerts(int parity, float radius, float height, mtx4 &mat, int iRowNumVerts, float &fTexScroll, int iColor) __asm__("FXU_SetupRingStripVerts");
/* Not byte-exact yet: 13 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(FXU_SetupRingStripVerts) void FXU_SetupRingStripVerts(int parity, float radius, float height, mtx4 &mat, int iRowNumVerts, float &fTexScroll, int iColor)
{
	vec4 vSpherePos;
	s128 pos;
	int iVert;
	int i;
	{
		s128 _zw;
		s128 _xy;
		MMI_OP("pextlw %0, %1, %2" : "=r"(_zw) : "r"(1.0f), "r"(height));
		{
			int _tmp2;
			int _tmp1;
			MMI_OP("addiu %1, $0, 0\n\taddiu %2, $0, 0\n\tpextlw %0, %1, %2" : "=r"(_xy), "=&r"(_tmp2), "=&r"(_tmp1));
		}
		MMI_OP("pcpyld %0, %1, %2" : "=r"(pos) : "r"(_zw), "r"(_xy));
	}
	fTexScroll -= 1.0f;
	i = 0;
	for (iVert = parity; iVert < iRowNumVerts; iVert += 2) {
		s128 tmp;
		s128 acc;
		s128 _zw;
		s128 _xy;
		float x = radius * fShellCircleCos[i];
		float y = radius * fShellCircleSin[i];
		i++;
		{
			int _tmp4;
			int _tmp3;
			MMI_OP("addiu %1, $0, 0\n\taddiu %2, $0, 0\n\tpextlw %0, %1, %2" : "=r"(_zw), "=&r"(_tmp4), "=&r"(_tmp3));
		}
		MMI_OP("pextlw %0, %1, %2" : "=r"(_xy) : "r"(y), "r"(x));
		MMI_OP("pcpyld %0, %1, %2" : "=r"(tmp) : "r"(_zw), "r"(_xy));
		VU0_OP("vmove.xy %0, %1" : "+j"(pos) : "j"(tmp));
		register int offset __asm__("$6") = iVert * sizeof(vec4);
		s128 *pOut = (s128 *)(offset + (int)FXRegStripXYZ);
		register s128 m0 __asm__("vf2") = mat.m_v0.v;
		s128 m1 = mat.m_v1.v;
		s128 m2 = mat.m_v2.v;
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(pos));
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(pos));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(pos));
		s128 m3 = mat.m_v3.v;
		VU0_OP("vmaddw.xyzw %0, %0, %1w" : "+j"(m3) : "j"(pos), "j"(acc));
		*(volatile s128 *)&vSpherePos = m3;
		*pOut = m3;
		FXRegStripRGBA[iVert] = iColor;
		FXRegStripST[iVert].t = fTexScroll;
	}
}

struct FXStripST { // 0x8
	/* 0x00 */ float s;
	/* 0x04 */ float t;
};
struct FXRegStrips {
	/* 0x00 */ FXStripST *stripST;
};
extern FXRegStrips FXRegST __asm__("D_221278");
void DrawStrip(void *, int, int, int) __asm__("DrawStrip");
void DrawLayeredRing(void *fxu, int numLayers, mtx4 &mat, float edgeHeight, float edgeRadius, float centerRadius, int texture, int quadST, float fTexScroll, int iColor, int blendMode) __asm__("DrawLayeredRing");
/* Not byte-exact yet: 2 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(DrawLayeredRing) void DrawLayeredRing(void *fxu, int numLayers, mtx4 &mat, float edgeHeight, float edgeRadius, float centerRadius, int texture, int quadST, float fTexScroll, int iColor, int blendMode)
{
	int iVert;
	float radius;
	float r0;
	float rDelta;
	float hDelta;
	float centerLayer;
	int i;
	float res;
	float radStep;
	int layers;

	int pos = numLayers > 0;
	layers = 1;
	if (pos)
		layers = numLayers;
	SetTexture(&FXReg, texture);
	SetBlendMode(&FXReg, blendMode, 1, 1);
	iVert = 0;
	do {
		FXRegST.stripST[iVert].s = (float)((iVert / 2) & 1);
		iVert++;
	} while (iVert < 0x16);
	r0 = centerRadius;
	if (layers > 1)
		r0 = edgeRadius;
	rDelta = centerRadius - edgeRadius;
	centerLayer = (float)layers * 0.5f;
	radStep = (rDelta + rDelta) / (float)(layers & ~1);
	{
		register float h2 __asm__("$f2") = edgeHeight + edgeHeight;
		hDelta = h2 / (float)layers;
	}
	FXU_SetupRingStripVerts(0, r0, edgeHeight, mat, 0x16, fTexScroll, iColor);
	for (i = 1; i <= layers; i++) {
		res = fastAbs(centerLayer - (float)i);
		if (res <= 0.5f) {
			radius = centerRadius;
			if (layers & 1)
				edgeHeight -= hDelta;
			else
				edgeHeight = 0.0f;
		} else {
			res = centerLayer - res;
			if (res == 0.0f)
				radius = edgeRadius;
			else {
				float ang = (radStep * res + edgeRadius) * 1.5707964f;
				radius = FastSin(ang / centerRadius) * centerRadius;
			}
			edgeHeight -= hDelta;
		}
		FXU_SetupRingStripVerts(i & 1, radius, edgeHeight, mat, 0x16, fTexScroll, iColor);
		DrawStrip(&FXReg, 0x16, 1, 1);
	}
}

GAME_SECTION(AttachPointToJoint) int AttachPointToJoint(void *self, void *pTargetMoby, vec4 &vWorldSpaceResult, vec4 &vJointSpacePoint, unsigned char volumeIdx, short jointIdx, int flag)
{
	MobyAttachInterface *iface = MobyGetInterface(0x2034, 0, 4);
	int ret;
	if (iface) ret = iface->attach(pTargetMoby, vWorldSpaceResult, vJointSpacePoint, volumeIdx, jointIdx, flag);
	else ret = 0;
	return ret;
}

GAME_SECTION(CubicLine_Init) void CubicLine_Init(void *self, FXU_CubicPoint *pEndPoints, int iNumEndPoints, void *pStyleIn, int preMadeStyle)
{
	FXU_CubicLineStatic_t *pStyle = (FXU_CubicLineStatic_t *)pStyleIn;
	float fMinRate = 0.0f;
	float fMaxRate = 0.0f;
	FXU_CubicPoint *pCurrEndPoint;
	s128 tmp1;
	s128 tmp2;

	pCurrEndPoint = pEndPoints;
	if (pStyle) {
		fMinRate = pStyle->fTangentOccRateMin * 0.017453292f * 0.016666668f;
		fMaxRate = pStyle->fTangentOccRateMax * 0.017453292f * 0.016666668f;
		{
			int iPoint;
			for (iPoint = 0; iPoint < iNumEndPoints; iPoint++) pCurrEndPoint[iPoint].style = 0;
		}
	} else if (preMadeStyle) {
		pStyle = CubicLineStylesTable[preMadeStyle];
		fMinRate = pStyle->fTangentOccRateMin * 0.017453292f * 0.016666668f;
		fMaxRate = pStyle->fTangentOccRateMax * 0.017453292f * 0.016666668f;
		pCurrEndPoint->style = preMadeStyle;
		{
			int iPoint;
			for (iPoint = 1; iPoint < iNumEndPoints; iPoint++) pCurrEndPoint[iPoint].style = 0;
		}
	}
	pEndPoints->count = iNumEndPoints;
	pEndPoints->bDisabled = 0;
	int iPoint;
	for (iPoint = 0; iPoint < iNumEndPoints; iPoint++) {
		float a;
		register s128 sc __asm__("vf15");
		s128 pair;
		VU0_OP("vsub.xyzw %0, $vf0, $vf0" : "=j"(tmp1));
		if (pCurrEndPoint->style) pStyle = CubicLineStylesTable[pCurrEndPoint->style];
		MB_randVector(pCurrEndPoint->vTangent, pStyle->fTangentOccAmpMin, pStyle->fTangentOccAmpMax);
		a = MB_randRot();
		tmp2 = MU.GetVectorSphere(1.0f, a, MB_randRot());
		{
			sc = vecFromFloatFree(MB_randRange(fMinRate, fMaxRate) * 0.5f);
		}
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(sc) : "i"(VU0_SIN_COS));
		{
			s128 q;
			q = pair;
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(tmp2) : "j"(q));
			VU0_OP("vsuby.w %0, %1, %2y" : "+j"(tmp2) : "j"(tmp1), "j"(q));
		}
		pCurrEndPoint->vTangentOccQuat.v = tmp2;
		pCurrEndPoint++;
	}
}

GAME_SECTION(CubicLine_Update) void CubicLine_Update(void *pThis, FXU_CubicPoint *pEndPoints, int iNumEndPoints)
{
	if (iNumEndPoints == 0) iNumEndPoints = pEndPoints->count;
	if (iNumEndPoints > 0) {
		long bits = 0x3fb504f3;
		s128 sqrt2;
		sqrt2 = vecFromBits(bits);
		do {
			s128 q = pEndPoints->vTangentOccQuat.v;
			register s128 v __asm__("vf2");
			register s128 t __asm__("vf3");
			iNumEndPoints--;
			v = pEndPoints->vTangent.v;
			VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(q) : "j"(sqrt2));
			VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %2, %1w\n\tvopmsub.xyz %0, %2, %1" : "=j"(t) : "j"(q), "j"(v));
			VU0_OP("vopmula.xyz ACC, %1, %2\n\tvmaddaw.xyz ACC, %0, vf0w\n\tvopmsub.xyz %0, %2, %1" : "+j"(v) : "j"(q), "j"(t));
			pEndPoints->vTangent.v = v;
			pEndPoints++;
		} while (iNumEndPoints != 0);
	}
}

JUNK_ASM(func_00451530,
	"\tsqc2 $vf1, 0x0($4)\n"
	"\tnop\n");

extern "C" int rand(void);
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
int FXU_BuildCubicLineGeometry(vec4 *vLinePoints, FXU_CubicPoint *pEndPoints, int iNumEndPoints, FXU_CubicLineStatic_t *pStyle) __asm__("FXU_BuildCubicLineGeometry");
extern char D_3D0130[] __asm__("D_3D0130");
extern char D_3D0238[] __asm__("D_3D0238");

/* Tessellates the cubic segments between consecutive end points into vLinePoints, jittered by the style's random offset,
   with one extrapolated point closing an unskipped end; returns the point count less one. */
/* Not byte-exact yet: 249 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(FXU_BuildCubicLineGeometry) int FXU_BuildCubicLineGeometry(vec4 *vLinePoints, FXU_CubicPoint *pEndPoints, int iNumEndPoints, FXU_CubicLineStatic_t *pStyle)
{
	float *pfCircleCos = (float *)(D_221278[1] + 0x410);
	float *pfCircleSin = (float *)(D_221278[1] + 0x514);
	vec4 *pvLinePoint = vLinePoints;
	FXU_CubicPoint *pCurr = pEndPoints;
	int iNumPoints = 0;
	int iCurrSegment;

	FastMemCopy(pfCircleCos, D_3D0130, 0x104);
	FastMemCopy(pfCircleSin, D_3D0238, 0x104);
	if (pCurr->iNumSkipPoints == 0) {
		*pvLinePoint++ = pCurr->pos;
		iNumPoints = 1;
	}
	for (iCurrSegment = 0; iCurrSegment < iNumEndPoints - 1; iCurrSegment++) {
		FXU_CubicPoint *pNext = pCurr + 1;
		int iNumSegmentPoints;
		int iStartPoint;
		int iEndPoint;
		int iSegmentPoint;
		float fLerpStep;
		s128 control;
		s128 coefT;
		s128 coefT2;
		s128 coefT3;
		s128 jitter;

		if (pCurr->style)
			pStyle = CubicLineStylesTable[pCurr->style];
		iNumSegmentPoints = pStyle->iNumPoints;
		if (iNumSegmentPoints < 0) {
			s128 delta = vecSub3(pNext->pos.v, pCurr->pos.v);
			s128 one = vecOneFree();
			float segLen;
			VU0_OP("vmul.xyzw %0, %0, %0\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(delta) : "j"(one));
			qSqrt(delta);
			segLen = vecXFloat(vecToGprFree(qWaitRead()));
			iNumSegmentPoints = (int)(segLen / ((float)iNumSegmentPoints * -0.1f));
			if (iNumSegmentPoints > 64)
				iNumSegmentPoints = 64;
			if (iNumSegmentPoints <= 2)
				iNumSegmentPoints = 3;
		}
		if (iCurrSegment == 0)
			control = vecSub3(pCurr->pos.v, pCurr->vTangent.v);
		else
			control = vecAdd3(pCurr->pos.v, pCurr->vTangent.v);
		jitter = vecFromBits(floatBits(pStyle->fPointRandomOfs));
		coefT = vecSub3(pNext->pos.v, control);
		coefT2 = vecSub3(control, pCurr->pos.v);
		coefT3 = vecSub3(vecSub3(vecSub3(pNext->pos.v, pNext->vTangent.v), pNext->pos.v), coefT2);
		coefT2 = vecSub3(coefT2, coefT3);
		iStartPoint = pCurr->iNumSkipPoints ? pCurr->iNumSkipPoints : 1;
		if (pNext->iNumSkipPoints)
			iEndPoint = iNumSegmentPoints - pNext->iNumSkipPoints + 1;
		else
			iEndPoint = iNumSegmentPoints - 1;
		fLerpStep = 1.0f / (float)(iNumSegmentPoints - 1);
		for (iSegmentPoint = iStartPoint; iSegmentPoint < iEndPoint; iSegmentPoint++) {
			float fLerp = (float)iSegmentPoint * fLerpStep;
			float fLerpSq = fLerp * fLerp;
			s128 point = vecScale3(coefT3, vecFromBits(floatBits(fLerpSq * fLerp)));
			point = vecAdd3(point, vecScale3(coefT2, vecFromBits(floatBits(fLerpSq))));
			point = vecAdd3(point, vecScale3(coefT, vecFromBits(floatBits(fLerp))));
			point = vecAdd3(point, pCurr->pos.v);
			if (0.0f < pStyle->fPointRandomOfs) {
				int iPitch = rand() & 0x3f;
				int iYaw = rand() & 0x3f;
				float cosPitch = pfCircleCos[iPitch];
				s128 xy = wordsMergeLowNew(floatBits(pfCircleSin[iYaw] * cosPitch), floatBits(pfCircleCos[iYaw] * cosPitch));
				s128 zw = wordsMergeLowNew(0, floatBits(pfCircleSin[iPitch]));
				s128 ofs = vecScale3(wordsJoinLow(zw, xy), jitter);
				point = vecAdd3(point, ofs);
			}
			pvLinePoint->v = point;
			pvLinePoint++;
			iNumPoints++;
		}
		if (pNext->iNumSkipPoints == 0) {
			*pvLinePoint++ = pNext->pos;
			iNumPoints++;
		}
		pCurr = pNext;
	}
	if (pCurr->iNumSkipPoints == 0) {
		iNumPoints++;
		pvLinePoint->v = vecSub3(pvLinePoint[-1].v, pvLinePoint[-2].v);
		pvLinePoint->v = vecAdd3(pvLinePoint->v, pvLinePoint[-1].v);
	}
	return iNumPoints - 1;
}

extern vec4 fxuCamera __asm__("Camera");

void MatAdjoint(mtx3 &, mtx4 &) __asm__("MatAdjoint");
void SetRotZ(mtx3 &, float) __asm__("SetRotZ");
void DrawShellEdgeFaded(void *, mtx4 &, int, float, int, int, int, float, float) __asm__("DrawShellEdgeFaded");

static inline void shellAssign(s128 &dst, s128 v)
{
	VU0_OP("sqc2 %1, %0" : "=m"(dst) : "j"(v));
}

static inline s128 shellRead(const s128 &a)
{
	s128 r;
	VU0_OP("lqc2 %0,0(%1)" : "=j"(r) : "r"(&a), "m"(a));
	return r;
}

// Build the pole and alternating latitude strips. Negative row counts disable the color fade.
/* Not byte-exact yet: 8 instruction words differ from retail. */
GAME_SECTION(DrawShellEdgeFaded)
void DrawShellEdgeFaded(void *self, mtx4 &mat, int texture, float scroll, int colorIn, int rowsIn, int blend,
						float edge, float scale)
{
	register int color __asm__("$22") = colorIn;
	register int rows __asm__("$19") = rowsIn;
	vec4 *cameraBase;
	mtx3 n, r;
	union {
		s128 scratch[3];
		float trigScratch[12];
	};
	vec4 directions[6];
	s128 savedOne, savedPos, savedZero;
	int i, rowColor;
	register mtx3 *rotation __asm__("$8");
	int edgeColor;
	float step, fade, pitch;
	register float delta __asm__("$f27") = 0.31415927f;
	// Transpose the adjoint to transform normals.
	MatAdjoint(n, mat);
	{
		const volatile mtx3 &adj = n;
		register s128 a __asm__("$2") = adj.m_v0.v;
		register s128 b __asm__("$9") = adj.m_v1.v;
		register s128 c __asm__("$8") = n.m_v2.v;
		register s128 zw __asm__("$7");
		MMI_OP("pextuw %0,%1,%2" : "=r"(zw) : "r"(b), "r"(a));
		register s128 z __asm__("$3");
		MMI_OP("pextlw %0,$0,%1" : "=r"(z) : "r"(c));
		register s128 xy __asm__("$2");
		MMI_OP("pextlw %0,%1,%2" : "=r"(xy) : "r"(b), "r"(a));
		register s128 y __asm__("$9");
		MMI_OP("pcpyud %0,%1,%2" : "=r"(y) : "r"(xy), "r"(z));
		register s128 w __asm__("$6");
		MMI_OP("pextuw %0,$0,%1" : "=r"(w) : "r"(c));
		register s128 v __asm__("$8");
		MMI_OP("pcpyld %0,%1,%2" : "=r"(v) : "r"(w), "r"(zw));
		register s128 u __asm__("$2");
		MMI_OP("pcpyld %0,%1,%2" : "=r"(u) : "r"(z), "r"(xy));
		n.m_v0.v = u;
		n.m_v1.v = y;
		n.m_v2.v = v;
	}
	SetTexture(&FXReg, texture);
	SetBlendMode(&FXReg, blend, 1, 1);
	register int mask __asm__("$2");
	switch (blend) {
	case 0:
	case 1:
	case 5:
	case 9:
		mask = 0xff000000;
		break;
	default:
		mask = 0xffffff;
		break;
	}
	edgeColor = color & mask;
	register s128 bot __asm__("$3");
	register s128 top __asm__("$2");
	register int r4 __asm__("$4");
	register int r5 __asm__("$5");
	register int r6 __asm__("$6");
	register int r7 __asm__("$7");
	WORDS_CONST_PAIR(bot, r4, r5, 0, 0);
	WORDS_CONST_PAIR(top, r6, r7, 0x3f800000, 0x3f800000);
	register s128 bits __asm__("$4") = fxuJoin(bot, top);
	register s128 x __asm__("vf1");
	VU0_ASM("lqc2 %0,%1" : "=j"(x) : "m"(mat.m_v0.v));
	s128 pos;
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(pos) : "r"(bits));
	int whole = (int)scroll;
	s128 y = vecLoad(mat.m_v1.v);
	VU0_ASM("vmulax.xyzw ACC,%0,%1x" : : "j"(x), "j"(pos));
	s128 z = vecLoad(mat.m_v2.v);
	accMaddY(y, pos);
	s128 w = vecLoad(mat.m_v3.v);
	accMaddZ(z, pos);
	{
		s128 world = accMaddWRow(w, pos);
		register s128 center __asm__("$17");
		{
			accMulX(vecLoad(n.m_v0.v), pos);
			s128 normalY = vecLoad(n.m_v1.v);
			float rounded = (float)whole;
			accMaddY(normalY, pos);
			s128 normalZ = vecLoad(n.m_v2.v);
			register s128 one __asm__("vf2") = vecOne();
			accMaddZ(normalZ, pos);
			vecStore(savedOne, one);
			register s128 v __asm__("vf4") = accAddW(pos);
			register float fract __asm__("$f0") = scroll - rounded;
			s128 product;
			VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(product) : "j"(v));
			register float bias __asm__("$f1") = 7.0f;
			accSum2(product);
			center = vecToGpr(world);
			register s128 sum __asm__("vf2") = accAddZ(one, product);
			vecStore(scratch[0], world);
			scroll = fract + bias;
			int n = vecBits(sum);
			s128 *d = &directions[0].v;
			vecStore(directions[0].v, v);
			qInvSqrt(sum);
			scratch[1] = sum;
			if (n) {
				qWait();
				s128 m = shellRead(*d);
				s128 res = qScale3Free(m);
				*d = res;
			} else {
				s128 zero = vecZero3();
				scratch[2] = zero;
				directions[0].v = zero;
			}
		}

		register s128 worldPos __asm__("vf3") = vecFromBitsFree(center);
		register s128 *eye __asm__("$3") = &directions[1].v;
		register s128 normal __asm__("vf2") = directions[0].v;
		{
			cameraBase = &fxuCamera;
			register vec4 *first __asm__("$2") = cameraBase;
			register s128 firstCam __asm__("vf1");
			VU0_OP("lqc2 %0,0(%1)" : "=j"(firstCam) : "r"(first), "m"(first->v));
			register s128 v __asm__("vf3") = vecSub3Free(worldPos, firstCam);
			s128 product;
			VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(product) : "j"(v));
			vecStore(directions[1].v, v);
			accSum2(product);
			s128 sum = accAddZSelf(product, vecLoad(savedOne));
			int n = vecBits(sum);
			vecStore(scratch[0], sum);
			qInvSqrt(sum);
			if (n) {
				qWait();
				*eye = qScale3Free(shellRead(*eye));
			} else {
				s128 zero = vecZero3();
				vecStore(directions[1].v, zero);
				scratch[1] = zero;
			}
		}
		{
			register s128 view __asm__("vf3") = vecLoad(directions[1].v);
			register int startColor __asm__("$4") = edgeColor;
			register s128 p __asm__("vf1");
			VU0_ASM("vmul.xyzw %0,%1,%2" : "=j"(p) : "j"(normal), "j"(view));
			register float hi __asm__("$f2") = 1.0f;
			accSum2(p);
			register s128 unit __asm__("vf2") = vecLoad(savedOne);
			s128 sum = accAddZSelf(p, unit);
			register float lo __asm__("$f1") = 0.0f;
			float f = vecLowFloatOrdered(sum);
			vecStore(savedPos, pos);
			register int endColor __asm__("$5") = color;
			register float val __asm__("$f0") = fastAbs(f) - edge;
			vecStore(scratch[0], sum);
			i = 0;
			rowColor = FastTweenColor(startColor, endColor, ((val * scale) <? hi) >? lo);
		}
		rotation = &r;
		pos = savedPos;
		register s128 vCopy __asm__("$6") = center;
		for (; i < 22; i++) {
			FXRegStripST[i].s = (float)((i / 2) & 1);
			if (!(i & 1)) {
				vecStoreGprFree(FXRegStripXYZ[i].v, vCopy);
				FXRegStripRGBA[i] = rowColor;
				FXRegStripST[i].t = scroll;
			}
		}
	}
	// Advance 36 degrees around each ring and 18 degrees between rings.
	savedPos = pos;
	SetRotZ(*rotation, 0.62831854f);
	pos = savedPos;
	if (rows < 0) {
		rows = (int)(0 - (u32)rows);
		step = 0.0f;
	} else
		step = 1.0f / rows;
	fade = 0.0f;
	pitch = 0.0f;
	register int left __asm__("$16") = 10 <? rows;
	while (left) {
		register int i __asm__("$16");

		register int base __asm__("$4") = color;
		register float blendVal __asm__("$f12");
		pitch += delta;
		register int outer __asm__("$5") = edgeColor;
		fade += step;
		register int count __asm__("$20") = left - 1;
		{
			int vf15;
			register s128 trig __asm__("$3");
			FLOAT_BITS_REG(trig, pitch);
			VU0_OP("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(trig) : "vf15");
			VU0_OP("vcallms %3\n\tqmfc2.i %0, $vf15" : "=r"(trig), "=h"(vf15) : "h"(vf15), "i"(VU0_SIN_COS) : "vf15",
				   "lo");

			register s128 rotated __asm__("$2");
			MMI_OP("prot3w %0,%1" : "=r"(rotated) : "r"(trig));
			float x = vecLowFloat(trig);
			float z = vecLowFloat(rotated);
			trigScratch[0] = x;
			trigScratch[1] = z;
			register s128 xb __asm__("$8");
			FLOAT_BITS_REG(xb, x);
			register int zero __asm__("$2") = 0;
			register s128 xy __asm__("$3");
			register s128 zw __asm__("$2");
			MMI_OP("pextlw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(xb));
			register s128 zb __asm__("$6");
			FLOAT_BITS_ORDERED(zb, z);
			blendVal = fade;
			i = 1;
			MMI_OP("pextlw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(zb));
			pos = vecCopyXyzFree(pos, wordsJoinLow(zw, xy));
		}
		register int loopColor __asm__("$19");
		savedPos = pos;
		register int result __asm__("$2") = FastTweenColor(base, outer, blendVal);
		register float stepScroll __asm__("$f0") = 1.0f;
		register vec4 *pair __asm__("$17") = &directions[2];
		pos = vecLoad(savedPos);
		loopColor = result;
		scroll -= stepScroll;
		s128 zero = vecZero3();
		register float limit __asm__("$f21") = stepScroll;
		{
			int more;
			do {

				s128 x = mat.m_v0.v;
				register int byteIndex __asm__("$2") = i << 4;
				register s128 y __asm__("vf1");
				VU0_ASM("lqc2 %0,%1" : "=j"(y) : "m"(mat.m_v1.v));
				accMulX(x, pos);
				register s128 z __asm__("vf2");
				VU0_ASM("lqc2 %0,%1" : "=j"(z) : "m"(mat.m_v2.v));
				VU0_ASM("vmadday.xyzw ACC,%0,%1y" : : "j"(y), "j"(pos));
				VU0_ASM("vmaddaz.xyzw ACC,%0,%1z" : : "j"(z), "j"(pos));
				register vec4 *dest __asm__("$3") = FXRegStripXYZ;
				s128 w = vecLoad(mat.m_v3.v);
				register int off __asm__("$5") = byteIndex;
				s128 world = accMaddWRow(w, pos);
				register vec4 *addr __asm__("$2") = (vec4 *)((u32)byteIndex + (u32)dest);
				scratch[0] = world;
				VU0_ASM("sqc2 %1,0(%2)" : "=m"(addr->v) : "j"(world), "r"(addr));
				{
					accMulX(vecLoad(n.m_v0.v), pos);
					accMaddY(vecLoad(n.m_v1.v), pos);
					accMaddZ(vecLoad(n.m_v2.v), pos);
					s128 unit = vecLoad(savedOne);
					register s128 v __asm__("vf4") = accAddW(pos);
					s128 product;
					VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(product) : "j"(v));
					vecStore(directions[2].v, v);
					accSum2(product);
					s128 sum = accAddZSelf(product, unit);
					int n = vecBits(sum);
					vecStore(scratch[0], sum);
					qInvSqrt(sum);

					if (n) {
						qWait();
						pair->v = qScale3Free(shellRead(pair->v));
					} else {
						scratch[1] = zero;
						directions[2].v = zero;
					}
				}

				register vec4 *camera __asm__("$2") = cameraBase;
				register vec4 *coords __asm__("$3") = FXRegStripXYZ;
				register s128 cam __asm__("vf2");
				VU0_OP("lqc2 %0,0(%1)" : "=j"(cam) : "r"(camera), "m"(camera->v));
				vec4 *look = pair + 1;
				s128 normal = vecLoadFree(directions[2].v);
				{
					register s128 v __asm__("vf3") = vecSub3Free(vecLoad(((vec4 *)((u32)off + (u32)coords))->v), cam);
					s128 product;
					VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(product) : "j"(v));
					vecStore(directions[3].v, v);
					accSum2(product);
					register s128 saved __asm__("vf3");
					VU0_OP("lqc2 %0,%1" : "=j"(saved) : "m"(savedOne));
					s128 sum = accAddZSelf(product, saved);
					int n = vecBits(sum);
					vecStore(scratch[0], sum);
					qInvSqrt(sum);

					if (n) {
						qWait();
						look->v = qScale3Free(vecLoad(look->v));
					} else {
						scratch[1] = zero;
						directions[3].v = zero;
					}
				}

				register s128 eye __asm__("vf3") = vecLoad(directions[3].v);
				register int a0 __asm__("$4") = edgeColor;
				register s128 dot __asm__("vf1");
				VU0_ASM("vmul.xyzw %0,%1,%2" : "=j"(dot) : "j"(normal), "j"(eye));
				s128 unit = vecLoad(savedOne);
				accSum2(dot);
				register float bottom __asm__("$f2") = 0.0f;
				s128 sum = accAddZSelf(dot, unit);
				register int a1 __asm__("$5") = loopColor;
				register float f __asm__("$f1") = vecLowFloatOrdered(sum);
				vecStore(scratch[0], sum);
				register float val __asm__("$f0");
				FAST_ABS_REG(val, f);
				val -= edge;
				savedPos = pos;
				shellAssign(savedZero, zero);
				int c = FastTweenColor(a0, a1, ((val * scale) <? limit) >? bottom);
				FXRegStripRGBA[i] = c;
				FXRegStripST[i].t = scroll;
				i += 2;
				more = i < 22;
				pos = vecLoadFree(savedPos);
				accMulX(vecLoad(r.m_v0.v), pos);
				accMaddY(vecLoad(r.m_v1.v), pos);
				accMaddZ(vecLoad(r.m_v2.v), pos);
				zero = vecLoadFree(savedZero);
				pos = accAddW(pos);
			} while (more);
		}
		savedPos = pos;
		DrawStrip(&FXReg, 22, 1, 1);
		pos = savedPos;

		left = count;
		if (!left)
			break;

		base = color;
		pitch += delta;
		outer = edgeColor;
		fade += step;
		count = left - 1;
		{
			int vf15;
			register s128 trig __asm__("$3");
			FLOAT_BITS_REG(trig, pitch);
			VU0_OP("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(trig) : "vf15");
			VU0_OP("vcallms %3\n\tqmfc2.i %0, $vf15" : "=r"(trig), "=h"(vf15) : "h"(vf15), "i"(VU0_SIN_COS) : "vf15",
				   "lo");

			register s128 rotated __asm__("$2");
			MMI_OP("prot3w %0,%1" : "=r"(rotated) : "r"(trig));
			float x = vecLowFloat(trig);
			float z = vecLowFloat(rotated);
			trigScratch[0] = x;
			trigScratch[1] = z;
			register s128 xb __asm__("$8");
			FLOAT_BITS_REG(xb, x);
			register int zero __asm__("$2") = 0;
			register s128 xy __asm__("$3");
			register s128 zw __asm__("$2");
			MMI_OP("pextlw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(xb));
			register s128 zb __asm__("$6");
			FLOAT_BITS_ORDERED(zb, z);
			blendVal = fade;
			i = 0;
			MMI_OP("pextlw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(zb));
			pos = vecCopyXyzFree(pos, wordsJoinLow(zw, xy));
		}
		savedPos = pos;
		result = FastTweenColor(base, outer, blendVal);
		stepScroll = 1.0f;
		pair = &directions[4];
		pos = vecLoad(savedPos);
		loopColor = result;
		scroll -= stepScroll;
		zero = vecZero3();
		limit = stepScroll;
		{
			int more;
			do {

				s128 x = mat.m_v0.v;
				register int byteIndex __asm__("$2") = i << 4;
				register s128 y __asm__("vf1");
				VU0_ASM("lqc2 %0,%1" : "=j"(y) : "m"(mat.m_v1.v));
				accMulX(x, pos);
				register s128 z __asm__("vf2");
				VU0_ASM("lqc2 %0,%1" : "=j"(z) : "m"(mat.m_v2.v));
				VU0_ASM("vmadday.xyzw ACC,%0,%1y" : : "j"(y), "j"(pos));
				VU0_ASM("vmaddaz.xyzw ACC,%0,%1z" : : "j"(z), "j"(pos));
				register vec4 *dest __asm__("$3") = FXRegStripXYZ;
				s128 w = vecLoad(mat.m_v3.v);
				register int off __asm__("$5") = byteIndex;
				s128 world = accMaddWRow(w, pos);
				register vec4 *addr __asm__("$2") = (vec4 *)((u32)byteIndex + (u32)dest);
				scratch[0] = world;
				VU0_ASM("sqc2 %1,0(%2)" : "=m"(addr->v) : "j"(world), "r"(addr));
				{
					accMulX(vecLoad(n.m_v0.v), pos);
					accMaddY(vecLoad(n.m_v1.v), pos);
					accMaddZ(vecLoad(n.m_v2.v), pos);
					s128 unit = vecLoad(savedOne);
					register s128 v __asm__("vf4") = accAddW(pos);
					s128 product;
					VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(product) : "j"(v));
					vecStore(directions[4].v, v);
					accSum2(product);
					s128 sum = accAddZSelf(product, unit);
					int n = vecBits(sum);
					vecStore(scratch[0], sum);
					qInvSqrt(sum);

					if (n) {
						qWait();
						pair->v = qScale3Free(shellRead(pair->v));
					} else {
						scratch[1] = zero;
						directions[4].v = zero;
					}
				}

				register vec4 *camera __asm__("$2") = cameraBase;
				register vec4 *coords __asm__("$3") = FXRegStripXYZ;
				register s128 cam __asm__("vf2");
				VU0_OP("lqc2 %0,0(%1)" : "=j"(cam) : "r"(camera), "m"(camera->v));
				vec4 *look = pair + 1;
				s128 normal = vecLoadFree(directions[4].v);
				{
					register s128 v __asm__("vf3") = vecSub3Free(vecLoad(((vec4 *)((u32)off + (u32)coords))->v), cam);
					s128 product;
					VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(product) : "j"(v));
					vecStore(directions[5].v, v);
					accSum2(product);
					register s128 saved __asm__("vf3");
					VU0_OP("lqc2 %0,%1" : "=j"(saved) : "m"(savedOne));
					s128 sum = accAddZSelf(product, saved);
					int n = vecBits(sum);
					vecStore(scratch[0], sum);
					qInvSqrt(sum);

					if (n) {
						qWait();
						look->v = qScale3Free(vecLoad(look->v));
					} else {
						scratch[1] = zero;
						directions[5].v = zero;
					}
				}
				register s128 eye __asm__("vf3") = vecLoad(directions[5].v);
				register int a0 __asm__("$4") = edgeColor;
				register s128 dot __asm__("vf1");
				VU0_ASM("vmul.xyzw %0,%1,%2" : "=j"(dot) : "j"(normal), "j"(eye));
				s128 unit = vecLoad(savedOne);
				accSum2(dot);
				register float bottom __asm__("$f2") = 0.0f;
				s128 sum = accAddZSelf(dot, unit);
				register int a1 __asm__("$5") = loopColor;
				register float f __asm__("$f1") = vecLowFloatOrdered(sum);
				vecStore(scratch[0], sum);
				register float val __asm__("$f0");
				FAST_ABS_REG(val, f);
				val -= edge;
				savedPos = pos;
				shellAssign(savedZero, zero);
				int c = FastTweenColor(a0, a1, ((val * scale) <? limit) >? bottom);
				FXRegStripRGBA[i] = c;
				FXRegStripST[i].t = scroll;
				i += 2;
				more = i < 22;
				pos = vecLoadFree(savedPos);
				accMulX(vecLoad(r.m_v0.v), pos);
				accMaddY(vecLoad(r.m_v1.v), pos);
				accMaddZ(vecLoad(r.m_v2.v), pos);
				zero = vecLoadFree(savedZero);
				pos = accAddW(pos);
			} while (more);
		}
		savedPos = pos;
		DrawStrip(&FXReg, 22, 1, 1);
		pos = savedPos;

		left = count;
	}
}

static inline bool fxuColorBlend(int blend)
{
	switch (blend) {
	case 0:
	case 1:
	case 5:
	case 6:
	case 7:
	case 9:
		return true;
	case 2:
	case 3:
	case 4:
	case 8:
	case 10:
	default:
		return false;
	}
}

/* Not byte-exact yet: 15 instruction words differ in vector register allocation and scheduling. */
GAME_SECTION(CubicLine_Draw) void CubicLine_Draw(void *self, FXU_CubicPoint *points, int numEndpoints, void *params, float lineAlphaIn)
{
	int count = numEndpoints;
	FXU_CubicLineStatic_t *style = (FXU_CubicLineStatic_t *)params;
	register float lineAlpha __asm__("$f31") = lineAlphaIn;
	bool fadeCoreColor, fadeGlowColor;
	float glowScale;
	register float coreWidth __asm__("$f30");
	if (points->bDisabled)
		return;
	if (lineAlpha < 0.01f)
		return;
	if (count == 0)
		count = points->count;
	vec4 *line = (vec4 *)D_221278[1];
	int numLinePoints = FXU_BuildCubicLineGeometry(line, points, count, style);
	vec4 *point = line;
	if (numLinePoints < 2)
		return;
	if (numLinePoints > 64)
		return;
	if (points->style)
		style = CubicLineStylesTable[points->style];
	vec4 *coreXYZ = FXRegStripXYZ, *glowXYZ = coreXYZ + 128;
	int *coreRGBA = FXRegStripRGBA, *glowRGBA = coreRGBA + 128;
	fxStripSt_t *coreST = FXRegStripST, *glowST = coreST + 128;
	fadeCoreColor = fxuColorBlend(style->coreBlendMode);
	fadeGlowColor = fxuColorBlend(style->glowBlendMode);
	float coreStep = style->fCoreTexturePerPoint;
	float coreS = -7.0f;
	if (coreStep < 0.0f)
		coreS = 7.0f;
	{
		int frames = style->iCoreScrollFrames;
		if (frames < 0) {
			int period = -frames;
			coreS -= (float)(worldUpdateTime % period) / (float)period;
		} else if (frames > 0)
			coreS += (float)(worldUpdateTime % frames) / (float)frames;
	}
	coreS += style->fCoreTextureOfs;
	float glowStep = style->fGlowTexturePerPoint;
	float glowS = -7.0f;
	if (glowStep < 0.0f)
		glowS = 7.0f;
	{
		int frames = style->iGlowScrollFrames;
		if (frames < 0) {
			int period = -frames;
			glowS -= (float)(worldUpdateTime % period) / (float)period;
		} else if (frames > 0)
			glowS += (float)(worldUpdateTime % frames) / (float)frames;
	}
	glowS += style->fGlowTextureOfs;
	FXU_CubicPoint *endpoint = points;
	FXU_CubicLineStatic_t *currentStyle = style;
	float alpha = MB_randRange(currentStyle->fAlphaScaleMin, currentStyle->fAlphaScaleMax) * lineAlpha;
	coreWidth = MB_randRange(currentStyle->fCoreWidthMin, currentStyle->fCoreWidthMax);
	glowScale = MB_randRange(currentStyle->fGlowScaleMin, currentStyle->fGlowScaleMax);
	if (fadeCoreColor) {
		if (endpoint->bFadeEnd)
			coreRGBA[0] = endpoint->iCoreRGBA & 0xff000000;
		else
			coreRGBA[0] = FastTweenColor(endpoint->iCoreRGBA & 0xff000000, endpoint->iCoreRGBA, alpha);
	} else {
		if (endpoint->bFadeEnd)
			coreRGBA[0] = endpoint->iCoreRGBA & 0xffffff;
		else
			coreRGBA[0] = FastTweenColor(endpoint->iCoreRGBA & 0xffffff, endpoint->iCoreRGBA, alpha);
	}
	coreRGBA[1] = coreRGBA[0];
	coreST[0].s = coreS;
	coreST[1].s = coreS;
	coreS += coreStep;
	if (coreS <= -8.0f || coreS >= 8.0f) {
		coreStep = 0.0f - coreStep;
		coreS += coreStep + coreStep;
	}
	coreST[0].t = 0.0f;
	coreST[1].t = 1.0f;
	/* The first point uses the forward tangent. Later points use the two neighbours. */
	s128 vertexOffset;
	FXU_CubicPoint *nextEndpoint;
	int nextIndex;
	register s128 widthBits __asm__("$3");
	FLOAT_BITS_REG(widthBits, coreWidth);
	s128 camera = fxuCamera.v;
	register s128 firstOne __asm__("vf2") = vecOneFree();
	s128 widthVector = vecFromBits(widthBits);
	s128 one = firstOne;
	{
		s128 direction = point[1].v;
		register s128 prevPos __asm__("vf1") = vecLoadFree(point[0].v);
		VU0_OP("vsub.xyz %0,%0,%1" : "+j"(direction) : "j"(prevPos));
		register s128 cameraDir __asm__("vf6") = vecSub3Free(vecCopy(prevPos), camera);
		int acc;
		VU0_OP("vopmula.xyz ACC,%2,%1" : "=l"(acc) : "j"(direction), "j"(cameraDir));
		VU0_OP("vopmsub.xyz %0,%0,%1" : "+j"(direction) : "j"(cameraDir), "l"(acc));
		s128 squares = vecSquareFree(direction);
		s128 copy = vecCopyFree(direction);
		s128 sum = vecSum3Free(firstOne, squares);
		qRsqrt(widthVector, sum);
		int nonzero = vecBits(sum);
		/* Retail also stores the squared length in an aligned temporary. */
		s128 firstDot[1];
		firstDot[0] = sum;
		register s128 result __asm__("vf1");
		if (nonzero) {
			qWait();
			result = qScale3Free(vecCopyFree(copy));
		} else {
			result = vecClear3Free(vecCopyFree(direction));
		}
		vertexOffset = result;
	}
	coreXYZ[0].v = vecAdd3Free(point->v, vertexOffset);
	coreXYZ[1].v = vecSub3Free(point->v, vertexOffset);
	coreXYZ += 2;
	coreRGBA += 2;
	coreST += 2;
	if (style->glowTexture != 124) {
		if (fadeGlowColor) {
			if (points->bFadeEnd)
				glowRGBA[0] = points->iGlowRGBA & 0xff000000;
			else
				glowRGBA[0] = FastTweenColor(points->iGlowRGBA & 0xff000000, points->iGlowRGBA, alpha);
		} else {
			if (points->bFadeEnd)
				glowRGBA[0] = points->iGlowRGBA & 0xffffff;
			else
				glowRGBA[0] = FastTweenColor(points->iGlowRGBA & 0xffffff, points->iGlowRGBA, alpha);
		}
		glowRGBA[1] = glowRGBA[0];
		glowST[0].s = glowS;
		glowST[1].s = glowS;
		glowS += glowStep;
		if (glowS <= -8.0f || glowS >= 8.0f) {
			glowStep = 0.0f - glowStep;
			glowS += glowStep + glowStep;
		}
		{
			register float bits __asm__("$2") = glowScale;
			float oneT = 1.0f;
			glowST[0].t = 0.0f;
			s128 scaleVector;
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(scaleVector) : "r"(bits));
			register s128 glowOffset __asm__("vf5") = vertexOffset;
			VU0_ASM("vmulx.xyz %0,%0,%1x" : "+j"(glowOffset) : "j"(scaleVector));
			glowST[1].t = oneT;
			glowXYZ[0].v = vecAdd3Free(point->v, glowOffset);
			s128 opposite = vecLoadFree(point->v);
			opposite = vecSub3Free(opposite, glowOffset);
			glowXYZ[1].v = opposite;
		}
		glowXYZ += 2;
		glowRGBA += 2;
		glowST += 2;
	}
	++point;
	/* Each segment interpolates the two endpoint colors and skips any trimmed points. */
	for (int i = 0; i < count - 1; i = nextIndex, endpoint = nextEndpoint) {
		int core[2] __attribute__((aligned(16))), glow[2] __attribute__((aligned(16)));
		if (endpoint->style && currentStyle != CubicLineStylesTable[endpoint->style]) {
			currentStyle = CubicLineStylesTable[endpoint->style];
			alpha = MB_randRange(currentStyle->fAlphaScaleMin, currentStyle->fAlphaScaleMax) * lineAlpha;
			coreWidth = MB_randRange(currentStyle->fCoreWidthMin, currentStyle->fCoreWidthMax);
			glowScale = MB_randRange(currentStyle->fGlowScaleMin, currentStyle->fGlowScaleMax);
		}
		{
			if (fadeCoreColor) {
				core[0] = FastTweenColor(endpoint[0].iCoreRGBA & 0xff000000, endpoint[0].iCoreRGBA, alpha);
				core[1] = FastTweenColor(endpoint[1].iCoreRGBA & 0xff000000, endpoint[1].iCoreRGBA, alpha);
			} else {
				core[0] = FastTweenColor(endpoint[0].iCoreRGBA & 0xffffff, endpoint[0].iCoreRGBA, alpha);
				core[1] = FastTweenColor(endpoint[1].iCoreRGBA & 0xffffff, endpoint[1].iCoreRGBA, alpha);
			}
		}
		if (style->glowTexture != 124) {
			if (fadeGlowColor) {
				glow[0] = FastTweenColor(endpoint[0].iGlowRGBA & 0xff000000, endpoint[0].iGlowRGBA, alpha);
				glow[1] = FastTweenColor(endpoint[1].iGlowRGBA & 0xff000000, endpoint[1].iGlowRGBA, alpha);
			} else {
				glow[0] = FastTweenColor(endpoint[0].iGlowRGBA & 0xffffff, endpoint[0].iGlowRGBA, alpha);
				glow[1] = FastTweenColor(endpoint[1].iGlowRGBA & 0xffffff, endpoint[1].iGlowRGBA, alpha);
			}
		}
		int segmentPoints;
		int pointSetting = currentStyle->iNumPoints;
		/* A negative point count encodes spacing in tenths of a world unit. */
		if (pointSetting < 0) {
			s128 orig = vecLoad(endpoint->pos.v);
			float setting = (float)pointSetting;
			s128 last = vecLoad(endpoint[1].pos.v);
			s128 d = vecSub3Free(last, orig);
			float spacing;
			float unitScale = -0.1f;
			s128 squares = vecSquareFree(d);
			int acc;
			VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(squares));
			spacing = setting * unitScale;
			s128 sum = squares;
			VU0_OP("vmaddz.x %0,%1,%0z" : "+j"(sum) : "j"(one), "l"(acc));
			qSqrt(sum);
			s128 dot[1];
			dot[0] = sum;
			qWait();
			s128 lenv = qRead();
			register int upper __asm__("$5") = 64;
			float len = vecLowFloat(vecToGpr(lenv));
			s128 result[1];
			result[0] = lenv;
			segmentPoints = (int)(len / spacing);
			if (segmentPoints >= upper + 1)
				segmentPoints = upper;
			if (segmentPoints < 3)
				segmentPoints = 3;
		} else
			segmentPoints = pointSetting;
		nextEndpoint = endpoint + 1;
		nextIndex = i + 1;
		int start = endpoint->iNumSkipPoints ? endpoint->iNumSkipPoints + 1 : 1;
		int end = endpoint[1].iNumSkipPoints ? segmentPoints - endpoint[1].iNumSkipPoints : segmentPoints;
		float lerpStep = 1.0f / (end - start);
		for (int j = start; j < end; j++) {
			coreRGBA[1] = coreRGBA[0] = FastTweenColor(core[0], core[1], (float)(j - start + 1) * lerpStep);
			coreST[0].s = coreS;
			coreST[1].s = coreS;
			coreS += coreStep;
			if (coreS <= -8.0f || coreS >= 8.0f) {
				coreStep = 0.0f - coreStep;
				coreS += coreStep + coreStep;
			}
			coreST[0].t = 0.0f;
			coreST[1].t = 1.0f;
			s128 vertexOffset;
			{
				s128 widthV = vecFromBitsFree(floatBits(coreWidth));
				s128 prevPos = point[-1].v, nextPos = point[1].v, position = point->v;
				register s128 direction __asm__("vf5") = nextPos;
				direction = vecSub3Free(direction, prevPos);
				register s128 cameraDir __asm__("vf6") = position;
				VU0_OP("vsub.xyz %0,%0,%1" : "+j"(cameraDir) : "j"(fxuCamera.v));
				int acc;
				VU0_OP("vopmula.xyz ACC,%2,%1" : "=l"(acc) : "j"(direction), "j"(cameraDir));
				VU0_OP("vopmsub.xyz %0,%0,%1" : "+j"(direction) : "j"(cameraDir), "l"(acc));
				s128 squares = vecSquareFree(direction);
				s128 saved;
				VU0_OP("vmove.xyzw %0,%1" : "=j"(saved) : "j"(direction));
				s128 sum = vecSum3SelfFree(squares, one);
				qRsqrt(widthV, sum);
				s128 out;
				int valid = vecBits(sum);
				s128 innerDot[1];
				innerDot[0] = sum;
				if (valid) {
					qWait();
					out = qScale3Free(saved);
				} else
					out = vecClear3Free(vecCopyFree(direction));
				vertexOffset = vecCopyFree(out);
			}
			register s128 coreOffset __asm__("vf5");
			coreOffset = vecCopyFree(vertexOffset);
			coreXYZ[0].v = vecAdd3Free(point->v, coreOffset);
			register s128 opposite __asm__("vf1") = point->v;
			VU0_OP("vsub.xyz %0,%0,%1" : "+j"(opposite) : "j"(coreOffset));
			coreXYZ[1].v = opposite;
			coreXYZ += 2;
			coreRGBA += 2;
			coreST += 2;
			if (style->glowTexture != 124) {
				glowRGBA[1] = glowRGBA[0] = FastTweenColor(glow[0], glow[1], (float)(j - start + 1) * lerpStep);
				glowST[0].s = glowS;
				glowST[1].s = glowS;
				glowS += glowStep;
				if (glowS <= -8.0f || glowS >= 8.0f) {
					glowStep = 0.0f - glowStep;
					glowS += glowStep + glowStep;
				}
				{
					glowST[0].t = 0.0f;
					register float glowBits __asm__("$2") = glowScale;
					register s128 glowBase __asm__("vf5");
					VU0_OP("vmove.xyzw %0,%1" : "=j"(glowBase) : "j"(vertexOffset));
					s128 glowWidth;
					VU0_ASM("qmtc2.ni %1,%0" : "=j"(glowWidth) : "r"(glowBits));
					glowST[1].t = 1.0f;
					s128 glowOffset = vecScale3Free(glowBase, glowWidth);
					glowXYZ[0].v = vecAdd3Free(point->v, glowOffset);
					glowXYZ[1].v = vecSub3Free(point->v, glowOffset);
				}
				glowXYZ += 2;
				glowRGBA += 2;
				glowST += 2;
			}
			++point;
		}
		if (endpoint[1].bFadeEnd) {
			if (fadeCoreColor) {
				coreRGBA[-2] = endpoint[1].iCoreRGBA & 0xff000000;
				coreRGBA[-1] = endpoint[1].iCoreRGBA & 0xff000000;
			} else {
				coreRGBA[-2] = endpoint[1].iCoreRGBA & 0xffffff;
				coreRGBA[-1] = endpoint[1].iCoreRGBA & 0xffffff;
			}
			if (style->glowTexture != 124) {
				if (fadeGlowColor) {
					glowRGBA[-2] = endpoint[1].iGlowRGBA & 0xff000000;
					glowRGBA[-1] = endpoint[1].iGlowRGBA & 0xff000000;
				} else {
					glowRGBA[-2] = endpoint[1].iGlowRGBA & 0xffffff;
					glowRGBA[-1] = endpoint[1].iGlowRGBA & 0xffffff;
				}
			}
		}
	}
	SetBlendMode(&FXReg, style->coreBlendMode, 1, 1);
	SetTexture(&FXReg, style->coreTexture);
	DrawStrip(&FXReg, numLinePoints * 2, 1, 1);
	if (style->glowTexture != 124) {
		SetBlendMode(&FXReg, style->glowBlendMode, 1, 1);
		SetTexture(&FXReg, style->glowTexture);
		DrawStrip(&FXReg, numLinePoints * 2, FXRegStripXYZ + 128, FXRegStripRGBA + 128, FXRegStripST + 128, 1, 1);
	}
}

GAME_SECTION(CubicLineSet_Init) void CubicLineSet_Init(void *self, FXU_CubicLineSet_t &lineSet, int iNumLineEndPoints, void *pStyle, int preMadeStyle, bool bAutoSetFadeSettings)
{
	int iLine;
	FXU_CubicPoint **pp;

	lineSet.iSetInitFrame = worldUpdateTime;
	lineSet.bDeactivating = 0;
	iLine = 0;
	if (lineSet.lines[0] != 0) {
		do {
			FXU_CubicPoint *pCurrLine = lineSet.lines[iLine];
			CubicLine_Init(self, pCurrLine, iNumLineEndPoints, pStyle, preMadeStyle);
			iLine++;
			pCurrLine->bDisabled = 1;
		} while (iLine < 0x20 && lineSet.lines[iLine] != 0);
	}
	lineSet.count = iLine;
	if (bAutoSetFadeSettings) {
		lineSet.fFadeTypeScale = 1.0f;
		lineSet.fFadeScale = 1.0f;
		lineSet.fFadeShift = 0.0f;
		lineSet.fFadeMinValue = 0.0f;
		lineSet.fFadeMaxValue = 1.0f;
	}
}

GAME_SECTION(CubicLineSet_SetEndPointPos) void CubicLineSet_SetEndPointPos(void *self, FXU_CubicLineSet_t &lineSet, int iEndPoint, vec4 &vPos)
{
	int i;
	for (i = 0; i < lineSet.count; i++) lineSet.lines[i][iEndPoint].pos = vPos;
}

GAME_SECTION(CubicLineSet_SetStyle) void CubicLineSet_SetStyle(void *self, FXU_CubicLineSet_t &lineSet, void *pStatic, int style)
{
	int i, j;
	for (i = 0; i < lineSet.count; i++) {
		FXU_CubicPoint *line = lineSet.lines[i];
		if (pStatic) {
			for (j = 0; j < line->count; j++) line[j].style = 0;
		} else {
			line->style = style;
			for (j = 1; j < line->count; j++) line[j].style = 0;
		}
	}
}

/* Not byte-exact yet: 104 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CubicLineSet_Update) void CubicLineSet_Update(void *self, FXU_CubicLineSet_t &lineSet, void *pStyle)
{
	int iLine = 0;
	int iCycleStep = lineSet.iCycleFrames / lineSet.count;
	int iOffset;
	FXU_CubicPoint *pEndPoints;
	int iFrame;
	if (lineSet.count <= 0) return;
	iOffset = 0;
top:
	pEndPoints = lineSet.lines[iLine];
	iFrame = (worldUpdateTime + lineSet.iCycleOffset + iOffset) % lineSet.iCycleFrames;
	if (lineSet.bDeactivating) {
		if (pEndPoints->bDisabled) goto next;
		if (iFrame == 0) pEndPoints->bDisabled = 1;
		goto check;
	}
	if (iFrame != 0 && pEndPoints->bDisabled == 0) goto update;
	if ((lineSet.iSetInitFrame + lineSet.iCycleFrames <= worldUpdateTime) | (iFrame == 0)) {
		int (*cb)(FXU_CubicLineSet_t &, int);
		CubicLine_Init(self, pEndPoints, pEndPoints->count, pStyle, pEndPoints->style);
		if (lineSet.iMinStartSkipPoints != 0 || lineSet.iMaxStartSkipPoints != 0)
			pEndPoints->iNumSkipPoints = MB_randRangeInt(lineSet.iMinStartSkipPoints, lineSet.iMaxStartSkipPoints);
		if (lineSet.iMinEndSkipPoints != 0 || lineSet.iMaxEndSkipPoints != 0)
			pEndPoints[pEndPoints->count - 1].iNumSkipPoints = MB_randRangeInt(lineSet.iMinEndSkipPoints, lineSet.iMaxEndSkipPoints);
		cb = lineSet.LineReinitCallback;
		if (cb && cb(lineSet, iLine) == 0) pEndPoints->bDisabled = 1;
	}
check:
	if (pEndPoints->bDisabled) goto next;
update:
	CubicLine_Update(self, pEndPoints, 0);
next:
	iLine++;
	iOffset += iCycleStep;
	if (iLine < lineSet.count) goto top;
}

GAME_SECTION(CubicLineSet_Draw) void CubicLineSet_Draw(void *self, FXU_CubicLineSet_t &lineSet, void *pStyle)
{
	int iLine;
	int iCycleStep;
	float fLineAlpha;
	int ofs;
	FXU_CubicPoint **pp;

	iCycleStep = lineSet.iCycleFrames / lineSet.count;
	for (iLine = 0; iLine < lineSet.count; iLine++) {
		FXU_CubicPoint *pCurrLine = lineSet.lines[iLine];
		if (!pCurrLine->bDisabled) {
			fLineAlpha = CalcCycleFade(self, ((float)((worldUpdateTime + lineSet.iCycleOffset + iLine * iCycleStep) % lineSet.iCycleFrames) / (float)lineSet.iCycleFrames) * lineSet.fFadeTypeScale, lineSet.fadeType);
			CubicLine_Draw(self, pCurrLine, 0, pStyle, (fLineAlpha * lineSet.fFadeScale + lineSet.fFadeShift <? lineSet.fFadeMaxValue) >? lineSet.fFadeMinValue);
		}
	}
}

JUNK_ASM(func_00452A90,
	"\tdaddu $2, $0, $0\n"
	"\tnop\n");

GAME_SECTION(CubicLineSet_InitAsLightning) void CubicLineSet_InitAsLightning(void *self, FXU_CubicLineSet_t &lineSet, int iNumLineEndPoints, int iStartCoreColor, int iStartGlowColor, int iEndCoreColor, int iEndGlowColor)
{
	float fColorLerp;
	int iLine;
	int iEndPoint;
	int iCurrCoreColor;
	int iCurrGlowColor;
	FXU_CubicPoint *pCurrLine;

	lineSet.iCycleFrames = 0x32;
	lineSet.iCycleOffset = MB_randRangeInt(0, 0x32);
	lineSet.fadeType = 3;
	lineSet.fFadeTypeScale = 2.0f;
	lineSet.LineReinitCallback = 0;
	lineSet.fFadeScale = 1.1f;
	lineSet.fFadeMaxValue = 1.1f;
	lineSet.fFadeShift = 0.0f;
	lineSet.fFadeMinValue = 0.0f;
	for (iLine = 0; iLine < lineSet.count; iLine++) {
		pCurrLine = lineSet.lines[iLine];
		for (iEndPoint = 0; iEndPoint < iNumLineEndPoints; iEndPoint++) {
			fColorLerp = (float)iEndPoint / (float)(iNumLineEndPoints - 1);
			iCurrCoreColor = FastTweenColor(iStartCoreColor, iEndCoreColor, fColorLerp);
			iCurrGlowColor = FastTweenColor(iStartGlowColor, iEndGlowColor, fColorLerp);
			pCurrLine[iEndPoint].iCoreRGBA = FastTweenColor(iCurrCoreColor & 0xff000000, iCurrCoreColor, MB_randRange(1.0f, 1.15f));
			pCurrLine[iEndPoint].iGlowRGBA = FastTweenColor(iCurrGlowColor & 0xff000000, iCurrGlowColor, MB_randRange(1.0f, 1.15f));
			pCurrLine[iEndPoint].bFadeEnd = 1;
			pCurrLine[iEndPoint].iNumSkipPoints = 0;
		}
	}
	CubicLineSet_Init(self, lineSet, iNumLineEndPoints, 0, 1, false);
}

GAME_SECTION(Contrail_Init) void Contrail_Init(void *self, vec4 vInitPos, FXU_ContrailInstance_t *pTrail, FXU_ContrailStyle_t *pStyle, FXU_ContrailDataPoint_t *pDataPoints, int iNumDataPoints, unsigned char *pcDataPointFades)
{
	pTrail->pStyle = pStyle;
	pTrail->pDataPoints = pDataPoints;
	pTrail->pcDataPointFades = pcDataPointFades;
	pTrail->iNumDataPoints = iNumDataPoints;
	pTrail->iNumContrailPoints = 1;
	pTrail->iLastAddedPoint = 0;
	pDataPoints[0].vPos.x = vecLowFloat(vInitPos.v);
	pDataPoints[0].vPos.y = vecYFloat(vInitPos.v);
	pDataPoints[0].vPos.z = vecZFloat(vInitPos.v);
	pTrail->pDataPoints[0].fDistToPrevPos = 0.0f;
	if (pTrail->pcDataPointFades) {
		int frames = pStyle->iOptionalDataPointFadeFrames;
		if (frames > 255) frames = 255;
		pStyle->iOptionalDataPointFadeFrames = (frames >= 2) ? frames : 2;
		pTrail->pcDataPointFades[0] = 0;
	}
	pTrail->vLastUpdatePos = vInitPos;
	vecStoreZeroAsm(pTrail->vCenterLineDir.v);
	pTrail->fHeadTextureOfs = 0.0f;
	pStyle->fAddPointSideDistThresholdSquared = pStyle->fAddPointSideDistThreshold * pStyle->fAddPointSideDistThreshold;
	pStyle->fDataPointFadeFramesFactor = 1.0f / (float)pStyle->iOptionalDataPointFadeFrames;
}

JUNK_ASM(func_00452D70,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\tsqc2 $vf2, 0x10($5)\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x120\n"
	"\tnop\n"
	"\tswc1 $f0, 0x50($6)\n"
	"\tnop\n");

struct FXRegistrySystemInternal;
extern FXRegistrySystemInternal IntFXReg __asm__("IntFXReg");
int IsTrackingRegisters(FXRegistrySystemInternal *self) __asm__("IsTrackingRegisters");
int FastBsphereCheck(vec4 &bSphere, float draw_dist) __asm__("FastBsphereCheck");
int MB_FastBsphereCheck(vec4 bSphere, float draw_dist, float *closestDistSqr) __asm__("MB_FastBsphereCheck");

GAME_SECTION(IsDrawOK) FXU_Drawn_e IsDrawOK(void *self, vec4 &vPos, float fDrawDist, float fRadius)
{
	vec4 vBSphere;
	int raw = floatBits(fRadius);
	// Retail keeps the float bits in $4: the shift owns $2 and $3 stays free.
	register long high __asm__("$2");
	MMI_OP("dsll32 %0, %1, 0" : "=&r"(high) : "r"(raw) : "$3");
	s128 tmp;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(high));
	register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
	register s128 cur __asm__("vf1") = vPos.v;
	VU0_OP("vmove.w %0, %1" : "+j"(cur) : "j"(t));
	vBSphere.v = cur;
	FXU_Drawn_e r;
	if (!IsTrackingRegisters(&IntFXReg)) r = (FXU_Drawn_e)MB_FastBsphereCheck(vBSphere, fDrawDist, 0);
	else r = (FXU_Drawn_e)FastBsphereCheck(vBSphere, fDrawDist);
	return r;
}
