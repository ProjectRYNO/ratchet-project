// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf14
/* ComposeCameraMatrix uses vf13 and vf14 in the retail projection code. */
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "gameglobals.h"
#include "draw.h"
#include "hud.h"
#include "guber/RemoteHero.h"
#include "fonts.h"
#include "mathfunc_inline.h"
#include "camera.h"
#include "tables.h"
#include "water.h"
#include "tfragfunc.h"


struct RegisteredDrawRoutine_t {
	/* 0x00 */ void (*drawFunc)(moby *);
	/* 0x04 */ moby *pMoby;
	/* 0x08 */ RegisteredDrawRoutine_t *pNext;
	/* 0x0c */ RegisteredDrawRoutine_t *pTail;
};
extern int RegisteredDrawsCount __asm__("RegisteredDrawsCount");
extern void *pRegistered_PreDraws __asm__("pRegistered_PreDraws");
extern void *pRegistered_PostPreDraws __asm__("pRegistered_PostPreDraws");
extern void *pRegistered_MobyDraws __asm__("pRegistered_MobyDraws");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
extern void *pRegistered_FontDraws __asm__("pRegistered_FontDraws");
extern void *pRegistered_ScreenEffectDraws __asm__("pRegistered_ScreenEffectDraws");
extern RegisteredDrawRoutine_t RegisteredDrawRoutines[] __asm__("RegisteredDrawRoutines");
extern FrustumDef SpecialFrustums[] __asm__("D_3D74B0");
extern FrustumDef *WideScreenFrustumMap[] __asm__("D_3D7690");
extern unsigned char SettingsWide[] __asm__("D_171DEB");
unsigned char EffectDrawInProgress __asm__("EffectDrawInProgress") GAME_GP_DATA = 0;
void CleanRegisteredDraws() __asm__("CleanRegisteredDraws");
FrustumDef *GetFrustumDef(int) __asm__("GetFrustumDef");
void RegisterDrawFunction(void *&, void (*)(moby *), MobyInstance *) __asm__("RegisterDrawFunction");
void ExecuteDrawFunctions(void *&) __asm__("ExecuteDrawFunctions");



unsigned char ScreenColorEffectEnabled __asm__("D_21EB34") GAME_GP_DATA = 0;
unsigned char ScreenInsertCycEnabled __asm__("D_21EB40") GAME_GP_DATA = 0;
unsigned char ScreenInsertBkgEnabled __asm__("D_21EB50") GAME_GP_DATA = 0;
extern int OcclUpdate __asm__("OcclUpdate");
extern char OcclVisibility[0x80] __asm__("OcclVisibility");
extern int LameShadowCnt __asm__("LameShadowCnt");
extern int LetterBoxOn __asm__("LetterBoxOn");
extern int LetterBoxPixels __asm__("LetterBoxPixels");
extern int OcclMode __asm__("OcclMode");
struct WaterTile;
struct WaterTileBox;
extern WaterTile *WaterTiles __asm__("WaterTiles");
extern WaterTileBox *WaterTileBoxes __asm__("WaterTileBoxes");
extern int WaterTileCnt __asm__("WaterTileCnt");
extern int WaterPlaneActive __asm__("WaterPlaneActive");
struct DisplayEnv {
	/* 0x00 */ unsigned long smode2;
	/* 0x08 */ unsigned long dispfb;
	/* 0x10 */ unsigned long display;
	/* 0x18 */ unsigned long bgcolor;
};
extern DisplayEnv aaBuffDisp __asm__("aaBuffDisp");
extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern float ScreenFade[4] __asm__("ScreenFade");
void BuildOcclVisibility() __asm__("BuildOcclVisibility");
void DrawIOPInfo() __asm__("DrawIOPInfo");
void UpdateOcclusion() __asm__("UpdateOcclusion");
void ResetDrawGlobals() __asm__("ResetDrawGlobals");
void ResetGsRegistersPr() __asm__("ResetGsRegistersPr");
void GetScreenFrustumScales(int, float &, float &) __asm__("GetScreenFrustumScales");
unsigned long ConstructEffectTex0(int, int, int, int, int) __asm__("ConstructEffectTex0");
bool Screen_FadeOut(float) __asm__("Screen_FadeOut");
#define GS_REG(a) (*(volatile unsigned long *)(a))

typedef unsigned int alQword[4];
extern alQword *vu1_bufPtr __asm__("vu1_bufPtr");
extern int GSloc __asm__("GSloc");
extern char FastPalTrns_4[] __asm__("FastPalTrns_4");
extern char FastPalTrns_8[] __asm__("FastPalTrns_8");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
void ZAddGSRegister(void *, unsigned int, unsigned long, int) __asm__("ZAddGSRegister");
extern char gif_clear_screen[] __asm__("gif_clear_screen");
void VU1_texFlush() __asm__("VU1_texFlush");
char *ParseOcclGrid(int, int, int) __asm__("ParseOcclGrid");
char *GetOcclGridFromPair(int, int, int, int, int, int, float) __asm__("GetOcclGridFromPair");
int LoadPalToGs(void *, int) __asm__("LoadPalToGs");
extern SCRN Scrn __asm__("Scrn");
void DrawScreenGQuad(long *, int *) __asm__("DrawScreenGQuad");
void DrawScreenGQuad2(int, int, int, int, int, int *) __asm__("DrawScreenGQuad___dupe2");
extern unsigned int *OcclGrid __asm__("OcclGrid");
extern int screenMode __asm__("screenMode");
extern fsAABuff aaBuff __asm__("aaBuff");
int GetScreenFrustumIndex(int) __asm__("GetScreenFrustumIndex");
void GetScreenFrustumCoords(int, int &, int &, int &, int &) __asm__("GetScreenFrustumCoords");
extern ViewContext VC __asm__("VC");
extern unsigned char LevelFogR __asm__("LevelFogR");
extern unsigned char LevelFogG __asm__("LevelFogG");
extern unsigned char LevelFogB __asm__("LevelFogB");
extern float LevelFogNearDist __asm__("LevelFogNearDist");
extern float LevelFogFarDist __asm__("LevelFogFarDist");
extern float LevelFogNearIntensity __asm__("LevelFogNearIntensity");
extern float LevelFogFarIntensity __asm__("LevelFogFarIntensity");
extern int LevelFogMode __asm__("LevelFogMode");
extern unsigned char WaterFogR __asm__("WaterFogR");
extern unsigned char WaterFogG __asm__("WaterFogG");
extern unsigned char WaterFogB __asm__("WaterFogB");
extern float WaterFogNearDist __asm__("WaterFogNearDist");
extern float WaterFogFarDist __asm__("WaterFogFarDist");
extern float WaterFogNearIntensity __asm__("WaterFogNearIntensity");
extern float WaterFogFarIntensity __asm__("WaterFogFarIntensity");
extern int PartClipDist __asm__("PartClipDist");
void UpdateViewContext() __asm__("UpdateViewContext");
/* RenderConsts1.x (proto tables.h: vec4a RenderConsts1); a store through the vec4a schedules the fog math differently from retail */
extern float RenderConsts1X __asm__("D_2202B0");
extern int gameMode __asm__("gameMode");
/* FastFrustum[4..7] (proto draw.h: vec4 FastFrustum[8]); retail addresses this half directly */
extern vec4 FastFrustumClip[4] __asm__("D_237500");
float FastArcTan(float, float) __asm__("FastArcTan");
void UpdateFog(int) __asm__("UpdateFog");
extern alQword *gif_page_markerA __asm__("gif_page_markerA");
extern alQword *gif_page_markerB __asm__("gif_page_markerB");
extern int GSbase __asm__("GSbase");
extern int GifLoadCnt __asm__("GifLoadCnt");
extern int EffectTexCnt __asm__("EffectTexCnt");
extern EffectTex EffectTexs[128] __asm__("EffectTexs");
unsigned long BackBufferTex __asm__("BackBufferTex") GAME_GP_DATA = 0;
unsigned long BackBufferTex64 __asm__("BackBufferTex64") GAME_GP_DATA = 0;
int AlphaPalAdr __asm__("AlphaPalAdr") GAME_GP_DATA = 0;
extern hudGlobals Hud __asm__("Hud");
extern GSMEM GSmem __asm__("GSmem");
void FontForceInitialize() __asm__("FontForceInitialize");
void BuildGifTextureDma() __asm__("BuildGifTextureDma");
void SetupGifPaging(int) __asm__("SetupGifPaging");
void DoGifPaging() __asm__("DoGifPaging");
extern char FastTexTrns[] __asm__("FastTexTrns");
int LoadTexToGs(void *, int, int, int) __asm__("LoadTexToGs");

void DrawRectOverlay(int, int, int, int, unsigned long) __asm__("DrawRectOverlay");
void DrawTextShadow(int, int, int, int, int, int) __asm__("DrawTextShadow");
extern GifLoad GifLoads[64] __asm__("GifLoads");
extern char *EffectTexBase __asm__("EffectTexBase");
extern int g_BloomTexOffset __asm__("g_BloomTexOffset");
unsigned long PostEffects_GetFbTex(int) __asm__("PostEffects_GetFbTex");
unsigned long GetEffectTex(int, int) __asm__("GetEffectTex");
extern char reset_gs_regs_fixed[] __asm__("reset_gs_regs_fixed");
extern u64 reset_gs_regs_draw[] __asm__("reset_gs_regs_draw");
extern unsigned long reset_gs_regs_scis[] __asm__("reset_gs_regs_scis");
void VU1_addGSregister(unsigned int, unsigned long, bool) __asm__("VU1_addGSregister");
void ResetGsRegisters() __asm__("ResetGsRegisters");
extern SceneDef Scene __asm__("Scene");
extern int g_easyAbort __asm__("g_easyAbort");
extern int g_CurrentFontName __asm__("g_CurrentFontName");
float FastCos(float) __asm__("FastCos");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
void FontSet(int) __asm__("FontSet");
char *msg_string(int) __asm__("msg_string");
void FontPrint(float, float, unsigned long, char *, int, float, float, int, bool, unsigned long, float, float) __asm__("FontPrint");
void SetFontWindow(FontWindow *window, int win_top, int win_bot, int win_left, int win_right, int text_x, int text_y, int line_spacing, int flags) __asm__("SetFontWindow");
void FontPrintWindowSmall(FontWindow *, unsigned long, char *, int) __asm__("FontPrintWindowSmall");
void FontPrintSmall(int, int, unsigned long, char *, int) __asm__("FontPrintSmall");
int FontPrintCenterSmall(int, int, unsigned long, char *, int) __asm__("FontPrintCenterSmall");
extern "C" unsigned int strlen(const char *);
void DrawSubtitles() __asm__("DrawSubtitles");
void DrawLogoAndStart() __asm__("DrawLogoAndStart");

struct FXRegistryDraw {
	void ZUpdateRegisterValue(unsigned int, unsigned long) __asm__("ZUpdateRegisterValue");
};
extern FXRegistryDraw FXRegDraw __asm__("FXReg");
bool DrawSpriteFont(float, float, float, float, int, int, int, int, unsigned long, unsigned long, int) __asm__("DrawSpriteFont");












extern s128 GIFtag_PrimGquad __asm__("GIFtag_PrimGquad");

extern s128 GIFtag_PrimRgba __asm__("GIFtag_PrimRgba");
extern s128 GIFtag_Vert __asm__("GIFtag_Vert");
extern s128 GIFtag_PrimSprite __asm__("GIFtag_PrimSprite");
void DrawSprite(float, float, float, float, int, int, int, int, unsigned long, unsigned long) __asm__("DrawSprite___dupe2");

bool DrawSpriteFontGouraud(float sc_x, float sc_y, float sc_w, float sc_h, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long *rgba, unsigned long tex0, int one_to_one) __asm__("DrawSpriteFontGouraud");
bool DrawSpriteFontWithShadow(float sc_x, float sc_y, float sc_w, float sc_h, float shd_x, float shd_y, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long rgba, unsigned long shd_rgba, unsigned long tex0, int one_to_one) __asm__("DrawSpriteFontWithShadow");

GAME_SECTION(DrawIOPInfo) void DrawIOPInfo()
{
}

