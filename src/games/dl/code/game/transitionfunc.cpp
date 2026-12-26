#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "gameglobals.h"
#include "fonts.h"
#include "partfunc.h"
#include "globals.h"
#include "guber/LevelBox.h"
#include "mathfunc_inline.h"
#include "lights.h"
#include "quad.h"

struct TransitionData_Undefined {
	/* 0x00 */ int m_Timer;
};
extern TransitionData_Undefined g_TransitionData_Undefined __asm__("g_TransitionData_Undefined");
void Transition_LoadWad(bool, bool) __asm__("Transition_LoadWad");
void FadeToBlack(int, unsigned int) __asm__("FadeToBlack");
bool TransitionPre_Undefined(unsigned int, unsigned int) __asm__("TransitionPre_Undefined");
extern SpaceDef Space __asm__("Space");
void Transition_UpdateScreenFade(int, int, int, int) __asm__("Transition_UpdateScreenFade");
int FastDecTimer(int &) __asm__("FastDecTimer");
bool TransitionUpdate_Undefined(bool) __asm__("TransitionUpdate_Undefined");
void TransitionDraw_Undefined() __asm__("TransitionDraw_Undefined");
void Transition_SetKeepLastFrame(bool) __asm__("Transition_SetKeepLastFrame");
bool TransitionPre_E3(unsigned int, unsigned int) __asm__("TransitionPre_E3");
struct TransitionData_E3 {
	/* 0x00 */ unsigned char *m_pImage;
	/* 0x04 */ char m_Text[64];
	/* 0x44 */ char m_TextDots[7];
	/* 0x4b */ char pad4b;
	/* 0x4c */ int m_Timer;
	/* 0x50 */ unsigned char m_bUnloadedSounds;
	/* 0x51 */ char unk51[0xf];
};
extern TransitionData_E3 g_TransitionData_E3 __asm__("g_TransitionData_E3");
void Transition_UnloadSounds() __asm__("Transition_UnloadSounds");
bool TransitionUpdate_E3(bool) __asm__("TransitionUpdate_E3");
extern void *PartUpdate[0x100] __asm__("PartUpdate");
void UpdatePart_097(void *) __asm__("UpdatePart_097");
void UpdatePart_127(void *) __asm__("UpdatePart_127");
void TransitionSpace_ResetParticles() __asm__("TransitionSpace_ResetParticles");


extern void *pRegistered_MobyDraws __asm__("pRegistered_MobyDraws");
void RegisterDrawFunction(void *&, void (*)(moby *), MobyInstance *) __asm__("RegisterDrawFunction");
void TransitionSpace_DrawMobyPlanet(moby *) __asm__("TransitionSpace_DrawMobyPlanet");
void TransitionSpace_UpdateMobySpace(moby *) __asm__("TransitionSpace_UpdateMobySpace");
void Level_TransitionFX(bool) __asm__("Level_TransitionFX");
void TransitionSpace_DrawMobyShip(moby *) __asm__("TransitionSpace_DrawMobyShip");
void Transition_ResetParticles() __asm__("Transition_ResetParticles");
void Transition_CleanupMovie() __asm__("Transition_CleanupMovie");
void TransitionPost_Space() __asm__("TransitionPost_Space");
struct TransitionData_ShuttleInterior {
	/* 0x00 */ unsigned char m_bMovieDone;
	/* 0x01 */ unsigned char m_bPlayingFinalAproach;
};
extern TransitionData_ShuttleInterior g_TransitionData_ShuttleInterior __asm__("g_TransitionData_ShuttleInterior");
void Transition_SetupFirstMovie(int) __asm__("Transition_SetupFirstMovie");
void Transition_InitMobys(void (*)(moby *)) __asm__("Transition_InitMobys");
void Transition_LoadSounds(int, int *) __asm__("Transition_LoadSounds");
bool TransitionPre_ShuttleInterior(unsigned int, unsigned int) __asm__("TransitionPre_ShuttleInterior");
void TransitionShuttleInterior_InitMoby(moby *) __asm__("TransitionShuttleInterior_InitMoby");
void Transition_DefaultDraw(bool) __asm__("Transition_DefaultDraw");
void UpdateSceneMonitors() __asm__("UpdateSceneMonitors");
void TransitionDraw_ShuttleInterior(bool) __asm__("TransitionDraw_ShuttleInterior");
void TransitionPost_ShuttleInterior() __asm__("TransitionPost_ShuttleInterior");


