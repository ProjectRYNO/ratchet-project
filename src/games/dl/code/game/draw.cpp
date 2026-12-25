#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "gameglobals.h"
#include "draw.h"
#include "hud.h"
#include "guber/RemoteHero.h"
#include "fonts.h"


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
extern char reset_gs_regs_draw[] __asm__("reset_gs_regs_draw");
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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", SetupUVMatrix);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", ComposeCameraMatrix);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", BuildOcclVisibility);

GAME_SECTION(UpdateOcclusion) void UpdateOcclusion()
{
	if (OcclUpdate == 0) {
		FastMemSet(OcclVisibility, -1, 0x80);
	} else if (OcclUpdate == 2) {
		BuildOcclVisibility();
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", CalcAdditionalScrnInfo);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", InitViewContext);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", UpdateViewContext);

JUNK_ASM(func_00448340,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", SetPalMode);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", CalcWorldSpaceUV);

JUNK_ASM(func_00448F90,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", GetEffectTex);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", FadeToBlack);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", DrawSprite);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", FastDrawStripInit);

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/draw", Screen_FadeOut);
