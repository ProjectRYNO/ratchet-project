// GAME_EXTRA_FLAGS: -G16
/* retail update was built with -G16 (matching retail flags); mode_sceneUnInit matches only with it */
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "draw.h"
#include "globals.h"
#include "stream.h"
#include "npc.h"
#include "guber/Hero.h"
#include "fastfunc.h"
#include "gameglobals.h"



extern int LameShadowCnt __asm__("LameShadowCnt");
void CleanRegisteredDraws() __asm__("CleanRegisteredDraws");
void Camera_DestroyReticule(moby *) __asm__("Camera_DestroyReticule");
void ResetGameCounters() __asm__("ResetGameCounters");
extern moby *MobyInstancePermEnd __asm__("MobyInstancePermEnd");
void HideMobysForScene(int) __asm__("HideMobysForScene");
extern float ScreenFade[4] __asm__("ScreenFade");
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
/* the word after TieCacheList: the tie cache size */
extern int TieCacheSize __asm__("D_221D84");
extern unsigned int MoviesPlayedRecord[] __asm__("MoviesPlayedRecord");
void TagMoviesAsPlayed(MovieQueue *) __asm__("TagMoviesAsPlayed");
int GetMovieOffset(int) __asm__("GetMovieOffset");
extern int gFadeVolumes[6] __asm__("gFadeVolumes");
void music_Pause(int) __asm__("music_Pause");
int music_Sync(int) __asm__("music_Sync");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
extern COLL_DAM_OUT CollDamage[64] __asm__("CollDamage");
/* the scene's seven 0x40-byte channel blocks, cleared at each scene start */
extern unsigned char SceneChannels[7][0x40] __asm__("D_326880");
extern int SceneCameraBackup __asm__("SceneCameraBackup");
extern float SceneCameraFovMult __asm__("SceneCameraFovMult");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
void Help_Kill() __asm__("Help_Kill");
extern int gameMode __asm__("gameMode");
void MakeInvisible(Hero *) __asm__("MakeInvisible");
extern int Level __asm__("Level");
extern int g_gameRules __asm__("g_gameRules");
int LoadNpcSubtitles(int, int) __asm__("LoadNpcSubtitles");
int LoadNpcMobys(int, int) __asm__("LoadNpcMobys");
void Sync(int) __asm__("Sync");
int PreLoadNpcChunk(int) __asm__("PreLoadNpcChunk");
void ParseNpcMobys() __asm__("ParseNpcMobys");
void ParseNpcChunk() __asm__("ParseNpcChunk");
void FastMemCopyReverse16(void *, void *, int) __asm__("FastMemCopyReverse16");
void sound_Update() __asm__("sound_Update");
extern "C" int sceGsSyncV(int) __asm__("sceGsSyncV");
extern float NtscPalFrameTimeInSecondsFloat __asm__("NtscPalFrameTimeInSecondsFloat");
extern music_Globals Music __asm__("Music");
/* the handle of the scene's speech stream */
unsigned int SceneStreamHandle __asm__("D_2206E4") GAME_GP_DATA = 0;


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