struct SceneActors {
	/* 0x000 */ char unk000[0x74];
	/* 0x074 */ int iframe;
	/* 0x078 */ int cframe;
	/* 0x07c */ int ichunk;
	/* 0x080 */ short frame_cnt;
	/* 0x082 */ short unk082;
	/* 0x084 */ short actor_cnt;
	/* 0x086 */ char unk086[0x16a];
	/* 0x1f0 */ moby *actors[16];
	/* 0x230 */ char unk230[0x10];
};
extern SceneActors Scene __asm__("Scene");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern MobyInstance *MobyInstancePermEnd __asm__("MobyInstancePermEnd");
extern int g_TransitionSpace_Amb __asm__("g_TransitionSpace_Amb");
void SetMobyLights(moby *, int, int, int, int) __asm__("SetMobyLights");
void PostUpdateMobyBsphere(moby *) __asm__("PostUpdateMobyBsphere");
bool Transition_UpdateMovie() __asm__("Transition_UpdateMovie");
void LevelTScene_VoxShuttle_UpdateMonitors() __asm__("LevelTScene_VoxShuttle_UpdateMonitors");
void LevelTScene_VoxShuttle_UpdateFX() __asm__("LevelTScene_VoxShuttle_UpdateFX");
void TransitionSpace_InitMoby(moby *) __asm__("TransitionSpace_InitMoby");
bool TransitionUpdate_ShuttleInterior(bool) __asm__("TransitionUpdate_ShuttleInterior");

int Transition_GetNumMoviesPlayed() __asm__("Transition_GetNumMoviesPlayed");
void Transition_UpdateMidSceneOrMovie() __asm__("Transition_UpdateMidSceneOrMovie");
void TransitionPostUpdate_ShuttleInterior(bool) __asm__("TransitionPostUpdate_ShuttleInterior");
struct TransitionData_Space { // 0x58
	/* 0x00 */ void *m_pPlanetTex;
	/* 0x08 */ u64 m_PlanetTex0;
	/* 0x10 */ char m_StrPlanetName[64];
	/* 0x50 */ unsigned char m_bMovieDone;
	/* 0x51 */ unsigned char m_bPlayingFinalAproach;
};
extern TransitionData_Space g_TransitionData_Space __asm__("g_TransitionData_Space");
struct SpaceShipClass {
	/* 0x00 */ char unk00[0x24];
	/* 0x24 */ float scale;
};
struct SpaceShip {
	/* 0x00 */ char unk00[0x24];
	/* 0x24 */ SpaceShipClass *pClass;
	/* 0x28 */ char unk28[0x69 - 0x28];
	/* 0x69 */ unsigned char alpha;
	/* 0x6a */ char unk6a[6];
	/* 0x70 */ float scale;
};
bool TransitionUpdate_Space(bool) __asm__("TransitionUpdate_Space");
extern PartInstance *PartInstances __asm__("PartInstances");
extern int PartIndexTop __asm__("PartIndexTop");
extern int TransitionSpace_MovieIds[] __asm__("TransitionSpace_MovieIds");
int Transition_GetMovieId() __asm__("Transition_GetMovieId");
void Transition_SetupNextMovie(int) __asm__("Transition_SetupNextMovie");
void TransitionPostUpdate_Space(bool) __asm__("TransitionPostUpdate_Space");
extern SCRN Scrn __asm__("Scrn");
extern int g_CurrentFontName __asm__("g_CurrentFontName");
int FontStringLength(const char *, int, float) __asm__("FontStringLength");
void FontPrint(float, float, unsigned long, char *, int, float, float, int, bool, unsigned long, float, float) __asm__("FontPrint");
void FontSet(int) __asm__("FontSet");
void SetupGifPaging(int) __asm__("SetupGifPaging");
void DoGifPaging() __asm__("DoGifPaging");
void VU1_addGSregister(unsigned int, unsigned long, int) __asm__("VU1_addGSregister");
void DrawTextShadow(int, int, int, int, int, int) __asm__("DrawTextShadow");
void TransitionDraw_Space(bool) __asm__("TransitionDraw_Space");

