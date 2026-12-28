// GAME_EXTRA_FLAGS: -G16
/* retail posteffects was built with -G16 (matching retail flags): 16-byte globals count as $gp data when GCC fills delay slots */
#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "gameglobals.h"
#include "draw.h"
#include "snow_c.h"


extern int *vu1_bufPtr __asm__("vu1_bufPtr");
int g_SandStormFlag __asm__("D_2209DC") GAME_GP_DATA = 0;
void PostEffects_Init_new() __asm__("PostEffects_Init_new");
void PostEffects_Blur(int, int, int, int, int) __asm__("PostEffects_Blur");
void PostEffects_BlurOnce(int, int, int, int, int) __asm__("PostEffects_BlurOnce");
void PostEffects_RegisterEngine_Blur(int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_Blur");
void PostEffects_Init() __asm__("PostEffects_Init");
void PostEffects_LocalAlloc(int *ptr, int size) __asm__("PostEffects_LocalAlloc");
void PostEffects_Blur256(int a, int b, int c) __asm__("PostEffects_Blur256");
void PostEffects_Blur256(unsigned long **, int, int) __asm__("PostEffects_Blur256");
void PostEffects_BlurOnce256(int a, int b, int c) __asm__("PostEffects_BlurOnce256");
void PostEffects_RegisterEngine_Blur64(int a, int b, int c, int d) __asm__("PostEffects_RegisterEngine_Blur64");
void PostEffects_RegisterEngine_Blur128(int a, int b, int c, int d) __asm__("PostEffects_RegisterEngine_Blur128");
void PostEffects_RegisterEngine_Blur256(int a, int b, int c, int d) __asm__("PostEffects_RegisterEngine_Blur256");
int PostEffects_LocalAlloc(int &, int) __asm__("PostEffects_LocalAlloc");
void PostEffects_RegisterEngine_Blur256(unsigned long *&, int &, int, int) __asm__("PostEffects_RegisterEngine_Blur256");
void PostEffects_RegisterEngineCleanup() __asm__("PostEffects_RegisterEngineCleanup");
int PE_GetEnvironmentType() __asm__("PE_GetEnvironmentType");



void *MobyGetInterface(int, int) __asm__("MobyGetInterface");
void ComposeCameraMatrix() __asm__("ComposeCameraMatrix");
void PE_UpdateEnvEffectsForCameraWarp(void *camera) __asm__("PE_UpdateEnvEffectsForCameraWarp");

struct SandStormParms_t { // 0x124
	/* 0x000 */ float fWindMinScale[3];
	/* 0x00c */ float fWindMaxScale[3];
	/* 0x018 */ char bWindBidirectional[4];
	/* 0x01c */ float fWindNormalizeSpeed;
	/* 0x020 */ float fWindChangeAccel;
	/* 0x024 */ float fWindChangeDecel;
	/* 0x028 */ float fWindChangeMaxRate;
	/* 0x02c */ short int iWindChangeMinTime;
	/* 0x02e */ short int iWindChangeMaxTime;
	/* 0x030 */ float fMaxCameraMove;
	/* 0x034 */ float fCameraMoveScale[2];
	/* 0x03c */ float fMaxCameraRotateMove;
	/* 0x040 */ float fCameraRotateMoveScale[2];
	/* 0x048 */ float fMaxCameraRotateRoll;
	/* 0x04c */ float fCameraRotateRollScale;
	/* 0x050 */ int iNumDistanceBlurs;
	/* 0x054 */ unsigned char cDepthOfFieldR;
	/* 0x055 */ unsigned char cDepthOfFieldG;
	/* 0x056 */ unsigned char cDepthOfFieldB;
	/* 0x057 */ unsigned char cDepthOfFieldA;
	/* 0x058 */ float fDepthOfFieldWaver;
	/* 0x05c */ float fDepthOfFieldWaverDecay;
	/* 0x060 */ short int iDepthOfFieldWaverTimer;
	/* 0x062 */ signed char iFullScreenBlurLayerPlacement;
	/* 0x063 */ unsigned char cFullScreenBlurR;
	/* 0x064 */ unsigned char cFullScreenBlurG;
	/* 0x065 */ unsigned char cFullScreenBlurB;
	/* 0x066 */ unsigned char cFullScreenBlurA;
	/* 0x067 */ char bFullScreenBlurAdditive;
	/* 0x068 */ unsigned char sandTexture[2];
	/* 0x06c */ float fTexReps[2][3];
	/* 0x084 */ float fMinTexReps[2];
	/* 0x08c */ char bLayerAdditive[2];
	/* 0x08e */ char bLayerUseDestAlpha[2];
	/* 0x090 */ int iLayerColor[2];
	/* 0x098 */ float fLayerScrollRate[2][3];
	/* 0x0b0 */ float fLayerScrollScaleMult[2][3];
	/* 0x0c8 */ float fSubLayerScrollMult[2][2];
	/* 0x0d8 */ float fLayerZoomFadeStart[2];
	/* 0x0e0 */ float fLayerZoomFadeEnd[2];
	/* 0x0e8 */ float fSkewFactor[2];
	/* 0x0f0 */ short int iLightningMinTime;
	/* 0x0f2 */ short int iLightningMaxTime;
	/* 0x0f4 */ short int iLightningFullEffectDelayMinTime;
	/* 0x0f6 */ short int iLightningFullEffectDelayMaxTime;
	/* 0x0f8 */ float fLightningReflashChance;
	/* 0x0fc */ short int iLightningFullEffectReflashMinTime;
	/* 0x0fe */ short int iLightningFullEffectReflashMaxTime;
	/* 0x100 */ short int iPartDensity;
	/* 0x104 */ float fPartFarDist;
	/* 0x108 */ int iPartColor;
	/* 0x10c */ float fPartMotionFade;
	/* 0x110 */ float fPartRadius;
	/* 0x114 */ float fPartFallSpeed;
	/* 0x118 */ float fPartFlurryAmplitude;
	/* 0x11c */ float fPartFlurryPeriod;
	/* 0x120 */ int iDoorwayClipPlane;
};
SandStormParms_t *PE_pSandStorm __asm__("PE_pSandStorm") GAME_GP_DATA = 0;
unsigned char PE_bHeroOutdoors __asm__("PE_bHeroOutdoors") GAME_GP_DATA = 0;
int g_iDofPalette __asm__("D_220A1C") GAME_GP_DATA = 0;
extern int g_SandStormApplySize __asm__("g_SandStormApplySize");
extern int g_pSandStormTemp1 __asm__("D_21DF18");
extern int g_pSandStormTex __asm__("g_pSandStormTex");
extern int g_pSandStormPal __asm__("D_21DF10");
extern int g_pSandStormSrc __asm__("D_21DF14");
extern int g_PostEffectsFlags __asm__("g_PostEffectsFlags");
extern GSMEM GSmem __asm__("GSmem");
extern unsigned int g_DofPalette[2][256] __asm__("g_DofPalette");
extern fsAABuff aaBuff __asm__("aaBuff");
struct t_PostEffectsInfo { // 0x4c
	/* 0x00 */ int m_iPane;
	/* 0x04 */ int m_iFrustum;
	/* 0x08 */ int m_PrevScreenW;
	/* 0x0c */ int m_PrevScreenH;
	/* 0x10 */ float m_PrevPane_sx;
	/* 0x14 */ float m_PrevPane_sy;
	/* 0x18 */ int m_ScreenW;
	/* 0x1c */ int m_ScreenH;
	/* 0x20 */ int m_ScreenW_log2;
	/* 0x24 */ int m_ScreenH_log2;
	/* 0x28 */ int m_ScreenW_d64;
	/* 0x2c */ int m_PaneW;
	/* 0x30 */ int m_PaneH;
	/* 0x34 */ int m_Pane_x1;
	/* 0x38 */ int m_Pane_y1;
	/* 0x3c */ int m_Pane_x2;
	/* 0x40 */ int m_Pane_y2;
	/* 0x44 */ float m_Pane_sx;
	/* 0x48 */ float m_Pane_sy;
};
extern t_PostEffectsInfo g_PeInfo __asm__("g_PeInfo");
extern int g_PostEffectsSrcH __asm__("g_PostEffectsSrcH");
extern int g_PostEffectsSrcW __asm__("g_PostEffectsSrcW");
extern unsigned long g_PostEffects_Common_new[10] __asm__("g_PostEffects_Common_new");
extern int g_PostEffectsCommonSize_new __asm__("D_21DF1C");
extern int g_pBloomTex1 __asm__("g_pBloomTex1");
extern int g_pBloomTemp1 __asm__("g_pBloomTemp1");
extern int g_pBloomTemp2 __asm__("g_pBloomTemp2");
void PostEffects_SandStorm_Init_Globals() __asm__("PostEffects_SandStorm_Init_Globals");
void PostEffects_SandStorm_Init_AlphaMappingPalette() __asm__("PostEffects_SandStorm_Init_AlphaMappingPalette");
void PostEffects_SandStorm_Init_CreateB() __asm__("PostEffects_SandStorm_Init_CreateB");
void PostEffects_FrameInit_new() __asm__("PostEffects_FrameInit_new");
void PostEffects_RegisterEngine_AddFilterCopy(unsigned long *&, int &, int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddFilterCopy___dupe2");
void PostEffects_SandStorm_Init_Apply() __asm__("PostEffects_SandStorm_Init_Apply");
void PostEffects_SandStorm_Init() __asm__("PostEffects_SandStorm_Init");
void PostEffects_SetDofRamp(unsigned char *) __asm__("PostEffects_SetDofRamp");
void PostEffects_CommonInit_new() __asm__("PostEffects_CommonInit_new");
void PostEffects_RegisterEngine_BloomInitApply_new(unsigned long *&, int &) __asm__("PostEffects_RegisterEngine_BloomInitApply_new");

typedef unsigned int alQword[4];
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
extern char FastPalTrns_8[] __asm__("FastPalTrns_8");
extern char Gif_Tex_Flush[] __asm__("Gif_Tex_Flush");
extern int g_pDofTemp1 __asm__("g_pDofTemp1");
extern int g_pDofTex __asm__("g_pDofTex");
extern int g_pDofPal __asm__("g_pDofPal");
extern int g_pDofSrc __asm__("g_pDofSrc");
void PostEffects_DofInitCreateB_new() __asm__("PostEffects_DofInitCreateB_new");
void PostEffects_DofInit_new() __asm__("PostEffects_DofInit_new");
void PostEffects_LoadPalToGs_imm(int, void *) __asm__("PostEffects_LoadPalToGs_imm");
extern int g_BloomApplySize_new __asm__("g_BloomApplySize_new");
extern int g_BloomApplySize_vu1 __asm__("g_BloomApplySize_vu1");
extern unsigned long g_BloomApply_new[] __asm__("g_BloomApply_new");
extern int g_RegEngBase __asm__("g_RegEngBase");
int g_BloomApply1A __asm__("g_BloomApply1A") GAME_GP_DATA = 0;
int g_BloomTexOffset __asm__("g_BloomTexOffset") GAME_GP_DATA = 0;
void PostEffects_AddPutToScreen_imm(int, int, int, bool, bool, int, int, int) __asm__("PostEffects_AddPutToScreen_imm");
void PostEffects_BloomApply_new() __asm__("PostEffects_BloomApply_new");
extern unsigned long g_DofCreateB_new[] __asm__("g_DofCreateB_new");
extern int g_DofCreateSizeB_new __asm__("g_DofCreateSizeB_new");
int g_RegEngResident __asm__("g_RegEngResident") GAME_GP_DATA = 0;
extern unsigned short regeng_mpg_tag[] __asm__("D_118150");
extern char regeng_mpg[] __asm__("D_118160");
/* VU addresses: ints so that each address loads as one la */
extern int regeng_vu_addr __asm__("D_3E80");
void VU1_addDataRef(void *, int) __asm__("VU1_addDataRef");
void PostEffects_RegisterEngineInit() __asm__("PostEffects_RegisterEngineInit");
extern unsigned int PE_sandStormPal[256] __asm__("PE_sandStormPal");
float Lerp(float, float, float) __asm__("Lerp___dupe2");

extern int g_BloomTexEnd __asm__("D_21DEF8");
extern int g_pBloomPal __asm__("g_pBloomPal");
extern int g_pBloomTex2 __asm__("D_21DEE0");
extern int g_pBloomTempCopy __asm__("g_pBloomTempCopy");
extern int g_pBloomSrc __asm__("g_pBloomSrc");
extern unsigned int g_BloomPal[256] __asm__("g_BloomPal");
extern unsigned long g_BloomCreateA_new[] __asm__("g_BloomCreateA_new");
extern unsigned long g_BloomCreateC_new[] __asm__("g_BloomCreateC_new");
extern int g_BloomCreateSizeA_new __asm__("g_BloomCreateSizeA_new");
extern int g_BloomCreateSizeA_vu1 __asm__("g_BloomCreateSizeA_vu1");
extern int g_BloomCreateSizeC_new __asm__("g_BloomCreateSizeC_new");
extern int g_BloomCreateSizeC_vu1 __asm__("g_BloomCreateSizeC_vu1");
void PostEffects_RegisterEngine_BloomInitCreateA_new(unsigned long *&, int &) __asm__("PostEffects_RegisterEngine_BloomInitCreateA_new");
void PostEffects_RegisterEngine_BloomInitCreateC_new(unsigned long *&, int &) __asm__("PostEffects_RegisterEngine_BloomInitCreateC_new");
void PostEffects_BloomInit_new() __asm__("PostEffects_BloomInit_new");
void PostEffects_BloomCreateB_new(unsigned long *&, int &) __asm__("PostEffects_BloomCreateB_new");
void PostEffects_BloomCreate_new() __asm__("PostEffects_BloomCreate_new");
extern SCRN Scrn __asm__("Scrn");
unsigned char bTemp_ShowDestAlpha_2866 __asm__("bTemp_ShowDestAlpha_2866") GAME_GP_DATA = 0;
void PostEffects_DofCreateA_new() __asm__("PostEffects_DofCreateA_new");
void PostEffects_CreateFrameBufferAlphaFromDepth_imm() __asm__("PostEffects_CreateFrameBufferAlphaFromDepth_imm");
void PostEffects_AddRemapAlpha(unsigned long *&, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_AddRemapAlpha") GAME_SAVE_GPR128;
void PostEffects_AddRemapAlpha_imm(int, int, int, int, int, int, int, int, int) __asm__("PostEffects_AddRemapAlpha_imm") GAME_SAVE_GPR128;
void VU1_addGSregister(unsigned int, unsigned long, bool) __asm__("VU1_addGSregister");
void PostEffects_DofCreate_new() __asm__("PostEffects_DofCreate_new");


extern unsigned long g_SandStormCreate[] __asm__("g_SandStormCreate");
extern int g_SandStormCreateSize __asm__("g_SandStormCreateSize");
extern int g_pSandStormTexOrTemp1 __asm__("g_pSandStormTexOrTemp1");
void PostEffects_BlurOnce256(unsigned long **, int, int) __asm__("PostEffects_BlurOnce256");


















































extern int g_ActiveDrawPane __asm__("g_ActiveDrawPane");
extern int g_ActiveDrawFrustum __asm__("g_ActiveDrawFrustum");
void GetScreenFrustumCoords(int, int &, int &, int &, int &) __asm__("GetScreenFrustumCoords");
void GetScreenFrustumScales(int, float &, float &) __asm__("GetScreenFrustumScales");
void PostEffects_FbCopyInit() __asm__("PostEffects_FbCopyInit");
void PostEffects_AddStrips(unsigned long *&, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_AddStrips");
void PostEffects_BlurOnce(unsigned long *&, int, int, int, int) __asm__("PostEffects_BlurOnce");
void PostEffects_Blur(unsigned long *&, int, int, int, int) __asm__("PostEffects_Blur");
void PostEffects_AddFilterCopy(unsigned long *&, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_AddFilterCopy") GAME_SAVE_GPR128;
int g_BloomCopyTintR __asm__("g_BloomCopyTintR") GAME_GP_DATA = 0;
int g_BloomCopyTintG __asm__("D_2209C4") GAME_GP_DATA = 0;
int g_BloomCopyTintB __asm__("D_2209C8") GAME_GP_DATA = 0;
int g_BloomCopyTintA __asm__("D_2209CC") GAME_GP_DATA = 0;
extern int regeng_strips_addr __asm__("D_3E90");
void PostEffects_RegisterEngine_AddStrips(unsigned long *&, int &, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddStrips");
void PostEffects_RegisterEngine_AddStrips(unsigned long *&, int &, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddStrips___dupe2");
void PostEffects_RegisterEngine_AddRemapAlpha(unsigned long *&, int &, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddRemapAlpha") GAME_SAVE_GPR128;
void PostEffects_RegisterEngine_AddMulByAlpha(unsigned long *&, int &, int, int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddMulByAlpha") GAME_SAVE_GPR128;
void PostEffects_RegisterEngine_Blur128(unsigned long *&, int &, int, int) __asm__("PostEffects_RegisterEngine_Blur128");
void PostEffects_RegisterEngine_Blur64(unsigned long *&, int &, int, int) __asm__("PostEffects_RegisterEngine_Blur64");
void PostEffects_RegisterEngine_Clear(unsigned long *&, int &, int, int, int, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_Clear") GAME_SAVE_GPR128;
void PostEffects_RegisterEngine_AddBloomAccum(unsigned long *&, int &, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddBloomAccum") GAME_SAVE_GPR128;
/* GS ALPHA_1 value */
static inline unsigned long gsSetAlpha(unsigned long a, unsigned long b, unsigned long c, unsigned long d, unsigned long fix)
{
	return a | (b << 2) | (c << 4) | (d << 6) | (fix << 32);
}
/* fastfunc_inline.h-style log2 of a power-of-two size from the leading-zero count */
static inline int fastLog2(int value)
{
	int res;
	MMI_OP("plzcw %0, %1" : "=r"(res) : "r"(value));
	return 0x1e - res;
}

/* rounded up for sizes that are not a power of two */
static inline int peLog2(int value)
{
	if (value & (value - 1)) return fastLog2(value) + 1;
	return fastLog2(value);
}

void PostEffects_RegisterEngine_AddFilterCopy(unsigned long *&, int &, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddFilterCopy") GAME_SAVE_GPR128;

GAME_SECTION(PostEffects_LocalAlloc) int PostEffects_LocalAlloc(int &loc, int size)
{
	int ret = (loc + 0x1fff) & -0x2000;
	loc = ret + size;
	return ret;
}

void PostEffects_RegisterEngine_AddStrips(unsigned int *&, int &, int, int, int, int, int) __asm__("PostEffects_RegisterEngine_AddStrips");
extern int regeng_strips_flat_addr __asm__("D_3EB0");
GAME_SECTION(PostEffects_RegisterEngine_AddStrips) void PostEffects_RegisterEngine_AddStrips(unsigned int *&p_word, int &RegEngBase, int x0, int y0, int x1, int y1, int z)
{
	int w = x1 - x0;
	int nStrips = w >> 9;
	w /= nStrips;
	*p_word++ = RegEngBase | 0x6c038000;
	*p_word++ = 0x8002;
	*p_word++ = 0x20000000;
	*p_word++ = 0x5f;
	*p_word++ = nStrips;
	p_word[2] = y1;
	p_word += 4;
	*p_word++ = x0;
	*p_word++ = y0;
	*p_word++ = z;
	*p_word++ = w;
	*p_word++ = ((int)&regeng_strips_flat_addr >> 3) | 0x14000000;
	RegEngBase += 10;
	*p_word++ = RegEngBase | 0x64018000;
	*p_word++ = 0x8001;
	*p_word++ = 0x10000000;
	*p_word++ = RegEngBase | 0x72028000;
	*p_word++ = 0x3f0e;
	*p_word++ = ((int)&regeng_strips_addr >> 3) | 0x14000000;
	RegEngBase += 2;
}

void PostEffects_AddStrips(unsigned long *&, int, int, int, int, int, int, int, int, int) __asm__("PostEffects_AddStrips") GAME_SAVE_GPR128;
GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128PrimerStrips);
/* Not byte-exact yet: 34 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(PostEffects_AddStrips) void PostEffects_AddStrips(unsigned long *&pCurrent_, int x1_, int y1_, int u1_, int v1_, int x2_, int y2_, int u2_, int v2_, int z_)
{
	int w = x2_ - x1_;
	int nStrips = w >> 9;
	int wu = u2_ - u1_;
	int x = x1_;
	int u = u1_;
	int i;
	int xStep = w / nStrips;
	int uStep = wu / nStrips;
	*pCurrent_++ = (long)nStrips | 0x8000 | 0x4400000000000000;
	*pCurrent_++ = 0x5353;
	for (i = 0; i < nStrips; i++) {
		int xn;
		*pCurrent_++ = u | (long)v1_ << 16;
		u += uStep;
		*pCurrent_++ = x | (long)y1_ << 16 | (long)z_ << 32;
		xn = x + xStep;
		*pCurrent_++ = u | (long)v2_ << 16;
		*pCurrent_++ = xn | (long)y2_ << 16 | (long)z_ << 32;
		x = xn;
	}
}

void PostEffects_RegisterEngine_AddStrips(unsigned int *&p_word, int &RegEngBase, int x0, int y0, int u0, int v0, int x1, int y1, int u1, int v1, int z) __asm__("PostEffects_RegisterEngine_AddStrips___dupe2") GAME_SAVE_GPR128;

GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128Primer3);

GAME_SECTION(PostEffects_RegisterEngine_AddStrips___dupe2) void PostEffects_RegisterEngine_AddStrips(unsigned int *&p_word, int &RegEngBase, int x0, int y0, int u0, int v0, int x1, int y1, int u1, int v1, int z)
{
	int w = x1 - x0;
	int wu = u1 - u0;
	int nStrips = w >> 9;
	wu /= nStrips;
	w /= nStrips;
	*p_word++ = RegEngBase | 0x6c038000;
	*p_word++ = 0x8002;
	*p_word++ = v1 | 0x20000000;
	*p_word++ = 0x53;
	*p_word++ = nStrips;
	*p_word++ = u0;
	*p_word++ = v0;
	*p_word++ = y1;
	*p_word++ = wu;
	*p_word++ = x0;
	*p_word++ = y0;
	*p_word++ = z;
	*p_word++ = w;
	*p_word++ = ((int)&regeng_strips_flat_addr >> 3) | 0x14000000;
	RegEngBase += 10;
	*p_word++ = RegEngBase | 0x64018000;
	*p_word++ = 0x8001;
	*p_word++ = 0x10000000;
	*p_word++ = RegEngBase | 0x72028000;
	*p_word++ = 0x3f0e;
	*p_word++ = ((int)&regeng_strips_addr >> 3) | 0x14000000;
	RegEngBase += 2;
}

JUNK_ASM(func_004F6940,
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128Primer);

GAME_SECTION(PostEffects_RegisterEngine_Clear) void PostEffects_RegisterEngine_Clear(unsigned long *&pCurrent, int &RegEngBase, int pDst, int DstW, int DstH, int DstW_d64, int x1, int y1, int x2, int y2, int r, int g, int b, int a)
{
	*pCurrent++ = (unsigned long)(RegEngBase | 0x64048000) << 32;
	*pCurrent++ = 0x1183400000008003;
	*pCurrent++ = ((long)(DstW - 1) << 16) | ((long)(DstH - 1) << 48);
	*pCurrent++ = (pDst >> 13) | ((long)DstW_d64 << 16);
	*pCurrent++ = r | ((long)g << 8) | ((long)b << 16) | ((long)a << 24);
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x72048000) | 0x014d410e00000000;
	*pCurrent++ = (unsigned long)(unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000);
	*pCurrent++ = 0;
	RegEngBase += 4;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, x2, y2, 0);
}

JUNK_ASM(func_004F6AE0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128Primer5);

GAME_SECTION(PostEffects_AddFilterCopy) void PostEffects_AddFilterCopy(unsigned long *&pCurrent_, int pSrc_, int SrcW_, int SrcH_, int SrcTexW_d64_, int SrcTexW_log2_, int SrcTexH_log2_, int pDst_, int DstW_, int DstH_, int DstW_d64_, int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2)
{
	*pCurrent_++ = 0x1000000000000004;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = ((long)(DstW_ - 1) << 16) | ((long)(DstH_ - 1) << 48);
	*pCurrent_++ = 0x41;
	*pCurrent_++ = (pSrc_ >> 8) | ((long)SrcTexW_d64_ << 14) | ((long)SrcTexW_log2_ << 26) | ((long)SrcTexH_log2_ << 30) | 0x400000000;
	*pCurrent_++ = 7;
	*pCurrent_++ = (pDst_ >> 13) | ((long)DstW_d64_ << 16);
	*pCurrent_++ = 0x4d;
	*pCurrent_++ = 0x30802;
	*pCurrent_++ = 0x48;
	*pCurrent_++ = 0x2400000000000001;
	*pCurrent_++ = 1;
	*pCurrent_++ = 0x80808080;
	*pCurrent_++ = 0x316;
	PostEffects_AddStrips(pCurrent_, x1, y1, u1, v1, x2, y2, u2, v2, 0);
	*pCurrent_++ = 0x1000000000008001;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x3f;
}

GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128Primer4);

GAME_SECTION(PostEffects_RegisterEngine_AddFilterCopy) void PostEffects_RegisterEngine_AddFilterCopy(unsigned long *&pCurrent, int &RegEngBase, int pSrc, int SrcW, int SrcH, int SrcTexW_d64, int SrcTexW_log2, int SrcTexH_log2, int pDst, int DstW, int DstH, int DstW_d64, int x1, int y1, int x2, int y2, int u1, int v1, int u2, int v2)
{
	*pCurrent++ = (unsigned long)(RegEngBase | 0x64068000) << 32;
	*pCurrent++ = 0x118b400000008005;
	*pCurrent++ = ((long)(DstW - 1) << 16) | ((long)(DstH - 1) << 48);
	*pCurrent++ = (pSrc >> 8) | ((long)SrcTexW_d64 << 14) | ((long)SrcTexW_log2 << 26) | ((long)SrcTexH_log2 << 30) | 0x400000000;
	*pCurrent++ = (pDst >> 13) | ((long)DstW_d64 << 16);
	*pCurrent++ = 0x30802;
	*pCurrent++ = 0x80808080;
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x72068000) | 0x4d07410e00000000;
	*pCurrent++ = ((unsigned long)(((int)&regeng_strips_addr >> 3) | 0x14000000) << 32) | 0x148;
	*pCurrent++ = 0;
	RegEngBase += 6;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, u1, v1, x2, y2, u2, v2, 0);
}

GAME_SECTION(PostEffects_RegisterEngine_AddFilterCopy___dupe2) void PostEffects_RegisterEngine_AddFilterCopy(unsigned long *&pCurrent, int &RegEngBase, int pSrc, int SrcW, int SrcH, int pDst, int DstW, int DstH)
{
	if (SrcW < 0x40) SrcW = 0x40;
	if (SrcH < 0x40) SrcH = 0x40;
	if (DstW < 0x40) DstW = 0x40;
	if (DstH < 0x40) DstH = 0x40;
	PostEffects_RegisterEngine_AddFilterCopy(pCurrent, RegEngBase, pSrc, SrcW, SrcH, SrcW >> 6, peLog2(SrcW), peLog2(SrcH), pDst, DstW, DstH, DstW >> 6, 0x98, 0x98, DstW * 0x10 + 0x98, DstH * 0x10 + 0x98, 0, 0, SrcW << 4, SrcH << 4);
}

GAME_SECTION(PostEffects_Blur) void PostEffects_Blur(unsigned long *&pCurrent_, int pSrc_, int SrcW_, int SrcH_, int pTemp_)
{
	int u2 = SrcW_ * 16;
	int v2 = SrcH_ * 16;
	int x2 = u2 + 0xa0;
	int y2 = v2 + 0xa0;
	int u2b = (SrcW_ + 1) * 16;
	int v2b = (SrcH_ + 1) * 16;
	if (SrcW_ < 0x40) SrcW_ = 0x40;
	if (SrcH_ < 0x40) SrcH_ = 0x40;
	int SrcW_log2 = peLog2(SrcW_);
	int SrcH_log2 = peLog2(SrcH_);
	*pCurrent_++ = 0x1000000000000005UL;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = ((long)(SrcW_ - 1) << 16) | ((long)(SrcH_ - 1) << 48);
	*pCurrent_++ = 0x41;
	*pCurrent_++ = (long)(pSrc_ >> 8) | ((long)(SrcW_ >> 6) << 14) | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0x400000000L;
	*pCurrent_++ = 7;
	*pCurrent_++ = (long)(pTemp_ >> 13) | ((long)(SrcW_ >> 6) << 16);
	*pCurrent_++ = 0x4d;
	*pCurrent_++ = 0x60;
	*pCurrent_++ = 0x15;
	*pCurrent_++ = 5;
	*pCurrent_++ = 9;
	*pCurrent_++ = 0x2400000000000001UL;
	*pCurrent_++ = 1;
	*pCurrent_++ = 0x80808080UL;
	*pCurrent_++ = 0x316;
	PostEffects_AddStrips(pCurrent_, 0xa0, 0xa0, 0, 0, x2, y2, u2, v2, 0);
	*pCurrent_++ = 0x1000000000000001UL;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x3f;
	*pCurrent_++ = 0x1000000000000002UL;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = (long)(pTemp_ >> 8) | ((long)(SrcW_ >> 6) << 14) | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0x400000000L;
	*pCurrent_++ = 7;
	*pCurrent_++ = (long)(pSrc_ >> 13) | ((long)(SrcW_ >> 6) << 16);
	*pCurrent_++ = 0x4d;
	*pCurrent_++ = 0x2400000000000001UL;
	*pCurrent_++ = 1;
	*pCurrent_++ = 0x80808080UL;
	*pCurrent_++ = 0x316;
	PostEffects_AddStrips(pCurrent_, 0xa0, 0xa0, 0x10, 0x10, x2, y2, u2b, v2b, 0);
	*pCurrent_++ = 0x1000000000008001UL;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x3f;
}

void PostEffects_RegisterEngine_Blur(unsigned long *&, int &, int, int, int, int) __asm__("PostEffects_RegisterEngine_Blur");
GAME_SECTION(PostEffects_RegisterEngine_Blur) void PostEffects_RegisterEngine_Blur(unsigned long *&pCurrent, int &RegEngBase, int pSrc, int SrcW, int SrcH, int pTemp)
{
	int SrcW_log2;
	int SrcH_log2;
	if (SrcW < 0x40) SrcW = 0x40;
	if (SrcH < 0x40) SrcH = 0x40;
	SrcW_log2 = peLog2(SrcW);
	SrcH_log2 = peLog2(SrcH);
	*pCurrent++ = (long)(RegEngBase | 0x64078000) << 32;
	*pCurrent++ = 0x118b400000008006;
	*pCurrent++ = ((long)(SrcW - 1) << 16) | ((long)(SrcH - 1) << 48);
	*pCurrent++ = (long)(pSrc >> 8) | ((long)(SrcW >> 6) << 14) | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0x400000000L;
	*pCurrent++ = (long)(pTemp >> 13) | ((long)(SrcW >> 6) << 16);
	*pCurrent++ = 0x60;
	*pCurrent++ = 5;
	*pCurrent++ = 0x80808080UL;
	*pCurrent++ = (unsigned int)(RegEngBase | 0x72078000) | 0x4d07410e00000000;
	*pCurrent++ = ((unsigned long)(unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000) << 32) | 0x10915;
	RegEngBase += 7;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, 0xa0, 0xa0, 0, 0, (SrcW << 4) + 0xa0, (SrcH << 4) + 0xa0, SrcW << 4, SrcH << 4, 0);
	*pCurrent++ = (long)(RegEngBase | 0x64038000) << 32;
	*pCurrent++ = 0x1000000000008002;
	*pCurrent++ = (long)(pTemp >> 8) | ((long)(SrcW >> 6) << 14) | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0x400000000L;
	*pCurrent++ = (long)(pSrc >> 13) | ((long)(SrcW >> 6) << 16);
	*pCurrent++ = (unsigned int)(RegEngBase | 0x72038000) | 0x4d070e00000000;
	*pCurrent++ = (unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000);
	RegEngBase += 3;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, 0xa0, 0xa0, 0x10, 0x10, (SrcW << 4) + 0xa0, (SrcH << 4) + 0xa0, (SrcW + 1) << 4, (SrcH + 1) << 4, 0);
}

GAME_SECTION(PostEffects_BlurOnce) void PostEffects_BlurOnce(unsigned long *&pCurrent_, int pSrc_, int SrcW_, int SrcH_, int pTemp_)
{
	int u2 = SrcW_ * 16;
	int v2 = SrcH_ * 16;
	int x2 = u2 + 0xa0;
	int y2 = v2 + 0xa0;
	if (SrcW_ < 0x40) SrcW_ = 0x40;
	if (SrcH_ < 0x40) SrcH_ = 0x40;
	int SrcW_log2 = peLog2(SrcW_);
	int SrcH_log2 = peLog2(SrcH_);
	*pCurrent_++ = 0x1000000000000005UL;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = ((long)(SrcW_ - 1) << 16) | ((long)(SrcH_ - 1) << 48);
	*pCurrent_++ = 0x41;
	*pCurrent_++ = (long)(pSrc_ >> 8) | ((long)(SrcW_ >> 6) << 14) | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0x400000000L;
	*pCurrent_++ = 7;
	*pCurrent_++ = (long)(pTemp_ >> 13) | ((long)(SrcW_ >> 6) << 16);
	*pCurrent_++ = 0x4d;
	*pCurrent_++ = 0x60;
	*pCurrent_++ = 0x15;
	*pCurrent_++ = 5;
	*pCurrent_++ = 9;
	*pCurrent_++ = 0x2400000000000001UL;
	*pCurrent_++ = 1;
	*pCurrent_++ = 0x80808080UL;
	*pCurrent_++ = 0x316;
	PostEffects_AddStrips(pCurrent_, 0xa0, 0xa0, 0, 0, x2, y2, u2, v2, 0);
	*pCurrent_++ = 0x1000000000000001UL;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x3f;
}

JUNK_ASM(func_004F7A40,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(PostEffects_Blur256) void PostEffects_Blur256(int a, int b, int c)
{
	PostEffects_Blur(a, b, 0x100, 0x100, c);
}

JUNK_ASM(func_004F7A70,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(PostEffects_BlurOnce256) void PostEffects_BlurOnce256(int a, int b, int c)
{
	PostEffects_BlurOnce(a, b, 0x100, 0x100, c);
}

GAME_SECTION(PostEffects_RegisterEngine_Blur256) void PostEffects_RegisterEngine_Blur256(int a, int b, int c, int d)
{
	PostEffects_RegisterEngine_Blur(a, b, c, 0x100, 0x100, d);
}

GAME_SECTION(PostEffects_RegisterEngine_Blur128) void PostEffects_RegisterEngine_Blur128(int a, int b, int c, int d)
{
	PostEffects_RegisterEngine_Blur(a, b, c, 0x80, 0x80, d);
}

GAME_SECTION(PostEffects_RegisterEngine_Blur64) void PostEffects_RegisterEngine_Blur64(int a, int b, int c, int d)
{
	PostEffects_RegisterEngine_Blur(a, b, c, 0x40, 0x40, d);
}

JUNK_ASM(func_004F7B38,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128Primer6);

GAME_SECTION(PostEffects_RegisterEngine_AddBloomAccum) void PostEffects_RegisterEngine_AddBloomAccum(unsigned long *&pCurrent, int &RegEngBase, int pSrc, int SrcW, int SrcH, int SrcTexW_d64, int SrcTexW_log2, int SrcTexH_log2, int pDst, int DstW, int DstH, int DstW_d64, int x1, int y1, int x2, int y2, int u1a, int v1a, int u2a, int v2a, int u1b, int v1b, int u2b, int v2b, int u1c, int v1c, int u2c, int v2c, int u1d, int v1d, int u2d, int v2d)
{
	unsigned int strips = ((int)&regeng_strips_addr >> 3) | 0x14000000;
	*pCurrent++ = (unsigned long)(RegEngBase | 0x64068000) << 32;
	*pCurrent++ = 0x11ab400000008005;
	*pCurrent++ = ((long)(DstW - 1) << 16) | ((long)(DstH - 1) << 48);
	*pCurrent++ = (pSrc >> 8) | ((long)SrcTexW_d64 << 14) | ((long)SrcTexW_log2 << 26) | ((long)SrcTexH_log2 << 30) | 0x400000000;
	*pCurrent++ = (pDst >> 13) | ((long)DstW_d64 << 16);
	*pCurrent++ = 0x32000000a8;
	*pCurrent++ = 0x80808080;
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x72068000) | 0x4d07410e00000000;
	*pCurrent++ = ((unsigned long)strips << 32) | 0x143;
	*pCurrent++ = 0;
	RegEngBase += 6;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, u1a, v1a, x2, y2, u2a, v2a, 0);
	*pCurrent++ = (unsigned long)(RegEngBase | 0x64028000) << 32;
	*pCurrent++ = 0x1000000000008001;
	*pCurrent++ = 0x3200000068;
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x72028000) | 0x430e00000000;
	*pCurrent++ = strips;
	RegEngBase += 2;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, u1b, v1b, x2, y2, u2b, v2b, 0);
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, u1c, v1c, x2, y2, u2c, v2c, 0);
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, u1d, v1d, x2, y2, u2d, v2d, 0);
}

JUNK_ASM(func_004F7EA0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n");

GAME_SECTION(PostEffects_SandStorm_Init_AlphaMappingPalette) void PostEffects_SandStorm_Init_AlphaMappingPalette()
{
	int i;
	float fFrac;
	unsigned char Ramp[256];
	int ci;

	for (i = 0; i < 0x100; i++) {
		fFrac = 1.0f - (float)i / 255.0f;
		Ramp[i] = (int)Lerp((float)i, (1.0f - fFrac * fFrac) * 255.0f, 0.8f);
	}
	for (i = 0; i < 0x100; i++) {
		ci = (i & 0xe7) | (i & 8) << 1 | (i & 0x10) >> 1;
		PE_sandStormPal[ci] = ((0xff - Ramp[i]) >> 1) << 24;
	}
	FlushCache(0);
}

JUNK_ASM(func_004F7FD0,
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n");

GAME_SECTION(PostEffects_SandStorm_Init_CreateB) void PostEffects_SandStorm_Init_CreateB()
{
	unsigned long *pInitial = g_SandStormCreate;
	unsigned long *pCurrent = pInitial;
	int i;
	if (PE_pSandStorm->cDepthOfFieldA == 0 && PE_pSandStorm->iFullScreenBlurLayerPlacement == -1) {
		g_SandStormCreateSize = 0;
		g_pSandStormTexOrTemp1 = g_pSandStormTex;
		return;
	}
	*pCurrent++ = 0x1000000000000005;
	*pCurrent++ = 0xe;
	*pCurrent++ = 0;
	*pCurrent++ = 0x3f;
	*pCurrent++ = 0xa0000000a0;
	*pCurrent++ = 0x19;
	*pCurrent++ = 0x100000000;
	*pCurrent++ = 0x4f;
	*pCurrent++ = 0x60;
	*pCurrent++ = 0x15;
	*pCurrent++ = 5;
	*pCurrent++ = 9;
	{ int *pn = &PE_pSandStorm->iNumDistanceBlurs; *pn = *pn <? 4; }
	if (PE_pSandStorm->iNumDistanceBlurs == 4) {
		PostEffects_BlurOnce256(&pCurrent, g_pSandStormTex, g_pSandStormTemp1);
		g_pSandStormTexOrTemp1 = g_pSandStormTemp1;
	} else {
		for (i = 0; i < PE_pSandStorm->iNumDistanceBlurs; i++) {
			PostEffects_Blur256(&pCurrent, g_pSandStormTex, g_pSandStormTemp1);
		}
		g_pSandStormTexOrTemp1 = g_pSandStormTex;
	}
	g_SandStormCreateSize = (char *)pCurrent - (char *)pInitial;
}

JUNK_ASM(func_004F81D8,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(PostEffects_SandStorm_Init_Apply) void PostEffects_SandStorm_Init_Apply()
{
	g_SandStormApplySize = 0;
	if ((PE_pSandStorm->cDepthOfFieldA || PE_pSandStorm->sandTexture[0]) && PE_bHeroOutdoors && PE_pSandStorm->cDepthOfFieldA) {
		g_SandStormApplySize = 1;
	}
}

/* the sandstorm's globals; one-element arrays, as retail reads them: their stores stay in source order */
extern st_t PE_sandStormTexSize[2] __asm__("D_221F88");
extern float PE_fSandStormZoom[2] __asm__("D_221F98");
extern float PE_fSandStormLastZoom[2] __asm__("D_221FA0");
extern float PE_fSandStormTexRoll[1] __asm__("D_221FA8");
extern int PE_iSandStormLastUpdateTime[1] __asm__("D_221FB4");
extern int PE_iSandStormLastWindUpdateTime[1] __asm__("PE_iSandStormLastWindUpdateTime");
extern float PE_fSandStormOneOverNormalWindSpeed[1] __asm__("D_221FBC");
extern float PE_fSandStormWindChangeSpeed[1] __asm__("D_221FC0");
extern int PE_iSandStormNextWindChangeTime[1] __asm__("PE_iSandStormNextWindChangeTime");
extern int PE_iSandStormLightningNextTime[1] __asm__("D_221FCC");
extern int PE_iSandStormLightningNextFullEffectTime[1] __asm__("PE_iSandStormLightningNextFullEffectTime");
extern int PE_iSandStormLightningNextCloudEffectOnlyTime[1] __asm__("D_221FD4");
extern int PE_iSandStormLightningUpdateTime[1] __asm__("D_221FD8");
extern int PE_iSandStormLightningActive[1] __asm__("D_221FDC");
extern st_t PE_sandStormScroll[2][2] __asm__("D_328E90");
extern st_t PE_stSandStormHeatWaverCornerOfs[4] __asm__("D_328EB0");
extern vec4 PE_vSandStormCurrWindDir __asm__("D_221F50");
extern vec4 PE_vSandStormTargetWindDir __asm__("D_221F60");
extern EffectTex EffectTexs[128] __asm__("EffectTexs");
extern "C" int rand();
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
static inline float pssRandUnit()
{
	return ((rand() >> 16) & 0x7fff) * (1.0f / 32768.0f);
}
static inline s128 pssQuadFloats(float lo, float hi)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}
#define pssJoin(xy, zw) ({ s128 v_; __asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy)); v_; })
/* pssJoin: xy in the low and zw in the high doubleword */
static inline s128 pssSetW(s128 v, s128 other)
{
	__asm__("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}
static inline u64 pssPairFloats(float lo, float hi)
{
	u64 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}
#define pssLoadW(value) ({ u64 zw_; int w_; s128 v_; __asm__("lw %0, %2\n\tdsll32 %1, %0, 0" : "=r"(w_), "=r"(zw_) : "m"(value)); __asm__("pcpyld %0, %1, $0" : "=r"(v_) : "r"(zw_)); v_; })
/* pssLoadW: a word in the w lane of an otherwise zero quadword */
/* the four bytes of a color as floats, red in x */
static inline s128 pssColorQuad(int color)
{
	int a = (color >> 24) & 0xff, b = (color >> 16) & 0xff, g = (color >> 8) & 0xff, r = color & 0xff;
	s128 xy = pssQuadFloats(r, g);
	u64 zw = pssPairFloats(b, a);

	return pssJoin(xy, zw);
}
/* Takes the scroll layers, the timers, the wind and the particle settings of the level's sandstorm over into the globals. */
GAME_SECTION(PostEffects_SandStorm_Init_Globals) void PostEffects_SandStorm_Init_Globals()
{
	float r;
	int iLayer, iSubLayer, iCorner;

	for (iLayer = 0; iLayer < 2; iLayer++) {
		if (PE_pSandStorm->sandTexture[iLayer] != 0) {
			PE_sandStormTexSize[iLayer].s = 1 << EffectTexs[PE_pSandStorm->sandTexture[iLayer]].uLog;
			PE_sandStormTexSize[iLayer].t = 1 << EffectTexs[PE_pSandStorm->sandTexture[iLayer]].vLog;
		} else {
			PE_sandStormTexSize[iLayer].t = PE_sandStormTexSize[iLayer].s = 1.0f;
		}
		for (iSubLayer = 0; iSubLayer < 2; iSubLayer++) {
			PE_sandStormScroll[iLayer][iSubLayer].s = pssRandUnit();
			PE_sandStormScroll[iLayer][iSubLayer].t = pssRandUnit();
			r = pssRandUnit();
			PE_fSandStormZoom[iLayer] = r;
			PE_fSandStormLastZoom[iLayer] = r;
		}
	}
	PE_fSandStormTexRoll[0] = pssRandUnit();
	PE_vSandStormTargetWindDir.v = PE_vSandStormCurrWindDir.v;
	PE_iSandStormLastWindUpdateTime[0] = 0;
	PE_fSandStormWindChangeSpeed[0] = 0;
	PE_iSandStormNextWindChangeTime[0] = 0;
	for (iCorner = 0; iCorner < 4; iCorner++) {
		PE_stSandStormHeatWaverCornerOfs[iCorner].s = 0.0f;
		PE_stSandStormHeatWaverCornerOfs[iCorner].t = 0.0f;
	}
	PE_iSandStormLastUpdateTime[0] = 0;
	PE_fSandStormOneOverNormalWindSpeed[0] = 1.0f / PE_pSandStorm->fWindNormalizeSpeed;
	PE_iSandStormLastWindUpdateTime[0] = 0;
	PE_iSandStormNextWindChangeTime[0] = 0;
	if (PE_pSandStorm->iLightningMaxTime != 0) {
		PE_iSandStormLightningNextTime[0] = MB_randRangeInt(PE_pSandStorm->iLightningMinTime, PE_pSandStorm->iLightningMaxTime);
		PE_iSandStormLightningNextFullEffectTime[0] = MB_randRangeInt(PE_pSandStorm->iLightningFullEffectDelayMinTime, PE_pSandStorm->iLightningFullEffectDelayMaxTime);
		PE_iSandStormLightningNextCloudEffectOnlyTime[0] = MB_randRangeInt(PE_pSandStorm->iLightningMinTime, PE_pSandStorm->iLightningMaxTime);
	} else {
		PE_iSandStormLightningNextTime[0] = 0;
		PE_iSandStormLightningNextFullEffectTime[0] = 0;
		PE_iSandStormLightningNextCloudEffectOnlyTime[0] = 0;
	}
	PE_iSandStormLightningUpdateTime[0] = 0;
	PE_iSandStormLightningActive[0] = 0;
	ComposeCameraMatrix();
	InitSnowParticles();
	snow.rate = PE_pSandStorm->iPartDensity;
	snow.frustum.v = pssSetW(snow.frustum.v, pssLoadW(PE_pSandStorm->fPartFarDist));
	snow.RGBA.v = pssColorQuad(PE_pSandStorm->iPartColor);
	snow.motion_fade = PE_pSandStorm->fPartMotionFade;
	snow.flake_radius = PE_pSandStorm->fPartRadius;
	snow.descent_speed = PE_pSandStorm->fPartFallSpeed;
	snow.flurry_amplitude = PE_pSandStorm->fPartFlurryAmplitude;
	snow.flurry_period = PE_pSandStorm->fPartFlurryPeriod;
}

JUNK_ASM(func_004F8600,
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n");

GAME_SECTION(PostEffects_SandStorm_Init) void PostEffects_SandStorm_Init()
{
	int LocalGsLoc = 0x37e000;
	g_pSandStormTemp1 = PostEffects_LocalAlloc(LocalGsLoc, 0x40000);
	g_pSandStormTex = PostEffects_LocalAlloc(LocalGsLoc, 0x40000);
	g_pSandStormPal = PostEffects_LocalAlloc(LocalGsLoc, 0x400);
	g_pSandStormSrc = GSmem.draw;
	PostEffects_SandStorm_Init_Globals();
	PostEffects_SandStorm_Init_AlphaMappingPalette();
	PostEffects_SandStorm_Init_CreateB();
	PostEffects_SandStorm_Init_Apply();
	g_PostEffectsFlags |= 4;
}

JUNK_ASM(func_004F86A0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb90\n"
	"\tnop\n");

GAME_SECTION(PE_GetEnvironmentType) int PE_GetEnvironmentType()
{
	switch (g_SandStormFlag) {
	case 1:
	case 2:
		return 1;
	case 3:
	case 4:
		return 2;
	case 5:
	case 0xb:
	case 0x10:
		return 3;
	default:
		return 0;
	}
}

GAME_SECTION(PE_UpdateEnvEffectsForCameraWarp) void PE_UpdateEnvEffectsForCameraWarp(void *camera)
{
	char *iface = (char *)MobyGetInterface(0x2022, 0x50);
	if (iface) {
		(*(void (**)(void *))(iface + 0x44))(camera);
		ComposeCameraMatrix();
		InitSnowParticles();
	}
}

GAME_SECTION(PostEffects_Init) void PostEffects_Init()
{
	PostEffects_Init_new();
}

GAME_SECTION(PostEffects_AddPutToScreen_imm) void PostEffects_AddPutToScreen_imm(int pSrc_, int SrcW_, int SrcH_, bool bAdd_, bool bDestAlpha_, int Alpha_, int rgb_, int z_)
{
	int SrcW_log2;
	int SrcH_log2;
	int b;
	unsigned long *pInitial;
	unsigned long *pCurrent;
	int x1;
	int y1;
	int v2;
	unsigned int Size;

	if (SrcW_ < 0x40) SrcW_ = 0x40;
	if (SrcH_ < 0x40) SrcH_ = 0x40;
	SrcW_log2 = peLog2(SrcW_);
	SrcH_log2 = peLog2(SrcH_);
	pInitial = (unsigned long *)(vu1_bufPtr + 4);
	pCurrent = pInitial;
	b = bAdd_ ? 2 : 1;
	int c = bDestAlpha_ ? 1 : 2;
	*pCurrent++ = 0x1000000000000004;
	*pCurrent++ = 0xe;
	*pCurrent++ = gsSetAlpha(0, b, c, 1, Alpha_);
	*pCurrent++ = 0x42;
	*pCurrent++ = 5;
	*pCurrent++ = 8;
	*pCurrent++ = (long)(pSrc_ >> 8) | ((long)(SrcW_ >> 6) << 14) | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0x400000000;
	*pCurrent++ = 6;
	*pCurrent++ = 0x53001;
	*pCurrent++ = 0x47;
	*pCurrent++ = 0x2400000000000001;
	*pCurrent++ = 1;
	*pCurrent++ = rgb_ | (int)0x80000000;
	*pCurrent++ = 0x156;
	x1 = Scrn.ofs_x - 8;
	y1 = Scrn.ofs_y - 8;
	int x2 = (g_PeInfo.m_PaneW << 4) + Scrn.ofs_x - 8;
	int y2 = (g_PeInfo.m_PaneH << 4) + Scrn.ofs_y - 8;
	SrcW_ = (int)(SrcW_ * g_PeInfo.m_Pane_sx);
	SrcH_ = (int)(SrcH_ * g_PeInfo.m_Pane_sy);
	PostEffects_AddStrips(pCurrent, x1, y1, 8, 8, x2, y2, (SrcW_ << 4) + 8, (SrcH_ << 4) + 8, z_);
	*pCurrent++ = 0x1000000000008001;
	*pCurrent++ = 0xe;
	*pCurrent++ = 0;
	*pCurrent++ = 0x3f;
	*pCurrent++ = 0x1400000000000001;
	*pCurrent++ = 0xe;
	*pCurrent++ = 0x60;
	*pCurrent++ = 0x14;
	Size = (unsigned int)((char *)pCurrent - (char *)pInitial) >> 4;
	vu1_bufPtr[0] = Size | 0x10000000;
	vu1_bufPtr[1] = 0;
	vu1_bufPtr[2] = 0;
	vu1_bufPtr[3] = Size | 0x50000000;
	vu1_bufPtr += Size * 4 + 4;
}

/* Not byte-exact yet: 58 instruction words differ from retail (the strip loop: retail steps the x biv by a register 16 and shifts in the loop; ours folds it to 0x100). */
GAME_SECTION(PostEffects_CreateFrameBufferAlphaFromDepth_imm) void PostEffects_CreateFrameBufferAlphaFromDepth_imm()
{
	unsigned long *pInitial;
	unsigned long *pCurrent;
	int x1;
	int y1;
	int y2;
	int nStrips;
	unsigned int Size;
	int i;
	pInitial = (unsigned long *)(vu1_bufPtr + 4);
	pCurrent = pInitial;
	*pCurrent++ = 0x1000000000000008;
	*pCurrent++ = 0xe;
	*pCurrent++ = (long)(GSmem.draw >> 13 | 0x2080000) | 0x3fff00000000;
	*pCurrent++ = 0x4d;
	*pCurrent++ = (long)(GSmem.zbuf >> 13 | 0x31000000) | 0x100000000;
	*pCurrent++ = 0x4f;
	*pCurrent++ = 0x30000;
	*pCurrent++ = 0x48;
	*pCurrent++ = 0;
	*pCurrent++ = 0x19;
	*pCurrent++ = (long)(g_PeInfo.m_ScreenW - 1) << 16 | (long)(g_PeInfo.m_ScreenH * 2 - 1) << 48;
	*pCurrent++ = 0x41;
	*pCurrent++ = 0;
	*pCurrent++ = 0x3f;
	*pCurrent++ = 0;
	*pCurrent++ = 0x15;
	*pCurrent++ = (long)GSmem.zbuf >> 8 | (long)g_PeInfo.m_ScreenW_d64 << 14 | 0xeab200000;
	*pCurrent++ = 7;
	*pCurrent++ = 0x2400000000000001;
	*pCurrent++ = 1;
	*pCurrent++ = 0x3f80000080808080;
	*pCurrent++ = 0x316;
	x1 = g_PeInfo.m_Pane_x1 & ~0x3f;
	nStrips = (int)(((g_PeInfo.m_Pane_x2 + 0x3f) & ~0x3f) - x1) >> 4;
	y1 = (g_PeInfo.m_Pane_y1 * 2) & ~0x3f;
	y2 = (g_PeInfo.m_Pane_y2 * 2 + 0x3f) & ~0x3f;
	*pCurrent++ = (long)(nStrips | 0x8000) | 0x4400000000000000;
	*pCurrent++ = 0x5353;
	for (i = 0; i < nStrips; i++) {
		*pCurrent++ = (long)((x1 << 4) + 8) | (long)((y1 << 4) + 8) << 16;
		*pCurrent++ = (long)((x1 + 8) << 4) | (long)(y1 << 4) << 16;
		*pCurrent++ = (long)(((x1 + 8) << 4) + 8) | (long)((y2 << 4) + 8) << 16;
		*pCurrent++ = (long)((x1 + 16) << 4) | (long)(y2 << 4) << 16;
		x1 += 16;
	}
	Size = (unsigned int)((char *)pCurrent - (char *)pInitial) >> 4;
	vu1_bufPtr[0] = Size | 0x10000000;
	vu1_bufPtr[1] = 0;
	vu1_bufPtr[2] = 0;
	vu1_bufPtr[3] = Size | 0x50000000;
	vu1_bufPtr += Size * 4 + 4;
}

extern alQword *alVu1 __asm__("vu1_bufPtr");
GAME_SECTION(PostEffects_LoadPalToGs_imm) void PostEffects_LoadPalToGs_imm(int pPalGS_, void *pPal_)
{
	unsigned char *pc;
	alQword *q;

	FastMemCopy(alVu1, FastPalTrns_8, 0x70);
	pc = (unsigned char *)alVu1;
	*(short *)(pc + 0x24) = pPalGS_ >> 8;
	*(int *)(pc + 0x64) = (int)pPal_;
	q = alVu1 + 7;
	alVu1 = q;
	(*q)[0] = 0x30000003;
	(*q)[1] = (unsigned int)Gif_Tex_Flush;
	(*q)[2] = 0;
	(*q)[3] = 0x50000003;
	alVu1 = alVu1 + 1;
}

GAME_SECTION(PostEffects_SetDofRamp) void PostEffects_SetDofRamp(unsigned char *Ramp_)
{
	int i;
	unsigned int *pDofPalette;
	g_iDofPalette ^= 1;
	pDofPalette = g_DofPalette[g_iDofPalette];
	for (i = 0; i < 0x100; i++) {
		int ci = (i & 0xe7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
		pDofPalette[ci] = ((0xff - Ramp_[i]) >> 1) << 24;
	}
	FlushCache(0);
}

GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128Primer7);
GAME_SECTION(PostEffects_AddRemapAlpha) void PostEffects_AddRemapAlpha(unsigned long *&pCurrent_, int pSrc_, int SrcW_, int SrcH_, int x1_, int y1_, int x2_, int y2_, int z_, int pPal_)
{
	int u1 = x1_ + 8;
	int v1 = y1_ + 8;
	int u2 = x2_ + 8;
	int v2 = y2_ + 8;
	int SrcW_log2;
	int SrcH_log2;
	*pCurrent_++ = 0x1000000000000009;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x3f;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x19;
	SrcW_log2 = peLog2(SrcW_);
	SrcH_log2 = peLog2(SrcH_);
	*pCurrent_++ = (long)(pSrc_ >> 8) | ((long)(SrcW_ >> 6) << 14) | 0x1b00000 | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0xc00000000 | ((long)(pPal_ >> 8) << 37) | 0x2000000000000000;
	*pCurrent_++ = 7;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x15;
	*pCurrent_++ = ((long)(SrcW_ - 1) << 16) | ((long)(SrcH_ - 1) << 48);
	*pCurrent_++ = 0x41;
	*pCurrent_++ = (pSrc_ >> 13) | ((long)(SrcW_ >> 6) << 16) | 0xffffff00000000;
	*pCurrent_++ = 0x4d;
	*pCurrent_++ = 0x50802;
	*pCurrent_++ = 0x48;
	*pCurrent_++ = (GSmem.zbuf >> 13) | 0x31000000 | 0x100000000;
	*pCurrent_++ = 0x4f;
	*pCurrent_++ = 5;
	*pCurrent_++ = 9;
	*pCurrent_++ = 0x2400000000000001;
	*pCurrent_++ = 1;
	*pCurrent_++ = 0x80808080;
	*pCurrent_++ = 0x316;
	PostEffects_AddStrips(pCurrent_, x1_, y1_, u1, v1, x2_, y2_, u2, v2, z_);
	*pCurrent_++ = 0x1000000000000003;
	*pCurrent_++ = 0xe;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x3f;
	*pCurrent_++ = (GSmem.zbuf >> 13) | 0x31000000;
	*pCurrent_++ = 0x4f;
	*pCurrent_++ = 0;
	*pCurrent_++ = 0x3f;
}

GAME_SECTION(PostEffects_RegisterEngine_AddRemapAlpha) void PostEffects_RegisterEngine_AddRemapAlpha(unsigned long *&pCurrent, int &RegEngBase, int pSrc, int SrcW, int SrcH, int x1, int y1, int x2, int y2, int z, int pPal)
{
	int SrcW_log2;
	int SrcH_log2;
	*pCurrent++ = (unsigned long)(RegEngBase | 0x640a8000) << 32;
	*pCurrent++ = 0x118b40000000800a;
	*pCurrent++ = 0;
	SrcW_log2 = peLog2(SrcW);
	SrcH_log2 = peLog2(SrcH);
	*pCurrent++ = (long)(pSrc >> 8) | ((long)(SrcW >> 6) << 14) | 0x1b00000 | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0xc00000000 | ((long)(pPal >> 8) << 37) | 0x2000000000000000;
	*pCurrent++ = 0;
	*pCurrent++ = ((long)(SrcW - 1) << 16) | ((long)(SrcH - 1) << 48);
	*pCurrent++ = (pSrc >> 13) | ((long)(SrcW >> 6) << 16) | 0xffffff00000000;
	*pCurrent++ = 0x50802;
	*pCurrent++ = (GSmem.zbuf >> 13) | 0x31000000 | 0x100000000;
	*pCurrent++ = 5;
	*pCurrent++ = 0x80808080;
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x720b8000) | 0x1507190e00000000;
	*pCurrent++ = 0x3f01094f484d41;
	*pCurrent++ = (unsigned long)(unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000);
	RegEngBase += 0xb;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, x1 + 8, y1 + 8, x2, y2, x2 + 8, y2 + 8, z);
	*pCurrent++ = (unsigned long)(RegEngBase | 0x64028000) << 32;
	*pCurrent++ = 0x1000000000008001;
	*pCurrent++ = (GSmem.zbuf >> 13) | 0x31000000;
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x72028000) | 0x4f0e00000000;
	*pCurrent++ = (unsigned long)(unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000);
	*pCurrent++ = 0;
	RegEngBase += 2;
}


GAME_SAVE_GPR128_PRIMER(posteffects_SaveGpr128Primer2);

GAME_SECTION(PostEffects_AddRemapAlpha_imm) void PostEffects_AddRemapAlpha_imm(int pSrc_, int SrcW_, int SrcH_, int x1_, int y1_, int x2_, int y2_, int z_, int pPal_)
{
	unsigned long *pInitial;
	unsigned long *pCurrent;
	unsigned int Size;

	pInitial = (unsigned long *)(vu1_bufPtr + 4);
	pCurrent = pInitial;
	PostEffects_AddRemapAlpha(pCurrent, pSrc_, SrcW_, SrcH_, x1_, y1_, x2_, y2_, z_, pPal_);
	Size = (unsigned int)((char *)pCurrent - (char *)pInitial) >> 4;
	vu1_bufPtr[0] = Size | 0x10000000;
	vu1_bufPtr[1] = 0;
	vu1_bufPtr[2] = 0;
	vu1_bufPtr[3] = Size | 0x50000000;
	vu1_bufPtr += Size * 4 + 4;
}

JUNK_ASM(func_004F9768,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

GAME_SECTION(PostEffects_RegisterEngine_AddMulByAlpha) void PostEffects_RegisterEngine_AddMulByAlpha(unsigned long *&pCurrent, int &RegEngBase, int pSrc, int SrcW, int SrcH, int x1, int y1, int x2, int y2)
{
	int SrcW_log2;
	int SrcH_log2;
	*pCurrent++ = (unsigned long)(RegEngBase | 0x640b8000) << 32;
	*pCurrent++ = 0x11ab40000000800b;
	*pCurrent++ = 0;
	SrcW_log2 = peLog2(SrcW);
	SrcH_log2 = peLog2(SrcH);
	*pCurrent++ = (long)(pSrc >> 8) | ((long)(SrcW >> 6) << 14) | ((long)SrcW_log2 << 26) | ((long)SrcH_log2 << 30) | 0x400000000;
	*pCurrent++ = 0;
	*pCurrent++ = ((long)(SrcW - 1) << 16) | ((long)(SrcH - 1) << 48);
	*pCurrent++ = (pSrc >> 13) | ((long)(SrcW >> 6) << 16);
	*pCurrent++ = 0x30802;
	*pCurrent++ = (GSmem.zbuf >> 13) | 0x31000000 | 0x100000000;
	*pCurrent++ = 0x8000000088;
	*pCurrent++ = 5;
	*pCurrent++ = 0x80808080;
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x720c8000) | 0x1507190e00000000;
	*pCurrent++ = 0x3f0109434f484d41;
	*pCurrent++ = (unsigned long)(unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000);
	RegEngBase += 0xc;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, x1, y1, x1 + 8, y1 + 8, x2, y2, x2 + 8, y2 + 8, 0);
	*pCurrent++ = (unsigned long)(RegEngBase | 0x64028000) << 32;
	*pCurrent++ = 0x1000000000008001;
	*pCurrent++ = (GSmem.zbuf >> 13) | 0x31000000;
	*pCurrent++ = (unsigned long)(unsigned int)(RegEngBase | 0x72028000) | 0x4f0e00000000;
	*pCurrent++ = (unsigned long)(unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000);
	RegEngBase += 2;
}

GAME_SECTION(PostEffects_Init_new) void PostEffects_Init_new()
{
	g_PostEffectsSrcW = aaBuff.drawW;
	g_PostEffectsSrcH = aaBuff.drawH;
	g_PeInfo.m_PrevScreenW = 0;
	g_PeInfo.m_PrevScreenH = 0;
	g_PeInfo.m_PrevPane_sx = 0.0f;
	g_PeInfo.m_PrevPane_sy = 0.0f;
	PostEffects_FrameInit_new();
}

GAME_SECTION(PostEffects_FrameInit_new) void PostEffects_FrameInit_new()
{
	g_PeInfo.m_ScreenW = aaBuff.drawW;
	g_PeInfo.m_ScreenH = aaBuff.drawH;
	g_PeInfo.m_ScreenW_log2 = peLog2(g_PeInfo.m_ScreenW);
	g_PeInfo.m_ScreenH_log2 = peLog2(g_PeInfo.m_ScreenH);
	g_PeInfo.m_ScreenW_d64 = g_PeInfo.m_ScreenW >> 6;
	g_PeInfo.m_iPane = g_ActiveDrawPane;
	g_PeInfo.m_PaneW = Scrn.size_x;
	g_PeInfo.m_PaneH = Scrn.size_y;
	g_PeInfo.m_iFrustum = g_ActiveDrawFrustum;
	GetScreenFrustumCoords(g_ActiveDrawFrustum, g_PeInfo.m_Pane_x1, g_PeInfo.m_Pane_y1, g_PeInfo.m_Pane_x2, g_PeInfo.m_Pane_y2);
	GetScreenFrustumScales(g_PeInfo.m_iFrustum, g_PeInfo.m_Pane_sx, g_PeInfo.m_Pane_sy);
	if (g_PeInfo.m_PrevScreenW != g_PeInfo.m_ScreenW || g_PeInfo.m_PrevScreenH != g_PeInfo.m_ScreenH || g_PeInfo.m_PrevPane_sx != g_PeInfo.m_Pane_sx || g_PeInfo.m_PrevPane_sy != g_PeInfo.m_Pane_sy) {
		PostEffects_CommonInit_new();
		PostEffects_BloomInit_new();
		PostEffects_DofInit_new();
		PostEffects_SandStorm_Init();
		PostEffects_FbCopyInit();
		g_PeInfo.m_PrevScreenW = g_PeInfo.m_ScreenW;
		g_PeInfo.m_PrevScreenH = g_PeInfo.m_ScreenH;
		g_PeInfo.m_PrevPane_sx = g_PeInfo.m_Pane_sx;
		g_PeInfo.m_PrevPane_sy = g_PeInfo.m_Pane_sy;
	}
}

GAME_SECTION(PostEffects_CommonInit_new) void PostEffects_CommonInit_new()
{
	g_PostEffects_Common_new[0] = 0x1000000000000004;
	g_PostEffects_Common_new[1] = 0xe;
	g_PostEffects_Common_new[2] = 0;
	g_PostEffects_Common_new[3] = 0x3f;
	g_PostEffects_Common_new[4] = 0xa0000000a0;
	g_PostEffects_Common_new[5] = 0x19;
	g_PostEffects_Common_new[6] = 0x60;
	g_PostEffects_Common_new[7] = 0x15;
	g_PostEffects_Common_new[8] = 5;
	g_PostEffects_Common_new[9] = 9;
	g_PostEffectsCommonSize_new = 0x50;
}

GAME_SECTION(PostEffects_BloomInit_new) void PostEffects_BloomInit_new()
{
	int LocalGsLoc;
	unsigned long *pCurrent;
	int RegEngBase;
	int TexBase;
	int i;
	int ci;
	unsigned int *pPal;

	TexBase = 0x3f8000;
	g_pBloomTex1 = TexBase;
	g_pBloomTex2 = TexBase + 0x4000;
	g_pBloomPal = TexBase + 0x6000;
	g_BloomTexEnd = TexBase + 0x8000;
	TexBase = 0x378000;
	LocalGsLoc = TexBase;
	g_pBloomTempCopy = PostEffects_LocalAlloc(LocalGsLoc, 0x40000);
	LocalGsLoc = TexBase;
	g_pBloomTemp1 = PostEffects_LocalAlloc(LocalGsLoc, 0x40000);
	g_pBloomTemp2 = PostEffects_LocalAlloc(LocalGsLoc, 0x40000);
	pPal = g_BloomPal;
	for (i = 0; i < 0x100; i++) {
		ci = (i & 0xe7) | (i & 8) << 1 | (i & 0x10) >> 1;
		if (ci < 0x80) {
			*pPal = 0;
		} else {
			*pPal = (ci - 0x7f) << 24;
		}
		pPal++;
	}
	FlushCache(0);
	pCurrent = g_BloomCreateA_new;
	RegEngBase = 0;
	g_pBloomSrc = GSmem.draw;
	PostEffects_RegisterEngine_BloomInitCreateA_new(pCurrent, RegEngBase);
	g_BloomCreateSizeA_new = (char *)pCurrent - (char *)g_BloomCreateA_new;
	g_BloomCreateSizeA_vu1 = RegEngBase;
	pCurrent = g_BloomCreateC_new;
	RegEngBase = 0;
	PostEffects_RegisterEngine_BloomInitCreateC_new(pCurrent, RegEngBase);
	g_BloomCreateSizeC_new = (char *)pCurrent - (char *)g_BloomCreateC_new;
	g_BloomCreateSizeC_vu1 = RegEngBase;
	pCurrent = g_BloomApply_new;
	RegEngBase = 0;
	PostEffects_RegisterEngine_BloomInitApply_new(pCurrent, RegEngBase);
	g_PostEffectsFlags |= 1;
	g_BloomApplySize_new = (char *)pCurrent - (char *)g_BloomApply_new;
	g_BloomApplySize_vu1 = RegEngBase;
}

GAME_SECTION(PostEffects_RegisterEngine_BloomInitCreateA_new) void PostEffects_RegisterEngine_BloomInitCreateA_new(unsigned long *&pCurrent, int &RegEngBase)
{
	*pCurrent++ = (long)(RegEngBase | 0x64098000) << 32;
	*pCurrent++ = 0x1183400000008009;
	*pCurrent++ = 0xa0000000a0;
	*pCurrent++ = 0x100000000;
	*pCurrent++ = 0x60;
	*pCurrent++ = 5;
	*pCurrent++ = (g_pBloomTempCopy >> 13) | 0x40000;
	*pCurrent++ = 0xff000000ff0000;
	*pCurrent++ = 0x3040c;
	*pCurrent++ = 0;
	*pCurrent++ = (unsigned int)(RegEngBase | 0x720a8000) | 0x154f190e00000000;
	*pCurrent++ = 0x3f0148414d09;
	*pCurrent++ = (unsigned int)(((int)&regeng_strips_addr >> 3) | 0x14000000);
	*pCurrent++ = 0;
	RegEngBase += 10;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, 0xa0, 0xa0, 0x10a0, 0x10a0, 0);
}

GAME_SECTION(PostEffects_BloomCreateB_new) void PostEffects_BloomCreateB_new(unsigned long *&pCurrent, int &RegEngBase)
{
	*pCurrent++ = (long)(RegEngBase | 0x64078000) << 32;
	*pCurrent++ = 0x118b400000008006;
	*pCurrent++ = (long)(g_pBloomSrc >> 8) | ((long)(g_PostEffectsSrcW >> 6) << 14) | ((long)peLog2(g_PostEffectsSrcW) << 26) | ((long)peLog2(g_PostEffectsSrcH) << 30) | 0x400000000;
	*pCurrent++ = (g_pBloomTempCopy >> 13) | 0x40000;
	*pCurrent++ = 0xff000000ff0000;
	*pCurrent++ = 0x30802;
	*pCurrent++ = 0x8000000088;
	*pCurrent++ = (long)g_BloomCopyTintR | ((long)g_BloomCopyTintG << 8) | ((long)g_BloomCopyTintB << 16) | ((long)g_BloomCopyTintA << 24);
	*pCurrent++ = (unsigned int)(RegEngBase | 0x72078000) | 0x414d070e00000000;
	*pCurrent++ = (long)(((int)&regeng_strips_addr >> 3) | 0x14000000) << 32 | 0x14348;
	RegEngBase += 7;
	PostEffects_RegisterEngine_AddStrips(pCurrent, RegEngBase, 0x98, 0x98, g_PeInfo.m_Pane_x1 << 4, g_PeInfo.m_Pane_y1 << 4, ((int)(g_PeInfo.m_Pane_sx * 256.0f) << 4) + 0x98, ((int)(g_PeInfo.m_Pane_sy * 256.0f) << 4) + 0x98, g_PeInfo.m_Pane_x2 << 4, g_PeInfo.m_Pane_y2 << 4, 0);
}

GAME_SECTION(PostEffects_RegisterEngine_BloomInitCreateC_new) void PostEffects_RegisterEngine_BloomInitCreateC_new(unsigned long *&pCurrent, int &RegEngBase)
{
	int x2;
	int y2;

	x2 = (int)(g_PeInfo.m_Pane_sx * 256.0f) << 4;
	y2 = (int)(g_PeInfo.m_Pane_sy * 256.0f) << 4;
	PostEffects_RegisterEngine_AddRemapAlpha(pCurrent, RegEngBase, g_pBloomTempCopy, 0x100, 0x100, 0, 0, x2, y2, 0xffffff, g_pBloomPal);
	PostEffects_RegisterEngine_AddMulByAlpha(pCurrent, RegEngBase, g_pBloomTempCopy, 0x100, 0x100, 0, 0, x2, y2);
	*pCurrent++ = (long)(RegEngBase | 0x64068000) << 32;
	*pCurrent++ = 0x1000000000008005;
	*pCurrent++ = 0xa0000000a0;
	*pCurrent++ = 0x100000000;
	*pCurrent++ = 0x60;
	*pCurrent++ = 5;
	*pCurrent++ = 0x30802;
	*pCurrent++ = (unsigned int)(RegEngBase | 0x72068000) | 0x154f190e00000000;
	*pCurrent++ = (long)(((int)&regeng_strips_addr >> 3) | 0x14000000) << 32 | 0x4809;
	*pCurrent++ = 0;
	RegEngBase += 6;
	PostEffects_RegisterEngine_AddFilterCopy(pCurrent, RegEngBase, g_pBloomTempCopy, 0x100, 0x100, g_pBloomTemp2, 0x80, 0x80);
	PostEffects_RegisterEngine_Blur128(pCurrent, RegEngBase, g_pBloomTemp2, g_pBloomTemp1);
	PostEffects_RegisterEngine_AddFilterCopy(pCurrent, RegEngBase, g_pBloomTemp1, 0x80, 0x80, g_pBloomTemp2, 0x40, 0x40);
	PostEffects_RegisterEngine_Blur64(pCurrent, RegEngBase, g_pBloomTemp2, g_pBloomTemp1);
	PostEffects_RegisterEngine_Blur64(pCurrent, RegEngBase, g_pBloomTemp2, g_pBloomTemp1);
	PostEffects_RegisterEngine_Blur64(pCurrent, RegEngBase, g_pBloomTemp2, g_pBloomTemp1);
	PostEffects_RegisterEngine_Clear(pCurrent, RegEngBase, g_pBloomTemp1, 0x40, 0x40, 1, 0xa0, 0xa0, 0x4a0, 0x4a0, 0, 0, 0, 0);
	PostEffects_RegisterEngine_Clear(pCurrent, RegEngBase, g_pBloomTex1, 0x40, 0x40, 1, 0xa0, 0xa0, 0x4a0, 0x4a0, 0, 0, 0, 0);
	PostEffects_RegisterEngine_AddBloomAccum(pCurrent, RegEngBase, g_pBloomTemp2, 0x40, 0x40, 1, 6, 6, g_pBloomTemp1, 0x40, 0x40, 1, 0xa0, 0xa0, 0x4a0, 0x4a0, 0, 0, 0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
	PostEffects_RegisterEngine_AddBloomAccum(pCurrent, RegEngBase, g_pBloomTemp1, 0x40, 0x40, 1, 6, 6, g_pBloomTex1, 0x40, 0x40, 1, 0xa0, 0xa0, 0x4a0, 0x4a0, 0, 0, 0x400, 0x400, 0x10, 0, 0x410, 0x400, 0, 0x10, 0x400, 0x410, 0x10, 0x10, 0x410, 0x410);
}

GAME_SECTION(PostEffects_RegisterEngine_BloomInitApply_new) void PostEffects_RegisterEngine_BloomInitApply_new(unsigned long *&pCurrent, int &RegEngBase)
{
	PostEffects_RegisterEngine_AddFilterCopy(pCurrent, RegEngBase, g_pBloomTex1, 0x40, 0x40, g_pBloomTemp2, 0x80, 0x80);
	PostEffects_RegisterEngine_AddFilterCopy(pCurrent, RegEngBase, g_pBloomTemp2, 0x80, 0x80, g_pBloomTemp1, 0x100, 0x100);
	PostEffects_RegisterEngine_Blur256(pCurrent, RegEngBase, g_pBloomTemp1, g_pBloomTemp2);
}

GAME_SECTION(PostEffects_BloomCreate_new) void PostEffects_BloomCreate_new()
{
	unsigned long *pCurrent;
	int RegEngBase;

	g_BloomTexOffset = 0x6000;
	(*alVu1)[0] = g_BloomCreateSizeA_new >> 4 | 0x30000000;
	(*alVu1)[1] = (unsigned int)g_BloomCreateA_new;
	(*alVu1)[2] = g_RegEngBase | 0x3000000;
	(*alVu1)[3] = 0x2000000;
	RegEngBase = 0;
	alVu1 = alVu1 + 1;
	pCurrent = (unsigned long *)(alVu1 + 1);
	g_RegEngBase = g_RegEngBase + g_BloomCreateSizeA_vu1;
	PostEffects_BloomCreateB_new(pCurrent, RegEngBase);
	(*alVu1)[0] = ((int)pCurrent + (-0x10 - (int)alVu1)) >> 4 | 0x10000000;
	(*alVu1)[2] = g_RegEngBase | 0x3000000;
	(*alVu1)[3] = 0x2000000;
	g_RegEngBase = g_RegEngBase + RegEngBase;
	alVu1 = (alQword *)pCurrent;
	PostEffects_LoadPalToGs_imm(g_pBloomPal, g_BloomPal);
	(*alVu1)[0] = g_BloomCreateSizeC_new >> 4 | 0x30000000;
	(*alVu1)[1] = (unsigned int)g_BloomCreateC_new;
	(*alVu1)[2] = g_RegEngBase | 0x3000000;
	(*alVu1)[3] = 0x2000000;
	g_RegEngBase = g_RegEngBase + g_BloomCreateSizeC_vu1;
	alVu1 = alVu1 + 1;
}

GAME_SECTION(PostEffects_BloomApply_new) void PostEffects_BloomApply_new()
{
	(*alVu1)[0] = g_BloomApplySize_new >> 4 | 0x30000000;
	(*alVu1)[1] = (unsigned int)g_BloomApply_new;
	(*alVu1)[2] = g_RegEngBase | 0x3000000;
	(*alVu1)[3] = 0x2000000;
	g_RegEngBase = g_RegEngBase + g_BloomApplySize_vu1;
	alVu1 = alVu1 + 1;
	PostEffects_AddPutToScreen_imm(g_pBloomTemp1, 0x100, 0x100, true, false, g_BloomApply1A, 0x808080, 0xffffff);
	g_BloomTexOffset = 0;
}

GAME_SECTION(PostEffects_DofInit_new) void PostEffects_DofInit_new()
{
	int LocalGsLoc;
	unsigned char Ramp[256];
	int i;

	LocalGsLoc = 0x37e000;
	g_pDofTemp1 = PostEffects_LocalAlloc(LocalGsLoc, 0x40000);
	g_pDofTex = PostEffects_LocalAlloc(LocalGsLoc, 0x40000);
	g_pDofPal = PostEffects_LocalAlloc(LocalGsLoc, 0x400);
	g_pDofSrc = GSmem.draw;
	PostEffects_DofInitCreateB_new();
	g_iDofPalette = 0;
	{
		unsigned char *p;
		i = 0xff;
		p = Ramp + 0xff;
		do {
			*p = i;
			i--;
			p--;
		} while (i >= 0);
	}
	PostEffects_SetDofRamp(Ramp);
	g_PostEffectsFlags |= 2;
}

GAME_SECTION(PostEffects_DofCreateA_new) void PostEffects_DofCreateA_new()
{
	unsigned long *pInitial;
	unsigned long *pCurrent;
	int u1;
	int v1;
	int u2;
	int v2;
	int x2;
	int y2;
	unsigned int Size;

	pInitial = (unsigned long *)(vu1_bufPtr + 4);
	pCurrent = pInitial;
	u1 = g_PeInfo.m_Pane_x1 << 4;
	v1 = g_PeInfo.m_Pane_y1 << 4;
	u2 = g_PeInfo.m_Pane_x2 << 4;
	v2 = g_PeInfo.m_Pane_y2 << 4;
	x2 = ((int)(g_PeInfo.m_Pane_sx * 256.0f) << 4) - 8;
	y2 = ((int)(g_PeInfo.m_Pane_sy * 256.0f) << 4) - 8;
	*pCurrent++ = 0x1000000000000005;
	*pCurrent++ = 0xe;
	*pCurrent++ = 0;
	*pCurrent++ = 0x3f;
	*pCurrent++ = 0xa0000000a0;
	*pCurrent++ = 0x19;
	*pCurrent++ = 0x100000000;
	*pCurrent++ = 0x4f;
	*pCurrent++ = 0x60;
	*pCurrent++ = 0x15;
	*pCurrent++ = 5;
	*pCurrent++ = 9;
	PostEffects_AddFilterCopy(pCurrent, g_pDofSrc, g_PostEffectsSrcW, g_PostEffectsSrcH, g_PostEffectsSrcW >> 6, peLog2(g_PostEffectsSrcW), peLog2(g_PostEffectsSrcH), g_pDofTex, 0x100, 0x100, 4, 0x98, 0x98, x2 + 0xa0, y2 + 0xa0, u1, v1, u2, v2);
	Size = (unsigned int)((char *)pCurrent - (char *)pInitial) >> 4;
	vu1_bufPtr[0] = Size | 0x10000000;
	vu1_bufPtr[1] = 0;
	vu1_bufPtr[2] = 0;
	vu1_bufPtr[3] = Size | 0x50000000;
	vu1_bufPtr += Size * 4 + 4;
}

GAME_SECTION(PostEffects_DofInitCreateB_new) void PostEffects_DofInitCreateB_new()
{
	unsigned long *pCurrent;

	g_DofCreateB_new[0] = 0x1000000000000005;
	g_DofCreateB_new[1] = 0xe;
	g_DofCreateB_new[3] = 0x3f;
	g_DofCreateB_new[4] = 0xa0000000a0;
	g_DofCreateB_new[5] = 0x19;
	g_DofCreateB_new[6] = 0x100000000;
	g_DofCreateB_new[7] = 0x4f;
	g_DofCreateB_new[8] = 0x60;
	g_DofCreateB_new[9] = 0x15;
	g_DofCreateB_new[10] = 5;
	g_DofCreateB_new[0xb] = 9;
	pCurrent = g_DofCreateB_new + 0xc;
	g_DofCreateB_new[2] = 0;
	PostEffects_Blur256(&pCurrent, g_pDofTex, g_pDofTemp1);
	PostEffects_Blur256(&pCurrent, g_pDofTex, g_pDofTemp1);
	g_DofCreateSizeB_new = (char *)pCurrent - (char *)g_DofCreateB_new;
}

GAME_SECTION(PostEffects_DofCreate_new) void PostEffects_DofCreate_new()
{
	int y2;
	int x2;

	PostEffects_DofCreateA_new();
	(*alVu1)[0] = g_DofCreateSizeB_new >> 4 | 0x30000000;
	(*alVu1)[1] = (unsigned int)g_DofCreateB_new;
	(*alVu1)[2] = 0;
	(*alVu1)[3] = g_DofCreateSizeB_new >> 4 | 0x50000000;
	alVu1 = alVu1 + 1;
	PostEffects_CreateFrameBufferAlphaFromDepth_imm();
	PostEffects_LoadPalToGs_imm(g_pDofPal, g_DofPalette[g_iDofPalette]);
	PostEffects_AddRemapAlpha_imm(g_pBloomSrc, g_PeInfo.m_ScreenW, g_PeInfo.m_ScreenH, g_PeInfo.m_Pane_x1 << 4,
		g_PeInfo.m_Pane_y1 << 4, g_PeInfo.m_Pane_x2 << 4, g_PeInfo.m_Pane_y2 << 4, 0xffff, g_pDofPal);
	PostEffects_AddPutToScreen_imm(g_pDofTex, 0x100, 0x100, false, true, 0x80, 0x808080, 0xffff);
	if (bTemp_ShowDestAlpha_2866) {
		VU1_addGSregister(0x47, 0x70000, false);
		VU1_addGSregister(1, 0x3f80000080808080, false);
		VU1_addGSregister(0x42, 0x8000000098, false);
		VU1_addGSregister(0x42, 0x8000000098, false);
		VU1_addGSregister(0, 0x146, false);
		x2 = g_PeInfo.m_PaneW * 0x10 + Scrn.ofs_x - 8;
		y2 = g_PeInfo.m_PaneH * 0x10 + Scrn.ofs_y - 8;
		VU1_addGSregister(5, (long)(Scrn.ofs_x - 8) | (long)(Scrn.ofs_y - 8) << 16 | 0xffff00000000, false);
		VU1_addGSregister(5, (long)x2 | (long)y2 << 16 | 0xffff00000000, false);
	}
}

int GetScreenFrustumIndex(int) __asm__("GetScreenFrustumIndex");
extern int screenMode __asm__("screenMode");
extern unsigned long g_FbCopyStripsHeader[] __asm__("D_3DD3B8");
extern unsigned long g_BackBufferCopy[] __asm__("D_20D280");
extern unsigned long g_BackBufferCopySmall[] __asm__("D_20DA80");
int g_BackBufferCopySize __asm__("D_220A24") GAME_GP_DATA = 0;
int g_BackBufferCopySmallSize __asm__("D_220A28") GAME_GP_DATA = 0;
int g_BackBufferTexW __asm__("g_BackBufferTexW") GAME_GP_DATA = 0;
int g_BackBufferTexH __asm__("g_BackBufferTexH") GAME_GP_DATA = 0;
int g_BackBufferTexW_log2 __asm__("g_BackBufferTexW_log2") GAME_GP_DATA = 0;
int g_BackBufferTexH_log2 __asm__("g_BackBufferTexH_log2") GAME_GP_DATA = 0;
GAME_SECTION(PostEffects_FbCopyInit) void PostEffects_FbCopyInit()
{
	int NumPanes = 1;
	int iStartFrustum;
	unsigned long *pInitial;
	unsigned long *pStrips;
	unsigned long *pBase;
	int cTex;
	switch (screenMode) {
	case 0: break;
	case 1: NumPanes = 2; break;
	case 2: NumPanes = 3; break;
	case 3: NumPanes = 4; break;
	}
	pInitial = (unsigned long *)0x70000000;
	iStartFrustum = GetScreenFrustumIndex(0);
	pStrips = pInitial;
	pBase = pInitial + 0x16;
	FastMemCopy(pInitial, g_FbCopyStripsHeader, 0xb0);
	pStrips += 0x16;
	for (cTex = 0; cTex < 2; cTex++) {
		int dw = 0;
		int dh = 0;
		unsigned long *pBuf = 0;
		int BufSize = 0;
		int *pSize = 0;
		int nStrips;
		unsigned long *pCurrent;
		int Size;
		int x2;
		int y2;
		int cPane;
		switch (cTex) {
		case 0:
			if (NumPanes == 1) {
				g_BackBufferTexW = 0x100;
				g_BackBufferTexH = 0x100;
				g_BackBufferTexW_log2 = 8;
				g_BackBufferTexH_log2 = 8;
			} else if (NumPanes == 2) {
				g_BackBufferTexW = 0x100;
				g_BackBufferTexH = 0x80;
				g_BackBufferTexW_log2 = 8;
				g_BackBufferTexH_log2 = 7;
			} else {
				g_BackBufferTexW = 0x80;
				g_BackBufferTexH = 0x80;
				g_BackBufferTexW_log2 = 7;
				g_BackBufferTexH_log2 = 7;
			}
			dw = g_BackBufferTexW;
			dh = g_BackBufferTexH;
			pBuf = g_BackBufferCopy;
			BufSize = 0x200;
			pSize = &g_BackBufferCopySize;
			break;
		case 1:
			dw = 0x40;
			dh = 0x40;
			pBuf = g_BackBufferCopySmall;
			BufSize = 0x200;
			pSize = &g_BackBufferCopySmallSize;
			break;
		}
		*(unsigned long *)0x70000020 = ((long)(dw - 1) << 16) | ((long)(dh - 1) << 48);
		nStrips = dw >> 5;
		pCurrent = pStrips + (nStrips * 4 + 2);
		*pCurrent++ = 0x1000000000008002UL;
		*pCurrent++ = 0xe;
		*pCurrent++ = 0;
		*pCurrent++ = 0x3f;
		*pCurrent++ = 0;
		*pCurrent++ = 0x45;
		Size = (int)pCurrent - (int)pInitial;
		*pSize = Size;
		x2 = dw << 4;
		y2 = dh << 4;
		for (cPane = 0; cPane < NumPanes; cPane++) {
			int u1;
			int v1;
			int u2;
			int v2;
			unsigned long *pTmpStrips;
			GetScreenFrustumCoords(iStartFrustum + cPane, u1, v1, u2, v2);
			pTmpStrips = pBase;
			PostEffects_AddStrips(pTmpStrips, 0, 0, u1 << 4, v1 << 4, x2, y2, u2 << 4, v2 << 4, 0);
			FastMemCopy(pBuf, pInitial, Size);
			pBuf += BufSize >> 3;
		}
	}
}

unsigned long PostEffects_GetFbTex(int) __asm__("PostEffects_GetFbTex");
extern int AlphaPalAdr __asm__("AlphaPalAdr");
extern int GSloc __asm__("GSloc");
extern unsigned long BackBufferTex __asm__("BackBufferTex");
extern unsigned long BackBufferTex64 __asm__("BackBufferTex64");
GAME_SECTION(PostEffects_GetFbTex) unsigned long PostEffects_GetFbTex(int Id_)
{
	bool bDoScreenCopy = false;
	unsigned int Tex_loc = 0;
	int TexW_d64 = 0;
	int TexFormat = 0;
	unsigned long *pTexCopyBase = 0;
	unsigned long Tex = 0;
	int BufSize = 0;
	int Size = 0;
	switch (Id_) {
	case -5:
		Tex = (long)(GSmem.zbuf >> 8) | 0x27020000L | 0x640000000L;
		break;
	case -8:
		{
			unsigned long tex = (long)(GSmem.draw >> 8) | 0x25b20000L;
			unsigned long clut = ((long)AlphaPalAdr << 37) | 0x640000000L;
			Tex = tex | clut | 0x2000000000000000L;
		}
		break;
	case -7:
		Tex = (long)(GSmem.display >> 8) | 0x24020000L | 0x640000000L;
		break;
	case -6:
		Tex = (long)(GSmem.draw >> 8) | 0x24020000L | 0x640000000L;
		break;
	case -2:
	case -1:
		if (BackBufferTex == 0) {
			Tex_loc = (GSloc + 0x1fff) & -0x2000;
			GSloc = Tex_loc + g_BackBufferTexW * g_BackBufferTexH * 2;
		} else if (Id_ == -1) {
			Tex = BackBufferTex;
			break;
		} else {
			Tex_loc = (int)(BackBufferTex & 0x3fff) << 8;
		}
		TexW_d64 = g_BackBufferTexW >> 6;
		TexFormat = 2;
		pTexCopyBase = g_BackBufferCopy;
		BufSize = 0x200;
		Size = g_BackBufferCopySize;
		BackBufferTex = (unsigned long)(Tex_loc >> 8) | ((long)TexW_d64 << 14) | ((long)TexFormat << 20) | ((long)g_BackBufferTexW_log2 << 26) | ((long)g_BackBufferTexH_log2 << 30) | 0x400000000L;
		Tex = BackBufferTex;
		bDoScreenCopy = true;
		break;
	case -4:
	case -3:
		if (BackBufferTex64 == 0) {
			Tex_loc = (GSloc + 0x1fff) & -0x2000;
			GSloc = Tex_loc + 0x2000;
		} else if (Id_ == -3) {
			Tex = BackBufferTex64;
			break;
		} else {
			Tex_loc = (int)(BackBufferTex64 & 0x3fff) << 8;
		}
		TexW_d64 = 1;
		TexFormat = 2;
		BackBufferTex64 = (unsigned long)(Tex_loc >> 8) | ((long)TexW_d64 << 14) | ((long)TexFormat << 20) | 0x598000000L;
		Tex = BackBufferTex64;
		pTexCopyBase = g_BackBufferCopySmall;
		BufSize = 0x200;
		Size = g_BackBufferCopySmallSize;
		bDoScreenCopy = true;
		break;
	}
	if (bDoScreenCopy) {
		unsigned long *pTexCopy;
		vu1_bufPtr[0] = 0x10000003;
		vu1_bufPtr[1] = 0;
		vu1_bufPtr[2] = 0;
		vu1_bufPtr[3] = 0x50000003;
		vu1_bufPtr += 4;
		pTexCopy = (unsigned long *)vu1_bufPtr;
		pTexCopy[0] = 0x1000000000008002UL;
		pTexCopy[1] = 0xe;
		pTexCopy[2] = (long)(GSmem.draw >> 8) | 0x24020000L | 0x240000000L;
		pTexCopy[3] = 7;
		pTexCopy[4] = (unsigned long)(Tex_loc >> 13) | ((long)TexW_d64 << 16) | ((long)TexFormat << 24);
		pTexCopy[5] = 0x4d;
		int Offset = g_ActiveDrawPane * BufSize;
		vu1_bufPtr += 12;
		vu1_bufPtr[0] = (Size >> 4) | 0x30000000;
		vu1_bufPtr[1] = (int)pTexCopyBase + Offset;
		vu1_bufPtr[2] = 0;
		vu1_bufPtr[3] = (Size >> 4) | 0x50000000;
		vu1_bufPtr += 4;
	}
	return Tex;
}

GAME_SECTION(PostEffects_RegisterEngineInit) void PostEffects_RegisterEngineInit()
{
	if (!g_RegEngResident) {
		VU1_addDataRef(regeng_mpg, regeng_mpg_tag[0]);
		g_RegEngResident = 1;
	}
	g_RegEngBase = 0;
	vu1_bufPtr[0] = 0x10000001;
	vu1_bufPtr[2] = 0x20000000;
	vu1_bufPtr[3] = 0xcfcfcfcf;
	vu1_bufPtr[4] = 0x1000404;
	vu1_bufPtr[5] = ((int)&regeng_vu_addr >> 3) | 0x14000000;
	vu1_bufPtr[6] = 0x3000000;
	vu1_bufPtr[7] = 0x2000000;
	vu1_bufPtr += 8;
}

GAME_SECTION(PostEffects_RegisterEngineCleanup) void PostEffects_RegisterEngineCleanup()
{
	vu1_bufPtr[0] = 0x10000000;
	vu1_bufPtr[2] = 0x20000000;
	vu1_bufPtr[3] = 0;
	vu1_bufPtr += 4;
}