JUNK_ASM(func_00446C78,
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

static inline s128 uvClearXyz()
{
	s128 zero;
	__asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
	return zero;
}
static inline s128 uvRotate(s128 v)
{
	s128 r;
	__asm__("vmr32.xyzw %0, %1" : "=j"(r) : "j"(v));
	return r;
}
static inline s128 uvSetW(s128 v, s128 other)
{
	__asm__("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}
static inline s128 uvWConst(u16 high)
{
	u64 zw;
	u32 bits;
	s128 v;
	__asm__("lui %0, %2\n\tdsll32 %1, %0, 0" : "=r"(bits), "=r"(zw) : "i"((u32)high));
	__asm__("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}
static inline void uvStoreAxis(s128 *p)
{
	__asm__("sqc2 $vf0, %0" : "=m"(*p));
}
#define uvTurnRow(out, v, x, y, z, w, acc) { s128 r_; __asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); __asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(v)); __asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(v)); out = r_; }
static inline s128 uvMul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}
static inline s128 uvAddXyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 uvNegXyz(s128 v)
{
	__asm__("vsub.xyz %0, $vf0, %0" : "+j"(v));
	return v;
}
static inline s128 uvScaleXyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}
static inline s128 uvFloatX(float value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}
static inline s128 uvLoadX(float &value)
{
	s128 x;
	__asm__("lw %0, %1" : "=r"(x) : "m"(value));
	return x;
}
static inline s128 uvConstX(int word)
{
	s128 x;
	__asm__("li %0, %1" : "=r"(x) : "i"(word));
	return x;
}
static inline u64 uvPairConst(int loWord, int hiWord)
{
	u64 pair;
	int hi, lo;
	__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" : "=r"(hi), "=r"(lo), "=r"(pair) : "i"(hiWord), "i"(loWord));
	return pair;
}
static inline s128 uvLoadPair(float &lo, float &hi)
{
	s128 pair;
	int h, l;
	__asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2" : "=r"(pair), "=&r"(h), "=&r"(l) : "m"(lo), "m"(hi));
	return pair;
}
static inline s128 uvQuadFloats(float lo, float hi)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}
static inline s128 uvJoin(s128 xy, u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}
static inline float uvVecX(s128 v)
{
	float r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}
static inline float uvVecY(s128 v)
{
	float r;
	s128 t;
	__asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v));
	return r;
}
static inline void uvScaleRows(s128 *out, const s128 *m, s128 scale)
{
	out[0] = uvMul(m[0], scale);
	out[1] = uvMul(m[1], scale);
	out[2] = uvMul(m[2], scale);
	out[3] = uvMul(m[3], scale);
}
static inline void uvTransformRows(s128 *out, const s128 *a, const s128 *b)
{
	s128 x, y, z, w, r0, r1, r2, r3;
	int acc;

	x = b[0];
	y = b[1];
	z = b[2];
	w = b[3];
	r0 = a[0];
	r1 = a[1];
	r2 = a[2];
	r3 = a[3];
	uvTurnRow(out[0], r0, x, y, z, w, acc);
	uvTurnRow(out[1], r1, x, y, z, w, acc);
	uvTurnRow(out[2], r2, x, y, z, w, acc);
	uvTurnRow(out[3], r3, x, y, z, w, acc);
}
static inline void uvMoveRows(s128 *m, s128 move)
{
	m[0] = uvAddXyz(m[0], uvScaleXyz(move, uvFloatX(((float *)&m[0])[3])));
	m[1] = uvAddXyz(m[1], uvScaleXyz(move, uvLoadX(((float *)&m[1])[3])));
	m[2] = uvAddXyz(m[2], uvScaleXyz(move, uvLoadX(((float *)&m[2])[3])));
	m[3] = uvAddXyz(m[3], uvScaleXyz(move, uvLoadX(((float *)&m[3])[3])));
}
static inline void uvScaleUniform(s128 *m)
{
	s128 base[1], zero;

	zero = uvClearXyz();
	base[0] = zero;
	m[2] = uvRotate(uvSetW(zero, uvWConst(0x4480)));
	m[1] = uvRotate(m[2]);
	m[0] = uvRotate(m[1]);
	uvStoreAxis(&m[3]);
}
/* retail reaches Scrn.vHalfSize and Scrn.vOneOverSize through their own label at Scrn + 0x30 */
extern vec4 ScrnTransform[2] __asm__("D_1D3F70");
/* the camera matrix rows sit 0x100 bytes before the Camera label; the screen matrix is written at Camera + 0x50 */
extern s128 uvCameraRows[] __asm__("Camera");
void SetupUVMatrix() __asm__("SetupUVMatrix");
GAME_SECTION(SetupUVMatrix) void SetupUVMatrix()
{
	s128 m[4];
	s128 middle, size;
	u64 zwPair;

	uvScaleUniform(m);
	m[3] = uvScaleXyz(uvNegXyz(uvCameraRows[0]), uvConstX(0x44800000));
	((float *)&m[3])[3] = 1.0f;
	uvTransformRows(m, m, uvCameraRows - 16);
	zwPair = uvPairConst(0, 0x3f800000);
	uvScaleRows(m, m, uvJoin(uvLoadPair(VC.fog0, VC.fog0), zwPair));
	middle = ScrnTransform[0].v;
	uvMoveRows(m, uvJoin(uvQuadFloats(uvVecX(middle), uvVecY(middle)), uvPairConst(0, 0)));
	size = ScrnTransform[1].v;
	uvScaleRows(&uvCameraRows[5], m, uvJoin(uvQuadFloats(uvVecX(size), uvVecY(size)), zwPair));
}

#ifndef GAME_DRAFT_COMPOSE_CAMERA_MATRIX
INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", ComposeCameraMatrix);
#else
extern volatile s32 D_21EB78[];
extern unsigned char CheatsActivated[8] __asm__("CheatsActivated");
extern CAMERA CameraState __asm__("D_229A80");
extern vec4 FastFrustum[8];
void ComposeCameraMatrix() __asm__("ComposeCameraMatrix");

static inline float cameraW(s128 v) { return vecYFloat(wordsJoinHighFree(v, v)); }

/* Not byte-exact yet: 223 instruction words differ (matrix scheduling, register allocation and spills). */
GAME_SECTION(ComposeCameraMatrix)
void ComposeCameraMatrix()
{
	vec4f basis[3];
	s32 acc;
	if (CheatsActivated[1]) {
		mtx3 &u = CameraState.uMtx;
		s128 x = u.m_v0.v, z = u.m_v2.v;
		VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(x), "j"(z));
		VU0_OP("vopmsub.xyz %0, %0, %1" : "+j"(z) : "j"(x), "l"(acc));
		u.m_v1.v = z;
	}
	{
		/* Convert the camera basis to the render coordinate system. */
		__builtin_memcpy(basis, &CameraState.uMtx, sizeof(basis));
		{
			mtx4 &r = CameraState.rMtx;
			const mtx4 &f = VC.fMtx;
			const mtx4 &nf = VC.nfMtx;
			const mtx4 &h = VC.hMtx;
			{
				register s128 unit __asm__("vf0");
				*(volatile s128 *)&r.m_v3.v = unit;
			}
			{
				{
					float x = -basis[1].x;
					float y = -basis[2].x;
					s32 w = D_21EB78[0];
					s32 t;
					__builtin_memcpy(&t, &basis[0].x, sizeof(t));
					register s128 zw __asm__("$3");
					zw = wordsMergeLowFree(w, t);
					s32 xb = floatBits(x);
					s32 yb = floatBits(y);
					s128 xy;
					xy = wordsMergeLowFree(yb, xb);
					s128 bits;
					bits = WORDS_JOIN_XY_ZW(xy, zw);
					register s128 row __asm__("vf4");
					VU0_OP("qmtc2.ni %1,%0" : "=j"(row) : "r"(bits));
					r.m_v0.v = row;
				}
				{
					float x = -basis[1].y;
					register float y __asm__("$f1") = -basis[2].y;
					float side = basis[0].y;
					s32 w = 0;
					s32 t = floatBits(side);
					s32 xb = floatBits(x);
					register s32 yb __asm__("$2");
					FLOAT_BITS_REG(yb, y);
					s128 xy;
					xy = wordsMergeLowFree(yb, xb);
					register s128 zw __asm__("$2");
					zw = wordsMergeLowFree(w, t);
					s128 bits;
					bits = WORDS_JOIN_XY_ZW(xy, zw);
					register s128 row __asm__("vf3");
					VU0_OP("qmtc2.ni %1,%0" : "=j"(row) : "r"(bits));
					r.m_v1.v = row;
				}
				{
					float x = -basis[1].z;
					float y = -basis[2].z;
					float side = basis[0].z;
					s32 w = 0;
					s32 t = floatBits(side);
					register s32 xb __asm__("$14");
					FLOAT_BITS_REG(xb, x);
					register s32 yb __asm__("$2");
					FLOAT_BITS_REG(yb, y);
					register s128 xy __asm__("$3");
					xy = wordsMergeLowFree(yb, xb);
					register s128 zw __asm__("$2");
					zw = wordsMergeLowFree(w, t);
					register s128 bits __asm__("$14");
					bits = WORDS_JOIN_XY_ZW(xy, zw);
					register s128 row __asm__("vf2");
					VU0_OP("qmtc2.ni %1,%0" : "=j"(row) : "r"(bits));
					r.m_v2.v = row;
				}
				{
					register mtx4 *dst __asm__("$8") = &CameraState.fMtx;
					s128 bx = f.m_v0.v;
					register s128 by __asm__("vf8") = f.m_v1.v;
					register s128 bz __asm__("vf6") = f.m_v2.v;
					register s128 bw __asm__("vf5") = f.m_v3.v;
					s128 a0 = r.m_v0.v;
					s128 a1 = r.m_v1.v;
					register s128 a2 __asm__("vf2") = r.m_v2.v;
					register s128 a3 __asm__("vf1") = r.m_v3.v;
					register s128 o0 __asm__("vf14");
					uvTurnRow(o0, a0, bx, by, bz, bw, acc);
					s128 o1;
					uvTurnRow(o1, a1, bx, by, bz, bw, acc);
					register s128 o2 __asm__("vf10");
					uvTurnRow(o2, a2, bx, by, bz, bw, acc);
					s128 o3;
					uvTurnRow(o3, a3, bx, by, bz, bw, acc);
					dst->m_v0.v = o0;
					dst->m_v1.v = o1;
					dst->m_v2.v = o2;
					dst->m_v3.v = o3;
				}
				/* Apply the viewport offset in homogeneous coordinates. */
				mtx4 &out = CameraState.nfMtx;
				register s128 a __asm__("vf12") = nf.m_v0.v;
				s128 b = nf.m_v1.v;
				register s128 c __asm__("vf9") = nf.m_v2.v;
				s128 d = nf.m_v3.v;
				register s128 ra0 __asm__("vf4") = r.m_v0.v;
				register s128 ra1 __asm__("vf3") = r.m_v1.v;
				register s128 ra2 __asm__("vf2") = r.m_v2.v;
				s128 ra3 = r.m_v3.v;
				vec4 p[1];
				uvTurnRow(p[0].v, ra0, a, b, c, d, acc);
				s128 q;
				uvTurnRow(q, ra1, a, b, c, d, acc);
				s128 s;
				uvTurnRow(s, ra2, a, b, c, d, acc);
				s128 t;
				uvTurnRow(t, ra3, a, b, c, d, acc);
				out.m_v0.v = p[0].v;
				out.m_v1.v = q;
				out.m_v2.v = s;
				out.m_v3.v = t;
				{
					vec4 step[1];
					step[0] = VC.hvdf;
					s128 scale = vecFromFloatFree(vecWFloatMemory(p[0].v));
					step[0].v = vecScale3Free(step[0].v, scale);
					p[0].v = vecAdd3Free(p[0].v, step[0].v);
				}
				{
					vec4 step[1];
					step[0].v = vecCopyFree(VC.hvdf.v);
					s128 scale = vecFromFloatFree(vecWFloatMemory(q));
					step[0].v = vecScale3Free(step[0].v, scale);
					q = vecAdd3Free(q, step[0].v);
				}
				{
					s128 shift = vecCopyFree(VC.hvdf.v);
					s128 scale = vecFromFloatFree(cameraW(s));
					shift = vecScale3Free(shift, scale);
					s = vecAdd3Free(s, shift);
				}
				{
					s128 shift = vecCopyFree(VC.hvdf.v);
					s128 scale = vecFromFloatFree(cameraW(t));
					shift = vecScale3Free(shift, scale);
					t = vecAdd3Free(t, shift);
				}
				out.m_v0.v = p[0].v;
				out.m_v1.v = vecToGprFree(q);
				out.m_v2.v = vecToGprFree(s);
				out.m_v3.v = vecToGprFree(t);
				{
					/* Build both the normal and guard-band projections. */
					mtx4 &hs = CameraState.hsMtx;

					mtx4 &clip = CameraState.hMtx;
					s128 gy;
					register s128 x __asm__("vf10") = h.m_v0.v;
					register s128 y __asm__("vf11") = h.m_v1.v;
					s128 z = h.m_v2.v;
					s128 w = h.m_v3.v;
					register s128 a __asm__("vf4") = r.m_v0.v;
					register s128 b __asm__("vf3") = r.m_v1.v;
					register s128 c __asm__("vf2") = r.m_v2.v;
					register s128 d __asm__("vf1") = r.m_v3.v;
					s128 temp[2];
					uvTurnRow(temp[0], a, x, y, z, w, acc);
					uvTurnRow(temp[1], b, x, y, z, w, acc);
					uvTurnRow(q, c, x, y, z, w, acc);
					uvTurnRow(clip.m_v3.v, d, x, y, z, w, acc);
					hs.m_v0.v = vecScale3Free(x, vecFromFloatFree(VC.guard.x));
					gy = vecScale3Free(vecCopyFree(y), vecFromFloatFree(VC.guard.y));
					hs.m_v1.v = gy;
					vecStore(hs.m_v2.v, z);
					hs.m_v3.v = w;
					{
						vec4 guardRow[1];
						s128 gx = hs.m_v0.v;
						uvTurnRow(guardRow[0].v, a, gx, gy, z, w, acc);
						hs.m_v0.v = guardRow[0].v;
						uvTurnRow(guardRow[0].v, b, gx, gy, z, w, acc);
						hs.m_v1.v = guardRow[0].v;
						uvTurnRow(guardRow[0].v, c, gx, gy, z, w, acc);
						hs.m_v2.v = guardRow[0].v;
						uvTurnRow(guardRow[0].v, d, gx, gy, z, w, acc);
						hs.m_v3.v = guardRow[0].v;
					}
					clip.m_v0.v = temp[0];
					vecStore(clip.m_v1.v, temp[1]);
					clip.m_v2.v = q;
					{
						FastFrustum[0].v = r.m_v0.v;
						FastFrustum[1].v = vecLoadFree(r.m_v1.v);
						s128 finalPos =
							vecCopyWFree(vecScale3Free(vecCopyFree(CameraState.pos.v), vecFromBitsFree(0x44800000)),
										 WORDS_JOIN_XY_ZW(0, (u64)0x4480 << 48));
						register s128 bits __asm__("$4") = finalPos;
						vecStore(FastFrustum[2].v, r.m_v2.v);
						FastFrustum[3].v = bits;
						SetupUVMatrix();
					}
				}
			}
		}
	}
}
#endif // GAME_DRAFT_COMPOSE_CAMERA_MATRIX