extern int g_TransitionSpaceLight __asm__("D_221F44");

GAME_SECTION(Transition_InitMobys) void Transition_InitMobys(void (*fnInit_)(moby *))
{
	moby *pMoby;
	int cActor;
	for (pMoby = MobyInstances; pMoby != MobyInstancePermEnd; pMoby++) {
		fnInit_(pMoby);
	}
	for (cActor = 0; cActor < Scene.actor_cnt; cActor++) {
		if (Scene.actors[cActor]) fnInit_(Scene.actors[cActor]);
	}
}

GAME_SECTION(TransitionPre_Undefined) bool TransitionPre_Undefined(unsigned int Arg1_, unsigned int Arg2_)
{
	Transition_LoadWad(false, false);
	FadeToBlack(6, 0);
	g_TransitionData_Undefined.m_Timer = 300;
	return true;
}

GAME_SECTION(TransitionUpdate_Undefined) bool TransitionUpdate_Undefined(bool bLevelLoadAlmostDone_)
{
	bool done = FastDecTimer(g_TransitionData_Undefined.m_Timer) != 0;
	Transition_UpdateScreenFade(Space.timer, 300, 0xf, 0xf);
	return done;
}

GAME_SECTION(TransitionDraw_Undefined) void TransitionDraw_Undefined()
{
}

GAME_SECTION(TransitionPre_E3) bool TransitionPre_E3(unsigned int Arg1_, unsigned int Arg2_)
{
	Transition_LoadWad(false, false);
	Transition_SetKeepLastFrame(true);
	return true;
}

GAME_SECTION(TransitionUpdate_E3) bool TransitionUpdate_E3(bool bLevelLoadAlmostDone_)
{
	if (!g_TransitionData_E3.m_bUnloadedSounds) {
		Transition_UnloadSounds();
		g_TransitionData_E3.m_bUnloadedSounds = 1;
	}
	return (FastDecTimer(g_TransitionData_E3.m_Timer) & bLevelLoadAlmostDone_) != 0;
}

extern "C" int sprintf(char *, const char *, ...);
extern "C" void *memset(void *, int, unsigned int);
extern "C" unsigned int strlen(const char *);
extern "C" char *strcpy(char *, const char *);
extern GSMEM GSmem __asm__("GSmem");
extern int gsFrame __asm__("gsFrame");
unsigned long UploadGSMemLinear(void *ram, int gs_loc, int width, int height) __asm__("UploadGSMemLinear");
void SetFontWindow(FontWindow *window, int win_top, int win_bot, int win_left, int win_right, int text_x, int text_y, int line_spacing, int flags) __asm__("SetFontWindow");
void FontPrintWindow(FontWindow *, unsigned long, char *, int, float, float, unsigned long) __asm__("FontPrintWindow");
void DrawRectOverlay(int top, int bot, int left, int right, unsigned long color) __asm__("DrawRectOverlay");
void TransitionDraw_E3(bool) __asm__("TransitionDraw_E3");
GAME_SECTION(TransitionDraw_E3) void TransitionDraw_E3(bool)
{
	FontWindow fontWindow;
	UploadGSMemLinear(g_TransitionData_E3.m_pImage, GSmem.draw, 0x200, 0x200);
	SetupGifPaging(1);
	strcpy(g_TransitionData_E3.m_Text, "Loading");
	if ((gsFrame & 3) == 0) {
		if (strlen(g_TransitionData_E3.m_TextDots) < 6) {
			g_TransitionData_E3.m_TextDots[strlen(g_TransitionData_E3.m_TextDots)] = '.';
			g_TransitionData_E3.m_TextDots[strlen(g_TransitionData_E3.m_TextDots) + 1] = 0;
		} else {
			memset(g_TransitionData_E3.m_TextDots, 0, 7);
		}
	}
	sprintf(g_TransitionData_E3.m_Text, "%s%s", g_TransitionData_E3.m_Text, g_TransitionData_E3.m_TextDots);
	SetFontWindow(&fontWindow, 0, Scrn.size_y, 0, Scrn.size_x, 0x14d, 0xe3, 0x10, 2);
	FontPrintWindow(&fontWindow, 0x80808080, g_TransitionData_E3.m_Text, strlen(g_TransitionData_E3.m_Text), 1.0f, 1.0f, 0x80000000);
	DoGifPaging();
	DrawRectOverlay(0x10e, 0x12c, 0x15e, 0x1d6, (int)0x80000000);
}