/* sets the six fade volumes to one value */
static inline void msiSetFadeVolumes(int value)
{
	int i;
	for (i = 5; i >= 0; i--) gFadeVolumes[i] = value;
}
/* the level number the npc files are kept under */
static inline int msiNpcLevel()
{
	int level = Level;
	if (g_gameType == 0 && g_gameRules == 1) level -= 0x14;
	return level;
}
void mode_sceneInit(int absolute_scene_id) __asm__("mode_sceneInit");
GAME_SECTION(mode_sceneInit) void mode_sceneInit(int absolute_scene_id)
{
	int stream_state;
	int scene_id;
	int load_mobys;

	if (*gNumLocalHeroes >= 2) {
		ResetTieLightingCache();
		TieCacheSize = 0x10000;
	}
	if (absolute_scene_id >= 0) MoviesPlayedRecord[(unsigned int)absolute_scene_id >> 5] |= 1 << (absolute_scene_id & 0x1f);
	TagMoviesAsPlayed(&gMovieQueue);
	scene_id = GetMovieOffset(absolute_scene_id);
	if (scene_id < 0) {
		msiSetFadeVolumes(0x400);
		return;
	}
	if (Scene.pre_init == 0) {
		music_Pause(0);
		music_Sync(0);
	}
	FastMemSet(&Scene, 0, 0x230);
	FastMemSet((char *)CollDamage + 0x1000, 0, 0x40);
	{
		unsigned char *channel = SceneChannels[0];
		int i;
		for (i = 0; i < 7; i++) {
			FastMemSet(channel, 0, 0x40);
			channel += 0x40;
		}
	}
	SceneCameraBackup = 0;
	SceneCameraFovMult = 1.0f;
	Scene.scene_id = scene_id;
	Scene.iframe = 0;
	Scene.ichunk = 0;
	FadeToBlack(2, 0);
	Scene.mem_alloc_base = (char *)(Scene.vu1_chain_stash[0] = MemSlots.vu1_chain[0]) + 0x20000;
	Scene.mem_alloc_top = (char *)(Scene.vu1_chain_stash[1] = MemSlots.vu1_chain[1]) + vu1_bufSize;
	Scene.mem_chunk_comp = 0;
	Scene.mem_chunk_uncomp = 0;
	Scene.mobyload = 0;
	Scene.subtitles = 0;
	vu1_bufSize = 0x10000;
	MemSlots.vu1_chain[1] = (char *)MemSlots.vu1_chain[0] + 0x10000;
	VU1_initChain();
	Help_Kill();
	{
		int i;
		for (i = 0; i < 4; i++) {
			ScreenFade[i] = 1.0f;
			ScreenFlash[i] = 0;
		}
	}
	gameMode = 2;
	Scene.level_fog_r = LevelFogR;
	Scene.level_fog_g = LevelFogG;
	Scene.level_fog_b = LevelFogB;
	Scene.level_fog_near_dist = LevelFogNearDist;
	Scene.level_fog_far_dist = LevelFogFarDist;
	Scene.level_fog_near_intensity = LevelFogNearIntensity;
	Scene.level_fog_far_intensity = LevelFogFarIntensity;
	SceneScreenFade = 0;
	if (g_gameType == 0) {
		int iHeroLoopIndex = 0;
		Hero *pLoopHero = g_Hero[0];
		do {
			if (pLoopHero != 0 && pLoopHero->pMoby != 0) {
				((HeroStateVtbl *)pLoopHero->__vtable)->setState(pLoopHero, 0x63, 2, 0, 1);
				pLoopHero->invisible = 1;
				MakeInvisible(pLoopHero);
			}
			iHeroLoopIndex++;
			pLoopHero = g_Hero[iHeroLoopIndex];
		} while (iHeroLoopIndex < 10);
	}
	if (NPC.pMoby != 0) NPC.pMoby->modeBits |= 1;
	LetterBoxOn = 1;
	LetterBoxPixels = 0x34;
	if (Music.loading != 0) music_Sync(1);
	if (bootSettings.SubtitlesActive & 0xff) LoadNpcSubtitles(msiNpcLevel(), scene_id);
	load_mobys = LoadNpcMobys(msiNpcLevel(), scene_id);
	{
		char *base = (char *)Scene.mem_alloc_base;
		Scene.mem_chunk_comp = base;
		Scene.mem_chunk_uncomp = base + 0x28000;
		Scene.mem_alloc_base = base + 0x28000;
	}
	Sync(1);
	PreLoadNpcChunk(0);
	Sync(1);
	if (load_mobys) ParseNpcMobys();
	HideMobysForScene(1);
	if (Music.loading != 0) music_Sync(1);
	Scene.mem_chunk_uncomp = Scene.mem_alloc_base;
	ParseNpcChunk();
	{
		int biggest_chunk_comp;
		void *old_chunk_comp;

		Scene.mem_chunk_uncomp = (char *)Scene.mem_alloc_top - (Scene.biggest_chunk_uncomp << 11);
		biggest_chunk_comp = Scene.biggest_chunk_comp << 11;
		old_chunk_comp = Scene.mem_chunk_comp;
		Scene.mem_chunk_comp = (char *)Scene.mem_chunk_uncomp - biggest_chunk_comp;
		Scene.mem_alloc_top = Scene.mem_chunk_comp;
		FastMemCopyReverse16(Scene.mem_chunk_comp, old_chunk_comp, biggest_chunk_comp);
	}
	ParseNpcChunk();
	vu1_bufSize = (((char *)Scene.mem_alloc_top - (char *)MemSlots.vu1_chain[0]) >> 1) & 0xfffffff0;
	MemSlots.vu1_chain[1] = (char *)MemSlots.vu1_chain[0] + vu1_bufSize;
	VU1_initChain();
	StreamSys.StopAll(1, 0x12c, 0, 0);
	SceneStreamHandle = StreamSys.Queue(Scene.scene_id, 3, 0, 0);
	{
		int i;
		for (i = 5; i >= 0; i--) gFadeVolumes[i] = 0x400;
	}
	{
		int numWaits = 0;
		do {
			sound_Update();
			sceGsSyncV(0);
			if (numWaits++ > 300) break;
			StreamSys.GetState(SceneStreamHandle, &stream_state);
		} while (stream_state != 4);
	}
	StreamSys.SetGain(SceneStreamHandle, 0.75f);
	Scene.speech_adjust = 0;
	StreamSys.Start(SceneStreamHandle);
	StreamSys.Update(NtscPalFrameTimeInSecondsFloat);
	PreLoadNpcChunk(1);
	{
		int wait;
		for (wait = 0; Scene.speech_adjust < wait; wait--) sceGsSyncV(0);
	}
}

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