GAME_SECTION(UpdateFog) void UpdateFog(int cameraIndex)
{
	if ((GameCamera + cameraIndex)->CamUnderWater != 0) {
		VC.fogR = WaterFogR;
		VC.fogG = WaterFogG;
		VC.fogB = WaterFogB;
		VC.fogNearDist = WaterFogNearDist;
		VC.fogFarDist = WaterFogFarDist;
		VC.fogNearIntensity = WaterFogNearIntensity;
		VC.fogFarIntensity = WaterFogFarIntensity;
		PartClipDist = 0x40000;
	} else {
		VC.fogR = LevelFogR;
		VC.fogG = LevelFogG;
		VC.fogB = LevelFogB;
		VC.fogNearDist = LevelFogNearDist;
		VC.fogFarDist = LevelFogFarDist;
		VC.fogNearIntensity = LevelFogNearIntensity;
		VC.fogFarIntensity = LevelFogFarIntensity;
		PartClipDist = 0x7d0000;
	}
	UpdateViewContext();
	LevelFogMode = 0;
}

GAME_SECTION(ParseOcclGrid) char *ParseOcclGrid(int x, int y, int z)
{
	char *pgrid;
	unsigned short *p;
	int rz;
	int ry;
	int rx;
	pgrid = (char *)OcclGrid + OcclGrid[0];
	p = (unsigned short *)(OcclGrid + 1);
	rz = z - p[0];
	if (rz < 0 || rz >= p[1] || p[rz + 2] == 0) return 0;
	p = (unsigned short *)((char *)OcclGrid + p[rz + 2] * 4);
	ry = y - p[0];
	if (ry < 0 || ry >= p[1]) return 0;
	if (p[ry + 2] == 0) return 0;
	p = (unsigned short *)((char *)OcclGrid + p[ry + 2] * 4);
	rx = x - p[0];
	if (rx < 0 || rx >= p[1]) return 0;
	if (p[rx + 2] == 0xffff) return 0;
	return pgrid + p[rx + 2] * 0x80;
}

GAME_SECTION(GetOcclGridFromPair) char *GetOcclGridFromPair(int x0, int y0, int z0, int x1, int y1, int z1, float interp)
{
	char *pgrid;
	int x, y, z;

	if (interp < 0.5f) {
		if ((pgrid = ParseOcclGrid(x0, y0, z0)) != 0) {
			return pgrid;
		}
		x = x1;
		y = y1;
		z = z1;
	} else {
		if ((pgrid = ParseOcclGrid(x1, y1, z1)) != 0) {
			return pgrid;
		}
		x = x0;
		y = y0;
		z = z0;
	}
	return ParseOcclGrid(x, y, z);
}

extern int OcclInvalidGrid __asm__("OcclInvalidGrid");
/* OcclPreviousGrid follows OcclInvalidGrid; retail reaches it as OcclInvalidGrid + 4 */
extern char *OcclGridState[5] __asm__("OcclInvalidGrid");
#define OcclPreviousGrid (&OcclGridState[1])
/* OcclVisibilityMerged follows OcclVisibility; retail reaches it as OcclVisibility + 0x80 */
extern char OcclVisibilityAll[5][0x80] __asm__("OcclVisibility");
#define OcclVisibilityMerged (&OcclVisibilityAll[1])
/* OcclOct lives at SkinVertexCache + 8 (no symbol of its own) */
extern float *SkinVertexCacheWord __asm__("SkinVertexCache");
#define OcclOct ((&SkinVertexCacheWord)[2])
extern int gCurrentCameraIndex __asm__("gCurrentCameraIndex");
void FastMemCopy16(void *, void *, int) __asm__("FastMemCopy16");
void FastMemZero16(void *, int) __asm__("FastMemZero16");
void FastMemOr16(void *, void *, void *, int) __asm__("FastMemOr16");
/* Not byte-exact yet: 2 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(BuildOcclVisibility) void BuildOcclVisibility()
{
	vec4f fCamPos;
	int x;
	int y;
	int z;
	char *pgrid;
	char *grid_x;
	char *grid_y;
	char *grid_z;
	int index;
	*(s128 *)&fCamPos = Camera.pos.v;
	x = (int)(fCamPos.x * 0.25f);
	y = (int)(fCamPos.y * 0.25f);
	z = (int)(fCamPos.z * 0.25f);
	pgrid = ParseOcclGrid(x, y, z);
	if (pgrid) {
		OcclInvalidGrid = 0;
		FastMemCopy16(OcclVisibility, pgrid, 0x80);
		index = gCurrentCameraIndex;
		OcclPreviousGrid[index] = pgrid;
		goto done;
	}
	OcclInvalidGrid = 1;
	if (OcclMode == 0) {
		grid_x = GetOcclGridFromPair(x - 1, y, z, x + 1, y, z, fCamPos.x * 0.25f - (float)x);
		grid_y = GetOcclGridFromPair(x, y - 1, z, x, y + 1, z, fCamPos.y * 0.25f - (float)y);
		grid_z = GetOcclGridFromPair(x, y, z - 1, x, y, z + 1, fCamPos.z * 0.25f - (float)z);
		if (grid_x || grid_y || grid_z) {
			FastMemZero16(OcclVisibilityMerged[gCurrentCameraIndex], 0x80);
			if (grid_x) FastMemOr16(OcclVisibilityMerged[gCurrentCameraIndex], OcclVisibilityMerged[gCurrentCameraIndex], grid_x, 0x80);
			if (grid_y) FastMemOr16(OcclVisibilityMerged[gCurrentCameraIndex], OcclVisibilityMerged[gCurrentCameraIndex], grid_y, 0x80);
			if (grid_z) FastMemOr16(OcclVisibilityMerged[gCurrentCameraIndex], OcclVisibilityMerged[gCurrentCameraIndex], grid_z, 0x80);
			pgrid = OcclVisibilityMerged[gCurrentCameraIndex];
			index = gCurrentCameraIndex;
			OcclPreviousGrid[index] = pgrid;
			FastMemCopy16(OcclVisibility, pgrid, 0x80);
		}
	}
	if (!pgrid) {
		switch (OcclMode) {
		case 2:
			if (OcclOct) {
				float *oct = OcclOct;
				int ix = fCamPos.x - oct[0] > 0.0f;
				int iy = fCamPos.y - oct[1] > 0.0f;
				int iz = fCamPos.z - oct[2] > 0.0f;
				FastMemCopy16(OcclVisibility, (char *)oct + ((iz + iy * 2 + ix * 4) * 0x80 + 0x10), 0x80);
				break;
			}
		case 0:
			index = gCurrentCameraIndex;
			if (OcclPreviousGrid[index]) {
				FastMemCopy16(OcclVisibility, OcclPreviousGrid[index], 0x80);
				break;
			}
		case 1:
			FastMemSet(OcclVisibility, -1, 0x80);
			break;
		case 3:
		case 4:
			index = gCurrentCameraIndex;
			if (OcclPreviousGrid[index]) {
				FastMemCopy16(OcclVisibility, OcclPreviousGrid[index], 0x80);
			} else {
				FastMemSet(OcclVisibility, -1, 0x80);
			}
			break;
		}
	}
done:
	OcclVisibility[0x7f] |= 0x80;
}

GAME_SECTION(UpdateOcclusion) void UpdateOcclusion()
{
	if (OcclUpdate == 0) {
		FastMemSet(OcclVisibility, -1, 0x80);
	} else if (OcclUpdate == 2) {
		BuildOcclVisibility();
	}
}

void CalcAdditionalScrnInfo() __asm__("CalcAdditionalScrnInfo");
/* Not byte-exact yet: 24 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CalcAdditionalScrnInfo) void CalcAdditionalScrnInfo()
{
	int z1, z2;
	MMI_OP("li %0, 0" : "=r"(z1));
	MMI_OP("li %0, 0" : "=r"(z2));
	s128 _zw = wordsMergeLowFree(z1, z2);
	Scrn.oneOverSize_x = 1.0f / (float)Scrn.size_x;
	Scrn.oneOverSize_y = 1.0f / (float)Scrn.size_y;
	Scrn.vOneOverSize.v = wordsJoinLowFree(_zw, wordsMergeLowFree(Scrn.oneOverSize_y, Scrn.oneOverSize_x));
	Scrn.vHalfSize.v = wordsJoinLowFree(_zw, wordsMergeLowFree((float)Scrn.size_y * 0.5f, (float)Scrn.size_x * 0.5f));
}

struct ivcVec {
	s128 v;
	inline ivcVec(float x, float y, float z, float w)
	{
		int _tmp1 = *(int *)&x;
		int _tmp2 = *(int *)&y;
		int _tmp3 = *(int *)&z;
		int _tmp4 = *(int *)&w;
		s128 _xy = wordsMergeLowNew(_tmp2, _tmp1);
		s128 _zw = wordsMergeLowNew(_tmp4, _tmp3);
		v = wordsJoinLowFree(_zw, _xy);
	}
};
static inline s128 ivcCopyXy(s128 v, s128 other)
{
	VU0_OP("vmove.xy %0, %1" : "+j"(v) : "j"(other));
	return v;
}
void InitViewContext() __asm__("InitViewContext");
/* Not byte-exact yet: 73 instruction words differ from retail (retail rematerializes the hvdf float constants in GPRs without CSE, scheduled among the view-context stores). */
GAME_SECTION(InitViewContext) void InitViewContext()
{
	Scrn.center_y = aaBuff.drawH >> 1;
	Scrn.center_x = aaBuff.drawW >> 1;
	Scrn.size_x = aaBuff.drawW;
	Scrn.ofs_y = (0x800 - Scrn.center_y) * 16;
	Scrn.ofs_x = (0x800 - Scrn.center_x) * 16;
	Scrn.lim_x = (Scrn.center_x + 0x800) * 16;
	Scrn.lim_y = (Scrn.center_y + 0x800) * 16;
	Scrn.size_y = aaBuff.drawH;
	CalcAdditionalScrnInfo();
	ivcVec hv(2048.0f, 2048.0f, 0.0f, 0.0f);
	VC.hvdf.v = ivcCopyXy(VC.hvdf.v, vecFromBitsFree(hv.v));
	VC.D = 32.0f;
	VC.F = 1048576.0f;
	VC.xratio = 0.62f;
	VC.xclip = aaBuff.drawW * 0.5f * 4.0f;
	VC.yclip = aaBuff.drawH * 0.5f * 4.0f;
	VC.fogFarDist = 524288.0f;
	VC.fogNearIntensity = 255.0f;
	VC.scis_r = Scrn.size_x - 1;
	VC.scis_b = Scrn.size_y - 1;
	VC.splitScreenMode = 0;
	VC.xpix = aaBuff.drawW * 0.5f;
	VC.ypix = aaBuff.drawH * 0.5f;
	VC.fogNearDist = 0.0f;
	VC.fogFarIntensity = 0.0f;
	VC.scis_l = 0;
	VC.scis_t = 0;
}