GAME_SECTION(TransitionSpace_ResetParticles) void TransitionSpace_ResetParticles()
{
	PartUpdate[0x61] = (void *)UpdatePart_097;
	PartUpdate[0x7f] = (void *)UpdatePart_127;
}

extern int screenMode __asm__("screenMode");
unsigned char g_UseLevel1Transitions __asm__("D_2209B4") GAME_GP_DATA = 0;
extern unsigned char g_save_planet_name[] __asm__("D_3DB7E0");
extern int TransitionSpace_Level1MovieIds[] __asm__("TransitionSpace_Level1MovieIds");
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern "C" char *strncpy(char *, const char *, unsigned int);
char *msg_string(int) __asm__("msg_string");
int Transition_GetLevelTo() __asm__("Transition_GetLevelTo");
void Transition_SetupMovieIds(int, int *, int) __asm__("Transition_SetupMovieIds");
void Transition_LoadPlanetTex(int, int &, void *) __asm__("Transition_LoadPlanetTex");
bool TransitionPre_Space(unsigned int, unsigned int) __asm__("TransitionPre_Space");
static inline s128 vec4Set(float x, float y, float z, float w)
{
	s128 _xy = wordsMergeLowNewFree(*(int *)&y, *(int *)&x);
	s128 _zw = wordsMergeLowNewFree(*(int *)&w, *(int *)&z);
	return wordsJoinLowFree(_zw, _xy);
}

/* Not byte-exact yet: 51 instruction words differ from retail (retail rematerializes each light vector constant per pextlw, with addiu for 0.0; ours shares them). */
GAME_SECTION(TransitionPre_Space) bool TransitionPre_Space(unsigned int Arg1_, unsigned int Arg2_)
{
	int Size;
	float f06 = 0.6f, fm06 = -0.6f, fm05 = -0.5f, f0 = 0.0f, fm04 = -0.4f, f08 = 0.8f;
	screenMode = 0;
	g_TransitionData_Space.m_bMovieDone = 0;
	g_TransitionData_Space.m_bPlayingFinalAproach = 0;
	int iLevelTo = Transition_GetLevelTo();
	Transition_SetKeepLastFrame(true);
	levelDef_t *pDef = GetLevelDef(ConvertLevelIndex(iLevelTo));
	if (g_UseLevel1Transitions) {
		if (g_save_planet_name[0] != 0) strncpy(g_TransitionData_Space.m_StrPlanetName, (char *)g_save_planet_name, 0x40);
	} else {
		strncpy(g_TransitionData_Space.m_StrPlanetName, msg_string(pDef->name_tag), 0x40);
	}
	Transition_LoadWad(true, false);
	Transition_LoadSounds(5, TransitionSpace_MovieIds);
	if (g_UseLevel1Transitions) {
		Transition_SetupMovieIds(4, TransitionSpace_Level1MovieIds + 1, TransitionSpace_Level1MovieIds[0]);
	} else {
		Transition_SetupMovieIds(4, TransitionSpace_MovieIds + 1, TransitionSpace_MovieIds[0]);
	}
	void *pTex = MemSlots.level_end;
	Transition_LoadPlanetTex(iLevelTo, Size, pTex);
	g_TransitionData_Space.m_pPlanetTex = pTex;
	MemSlots.level_end = (char *)pTex + Size;
	DirLights[0xe].dir_b.v = vec4Set(f06, f06, fm05, f0);
	g_TransitionSpaceLight = 0x2a2828;
	DirLights[0xe].dir_a.v = vec4Set(fm06, fm06, fm05, f0);
	DirLights[0xe].color_b.v = vec4Set(f06, f06, f06, fm04);
	DirLights[0xe].color_a.v = vec4Set(f08, f08, f08, fm04);
	Transition_SetupFirstMovie(Transition_GetMovieId());
	Transition_InitMobys(TransitionSpace_InitMoby);
	TransitionSpace_ResetParticles();
	Space.level_entry = 1;
	return true;
}

