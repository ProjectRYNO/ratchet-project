// GAME_EXTRA_FLAGS: -G16
/* retail update was built with -G16 (OpenRAC cflags); mode_sceneUnInit matches only with it */
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "draw.h"
#include "globals.h"
#include "stream.h"
#include "npc.h"
#include "guber/Hero.h"
#include "fastfunc.h"



extern int LameShadowCnt __asm__("LameShadowCnt");
void CleanRegisteredDraws() __asm__("CleanRegisteredDraws");
void Camera_DestroyReticule(moby *) __asm__("Camera_DestroyReticule");
void ResetGameCounters() __asm__("ResetGameCounters");
extern moby *MobyInstancePermEnd __asm__("MobyInstancePermEnd");
void HideMobysForScene(int) __asm__("HideMobysForScene");


GAME_SECTION(ResetGameCounters) void ResetGameCounters()
{
	CleanRegisteredDraws();
	LameShadowCnt = 0;
	Camera_DestroyReticule(0);
}

JUNK_ASM(func_004E55B8,
	"\tsw $3, 0x0($28)\n"
	"\tnop\n");

GAME_SECTION(HideMobysForScene) void HideMobysForScene(int hide)
{
	for (moby *pmoby = MobyInstancePermEnd; pmoby->state != 0xff; pmoby++) {
		if (pmoby->state & 0x80) continue;
		if (pmoby->oClass != 0x183a && pmoby->oClass != 0x183c) continue;
		if (hide) pmoby->modeBits |= 0x80;
		else pmoby->modeBits &= ~0x80;
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update", mode_sceneInit);

extern float ScreenFade[1] __asm__("ScreenFade");
extern StreamInterface StreamSys __asm__("StreamSys");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern SceneDef Scene __asm__("Scene");
extern MemSlotsUpper MemSlotsUpperView __asm__("D_0023AB10");
extern int LetterBoxOn __asm__("LetterBoxOn");
extern int LetterBoxPixels __asm__("LetterBoxPixels");
extern int ScreenFlash[4] __asm__("ScreenFlash");
extern int SceneScreenFade __asm__("SceneScreenFade");
extern unsigned char LevelFogR __asm__("LevelFogR");
extern unsigned char LevelFogG __asm__("LevelFogG");
extern unsigned char LevelFogB __asm__("LevelFogB");
extern float LevelFogNearDist __asm__("LevelFogNearDist");
extern float LevelFogFarDist __asm__("LevelFogFarDist");
extern float LevelFogNearIntensity __asm__("LevelFogNearIntensity");
extern float LevelFogFarIntensity __asm__("LevelFogFarIntensity");
extern ViewContext VC __asm__("VC");
extern int g_gameType __asm__("g_gameType");
extern Hero *g_Hero[10] __asm__("g_Hero");
extern npcMode NPC __asm__("D_23EE00");
extern void (*SceneEndFunc)(void *) __asm__("SceneEndFunc");
extern void *SceneEndParam __asm__("SceneEndParam");
extern MovieQueue gMovieQueue __asm__("gMovieQueue");
extern int pendingGameMode __asm__("pendingGameMode");
void FadeToBlack(int, unsigned int) __asm__("FadeToBlack");
void ResetTieLightingCache() __asm__("ResetTieLightingCache");
void VU1_initChain() __asm__("VU1_initChain");
void VU1_setBufSizeByLevel() __asm__("VU1_setBufSizeByLevel");
void UnloadNpcMobys() __asm__("UnloadNpcMobys");
void UpdateFog(int) __asm__("UpdateFog");
void UpdateViewContext() __asm__("UpdateViewContext");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
float GetGroundZ(s128, s32, float, moby *, float) __asm__("GetGroundZ");
void MakeVisible(Hero *) __asm__("MakeVisible");
void Warp(Hero *, vec4 &, vec4f &, s32, s32, s32, bool, bool) __asm__("Warp");
void music_UnpauseDelay(int time) __asm__("music_UnpauseDelay");
/* the Hero vtable slot that sets the hero's state; dltypes records no vtable layout */
struct HeroStateVtbl {
	/* 0x00 */ void *slots[15];
	/* 0x3c */ void (*setState)(Hero *, int, int, int, int);
};
/* the z of a vector set to a float, the other lanes kept */
static inline s128 msuSetZ(s128 v, float z)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(z));
	__asm__("vaddx.z %0, $vf0, %1x" : "+j"(v) : "j"(x));
	return v;
}
static inline float msuVecZ(s128 v)
{
	s128 bits;
	float z;
	__asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(z), "=&r"(bits) : "r"(v));
	return z;
}
#define msuConst(value) ({ float c_; __asm__ volatile("li.s %0, %1" : "=f"(c_) : "F"((float)(value))); c_; })
/* msuConst: a float constant loaded where it is used: retail leaves it in the loop, where SN GCC would hoist it */
void mode_sceneUnInit() __asm__("mode_sceneUnInit");
GAME_SECTION(mode_sceneUnInit) void mode_sceneUnInit()
{
	int i;
	int j;
	int k;

	if (ScreenFade[0] < 0.5f) {
		FadeToBlack(8, 0);
	} else {
		FadeToBlack(2, 0);
	}
	StreamSys.StopAll(0, 0x12c, 0, 0);
	if (*gNumLocalHeroes >= 2) {
		ResetTieLightingCache();
	}
	MemSlotsUpperView.vu1_chain1 = Scene.vu1_chain_stash[1];
	VU1_initChain();
	VU1_setBufSizeByLevel();
	UnloadNpcMobys();
	LetterBoxOn = 0;
	LetterBoxPixels = 0;
	for (i = 0; i < 4; i++) {
		ScreenFlash[i] = 0;
		SceneScreenFade = 0;
	}
	ResetGameCounters();
	LevelFogR = Scene.level_fog_r;
	LevelFogG = Scene.level_fog_g;
	LevelFogB = Scene.level_fog_b;
	LevelFogNearDist = Scene.level_fog_near_dist;
	LevelFogFarDist = Scene.level_fog_far_dist;
	LevelFogNearIntensity = Scene.level_fog_near_intensity;
	LevelFogFarIntensity = Scene.level_fog_far_intensity;
	UpdateFog(0);
	VC.xratio = 0.62f;
	UpdateViewContext();
	for (j = 0; j < Scene.actor_cnt; j++) {
		MobyInstance *pActor = Scene.actors[j];
		if (pActor != 0) {
			pActor->pVar = 0;
			DeleteMoby(pActor);
			Scene.actors[j] = 0;
		}
	}
	HideMobysForScene(0);
	if (g_gameType == 0) {
		Hero *pHero;
		float ground;

		for (k = 0; pHero = g_Hero[k], k < 10; k++) {
			if (pHero != 0 && pHero->pMoby != 0) {
				((HeroStateVtbl *)pHero->__vtable)->setState(pHero, 0, 2, 0, 1);
				ground = GetGroundZ(pHero->pos.v, 0, 0.5f, 0, 32.0f);
				if (ground > 2.0f) {
					s128 pos = pHero->pos.v;
					float limit = msuConst(4.5f);
					if (fastAbs(msuVecZ(pos) - ground) < limit) {
						pHero->pos.v = msuSetZ(pHero->pos.v, ground);
					}
				}
				pHero->invisible = 0;
				MakeVisible(pHero);
				if (Scene.hero_warp_active != 0) {
					float floor = GetGroundZ(Scene.hero_warp_pos.v, 0, 0.5f, 0, 32.0f);
					if (floor > 2.0f && fastAbs(msuVecZ(Scene.hero_warp_pos.v) - floor) < 2.0f) {
						Scene.hero_warp_pos.v = msuSetZ(Scene.hero_warp_pos.v, floor);
					}
					Warp(pHero, Scene.hero_warp_pos, Scene.hero_warp_rot, 0, 1, 1, 0, 1);
				}
			}
		}
	}
	if (NPC.pMoby != 0) {
		NPC.pMoby->modeBits &= 0xfffe;
		if (NPC.pMoby != 0) {
			MobyInstance *pMoby = NPC.pMoby;
			npcVars *vars = NPC.vars;
			NPC.pMoby = 0;
			NPC.vars = 0;
			UpdateNPCState(pMoby, vars, 1);
		}
	}
	music_UnpauseDelay(0x1e);
	if (SceneEndFunc != 0 && gMovieQueue.mItemCount == 0 && pendingGameMode != 2 && pendingGameMode != 1) {
		SceneEndFunc(SceneEndParam);
		SceneEndFunc = 0;
		SceneEndParam = 0;
	}
}