static inline float uvcTwice(float x)
{
	return x * -2.0f;
}

static inline void uvcSetProjection(float *m, float w, float h, float hfov, float vfov, float n, float f, float zs, float fogMul)
{
	m[0] = w / (hfov * n);
	m[1] = 0.0f;
	m[2] = 0.0f;
	m[3] = 0.0f;
	m[4] = 0.0f;
	m[5] = h / (vfov * n);
	m[6] = 0.0f;
	m[7] = 0.0f;
	m[8] = 0.0f;
	m[9] = 0.0f;
	m[10] = (f + n) / (n * (f - n)) * zs;
	m[11] = 1.0f / n * fogMul;
	m[12] = 0.0f;
	m[13] = 0.0f;
	m[14] = uvcTwice(n) * f / (n * (f - n)) * zs;
	m[15] = 0.0f;
}

#define UVC_BITS(f) (*(int *)&(f))
/* the bits of a float field, for the GIF tags and VU constants */

GAME_SECTION(UpdateViewContext) void UpdateViewContext()
{
	ViewContext *view;
	ViewContext *vc;
	float *fm, *nfm, *hm;
	float zscale;
	float zoffset;
	float xclip_radpad;
	float yclip_radpad;
	float fogRange;
	float clip_pad;
	float a_;
	float fogIntRange;
	float fogSlope;
	float D;
	float F;
	float fogMul;
	float fog0;
	float xratio;
	float yratio;
	float xpix;
	float ypix;
	int nearBits;
	int farBits;
	int mulBits;
	s128 hvdf;

	zscale = -8388080.0f;
	zoffset = 8388112.0f;
	if (bootSettings.PalMode != 0) {
		VC.yratio = VC.xratio * 0.756f;
	} else {
		VC.yratio = VC.xratio * 0.775f;
	}
	if (bootSettings.Wide & 0xff) {
		{ float k = 1.3333333f; VC.yratio = VC.yratio / k; }
	}
	if (screenMode == 1 && VC.splitScreenMode != 0) {
		{ float k = 1.66666f; VC.yratio = VC.yratio / k; }
	}
	view = &VC;
	view->xclipratio = view->xclip / view->xpix;
	view->yclipratio = view->yclip / view->ypix;
	view->xradpad = 1.0f / FastCos(FastArcTan(1.0f, view->xratio));
	view->yradpad = 1.0f / FastCos(FastArcTan(1.0f, view->yratio));
	xclip_radpad = 1.0f / FastCos(FastArcTan(1.0f, view->xratio * view->xclipratio));
	yclip_radpad = 1.0f / FastCos(FastArcTan(1.0f, view->yratio * view->yclipratio));
	xclip_radpad /= view->xradpad;
	yclip_radpad /= view->yradpad;
	clip_pad = xclip_radpad + yclip_radpad;
	clip_pad *= 0.5f;
	if (gameMode == 2 && view->xratio < 0.62f)
		clip_pad *= 1.15f;
	vc = &VC;
	fm = (float *)&vc->fMtx;
	nfm = (float *)&vc->nfMtx;
	hm = (float *)&vc->hMtx;
	vc->sphereCheckA.z = 1.0f / vc->xclipratio;
	vc->sphereCheckA.w = 1.0f / vc->yclipratio;
	vc->sphereCheckB.x = vc->xradpad;
	vc->sphereCheckB.y = vc->yradpad;
	vc->sphereCheckB.z = clip_pad;
	vc->sphereCheckC.x = vc->F;
	vc->sphereCheckC.y = vc->D;
	vc->sphereCheckA.x = vc->xclipratio;
	vc->sphereCheckA.y = vc->yclipratio;
	FastFrustumClip[0].v = *(s128 *)&vc->xratio;
	FastFrustumClip[1].v = *(s128 *)&vc->sphereCheckA;
	FastFrustumClip[2].v = *(s128 *)&vc->sphereCheckB;
	FastFrustumClip[3].v = *(s128 *)&vc->sphereCheckC;

	vc->fogFarDist = vc->fogFarDist >? vc->fogNearDist + 1024.0f;
	fogRange = vc->fogFarDist - vc->fogNearDist;
	fogIntRange = vc->fogFarIntensity - vc->fogNearIntensity;
	vc->fog1 = (vc->fogNearIntensity * vc->fogFarDist - vc->fogFarIntensity * vc->fogNearDist) / fogRange;
	fogMul = fogIntRange * vc->D;
	fogMul /= fogRange;
	vc->fog0 = fogMul;
	fogSlope = fogIntRange / (fogRange / 1024.0f);
	vc->fogMult = fogSlope;
	a_ = vc->fogNearDist / 1024.0f;
	a_ *= fogSlope;
	vc->fogAdd = vc->fogNearIntensity - a_;
	RenderConsts1X = fogMul;
	*(float *)&stripvif_head[0xc] = fogMul;
	*(float *)&watertile_blockvif_head[0xc] = fogMul;
	mulBits = UVC_BITS(vc->fog0);
	farBits = UVC_BITS(vc->fogFarIntensity);
	nearBits = UVC_BITS(vc->fogNearIntensity);
	tfrag_setup_consts[4] = mulBits;
	tfrag_setup_consts[5] = farBits;
	tfrag_setup_consts[6] = nearBits;
	shrub_setup_consts[10] = mulBits;
	shrub_setup_consts[12] = farBits;
	shrub_setup_consts[13] = nearBits;
	shrub_near_setup_consts[10] = mulBits;
	shrub_near_setup_consts[12] = farBits;
	shrub_near_setup_consts[13] = nearBits;
	shrub_setup_consts[11] = 0x437effff;
	shrub_near_setup_consts[11] = 0x437effff;
	SetTfragDists();

	D = vc->D;
	F = vc->F;
	xratio = vc->xratio;
	yratio = vc->yratio;
	xpix = vc->xpix;
	ypix = vc->ypix;
	fog0 = vc->fog0;
	part_constants[0] = 0.5f / 210000.0f;
	part_constants[1] = -0.5f / 210000.0f;
	part_constants[2] = 0.5f;
	part_constants[3] = xpix / (xratio * 210000.0f);
	uvcSetProjection(fm, xpix, ypix, xratio, yratio, D, F, zscale, fog0);
	FastMemCopy(nfm, fm, 0x40);
	nfm[11] = 1.0f / vc->D;
	FastMemCopy(hm, nfm, 0x40);
	hm[0] /= vc->xclip;
	hm[5] /= vc->yclip;
	hm[10] /= zscale;
	hm[14] /= zscale;
	vc->hmgScale.x = 1.0f / vc->xclip;
	vc->hmgScale.y = 1.0f / vc->yclip;
	vc->hmgScale.z = 1.0f / zscale;
	vc->hmgScale.w = 1.0f / vc->fog0;
	vc->ihmgScale.x = vc->xclip;
	vc->ihmgScale.y = vc->yclip;
	vc->ihmgScale.z = zscale;
	vc->ihmgScale.w = vc->fog0;
	vc->unSquish.x = vc->xclip / fm[0];
	vc->unSquish.y = vc->yclip / fm[5];
	vc->unSquish.z = zscale / fm[10];
	vc->unSquish.w = vc->fog0;
	{
		int _tmp1, _tmp2, _tmp3, _tmp4;
		s128 _xy, _zw, tmp;

		MMI_OP("li %0, 0\n\tli %1, 0\n\tpextlw %2, %0, %1" : "=r"(_tmp2), "=r"(_tmp1), "=r"(_xy));
		MMI_OP("pextlw %2, %3, %4" : "=r"(_tmp4), "=r"(_tmp3), "=r"(_zw) : "r#iFm"(vc->fog1), "r#iFm"(zoffset));
		MMI_OP("pcpyld %0, %1, %2" : "=r"(tmp) : "r"(_zw), "r"(_xy));
		hvdf = vecCopyZwFree(vc->hvdf.v, tmp);
		vc->hvdf.v = hvdf;
	}
	vc->guard.x = vc->xclip / vc->xpix;
	vc->guard.y = vc->yclip / vc->ypix;
	vc->guard.z = 1.0f;
	vc->guard.w = 1.0f;
	vc->iguard.x = 1.0f / vc->guard.x;
	vc->iguard.y = 1.0f / vc->guard.y;
	vc->iguard.z = 1.0f;
	vc->iguard.w = 1.0f;
	vc->headerBase[0][0] = UVC_BITS(vc->fogFarIntensity);
	vc->headerBase[0][1] = 0x103e4000;
	vc->headerBase[0][2] = 0xe;
	vc->headerBase[0][3] = 0;

	((int *)&vc->headerTex)[0] = UVC_BITS(vc->fog0);
	((int *)&vc->headerTex)[1] = 0x303e4000;
	((int *)&vc->headerTex)[2] = 0x412;
	((int *)&vc->headerTex)[3] = 0x303ec000;
	((int *)&vc->headerTexNoFog)[0] = UVC_BITS(vc->fog0);
	((int *)&vc->headerTexNoFog)[1] = 0x302e4000;
	((int *)&vc->headerTexNoFog)[2] = 0x412;
	((int *)&vc->headerTexNoFog)[3] = 0x302ec000;
	((int *)&vc->headerGr)[0] = UVC_BITS(vc->fog0);
	((int *)&vc->headerGr)[1] = 0x20364000;
	((int *)&vc->headerGr)[2] = 0x41;
	((int *)&vc->headerGr)[3] = 0;
	((int *)&vc->headerGrNoFog)[0] = UVC_BITS(vc->fog0);
	((int *)&vc->headerGrNoFog)[1] = 0x20264000;
	((int *)&vc->headerGrNoFog)[2] = 0x41;
	((int *)&vc->headerGrNoFog)[3] = 0;
	*(s128 *)vc->headerBase[1] = *(s128 *)&vc->headerTex;
	*(s128 *)vc->headerBase[2] = *(s128 *)&vc->guard;
	*(s128 *)vc->headerBase[3] = *(s128 *)&vc->hmgScale;
	*(s128 *)vc->headerBase[4] = *(s128 *)&vc->ihmgScale;
	*(s128 *)vc->headerBase[5] = hvdf;
	*(s128 *)&tfrag_setup_consts[0x18] = hvdf;
	*(s128 *)&tfrag_setup_consts[0x1c] = *(s128 *)&vc->hmgScale;
	*(s128 *)&tfrag_setup_consts[0x20] = *(s128 *)&vc->ihmgScale;
	tfrag_setup_consts[0x28] = UVC_BITS(vc->guard.x);
	tfrag_setup_consts[0x29] = UVC_BITS(vc->guard.y);
	*(s128 *)&shrub_near_setup_consts[0x10] = *(s128 *)&vc->ihmgScale;
	*(s128 *)&shrub_near_setup_consts[0x14] = hvdf;
}