GAME_SECTION(TransitionSpace_InitMoby) void TransitionSpace_InitMoby(moby *pMoby_)
{
	int bUpdate = 0;
	int bLights = 0;
	switch (pMoby_->oClass) {
	case 0x1e03:
		pMoby_->pUpdate = (void *)TransitionSpace_UpdateMobySpace;
		pMoby_->modeBits |= 1;
		bUpdate = 1;
		bLights = 1;
		break;
	case 0x2766:
		bUpdate = 1;
		pMoby_->pUpdate = (void *)TransitionSpace_DrawMobyShip;
		bLights = 1;
		break;
	}
	if (bUpdate) {
		pMoby_->modeBits &= 0xfffd;
	} else {
		pMoby_->modeBits |= 2;
	}
	if (bLights) {
		SetMobyLights(pMoby_, g_TransitionSpaceLight, 0xe, 0xe, 0);
	}
}

GAME_SECTION(TransitionUpdate_Space) bool TransitionUpdate_Space(bool bLevelLoadAlmostDone_)
{
	bool bDone = false;
	moby *pMoby;
	float scale;
	SpaceShip *ship;
	for (pMoby = MobyInstances; pMoby < MobyInstancePermEnd; pMoby++) {
		PostUpdateMobyBsphere(pMoby);
	}
	g_TransitionData_Space.m_bMovieDone = Transition_UpdateMovie();
	if (g_TransitionData_Space.m_bMovieDone && bLevelLoadAlmostDone_) {
		bDone = g_TransitionData_Space.m_bPlayingFinalAproach != 0;
	}
	if (g_TransitionData_Space.m_bPlayingFinalAproach && Scene.frame_cnt - 0x50 < Scene.iframe) {
		ship = (SpaceShip *)Scene.actors[0];
		scale = ((float)(Scene.frame_cnt - Scene.iframe - 4) * 0.013157895f) >? 0.0f;
		ship->scale = ship->pClass->scale * scale;
		ship->alpha = 0x80 - (int)(scale * 128.0f);
	}
	return bDone;
}

GAME_SECTION(TransitionPostUpdate_Space) void TransitionPostUpdate_Space(bool bLevelLoadAlmostDone_)
{
	int MovieId;
	SpaceShip *ship;
	int max_alpha;
	PartInstance *pTerm;
	PartInstance *pPart;
	if (g_TransitionData_Space.m_bMovieDone) {
		Transition_CleanupMovie();
		if (Transition_GetNumMoviesPlayed() == 1) {
			Transition_UpdateMidSceneOrMovie();
		}
		if (!g_TransitionData_Space.m_bPlayingFinalAproach) {
			if (Transition_GetNumMoviesPlayed() > 0 && bLevelLoadAlmostDone_) {
				g_TransitionData_Space.m_bPlayingFinalAproach = 1;
				MovieId = TransitionSpace_MovieIds[0];
			} else {
				MovieId = Transition_GetMovieId();
			}
			Transition_SetupNextMovie(MovieId);
			Transition_InitMobys(TransitionSpace_InitMoby);
			Transition_ResetParticles();
			TransitionSpace_ResetParticles();
		}
	}
	if (g_TransitionData_Space.m_bPlayingFinalAproach) {
		Transition_UpdateScreenFade(Scene.iframe, Scene.frame_cnt + 1, 0xf, 0);
	} else {
		Transition_UpdateScreenFade(Scene.iframe, Scene.frame_cnt, 0xf, 0xf);
	}
	if (g_TransitionData_Space.m_bPlayingFinalAproach) {
		ship = (SpaceShip *)Scene.actors[0];
		max_alpha = 0;
		if (ship) {
			max_alpha = 0x80 - ship->alpha;
		}
		pTerm = PartInstances + PartIndexTop + 1;
		for (pPart = PartInstances; pPart < pTerm; pPart++) {
			if (!(pPart->type & 0x80)) {
				((u8 *)&pPart->rgba)[3] = (((u8 *)&pPart->rgba)[3] * max_alpha) >> 7;
			}
		}
	}
}

GAME_SECTION(TransitionSpace_UpdateMobySpace) void TransitionSpace_UpdateMobySpace(moby *pMoby_)
{
	RegisterDrawFunction(pRegistered_MobyDraws, TransitionSpace_DrawMobyPlanet, pMoby_);
}