JUNK_ASM(func_00448340,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

void SetupFS_AA_buffer(int, int, int, int, int, int) __asm__("SetupFS_AA_buffer");
void PostEffects_Init() __asm__("PostEffects_Init");
void PutDispBuffer() __asm__("PutDispBuffer");
void PutDrawBufferLarge() __asm__("PutDrawBufferLarge");
void ClearDrawBufferLarge(int) __asm__("ClearDrawBufferLarge");
extern "C" int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
extern "C" int sceGsExecLoadImage(void *, void *);
extern "C" int sceGsSyncPath(int, unsigned short);
extern u64 zbufMaskGifPacket2[] __asm__("D_171760");
extern u64 zbufMaskGifPacket[] __asm__("D_1716F0");
/* retail reaches GeneralScratchBuffer through the D_0023AB10 label (MemSlots + 0x10); the depth-mask GIF packets are D_1716F0 and D_171760 */
extern char memSlotsUpperBytes[] __asm__("D_0023AB10");
void SetPalMode(int clear) __asm__("SetPalMode");
GAME_SECTION(SetPalMode) void SetPalMode(int clear)
{
	int w, h, i, count;
	u64 image[12];

	FlushCache(0);
	if (bootSettings.PalMode == 1) {
		GSmem.display = 0;
		GSmem.zbuf = 0x100000;
		GSmem.draw = 0x1e0000;
		GSmem.base = 0x2c0000;
		SetupFS_AA_buffer(512, 448, 512, 512, 4, 0);
	} else if (progressiveScan) {
		GSmem.display = 0;
		GSmem.zbuf = 0x118000;
		GSmem.draw = 0x1e8000;
		GSmem.base = 0x2c0000;
		SetupFS_AA_buffer(512, 416, 640, 448, 0, 0);
	} else {
		GSmem.display = 0;
		GSmem.zbuf = 0x118000;
		GSmem.draw = 0x1e8000;
		GSmem.base = 0x2c0000;
		SetupFS_AA_buffer(512, 416, 512, 448, 0, 0);
	}

	GSmem.perm_grey_tex = GSmem.base;
	GSmem.perm_debug_font = GSmem.base + 0x100;
	GSmem.perm_armor = GSmem.base + 0x500;
	GSmem.perm_armor2 = GSmem.base + 0xd00;
	GSmem.perm_bots = GSmem.base + 0x1500;
	GSmem.perm_landstalker = GSmem.base + 0x1d00;
	GSmem.perm_dropship = GSmem.base + 0x2500;
	GSmem.perm_bank = GSmem.base + 0x3100;

	w = aaBuff.drawW;
	h = aaBuff.drawH;
	Scrn.size_x = w;
	Scrn.size_y = h;
	Scrn.center_x = w >> 1;
	Scrn.center_y = h >> 1;
	Scrn.ofs_x = (2048 - Scrn.center_x) << 4;
	Scrn.ofs_y = (2048 - Scrn.center_y) << 4;
	Scrn.lim_x = (2048 + Scrn.center_x) << 4;
	Scrn.lim_y = (2048 + Scrn.center_y) << 4;

	CalcAdditionalScrnInfo();
	VC.scis_l = 0;
	VC.scis_r = Scrn.size_x - 1;
	VC.scis_t = 0;
	VC.scis_b = Scrn.size_y - 1;

	reset_gs_regs_draw[4] = reset_gs_regs_draw[2] = ((s64)GSmem.draw >> 13) | ((u64)(Scrn.size_x >> 6) << 16);
	reset_gs_regs_draw[8] = reset_gs_regs_draw[6] = (GSmem.zbuf >> 13) | 0x1000000;
	reset_gs_regs_draw[10] = (u64)Scrn.ofs_x | ((u64)Scrn.ofs_y << 32);
	reset_gs_regs_draw[12] = (u64)Scrn.ofs_x | ((u64)Scrn.ofs_y << 32);
	reset_gs_regs_scis[2] = ((u64)VC.scis_r << 16) | ((u64)VC.scis_b << 48);
	reset_gs_regs_scis[4] = ((u64)VC.scis_r << 16) | ((u64)VC.scis_b << 48);
	zbufMaskGifPacket2[0] = zbufMaskGifPacket[0] = reset_gs_regs_draw[6] | ((u64)1 << 32);

	if (clear) {
		GSbase = GSloc = GSmem.perm_bank;
		FlushCache(0);
		sceGsSyncPath(0, 0);
		FlushCache(0);
		PutDrawBufferLarge();
		ClearDrawBufferLarge(0);
		FlushCache(0);
		sceGsSyncPath(0, 0);
		PutDispBuffer();
		FastMemSet(memSlotsUpperBytes + 0xf0, 0, 0x1000);
		count = (aaBuff.dispW * aaBuff.dispH) >> 10;
		for (i = 0; i < count; i++) {
			sceGsSetDefLoadImage(image, i << 4, 1, 0, 0, 0, 32, 32);
			FlushCache(0);
			sceGsExecLoadImage(image, memSlotsUpperBytes + 0xf0);
			sceGsSyncPath(0, 0);
		}
	}
	PostEffects_Init();
}

GAME_SECTION(ResetDrawGlobals) void ResetDrawGlobals()
{
	CleanRegisteredDraws();
	LameShadowCnt = 0;
	LetterBoxOn = 0;
	LetterBoxPixels = 0;
	ScreenColorEffectEnabled = 0;
	ScreenInsertCycEnabled = 0;
	ScreenInsertBkgEnabled = 0;
	OcclMode = 0;
	WaterTiles = 0;
	WaterTileBoxes = 0;
	WaterTileCnt = 0;
	WaterPlaneActive = 0;
}

GAME_SECTION(ResetGsRegisters) void ResetGsRegisters()
{
	(*vu1_bufPtr)[0] = 0x30000013;
	(*vu1_bufPtr)[1] = (unsigned int)reset_gs_regs_fixed;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000013;
	vu1_bufPtr++;
	(*vu1_bufPtr)[0] = 0x30000009;
	(*vu1_bufPtr)[1] = (unsigned int)reset_gs_regs_draw;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000009;
	vu1_bufPtr++;
	(*vu1_bufPtr)[0] = 0x10000003;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000003;
	reset_gs_regs_scis[2] = (long)VC.scis_l | (long)VC.scis_r << 16 | (long)VC.scis_t << 32 | (long)VC.scis_b << 48;
	vu1_bufPtr++;
	reset_gs_regs_scis[4] = (long)VC.scis_l | (long)VC.scis_r << 16 | (long)VC.scis_t << 32 | (long)VC.scis_b << 48;
	FastMemCopy(vu1_bufPtr, reset_gs_regs_scis, 0x30);
	vu1_bufPtr += 3;
	VU1_addGSregister(0x3d, (long)VC.fogR | (long)VC.fogG << 8 | (long)VC.fogB << 16, false);
	VU1_addGSregister(0x51, 0, false);
}

GAME_SECTION(ResetGsRegistersPr) void ResetGsRegistersPr()
{
	GS_REG(0x120000e0) = 0;
	GS_REG(0x12000000) = 0xffa1;
	GS_REG(0x12000020) = aaBuffDisp.smode2;
	GS_REG(0x12000070) = aaBuffDisp.dispfb;
	GS_REG(0x12000090) = aaBuffDisp.dispfb;
	GS_REG(0x12000080) = aaBuffDisp.display;
	GS_REG(0x120000a0) = aaBuffDisp.display;
	GS_REG(0x120000d0) = 0;
}

JUNK_ASM(func_004489D8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x4f0\n"
	"\tnop\n"
	"\tsq $2, 0x10($3)\n"
	"\tnop\n"
	"\taddiu $2, $0, -0x1\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(GetFrustumDef) FrustumDef *GetFrustumDef(int frustrumIndex)
{
	FrustumDef *def;
	if (SettingsWide[0] && (def = WideScreenFrustumMap[frustrumIndex])) return def;
	return &SpecialFrustums[frustrumIndex];
}

GAME_SECTION(GetScreenFrustumIndex) int GetScreenFrustumIndex(int screenIndex)
{
	if (screenIndex == 4) return 0;
	switch (screenMode) {
	case 3:
		switch (screenIndex) {
		case 3: return 9;
		case 2: return 8;
		case 1: return 7;
		case 0: return 6;
		}
	case 2:
		switch (screenIndex) {
		case 2: return 5;
		case 1: return 4;
		case 0: break;
		}
		return 3;
	case 1:
		switch (screenIndex) {
		case 1: return 2;
		case 0:
		default: return 1;
		}
	case 0:
	default:
		return 0;
	}
}

GAME_SECTION(GetScreenFrustumCoords) void GetScreenFrustumCoords(int index, int &x0, int &y0, int &x1, int &y1)
{
	FrustumDef *pfrust = GetFrustumDef(index);

	x0 = (int)((float)aaBuff.drawW * pfrust->scis_l);
	y0 = (int)((float)aaBuff.drawH * pfrust->scis_t);
	x1 = (int)((float)aaBuff.drawW * pfrust->scis_r);
	y1 = (int)((float)aaBuff.drawH * pfrust->scis_b);
}

GAME_SECTION(GetScreenFrustumScales) void GetScreenFrustumScales(int index, float &sx, float &sy)
{
	FrustumDef *pfrust = GetFrustumDef(index);
	sx = pfrust->size_x;
	sy = pfrust->size_y;
}

JUNK_ASM(func_00448C50,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(SetupGifPaging) void SetupGifPaging(int no_hud)
{
	gif_page_markerA = vu1_bufPtr++;
	GSloc = GSbase;
	GifLoadCnt = 0;
	for (int i = 0; i < EffectTexCnt; i++) {
		EffectTexs[i].tex0 = 0;
	}
	BackBufferTex = 0;
	BackBufferTex64 = 0;
	AlphaPalAdr = 0;
	if (no_hud == 0) {
		for (int i = 0; i < Hud.header->tex_count[4]; i++) {
			if (Hud.texs[i].gsram >= GSmem.draw >> 8) {
				Hud.texs[i].gsram = 0;
			}
		}
		for (int i = 0; i < Hud.header->pal_count[4]; i++) {
			Hud.pals[i].gsram = 0;
		}
	}
	FontForceInitialize();
}

GAME_SECTION(DoGifPaging) void DoGifPaging()
{
	gif_page_markerB = vu1_bufPtr++;
	(*gif_page_markerA)[0] = 0x20000000;
	(*gif_page_markerA)[1] = (unsigned int)vu1_bufPtr;
	(*gif_page_markerA)[2] = 0;
	(*gif_page_markerA)[3] = 0;
	BuildGifTextureDma();
	VU1_texFlush();
	(*vu1_bufPtr)[0] = 0x20000000;
	(*vu1_bufPtr)[1] = (unsigned int)(gif_page_markerA + 1);
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0;
	vu1_bufPtr = vu1_bufPtr + 1;
	(*gif_page_markerB)[0] = 0x20000000;
	(*gif_page_markerB)[1] = (unsigned int)vu1_bufPtr;
	(*gif_page_markerB)[2] = 0;
	(*gif_page_markerB)[3] = 0;
}

JUNK_ASM(func_00448EA0,
	"\tswc1 $f1, 0x0($6)\n"
	"\tnop\n");

void CalcWorldSpaceUV(vec4 vec, st_t &st) __asm__("CalcWorldSpaceUV");
/* Not byte-exact yet: 40 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CalcWorldSpaceUV) void CalcWorldSpaceUV(vec4 vec, st_t &st)
{
	vec4 res;
	register s128 v __asm__("vf1") = vecFromBitsFree(vec.v);
	register s128 cp __asm__("vf2") = Camera.pos.v;
	v = vecSub3Free(v, cp);
	register s128 s __asm__("vf2") = vecFromBitsFree(0x44800000);
	v = vecScale3Free(v, s);
	int _tmp1 = 0x3f800000;
	long _tmp2;
	MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(_tmp1));
	s128 tmp;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(tmp) : "r"(_tmp2));
	register s128 t __asm__("vf2") = vecFromBitsFree(tmp);
	VU0_OP("vmove.w %0, %1" : "+j"(v) : "j"(t));
	s128 *m = (s128 *)((char *)&Camera - 0x100);
	s128 acc = accMulXTokenFree(m[0], v);
	acc = accMaddYFree(acc, m[1], v);
	acc = accMaddZFree(acc, m[2], v);
	register s128 r __asm__("vf2");
	VU0_OP("vmove.xyzw %0, %1" : "=j"(r) : "j"(v));
	register s128 m3 __asm__("vf4") = m[3];
	VU0_OP("vmaddw.xyzw %0, %2, %0w" : "+j"(r) : "j"(acc), "j"(m3));
	res.v = v;
	s128 q = vecToGprFree(r);
	s128 zw;
	MMI_OP("pcpyud %0, %1, %1" : "=r"(zw) : "r"(q));
	float w = vecXFloat(wordsYzxFree(zw));
	res.v = r;
	register s128 r2 __asm__("vf4");
	VU0_OP("vmove.xyzw %0, %1" : "=j"(r2) : "j"(r));
	register s128 half __asm__("vf3") = Scrn.vHalfSize.v;
	float f = VC.fog0 / w;
	register s128 fs __asm__("vf1") = vecFromBitsV0Free(*(int *)&f);
	r2 = vecScale3Free(r2, fs);
	res.v = r2;
	register s128 o __asm__("vf1");
	VU0_OP("vmove.xyzw %0, %1" : "=j"(o) : "j"(r2));
	o = vecAdd3Free(o, half);
	register s128 inv __asm__("vf2") = Scrn.vOneOverSize.v;
	res.v = o;
	VU0_OP("vmul.xyz %0, %0, %1" : "+j"(o) : "j"(inv));
	res.v = o;
	FastMemCopy(&st, &res, 8);
}

JUNK_ASM(func_00448F90,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

/* EffectTexBase seen as an incomplete array, so its load is lui/lw like retail instead of $gp-relative. */
extern char *EffectTexBaseFar[] __asm__("EffectTexBase");
/* Not byte-exact yet: 60 instruction words differ from retail (retail reloads uLog for the GSloc step; ours reuses the first load, so it is 1 word shorter). */
GAME_SECTION(GetEffectTex) unsigned long GetEffectTex(int index, int bUseAlphaChannel)
{
	if (index < 0)
		return PostEffects_GetFbTex(index);
	if (EffectTexs[index].tex0 == 0) {
		int tbw = EffectTexs[index].uLog - 6;
		int cbp = GSloc >> 8;
		if (tbw < 0)
			tbw = 0;
		int tloc = GSloc + 0x400;
		GSloc = tloc + (1 << (EffectTexs[index].uLog + EffectTexs[index].vLog));
		unsigned long tex0 = (long)(tloc >> 8) | (long)(1 << tbw) << 14 | (long)EffectTexs[index].format << 20 | (unsigned long)EffectTexs[index].uLog << 26 | (unsigned long)EffectTexs[index].vLog << 30 | (unsigned long)1 << 34 | (long)cbp << 37 | (unsigned long)0 << 51 | (unsigned long)0 << 55 | (unsigned long)0 << 56 | (unsigned long)4 << 61;
		int full = 0x400000 - g_BloomTexOffset < GSloc;
		EffectTexs[index].tex0 = tex0;
		if (full)
			return tex0;
		int cnt = GifLoadCnt;
		if (cnt < 0x40) {
			char *base = EffectTexBaseFar[0];
			GifLoads[cnt].ploc = cbp;
			GifLoads[cnt].texFmt = 0x93;
			GifLoads[cnt].pal = base + EffectTexs[index].ppal * 0x40;
			GifLoads[cnt].palFmt = 0;
			GifLoads[cnt].tex = base + EffectTexs[index].ptex * 0x40;
			GifLoads[cnt].tloc = tloc >> 8;
			GifLoads[cnt].uLog = EffectTexs[index].uLog;
			GifLoads[cnt].vLog = EffectTexs[index].vLog;
			GifLoadCnt = cnt + 1;
		}
	}
	return EffectTexs[index].tex0;
}

GAME_SECTION(LoadTexToGs) int LoadTexToGs(void *ram_addr, int u_log, int v_log, int format)
{
	int qsize;
	int tbw;
	int tex_loc;
	char *pc;
	int ret;

	tbw = u_log - 6;
	if (tbw < 0) {
		tbw = 0;
	}
	tbw = 1 << tbw;
	FastMemCopy(vu1_bufPtr, FastTexTrns, 0x70);
	switch (format) {
	case 0x14:
		qsize = (1 << (u_log + v_log)) >> 5;
		break;
	case 0x13:
		qsize = (1 << (u_log + v_log)) >> 4;
		break;
	case 2:
		qsize = (1 << (u_log + v_log)) >> 3;
		break;
	case 0:
		qsize = (1 << (u_log + v_log)) >> 2;
		break;
	}
	tex_loc = GSloc;
	ret = tex_loc >> 8;
	GSloc = tex_loc + qsize * 0x10;
	pc = (char *)vu1_bufPtr;
	pc[0x26] = tbw;
	pc[0x27] = format;
	*(int *)(pc + 0x64) = (int)ram_addr;
	*(short *)(pc + 0x24) = ret;
	*(int *)(pc + 0x30) = 1 << u_log;
	*(int *)(pc + 0x34) = 1 << v_log;
	*(int *)(pc + 0x50) = qsize | 0x8000;
	*(int *)(pc + 0x60) = qsize | 0x30000000;
	*(int *)(pc + 0x6c) = qsize | 0x50000000;
	vu1_bufPtr += 7;
	VU1_texFlush();
	return ret;
}

GAME_SECTION(LoadPalToGs) int LoadPalToGs(void *ram_addr, int format)
{
	int pal_loc = GSloc >> 8;

	if (format == 0x14) {
		FastMemCopy(vu1_bufPtr, FastPalTrns_4, 0x70);
		GSloc += 0x100;
	} else {
		FastMemCopy(vu1_bufPtr, FastPalTrns_8, 0x70);
		GSloc += 0x400;
	}
	alQword *pc = vu1_bufPtr;
	pc[6][1] = (unsigned int)ram_addr;
	*(short *)&pc[2][1] = pal_loc;
	vu1_bufPtr += 7;
	VU1_texFlush();
	return pal_loc;
}

GAME_SECTION(ConstructEffectTex0) unsigned long ConstructEffectTex0(int tex_loc, int pal_loc, int u_log, int v_log, int format)
{
	int tbw;

	tbw = u_log - 6;
	if (tbw < 0) tbw = 0;
	tbw = 1 << tbw;
	return (long)tex_loc | (long)tbw << 14 | (long)format << 20 | (long)u_log << 26 | (long)v_log << 30 | (long)1 << 34 | (long)pal_loc << 37 | (long)4 << 61;
}

GAME_SECTION(CleanRegisteredDraws) void CleanRegisteredDraws()
{
	RegisteredDrawsCount = 0;
	pRegistered_PreDraws = 0;
	pRegistered_PostPreDraws = 0;
	pRegistered_MobyDraws = 0;
	pRegistered_PostDraws = 0;
	pRegistered_FontDraws = 0;
	pRegistered_ScreenEffectDraws = 0;
}

/* NOT EXACT */
GAME_SECTION(RegisterDrawFunction) void RegisterDrawFunction(void *&pVoidHeader, void (*drawFunc)(moby *), MobyInstance *pMoby)
{
	RegisteredDrawRoutine_t *&header = (RegisteredDrawRoutine_t *&)pVoidHeader;
	if (RegisteredDrawsCount < 0x100) {
		RegisteredDrawRoutine_t *pNewRoutine = &RegisteredDrawRoutines[RegisteredDrawsCount];
		RegisteredDrawsCount++;
		pNewRoutine->drawFunc = drawFunc;
		pNewRoutine->pMoby = pMoby;
		if (header != 0) header->pTail->pNext = pNewRoutine;
		else header = pNewRoutine;
		header->pTail = pNewRoutine;
	}
}

GAME_SECTION(ExecuteDrawFunctions) void ExecuteDrawFunctions(void *&pVoidHeader)
{
	RegisteredDrawRoutine_t *&header = (RegisteredDrawRoutine_t *&)pVoidHeader;
	RegisteredDrawRoutine_t *pDrawRoutine;
	if (pVoidHeader != pRegistered_FontDraws) EffectDrawInProgress = 1;
	header->pTail->pNext = 0;
	for (pDrawRoutine = header; pDrawRoutine; pDrawRoutine = pDrawRoutine->pNext) {
		if (pDrawRoutine->pMoby) {
			if (pDrawRoutine->pMoby->state == 0xfe) continue;
			if (pDrawRoutine->pMoby->state == 0xfd) continue;
		}
		pDrawRoutine->drawFunc(pDrawRoutine->pMoby);
	}
	EffectDrawInProgress = 0;
}

extern int gsFrame __asm__("gsFrame");
extern int gFadeVolumes[6] __asm__("gFadeVolumes");
extern char gif_clear_frame_buf[] __asm__("gif_clear_frame_buf");
extern "C" int sceGsSyncV(int);
void VU1_syncChain(int) __asm__("VU1_syncChain");
void VU1_initChain() __asm__("VU1_initChain");
void VU1_sendChain() __asm__("VU1_sendChain");
void VU1_swapChain() __asm__("VU1_swapChain");
void sound_Update() __asm__("sound_Update");
void PutDrawBufferLarge() __asm__("PutDrawBufferLarge");
void ClearDrawBufferLarge(int) __asm__("ClearDrawBufferLarge");
void PutDrawBufferSmall() __asm__("PutDrawBufferSmall");

void FadeToBlack(int frames, unsigned int b_sound) __asm__("FadeToBlack");
GAME_SECTION(FadeToBlack) void FadeToBlack(int frames, unsigned int b_sound)
{
	int i;
	int j;
	int v;
	VU1_syncChain(1);
	sceGsSyncV(0);
	gsFrame++;
	VU1_initChain();
	v = 0x400 / frames;
	for (i = frames - 1; i >= 0; i--) {
		if (b_sound) {
			for (j = 0; j < 6; j++) {
				int vol = gFadeVolumes[j] - v;
				if (vol < 0) vol = 0;
				gFadeVolumes[j] = vol;
			}
			sound_Update();
		}
		PutDrawBufferLarge();
		ClearDrawBufferLarge(1);
		PutDrawBufferSmall();
		VU1_addGSregister(0x42, 0x8000000044, false);
		register u32 gs __asm__("$4") = 1;
		VU1_addGSregister(gs, (long)(0x80 - (i << 7) / (i + 1)) << 24, false);
		register u64 end __asm__("$6") = 0x50000014;
		(*vu1_bufPtr)[0] = 0x30000014;
		(*vu1_bufPtr)[1] = (unsigned int)gif_clear_frame_buf;
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = end;
		vu1_bufPtr++;
		VU1_syncChain(1);
		sceGsSyncV(0);
		gsFrame++;
		VU1_sendChain();
		VU1_swapChain();
	}
	VU1_syncChain(1);
	sceGsSyncV(0);
	gsFrame++;
	VU1_initChain();
	PutDrawBufferLarge();
	ClearDrawBufferLarge(1);
}

GAME_SECTION(DrawLogoAndStart) void DrawLogoAndStart()
{
	int y;
	float tween;
	int colour;
	int current_name;
	if (g_easyAbort == 1) {
		y = 0x14f;
		tween = (float)(Scene.iframe % 100) / 50.0f - 1.0f;
		if (SettingsWide[0]) y = 0x186;
		if (tween < -1.0f) tween = -1.0f;
		if (1.0f < tween) tween = 1.0f;
		colour = FastTweenColor(0x7fe0e0e0, 0x5f66ccff, (FastCos(tween * 3.1415927f) + 1.0f) * 0.5f);
		current_name = g_CurrentFontName;
		FontSet(0);
		FontPrint(256.0f, (float)y, colour, msg_string(0x244), -1, 1.0f, 1.0f, 1, true, 0x80000000, 1.0f, 1.0f);
		FontSet(current_name);
	}
}

GAME_SECTION(DrawSubtitles) void DrawSubtitles()
{
	int lang_id;
	Subtitle *psubend;
	int overlay_y;
	Subtitle *psub;
	int ty;
	int fade;
	FontWindow window;
	int colour;
	int win_wdt;
	int win_hgt;
	int win_left;
	unsigned char *text;

	if (!Scene.subtitles) return;
	lang_id = 0;
	if ((unsigned int)((((volatile GameSettings *)&bootSettings)->Language & 0xff) - 2) < 4) lang_id = (((volatile GameSettings *)&bootSettings)->Language & 0xff) - 1;
	psubend = (Subtitle *)((char *)Scene.subtitles + Scene.subtitles->text_ofs[0]);
	overlay_y = 0xd0;
	for (psub = Scene.subtitles; psub < psubend; psub++) {
		if (Scene.iframe < psub->start || psub->stop < Scene.iframe) continue;
		if (!(bootSettings.SubtitlesActive & 0xff) && *((unsigned char *)Scene.subtitles + psub->text_ofs[lang_id]) != '*') continue;
		text = (unsigned char *)Scene.subtitles + psub->text_ofs[lang_id];
		if (*text == '*') {
			int y = 0x40;
			int alpha = 0xb0000000;
			if (text[1] != '*') y = Scrn.size_y - 200;
			else if (bootSettings.Wide & 0xff) y = 0x18;
			if (psub->stop - Scene.iframe < 0x12) {
				int prev = Scene.iframe - 1;
				alpha = (psub->stop - prev) << 27;
			} else if (Scene.iframe - psub->start < 0x12) {
				int prev = psub->start - 1;
				alpha = (Scene.iframe - prev) << 27;
			}
			if (((unsigned char *)Scene.subtitles + psub->text_ofs[lang_id])[1] != '*') {
				FontPrintCenterSmall(0x100, overlay_y, alpha | 0xe0e0e0, (char *)Scene.subtitles + psub->text_ofs[lang_id] + 1, -1);
				overlay_y += 0x14;
			} else {
				FontPrintSmall(0x20, y, alpha | 0xe0e0e0, (char *)Scene.subtitles + psub->text_ofs[lang_id] + 2, -1);
			}
		} else {
			fade = 0x80;
			ty = Scrn.size_y - 100;
			if (bootSettings.Wide & 0xff) ty = Scrn.size_y - 0x36;
			if (psub->stop - Scene.iframe < 8) {
				int prev = Scene.iframe - 1;
				fade = (psub->stop - prev) << 4;
			} else if (Scene.iframe - psub->start < 8) {
				int prev = psub->start - 1;
				fade = (Scene.iframe - prev) << 4;
			}
			SetFontWindow(&window, 200, 0x1a4, 0x28, 0x1d8, 0x100, ty, 0x12, 7);
			colour = fade + (fade >> 1);
			colour = colour | colour << 8 | colour << 16 | fade << 24;
			FontPrintWindowSmall(&window, colour, (char *)Scene.subtitles + psub->text_ofs[lang_id], -1);
			window.text_y -= 4;
			win_hgt = (window.max_height >> 1) + 5;
			win_wdt = window.max_width >> 1;
			win_left = win_wdt + 10;
			if (window.text_y + win_hgt > Scrn.size_y - 0x14) {
				int bottom = (window.max_height >> 1) + 0x19;
				window.text_y = Scrn.size_y - bottom;
			}
			window.flags &= ~4;
			if (strlen((char *)Scene.subtitles + psub->text_ofs[lang_id]) >= 0x96) return;
			DrawTextShadow(window.text_y - win_hgt, window.text_y + win_hgt, 0x100 - win_left, win_wdt + 0x10a, (fade >> 1) + (fade >> 2), 0x40404);
			FontPrintWindowSmall(&window, colour, (char *)Scene.subtitles + psub->text_ofs[lang_id], -1);
			return;
		}
	}
}

JUNK_ASM(func_00449BE8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

void DrawScreenOverlay(int r, int g, int b, int a) __asm__("DrawScreenOverlay");

GAME_SECTION(DrawScreenOverlay) void DrawScreenOverlay(int r, int g, int b, int a)
{
	unsigned long *p;
	unsigned long *d;
	int nstrips;
	int left;
	int top;
	int bottom;
	int nqwords;
	int i;
	int x;
	int y;

	ZAddGSRegister(&FXRegDraw, 0x4e, ((GSmem.zbuf >> 13) | 0x31000000) | 0x100000000L, 0);
	ZAddGSRegister(&FXRegDraw, 1, (long)r | (long)g << 8 | (long)b << 16 | (long)a << 24, 0);
	if (Scrn.size_x == aaBuff.drawW && Scrn.size_y == aaBuff.drawH) {
		(*vu1_bufPtr)[0] = 0x30000014;
		(*vu1_bufPtr)[1] = (unsigned int)gif_clear_screen;
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = 0x50000014;
		vu1_bufPtr++;
	} else {
		d = (unsigned long *)vu1_bufPtr;
		d[2] = 0x10a3400000000001;
		d[3] = 0xe;
		d[4] = 0x30000;
		d[5] = 0x47;
		nstrips = Scrn.size_x >> 5;
		d[6] = (long)(nstrips | 0x8000) | 0x2400000000000000;
		d[7] = 0x55;
		x = Scrn.center_x * 16 + 0x8000;
		y = Scrn.center_y * 16 + 0x8000;
		left = x - aaBuff.drawW * 8 - Scrn.size_x * 8;
		top = y - aaBuff.drawH * 8 - Scrn.size_y * 8;
		bottom = y - aaBuff.drawH * 8 + Scrn.size_y * 8;
		p = d + 8;
		for (i = 0; i < nstrips; i++) {
			*p++ = (long)(left + i * 0x200) | (long)top << 16;
			*p++ = (long)(left + (i + 1) * 0x200) | (long)bottom << 16;
		}
		nqwords = (alQword *)p - vu1_bufPtr - 1;
		(*vu1_bufPtr)[0] = nqwords | 0x10000000;
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = nqwords | 0x50000000;
		vu1_bufPtr = (alQword *)p;
	}
	ZAddGSRegister(&FXRegDraw, 0x4e, (GSmem.zbuf >> 13) | 0x31000000, 0);
}

GAME_SECTION(DrawRectOverlay) void DrawRectOverlay(int top, int bot, int left, int right, unsigned long color)
{
	unsigned long *pd;
	(*vu1_bufPtr)[0] = 0x10000005;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000005;
	vu1_bufPtr++;
	*(s128 *)vu1_bufPtr = GIFtag_PrimRgba;
	*(short *)vu1_bufPtr = 0x8001;
	vu1_bufPtr++;
	pd = (unsigned long *)vu1_bufPtr;
	pd[0] = 0x144;
	pd[1] = color;
	vu1_bufPtr++;
	*(s128 *)vu1_bufPtr = GIFtag_Vert;
	*(short *)vu1_bufPtr = 0x8004;
	vu1_bufPtr++;
	pd = (unsigned long *)vu1_bufPtr;
	pd[0] = (long)(left * 16 + Scrn.ofs_x - 8) | (long)(top * 16 + Scrn.ofs_y - 8) << 16 | 0xfffff000000000;
	pd[1] = (long)(right * 16 + Scrn.ofs_x - 8) | (long)(top * 16 + Scrn.ofs_y - 8) << 16 | 0xfffff000000000;
	pd[2] = (long)(left * 16 + Scrn.ofs_x - 8) | (long)(bot * 16 + Scrn.ofs_y - 8) << 16 | 0xfffff000000000;
	pd[3] = (long)(right * 16 + Scrn.ofs_x - 8) | (long)(bot * 16 + Scrn.ofs_y - 8) << 16 | 0xfffff000000000;
	vu1_bufPtr += 2;
}

JUNK_ASM(func_0044A070,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xc0\n"
	"\tnop\n");

void DrawSprite(int, int, int, int, int, int, int, int, unsigned long, unsigned long) __asm__("DrawSprite") GAME_SAVE_GPR128;
GAME_SAVE_GPR128_PRIMER(draw_SaveGpr128Primer);
/* Not byte-exact yet: 2 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(DrawSprite) void DrawSprite(int sc_x, int sc_y, int sc_w, int sc_h, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long rgba, unsigned long tex0)
{
	int ofs_x;
	int ofs_y;
	int tx_left;
	int tx_right;
	unsigned long *pd;
	unsigned long x0;
	unsigned long x1;
	unsigned long y0;
	unsigned long y1;

	ofs_x = Scrn.ofs_x;
	ofs_y = Scrn.ofs_y;
	x0 = (long)(sc_x * 16 + ofs_x - 8);
	y0 = (long)(sc_y * 16 + ofs_y - 8) << 16;
	y1 = (long)((sc_y + sc_h) * 16 + ofs_y - 8) << 16;
	x1 = (long)((sc_x + sc_w) * 16 + ofs_x - 8);
	(*vu1_bufPtr)[0] = 0x10000007;
	(*vu1_bufPtr)[1] = 0;
	tx_right = (tx_u + tx_w) * 16;
	tx_left = (tx_v + tx_h) << 20;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000007;
	vu1_bufPtr++;
	*(s128 *)vu1_bufPtr = GIFtag_PrimSprite;
	vu1_bufPtr++;
	pd = (unsigned long *)vu1_bufPtr;
	pd[0] = tex0;
	pd[1] = 0x154;
	pd[2] = rgba;
	pd[3] = (tx_v << 20) + tx_u * 16;
	pd[4] = x0 | y0 | 0xfffff000000000;
	pd[5] = (tx_v << 20) + tx_right;
	pd[6] = x1 | y0 | 0xfffff000000000;
	pd[7] = tx_left + tx_u * 16;
	pd[8] = x0 | y1 | 0xfffff000000000;
	pd[9] = tx_left + tx_right;
	pd[10] = x1 | y1 | 0xfffff000000000;
	pd[11] = 0;
	vu1_bufPtr += 6;
	FXRegDraw.ZUpdateRegisterValue(6, tex0);
}

GAME_SECTION(DrawSprite___dupe2) void DrawSprite(float sc_x, float sc_y, float sc_w, float sc_h, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long rgba, unsigned long tex0)
{
	int ofs_x;
	int ofs_y;
	int tx_left;
	int tx_right;
	unsigned long *pd;
	unsigned long x0;
	unsigned long x1;
	unsigned long y0;
	unsigned long y1;

	ofs_x = Scrn.ofs_x;
	ofs_y = Scrn.ofs_y;
	x0 = (long)((int)(sc_x * 16.0f) + ofs_x - 8);
	y0 = (long)((int)(sc_y * 16.0f) + ofs_y - 8) << 16;
	x1 = (long)((int)((sc_x + sc_w) * 16.0f) + ofs_x - 8);
	y1 = (long)((int)((sc_y + sc_h) * 16.0f) + ofs_y - 8) << 16;
	(*vu1_bufPtr)[0] = 0x10000007;
	(*vu1_bufPtr)[1] = 0;
	tx_right = (tx_u + tx_w) * 16;
	tx_left = (tx_v + tx_h) << 20;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000007;
	vu1_bufPtr++;
	*(s128 *)vu1_bufPtr = GIFtag_PrimSprite;
	vu1_bufPtr++;
	pd = (unsigned long *)vu1_bufPtr;
	pd[0] = tex0;
	pd[1] = 0x154;
	pd[2] = rgba;
	pd[3] = (tx_v << 20) + tx_u * 16;
	pd[4] = x0 | y0 | 0xfffff000000000;
	pd[5] = (tx_v << 20) + tx_right;
	pd[6] = x1 | y0 | 0xfffff000000000;
	pd[7] = tx_left + tx_u * 16;
	pd[8] = x0 | y1 | 0xfffff000000000;
	pd[9] = tx_left + tx_right;
	pd[10] = x1 | y1 | 0xfffff000000000;
	pd[11] = 0;
	vu1_bufPtr += 6;
	FXRegDraw.ZUpdateRegisterValue(6, tex0);
}

JUNK_ASM(func_0044A408,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(DrawSpriteFont) bool DrawSpriteFont(float sc_x, float sc_y, float sc_w, float sc_h, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long rgba, unsigned long tex0, int one_to_one)
{
	int sc_left;
	int sc_right;
	int sc_top;
	int sc_bot;
	unsigned long *reg;
	sc_left = (int)(sc_x * 16.0f) + Scrn.ofs_x - 8;
	sc_right = (int)((sc_x + sc_w) * 16.0f) + Scrn.ofs_x - 8;
	sc_top = (int)(sc_y * 16.0f) + Scrn.ofs_y - 8;
	sc_bot = (int)((sc_y + sc_h) * 16.0f) + Scrn.ofs_y - 8;
	if (sc_left > 0x9000 || sc_right < 0x7000 || sc_top > 0x9000 || sc_bot < 0x7000) return false;
	if (one_to_one) {
		sc_left = (sc_left & 0xfff0) + 8;
		sc_right = (sc_right & 0xfff0) + 8;
		sc_top = (sc_top & 0xfff0) + 8;
		sc_bot = (sc_bot & 0xfff0) + 8;
	}
	reg = (unsigned long *)vu1_bufPtr;
	reg[0] = tex0;
	reg[1] = 0x156;
	{
		unsigned long t = (long)(tx_u + tx_w - 1) << 14 | 10;
		reg[2] = (long)tx_u << 4 | t | (long)tx_v << 24 | (long)(tx_v + tx_h - 1) << 34;
	}
	reg[3] = rgba;
	reg[4] = tx_v << 20 | tx_u << 4;
	reg[5] = (long)sc_left | (long)sc_top << 16;
	reg[6] = (tx_v + tx_h) << 20 | (tx_u + tx_w) << 4;
	reg[7] = (long)sc_right | (long)sc_bot << 16;
	vu1_bufPtr += 4;
	FXRegDraw.ZUpdateRegisterValue(6, tex0);
	return true;
}

GAME_SECTION(DrawSpriteFontGouraud) bool DrawSpriteFontGouraud(float sc_x, float sc_y, float sc_w, float sc_h, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long *rgba, unsigned long tex0, int one_to_one)
{
	int sc_left;
	int sc_right;
	int sc_top;
	int sc_bot;
	int tx_left;
	int tx_right;
	int tx_r;
	int tx_b;
	unsigned long *reg;
	sc_left = (int)(sc_x * 16.0f) + Scrn.ofs_x - 8;
	sc_right = (int)((sc_x + sc_w) * 16.0f) + Scrn.ofs_x - 8;
	tx_r = tx_u + tx_w;
	tx_left = tx_u * 16;
	tx_b = tx_v + tx_h;
	tx_right = tx_r * 16;
	sc_top = (int)(sc_y * 16.0f) + Scrn.ofs_y - 8;
	sc_bot = (int)((sc_y + sc_h) * 16.0f) + Scrn.ofs_y - 8;
	if (sc_left > 0x9000 || sc_right < 0x7000 || sc_top > 0x9000 || sc_bot < 0x7000) return false;
	if (one_to_one) {
		sc_left = (sc_left & 0xfff0) + 8;
		sc_right = (sc_right & 0xfff0) + 8;
		sc_top = (sc_top & 0xfff0) + 8;
		sc_bot = (sc_bot & 0xfff0) + 8;
	}
	reg = (unsigned long *)vu1_bufPtr;
	reg[0] = tex0;
	reg[1] = 0x154;
	{
		unsigned long t = (long)(tx_r - 1) << 14 | 10;
		reg[2] = (long)tx_u << 4 | t | (long)tx_v << 24 | (long)(tx_b - 1) << 34;
	}
	reg[3] = rgba[0];
	reg[4] = (tx_v << 20) + tx_left;
	reg[5] = (long)sc_left | (long)sc_top << 16;
	reg[6] = rgba[1];
	reg[7] = (tx_v << 20) + tx_right;
	reg[8] = (long)sc_right | (long)sc_top << 16;
	reg[9] = rgba[2];
	reg[10] = (tx_b << 20) + tx_left;
	reg[11] = (long)sc_left | (long)sc_bot << 16;
	reg[12] = rgba[3];
	reg[13] = (tx_b << 20) + tx_right;
	reg[14] = (long)sc_right | (long)sc_bot << 16;
	reg[15] = 0;
	vu1_bufPtr += 8;
	FXRegDraw.ZUpdateRegisterValue(6, tex0);
	return true;
}

GAME_SECTION(DrawSpriteFontWithShadow) bool DrawSpriteFontWithShadow(float sc_x, float sc_y, float sc_w, float sc_h, float shd_x, float shd_y, int tx_u, int tx_v, int tx_w, int tx_h, unsigned long rgba, unsigned long shd_rgba, unsigned long tex0, int one_to_one)
{
	int sc_left;
	int sc_right;
	int sc_top;
	int sc_bot;
	int shd_ix;
	int shd_iy;
	int shd_left;
	int shd_right;
	int shd_top;
	int shd_bot;
	unsigned long *reg;
	sc_left = (int)(sc_x * 16.0f) + Scrn.ofs_x - 8;
	sc_right = (int)((sc_x + sc_w) * 16.0f) + Scrn.ofs_x - 8;
	sc_top = (int)(sc_y * 16.0f) + Scrn.ofs_y - 8;
	sc_bot = (int)((sc_y + sc_h) * 16.0f) + Scrn.ofs_y - 8;
	shd_ix = (int)(shd_x * 16.0f);
	shd_iy = (int)(shd_y * 16.0f);
	shd_left = sc_left + shd_ix;
	shd_right = sc_right + shd_ix;
	shd_top = sc_top + shd_iy;
	shd_bot = sc_bot + shd_iy;
	if (sc_left > 0x9000 || sc_right < 0x7000 || sc_top > 0x9000 || sc_bot < 0x7000) return false;
	if (one_to_one) {
		sc_left = (sc_left & 0xfff0) + 8;
		sc_right = (sc_right & 0xfff0) + 8;
		sc_top = (sc_top & 0xfff0) + 8;
		sc_bot = (sc_bot & 0xfff0) + 8;
		shd_left = (shd_left & 0xfff0) + 8;
		shd_right = (shd_right & 0xfff0) + 8;
		shd_top = (shd_top & 0xfff0) + 8;
		shd_bot = (shd_bot & 0xfff0) + 8;
	}
	reg = (unsigned long *)vu1_bufPtr;
	reg[0] = tex0;
	reg[1] = 0x156;
	{
		unsigned long t = (long)(tx_u + tx_w - 1) << 14 | 10;
		reg[2] = (long)tx_u << 4 | t | (long)tx_v << 24 | (long)(tx_v + tx_h - 1) << 34;
	}
	reg[3] = shd_rgba;
	reg[4] = tx_v << 20 | tx_u << 4;
	reg[5] = (long)shd_left | (long)shd_top << 16;
	reg[6] = (tx_v + tx_h) << 20 | (tx_u + tx_w) << 4;
	reg[7] = (long)shd_right | (long)shd_bot << 16;
	reg[8] = tex0;
	reg[9] = 0x156;
	reg[10] = reg[2];
	reg[11] = rgba;
	reg[12] = reg[4];
	reg[13] = (long)sc_left | (long)sc_top << 16;
	reg[14] = reg[6];
	reg[15] = (long)sc_right | (long)sc_bot << 16;
	vu1_bufPtr += 8;
	FXRegDraw.ZUpdateRegisterValue(6, tex0);
	return true;
}

JUNK_ASM(func_0044AA50,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(DrawScreenGQuad) void DrawScreenGQuad(long *xys, int *rgbas)
{
	long *pd;
	(*vu1_bufPtr)[0] = 0x10000005;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000005;
	vu1_bufPtr++;
	*(s128 *)vu1_bufPtr = GIFtag_PrimGquad;
	vu1_bufPtr++;
	pd = (long *)vu1_bufPtr;
	pd[0] = 0x4c;
	pd[1] = rgbas[0];
	pd[2] = xys[0];
	pd[3] = xys[2];
	pd[4] = rgbas[1];
	pd[5] = xys[1];
	pd[6] = xys[3];
	pd[7] = 0;
	vu1_bufPtr += 4;
}

GAME_SECTION(DrawScreenGQuad___dupe2) void DrawScreenGQuad2(int x0, int y0, int x1, int y1, int z, int *rgbas)
{
	long xys[4];

	x0 = x0 * 16 + Scrn.ofs_x - 8;
	y0 = y0 * 16 + Scrn.ofs_y - 8;
	x1 = x1 * 16 + Scrn.ofs_x - 8;
	y1 = y1 * 16 + Scrn.ofs_y - 8;
	xys[0] = x0 | ((long)y0 << 16) | ((long)z << 32);
	xys[1] = x1 | ((long)y0 << 16) | ((long)z << 32);
	xys[2] = x0 | ((long)y1 << 16) | ((long)z << 32);
	xys[3] = x1 | ((long)y1 << 16) | ((long)z << 32);
	DrawScreenGQuad(xys, rgbas);
}

GAME_SECTION(DrawTextShadow) void DrawTextShadow(int top, int bot, int left, int right, int alpha, int rgb)
{
	int overlayRgba = alpha << 24 | rgb;

	DrawRectOverlay(top, bot, left, right, overlayRgba);
	DrawRectOverlay(top + 1, bot - 1, left - 2, left, overlayRgba);
	DrawRectOverlay(top + 2, bot - 2, left - 3, left - 2, overlayRgba);
	DrawRectOverlay(top + 4, bot - 4, left - 4, left - 3, overlayRgba);
	DrawRectOverlay(top + 1, bot - 1, right, right + 2, overlayRgba);
	DrawRectOverlay(top + 2, bot - 2, right + 2, right + 3, overlayRgba);
	DrawRectOverlay(top + 4, bot - 4, right + 3, right + 4, overlayRgba);
}

JUNK_ASM(func_0044AD00,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x190\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xd0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");

void VU1_addDataRef(void *, int) __asm__("VU1_addDataRef");
extern unsigned short strip_mpg_qwc __asm__("D_10F690");
extern char strip_mpg[] __asm__("D_10F6A0");
float zOffset __asm__("zOffset") GAME_GP_DATA = 0.0f;
extern int active_vu1_mpg __asm__("active_vu1_mpg");
void VU1_resetDrawContexts() __asm__("VU1_resetDrawContexts");
void FastDrawStripInit() __asm__("FastDrawStripInit");

/* out[i] = M * m[i] for the four rows of m. */
static inline void fdsMulRows(alQword *out, s128 *M, s128 *m)
{
	register s128 m0 __asm__("vf7") = M[0];
	s128 c0 = m[0];
	register s128 m1 __asm__("vf8") = M[1];
	s128 c1;
	s128 c2;
	s128 c3;
	register s128 m2 __asm__("vf6");
	register s128 m3 __asm__("vf5");
	s128 acc;
	acc = accMulXToken(m0, c0);
	m2 = M[2];
	acc = accMaddY(acc, m1, c0);
	m3 = M[3];
	acc = accMaddZ(acc, m2, c0);
	c1 = m[1];
	VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(c0) : "j"(m3), "j"(acc));
	acc = accMulXToken(m0, c1);
	c2 = m[2];
	acc = accMaddY(acc, m1, c1);
	c3 = m[3];
	acc = accMaddZ(acc, m2, c1);
	*(s128 *)out[0] = c0;
	VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(c1) : "j"(m3), "j"(acc));
	acc = accMulXToken(m0, c2);
	*(s128 *)out[1] = c1;
	acc = accMaddY(acc, m1, c2);
	acc = accMaddZ(acc, m2, c2);
	VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(c2) : "j"(m3), "j"(acc));
	acc = accMulXToken(m0, c3);
	*(s128 *)out[2] = c2;
	acc = accMaddY(acc, m1, c3);
	acc = accMaddZ(acc, m2, c3);
	VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(m3) : "j"(m3), "j"(acc), "j"(c3));
	*(s128 *)out[3] = m3;
}