struct FXRegistrySystemInternal;
void Transition_InitPlanetTex(void *, unsigned long &) __asm__("Transition_InitPlanetTex");
void FastMemCopy16(void *, void *, int) __asm__("FastMemCopy16");
void DrawQuad(FXRegistrySystemInternal *, QuadDef *, mtx4 *, int) __asm__("DrawQuad___dupe4");
extern int FXReg __asm__("FXReg");
extern vec4 Camera_pos __asm__("Camera");
/* the planet picture's quad corners and texture coordinates */
vec4 *TransitionPlanetCorners __asm__("D_2209B0") GAME_GP_DATA = 0;
extern float TransitionPlanetUVs[4][2] __asm__("D_3DC030");
static inline s128 tsdpSubXyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 tsdpMul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}
static inline s128 tsdpOnes()
{
	s128 v;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
	return v;
}
#define tsdpSumAcc(sum, v, weight, acc) { s128 v_ = (v), weight_ = (weight); __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight_), "j"(v_), "l"(acc)); }
static inline s128 tsdpTurn4(s128 v, const s128 *m)
{
	s128 r;
	int acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, %2, %3w" : "=j"(r) : "l"(acc), "j"(m[3]), "j"(v));
	return r;
}
static inline s128 tsdpTurned(s128 v, const s128 *m)
{
	s128 r[1];

	r[0] = tsdpTurn4(v, m);
	return r[0];
}
#define tsdpPairConstQ(out, loWord, hiWord) { int hi_, lo_; __asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" : "=r"(hi_), "=r"(lo_), "=r"(out) : "i"(hiWord), "i"(loWord)); }
static inline s128 tsdpJoin(s128 xy, s128 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
	return v;
}
static inline s128 tsdpCrossXyz(s128 old, s128 a, s128 b)
{
	s128 r;
	int acc;
	__asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	__asm__("vopmsub.xyz %0, %2, %3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(old));
	return r;
}
static inline s128 tsdpScaleXyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}
static inline s128 tsdpConstX(int word)
{
	s128 x;
	__asm__("li %0, %1" : "=r"(x) : "i"(word));
	return x;
}
/* vf0 is (0, 0, 0, 1), the last row of the matrix */
register s128 tsdpVf0 __asm__("vf0");
GAME_SECTION(TransitionSpace_DrawMobyPlanet) void TransitionSpace_DrawMobyPlanet(moby *pMoby)
{
	if (g_TransitionData_Space.m_bPlayingFinalAproach != 0) {
		QuadDef quad;
		s128 rows[4];
		s128 matrix[4];
		s128 pos;
		s128 dir;
		s128 xy, zw;
		int i;
		s128 r;
		s128 *unit;

		Transition_InitPlanetTex(g_TransitionData_Space.m_pPlanetTex, g_TransitionData_Space.m_PlanetTex0);
		pos = pMoby->pos.v;
		/* retail reads the vector it normalizes back through this address, held from here */
		unit = &r;
		__asm__("" : "+r"(unit));
		{
			int k;

			for (k = 3; k != -1; k--) {
			}
		}
		quad.clamp = 0;
		quad.tex0 = g_TransitionData_Space.m_PlanetTex0;
		quad.tex1 = 0xff9000000260;
		quad.alpha = 0x8000000044;
		FastMemCopy16(quad.st, TransitionPlanetUVs, 0x20);
		VU1_addGSregister(0x47, 0x5360b, 0);
		dir = tsdpSubXyz(Camera_pos.v, pos);
		/* dir scaled to length 1; a zero vector stays zero */
		{
			s128 saved[2], sum;
			int bits, acc, q;

			r = dir;
			tsdpSumAcc(sum, tsdpMul(dir, dir), tsdpOnes(), acc);
			saved[0] = sum;
			__asm__("vrsqrt Q, $vf0w, %1x" : "=h"(q) : "j"(sum));
			__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
			if (bits) {
				s128 t;
				__asm__("vwaitq" : : );
				t = *unit;
				__asm__("vmulq.xyz %0, %0, Q" : "+j"(t), "=h"(q) : "1"(q));
				*unit = t;
			} else {
				s128 zero;
				__asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(zero));
				r = saved[1] = zero;
			}
			dir = r;
		}
		tsdpPairConstQ(xy, 0, 0);
		tsdpPairConstQ(zw, 0xbf800000, 0);
		rows[0] = tsdpJoin(xy, zw);
		rows[1] = dir;
		rows[2] = tsdpCrossXyz(rows[0], dir, rows[0]);
		rows[3] = tsdpVf0;
		matrix[0] = rows[2];
		matrix[1] = rows[1];
		matrix[2] = tsdpScaleXyz(rows[0], tsdpConstX(0xbf800000));
		matrix[3] = pos;
		for (i = 0; i < 4; i++) {
			quad.rgba[i] = 0x80808080;
			quad.xyzw[i].v = tsdpScaleXyz(TransitionPlanetCorners[i].v, tsdpConstX(0x41c80000));
			quad.xyzw[i].v = tsdpTurned(quad.xyzw[i].v, matrix);
		}
		DrawQuad((FXRegistrySystemInternal *)&FXReg, &quad, 0, 0);
		VU1_addGSregister(0x47, 0x5360b, 0);
	}
}

GAME_SECTION(TransitionSpace_DrawMobyShip) void TransitionSpace_DrawMobyShip(moby *pMoby_)
{
	Level_TransitionFX(true);
}

/* declared without a size so GCC addresses it with lui/lw, as retail does */
extern int g_CurrentFontNameFar[] __asm__("g_CurrentFontName");

/* Not byte-exact yet: 15 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(TransitionDraw_Space) void TransitionDraw_Space(bool bLevelLoadAlmostDone_)
{
	int font_name;
	int len;
	int sizeY;
	int fade;
	int alpha;
	int y;
	long color;
	Transition_DefaultDraw(bLevelLoadAlmostDone_);
	if (g_TransitionData_Space.m_bPlayingFinalAproach && Scene.iframe > 0x1e) {
		font_name = g_CurrentFontNameFar[0];
		FontSet(0);
		len = FontStringLength(g_TransitionData_Space.m_StrPlanetName, -1, 1.2f);
		sizeY = Scrn.size_y;
		SetupGifPaging(1);
		fade = (Scene.iframe - 0x1e) * 2;
		if (fade > 0xa0) fade = 0xa0;
		alpha = (fade < 0x41) ? fade : 0x40;
		y = sizeY - 0x5a;
		color = (long)(fade << 0x18) | 0xc37a33;
		VU1_addGSregister(0x42, 0x8000000044, 0);
		VU1_addGSregister(0x47, 0x33001, 0);
		DrawTextShadow(sizeY - 0x5c, sizeY - 0x45, 0x56, len + 0x5e, alpha, 0);
		FontPrint(90.0f, (float)y, color, g_TransitionData_Space.m_StrPlanetName, -1, 1.2f, 1.2f, 0, 0, 0x80000000, 0.0f, 0.0f);
		FontSet(font_name);
		DoGifPaging();
	}
}

GAME_SECTION(TransitionPost_Space) void TransitionPost_Space()
{
	Transition_ResetParticles();
	Transition_CleanupMovie();
	TransitionSpace_ResetParticles();
	Space.ship_trans = 1;
}

GAME_SECTION(TransitionPre_ShuttleInterior) bool TransitionPre_ShuttleInterior(unsigned int Arg1_, unsigned int Arg2_)
{
	g_TransitionData_ShuttleInterior.m_bMovieDone = 0;
	g_TransitionData_ShuttleInterior.m_bPlayingFinalAproach = 0;
	Transition_LoadWad(true, false);
	Transition_SetupFirstMovie(0);
	Transition_InitMobys(TransitionShuttleInterior_InitMoby);
	Transition_LoadSounds(7, 0);
	return true;
}

GAME_SECTION(TransitionShuttleInterior_InitMoby) void TransitionShuttleInterior_InitMoby(moby *pMoby_)
{
	int bUpdate = 0;
	if (pMoby_->oClass == 0x216a || pMoby_->oClass == 0x2567) {
		pMoby_->pUpdate = 0;
		bUpdate = 1;
	}
	if (bUpdate) {
		pMoby_->modeBits &= 0xfffd;
		return;
	}
	pMoby_->modeBits |= 2;
}

GAME_SECTION(TransitionUpdate_ShuttleInterior) bool TransitionUpdate_ShuttleInterior(bool bLevelLoadAlmostDone_)
{
	moby *pMoby;
	for (pMoby = MobyInstances; pMoby < MobyInstancePermEnd; pMoby++) {
		PostUpdateMobyBsphere(pMoby);
	}
	g_TransitionData_ShuttleInterior.m_bMovieDone = Transition_UpdateMovie();
	bool bDone = g_TransitionData_ShuttleInterior.m_bMovieDone != 0;
	LevelTScene_VoxShuttle_UpdateMonitors();
	LevelTScene_VoxShuttle_UpdateFX();
	return bDone;
}

GAME_SECTION(TransitionPostUpdate_ShuttleInterior) void TransitionPostUpdate_ShuttleInterior(bool bLevelLoadAlmostDone_)
{
	if (g_TransitionData_ShuttleInterior.m_bMovieDone) {
		Transition_CleanupMovie();
		if (Transition_GetNumMoviesPlayed() == 1) {
			Transition_UpdateMidSceneOrMovie();
		}
		if (!g_TransitionData_ShuttleInterior.m_bPlayingFinalAproach) {
			g_TransitionData_ShuttleInterior.m_bPlayingFinalAproach = 1;
		}
	}
	Transition_UpdateScreenFade(Scene.iframe, Scene.frame_cnt, 0xf, 0xf);
}

GAME_SECTION(TransitionDraw_ShuttleInterior) void TransitionDraw_ShuttleInterior(bool b)
{
	Space.level_entry = 1;
	UpdateSceneMonitors();
	Space.level_entry = 0;
	Transition_DefaultDraw(b);
}

GAME_SECTION(TransitionPost_ShuttleInterior) void TransitionPost_ShuttleInterior()
{
	Transition_ResetParticles();
	Transition_CleanupMovie();
}