/* Not byte-exact yet: 169 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(FastDrawStripInit) void FastDrawStripInit()
{
	s128 m[4];
	s128 tmp[1];
	s128 *cam = (s128 *)&Camera;
	alQword *buf;
	alQword *end;
	{
		register s128 r __asm__("vf1");
		register s128 s __asm__("vf2");
		register s128 r1 __asm__("vf4");
		register s128 r0 __asm__("vf3");
		register s128 p __asm__("vf2");
		register s128 w __asm__("vf5");
		register s128 k __asm__("vf3");
		r = vecZero3();
		tmp[0] = r;
		{
			register int ob __asm__("$3") = 0x44800000;
			long wbits;
			s128 q;
			MMI_OP("dsll32 %0, %1, 0" : "=r"(wbits) : "r"(ob));
			MMI_OP("pcpyld %0, %1, $0" : "=r"(q) : "r"(wbits));
			s = vecFromBitsFree(q);
		}
		r = vecCopyW(r, s);
		{
			register int ob __asm__("$4") = 0x3f800000;
			long wbits;
			s128 q;
			p = cam[0];
			MMI_OP("dsll32 %0, %1, 0" : "=r"(wbits) : "r"(ob));
			MMI_OP("pcpyld %0, %1, $0" : "=r"(q) : "r"(wbits));
			VU0_OP("vmr32.xyzw %0, %0" : "+j"(r));
			k = vecFromBitsFree(0xc4800000);
			VU0_OP("vmr32.xyzw %0, %1" : "=j"(r1) : "j"(r));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(p) : "j"(k));
			w = vecFromBitsFree(q);
			VU0_OP("vmr32.xyzw %0, %1" : "=j"(r0) : "j"(r1));
			p = vecCopyWFree(p, w);
		}
		__asm__ volatile("sqc2 $vf0, %0" : "=m"(m[3]));
		m[0] = r0;
		m[3] = p;
		m[2] = r;
		m[1] = r1;
	}
	if (active_vu1_mpg != 8) {
		VU1_addDataRef(strip_mpg, strip_mpg_qwc);
		active_vu1_mpg = 8;
	}
	(*vu1_bufPtr)[0] = 0x10000000;
	(*vu1_bufPtr)[1] = 0;
	(*vu1_bufPtr)[2] = 0x11000000;
	(*vu1_bufPtr)[3] = 0x01000404;
	buf = vu1_bufPtr;
	buf[1][3] = 0x6c0c43a4;
	buf[1][0] = 0;
	buf[1][1] = 0;
	buf[1][2] = 0;
	fdsMulRows(&buf[2], (s128 *)((char *)&Camera - 0x100), m);
	*(float *)&buf[5][2] += zOffset;
	fdsMulRows(&buf[6], (s128 *)((char *)&Camera - 0x80), m);
	*(float *)&buf[9][2] += zOffset;
	buf[10][0] = 0x8000;
	buf[10][1] = 0x303ec000;
	buf[10][2] = 0x412;
	*(float *)&buf[10][3] = VC.fog0;
	*(s128 *)&buf[11] = *(s128 *)&VC.ihmgScale;
	*(vec4 *)&buf[12] = VC.hvdf;
	*(float *)&buf[13][0] = VC.fogFarIntensity;
	*(float *)&buf[13][1] = VC.fogNearIntensity;
	buf[14][0] = 0x03000000;
	buf[14][1] = 0x020001d2;
	buf[14][2] = 0x15000000;
	buf[13][2] = 0;
	buf[13][3] = 0;
	buf[14][3] = 0;
	end = buf + 15;
	(*vu1_bufPtr)[0] |= end - vu1_bufPtr - 1;
	vu1_bufPtr = end;
	reset_gs_regs_scis[2] = (long)VC.scis_l | (long)VC.scis_r << 16 | (long)VC.scis_t << 32 | (long)VC.scis_b << 48;
	reset_gs_regs_scis[4] = (long)VC.scis_l | (long)VC.scis_r << 16 | (long)VC.scis_t << 32 | (long)VC.scis_b << 48;
	VU1_resetDrawContexts();
}

JUNK_ASM(func_0044B058,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsw $0, 0x14($3)\n"
	"\tnop\n"
	"\tsw $0, 0x1c($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n");

/* Not byte-exact yet: 7 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Screen_FadeOut) bool Screen_FadeOut(float speed)
{
	bool done = true;
	int i;

	for (i = 0; i < *gNumLocalHeroes; i++) {
		CameraStatics *pCs = &GameCamera[i].camStatics;
		pCs->fadeSpeed = 0.0f;
		ScreenFade[i] += speed;
		if (ScreenFade[i] >= speed + 1.0f) {
			ScreenFade[i] = speed + 1.0f;
		} else {
			done = false;
		}
	}
	return done;
}
