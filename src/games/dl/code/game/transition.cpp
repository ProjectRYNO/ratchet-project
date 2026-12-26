#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "gameglobals.h"
#include "draw.h"
#include "globals.h"
#include "fs.h"
#include "memcard.h"
#include "sound.h"
#include "mathfunc_inline.h"
#include "tables.h"
#include "guber/LevelBox.h"
#include "guber/RemoteHero.h"
#include "guber/Hero.h"
#include "mobyfunc.h"
#include "wad.h"
#include "lights.h"
#include "tfragfunc.h"
#include "partfunc.h"
struct FXRegistrySystemInternal;


extern SpaceDef Space __asm__("Space");
extern unsigned char g_TransitionMoviePlayed[0x10] __asm__("g_TransitionMoviePlayed");
struct PifHeader;
unsigned long QueuePifLoad(PifHeader *) __asm__("QueuePifLoad");
void Transition_ParseMovie(int) __asm__("Transition_ParseMovie");
void ParseSpaceSceneChunk(int) __asm__("ParseSpaceSceneChunk");
void Transition_UpdateMovieMobys() __asm__("Transition_UpdateMovieMobys");
void Transition_InitPlanetTex(void *, unsigned long &) __asm__("Transition_InitPlanetTex");
void Transition_ResetPlayedMovies() __asm__("Transition_ResetPlayedMovies");
void Transition_SetupFirstMovie(int) __asm__("Transition_SetupFirstMovie");
void Transition_SetupNextMovie(int) __asm__("Transition_SetupNextMovie");


/* Data transition.cpp defines (reached through $gp outside delay slots, or delay-slot only and named
 * g_Transition* in the prototype). */
typedef bool (*fnTransition_Update)();
typedef void (*fnTransition_PostUpdate)(bool);
typedef void (*fnTransition_Draw)(int);
int g_LevelTransitions_LevelTo __asm__("g_LevelTransitions_LevelTo") GAME_GP_DATA = 0;
int g_LevelTransitions_LevelFrom __asm__("g_LevelTransitions_LevelFrom") GAME_GP_DATA = 0;
fnTransition_Update g_fnTransitionUpdate __asm__("D_220938") GAME_GP_DATA = 0;
fnTransition_PostUpdate g_fnTransitionPostUpdate __asm__("D_22093C") GAME_GP_DATA = 0;
fnTransition_Draw g_fnTransitionDraw __asm__("D_220940") GAME_GP_DATA = 0;
unsigned int g_TransitionFlags __asm__("D_220954") GAME_GP_DATA = 0;
int g_TransitionNumMoviesPlayed __asm__("D_22095C") GAME_GP_DATA = 0;
unsigned int g_TransitionNumSounds __asm__("D_220960") GAME_GP_DATA = 0;
float g_TransitionFade __asm__("D_220970") GAME_GP_DATA = 0;
unsigned char g_bTransitionKeepLastFrame __asm__("D_220975") GAME_GP_DATA = 0;
int g_TransitionNumMovieIds __asm__("D_220978") GAME_GP_DATA = 0;
int g_TransitionFinalMovieId __asm__("D_22097C") GAME_GP_DATA = 0;
int g_SpaceScene __asm__("g_SpaceScene") GAME_GP_DATA = 0;
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
extern int gameMode __asm__("gameMode");
extern int worldUpdateTime __asm__("worldUpdateTime");
extern int active_vu1_mpg __asm__("active_vu1_mpg");
extern int PartIndexNext __asm__("PartIndexNext");
extern int PartIndexTop __asm__("PartIndexTop");
extern int PartActiveCnt __asm__("PartActiveCnt");
extern int JointCacheNumEntries __asm__("JointCacheNumEntries");
extern int g_TransitionSoundIds[16] __asm__("g_TransitionSoundIds");
extern void *g_TransitionSoundBanks[16] __asm__("g_TransitionSoundBanks");
extern int g_TransitionSoundHandles[16] __asm__("g_TransitionSoundHandles");
extern int g_TransitionMovieIds[16] __asm__("g_TransitionMovieIds");
extern music_Globals Music __asm__("Music");
extern SceneDef Scene __asm__("Scene");
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern GSMEM GSmem __asm__("GSmem");
extern "C" {
	int snd_FlushSoundCommands();
	void snd_StartCaching();
	void snd_SendCache();
	void snd_UnloadBank(void *);
	void snd_ResolveBankXREFS();
	void snd_PlaySoundVolPanPMPB_CB(void *, int, int, int, int, int, void (*)(unsigned int, unsigned long), unsigned long);
	void BankLoadFromEE_SpuLoc_CB(unsigned int, unsigned int, unsigned int, void (*)(unsigned int, unsigned long), unsigned long);
	int sceGsSyncV(int);
}
void sound_BasicCB(unsigned int, unsigned long) __asm__("sound_BasicCB");
void VoiceProcess() __asm__("VoiceProcess");
void nwUpdate() __asm__("nwUpdate");
void UpdateParts() __asm__("UpdateParts");
void ComposeCameraMatrix() __asm__("ComposeCameraMatrix");
void ResetGsRegisters() __asm__("ResetGsRegisters");
void AA_BlurPass() __asm__("AA_BlurPass");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
void SetupSkyGifPaging() __asm__("SetupSkyGifPaging");
void SkyLevelGeneric() __asm__("SkyLevelGeneric");
void DoSkyGifPaging() __asm__("DoSkyGifPaging");
void VU1_addGSregister(unsigned int, unsigned long, int) __asm__("VU1_addGSregister");
void mode_movieInit(int) __asm__("mode_movieInit");
void mode_movieUnInit() __asm__("mode_movieUnInit");
void UpdateModeMovie(void *, unsigned int, void *, unsigned int, void *, unsigned int) __asm__("UpdateModeMovie");
int Transition_GetDropshipTexture(int) __asm__("Transition_GetDropshipTexture");
int Transition_GetLandStalkerTexture(int) __asm__("Transition_GetLandStalkerTexture");
int Transition_GetLevelTo() __asm__("Transition_GetLevelTo");
int Transition_GetLevelFrom() __asm__("Transition_GetLevelFrom");
void Transition_LoadSoundBank(void *, int *, int, int) __asm__("Transition_LoadSoundBank");
void Transition_PlaySound_cb(unsigned int, unsigned long) __asm__("Transition_PlaySound_cb");
void Transition_PlaySound(int) __asm__("Transition_PlaySound");
void Transition_UnloadSounds() __asm__("Transition_UnloadSounds");
void Transition_CleanupMovie() __asm__("Transition_CleanupMovie");
void Transition_Draw(int) __asm__("Transition_Draw");
void Transition_PostDraw() __asm__("Transition_PostDraw");
bool Transition_Update(bool) __asm__("Transition_Update");
void Transition_DrawSky() __asm__("Transition_DrawSky");
void Transition_SetupMovieIds(int, int *, int) __asm__("Transition_SetupMovieIds");
int Transition_GetNumMoviesPlayed() __asm__("Transition_GetNumMoviesPlayed");
void Transition_ResetParticles() __asm__("Transition_ResetParticles");
void Transition_SetScreenFade(float) __asm__("Transition_SetScreenFade");
void Transition_UpdateMidSceneOrMovie() __asm__("Transition_UpdateMidSceneOrMovie");
void Transition_DoMovieMpeg() __asm__("Transition_DoMovieMpeg");
void Transition_DoMovieNpc() __asm__("Transition_DoMovieNpc");
void Transition_SetKeepLastFrame(int) __asm__("Transition_SetKeepLastFrame");

extern int PlanetTexLookup[36] __asm__("D_3DBF10");
int FastDecompress(void *, void *) __asm__("FastDecompress");
void Transition_UpdateScreenFade(int, int, int, int) __asm__("Transition_UpdateScreenFade");
void Transition_LoadPlanetTex(int, int &, void *) __asm__("Transition_LoadPlanetTex");
extern int vu1_bufSize __asm__("vu1_bufSize");
void FastMemSet(void *, int, int) __asm__("FastMemSet");

extern unsigned int MoviesPlayedRecord[] __asm__("MoviesPlayedRecord");
bool Transition_QueueMidSceneOrMovie(int, int, int) __asm__("Transition_QueueMidSceneOrMovie");
extern long _dma_1[] __asm__("D_1170D0");
void VU0_loadMicroProgram(long *) __asm__("VU0_loadMicroProgram");
bool Transition_UpdateMovieCamera() __asm__("Transition_UpdateMovieCamera");
bool Transition_UpdateMovie() __asm__("Transition_UpdateMovie");
int MB_rand(int) __asm__("MB_rand");
int Transition_GetMovieId() __asm__("Transition_GetMovieId");

extern memcard_globals g_memcard __asm__("D_171948");
unsigned char g_bLevelLoadAlmostDone __asm__("D_220950") GAME_GP_DATA = 0;
unsigned char g_bLevelLoadComplete __asm__("D_220951") GAME_GP_DATA = 0;
typedef void (*fnTransition_Post)();
fnTransition_Post g_fnTransitionPost __asm__("D_220944") GAME_GP_DATA = 0;
extern float NtscPalFrameTimeInSecondsFloat __asm__("NtscPalFrameTimeInSecondsFloat");
void memcard_Update() __asm__("memcard_Update");
void UpdateMCState() __asm__("UpdateMCState");
int LoadLevelData() __asm__("LoadLevelData");
void DMAC_VIF1_Disable() __asm__("DMAC_VIF1_Disable");
void ResetDrawGlobals() __asm__("ResetDrawGlobals");
void Transition_Post() __asm__("Transition_Post");
extern SoundGlobals Sound __asm__("Sound");
struct TrSFXHeader {
	/* 0x00 */ char unk00[0x2c];
	/* 0x2c */ int sram_size;
};
struct TrSFXBlock {
	/* 0x00 */ char unk00[0x18];
	/* 0x18 */ TrSFXHeader hdr;
};
struct TrHdr {
	/* 0x00 */ int unk00[2];
	/* 0x08 */ int main_offset;
	/* 0x0c */ int unk0c[0x2a];
	/* 0xb4 */ int sound_offsets[16];
};
extern _HeroSave HeroSave __asm__("HeroSave");
static inline int GetPoints() { return HeroSave.points; }
static inline int GetGreenBadges() { return HeroSave.greenBadges; }
static inline int GetBlueBadges() { return HeroSave.blueBadges; }
static inline int GetGoldBadges() { return HeroSave.goldBadges; }
static inline int GetBlackBadges() { return HeroSave.blackBadges; }
void Transition_SetupMidSceneOrMovie() __asm__("Transition_SetupMidSceneOrMovie");
unsigned char g_bTransitionBlur __asm__("D_220974") GAME_GP_DATA = 0;
extern int g_newlevelnum __asm__("g_newlevelnum");
extern unsigned char InFrontEnd __asm__("InFrontEnd");
extern int OcclUpdate __asm__("OcclUpdate");
extern int gsFrame __asm__("gsFrame");
extern int LevelLoadState __asm__("LevelLoadState");
int memcard_Save(int, int) __asm__("memcard_Save");
void Transition_SetupForFrontend() __asm__("Transition_SetupForFrontend");
bool Transition_Pre() __asm__("Transition_Pre");
void Transition_DisplayPassBlur() __asm__("Transition_DisplayPassBlur");
void VU1_sendChain() __asm__("VU1_sendChain");
void VU1_swapChain() __asm__("VU1_swapChain");
void VU1_syncChain(int) __asm__("VU1_syncChain");
void PutDrawBufferSmall() __asm__("PutDrawBufferSmall");
void PutDrawBufferLarge() __asm__("PutDrawBufferLarge");
void ClearDrawBufferLarge(int) __asm__("ClearDrawBufferLarge");
void AA_DisplayPass(int) __asm__("AA_DisplayPass");
void UpdatePad() __asm__("UpdatePad___dupe2");
void UpdateOcclusion() __asm__("UpdateOcclusion");
void FadeToBlack(int, unsigned int) __asm__("FadeToBlack");
bool Transition_Update(unsigned char) __asm__("Transition_Update");
static inline void NetUpdate()
{
	if (g_gameType == 1) {
		VoiceProcess();
		nwUpdate();
	}
}
bool Transition_DoTransition() __asm__("Transition_DoTransition");
typedef unsigned int qword_t[4];
extern qword_t *vu1_bufPtr __asm__("vu1_bufPtr");
extern qword_t gs_regs_blur_copy[] __asm__("D_3DBFA0");
extern qword_t aaDisplayRegs[] __asm__("aaDisplayRegs");
extern qword_t gs_regs_normal[] __asm__("gs_regs_normal");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
extern char OcclVisibility[] __asm__("OcclVisibility");
extern void *LevelSounds __asm__("LevelSounds");
extern int Level __asm__("Level");
void mode_requestChange(int, int, int, int, char *) __asm__("mode_requestChange");
void mode_doChange() __asm__("mode_doChange");
void MobyResetAnimLayerCache() __asm__("MobyResetAnimLayerCache");
extern "C" void snd_SetReverbEx(int, int, int, int, int);
void sound_StopAllSounds() __asm__("sound_StopAllSounds");
void music_Stop() __asm__("music_Stop");
void MCSTATE_ClearCommand(int) __asm__("MCSTATE_ClearCommand");
int music_Sync(int) __asm__("music_Sync");
void LoadFrontData() __asm__("LoadFrontData");
extern int memcard_icon_delay __asm__("memcard_icon_delay");
extern int g_lastlevelnum __asm__("D_21DA78");
void SetupGifPaging(int) __asm__("SetupGifPaging");
void DoGifPaging() __asm__("DoGifPaging");
unsigned long GetEffectTex(int, int) __asm__("GetEffectTex");
void DrawSprite(int, int, int, int, int, int, int, int, unsigned long, unsigned long) __asm__("DrawSprite");
void Hud_DrawRotatedSprite16(float, float, float, float, float, int, int, unsigned long) __asm__("Hud_DrawRotatedSprite16");
void DrawScreenOverlay(int, int, int, int) __asm__("DrawScreenOverlay");
extern int g_ActiveDrawPane __asm__("g_ActiveDrawPane");
extern int g_ActiveDrawFrustum __asm__("g_ActiveDrawFrustum");
extern int g_BloomFlag __asm__("g_BloomFlag");
extern int g_DofFlag __asm__("g_DofFlag");
extern void *pRegistered_PreDraws __asm__("pRegistered_PreDraws");
extern void *pRegistered_MobyDraws __asm__("pRegistered_MobyDraws");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
extern long _dma_vu0[] __asm__("D_100AE0");
extern char LightTfragsData[] __asm__("LightTfragsData");
extern FXRegistrySystemInternal IntFXReg __asm__("IntFXReg");
int GetScreenFrustumIndex(int) __asm__("GetScreenFrustumIndex");
void UpdateViewContext() __asm__("UpdateViewContext");
void DrawTfrag() __asm__("DrawTfrag");
void Vif1ChainCmd(int) __asm__("Vif1ChainCmd");
void VU1_gsRegsEffects() __asm__("VU1_gsRegsEffects");
void VU1_gsRegsNormal() __asm__("VU1_gsRegsNormal");
void ExecuteDrawFunctions(void *&) __asm__("ExecuteDrawFunctions");
void DrawMobys() __asm__("DrawMobys");
extern "C" void PartProc();
struct Math {
	static void PreserveRegs() __asm__("PreserveRegs");
	static void RestoreRegs() __asm__("RestoreRegs");
};
extern "C" void LightTfrags(void *);
void PatchTfragGifs() __asm__("PatchTfragGifs");
void PatchMobyGifs() __asm__("PatchMobyGifs");
void PrepForEffectsRendering(FXRegistrySystemInternal *) __asm__("PrepForEffectsRendering");
void CleanUpAfterEffectsRendering(FXRegistrySystemInternal *) __asm__("CleanUpAfterEffectsRendering");
void UpdateFog(int) __asm__("UpdateFog");
void PostEffects_FrameInit_new() __asm__("PostEffects_FrameInit_new");
void PostEffects_RegisterEngineInit() __asm__("PostEffects_RegisterEngineInit");
void PostEffects_BloomCreate_new() __asm__("PostEffects_BloomCreate_new");
void PostEffects_BloomApply_new() __asm__("PostEffects_BloomApply_new");
void PostEffects_DofCreate_new() __asm__("PostEffects_DofCreate_new");
void PostEffects_RegisterEngineCleanup() __asm__("PostEffects_RegisterEngineCleanup");
void Transition_DefaultDraw(bool) __asm__("Transition_DefaultDraw");

/* declared with a small-data size so GCC materializes the address whole (la), as retail does; the array has 16 entries */
extern unsigned char g_TransitionMoviePlayedLa[1] __asm__("g_TransitionMoviePlayed");


































struct t_TransitionHdr { // 0xf4
	/* 0x00 */ unsigned int m_Flags;
	/* 0x04 */ unsigned int m_GsRam_off;
	/* 0x08 */ unsigned int m_Main_off;
	/* 0x0c */ unsigned int m_PlanetTex_off;
	/* 0x10 */ unsigned int m_NumPermGsTex;
	/* 0x14 */ unsigned int m_GsTexHeader_off;
	/* 0x18 */ unsigned int m_Tfrag_off;
	/* 0x1c */ unsigned int m_NumTfragPiffs;
	/* 0x20 */ unsigned int m_TfragPiffsHeader_off;
	/* 0x24 */ unsigned int m_Sky_off;
	/* 0x28 */ unsigned int m_NumMobyClasses;
	/* 0x2c */ unsigned int m_NumMobyInstances;
	/* 0x30 */ unsigned int m_MobyHeader_off;
	/* 0x34 */ unsigned int m_MobyInstancesHeader_off;
	/* 0x38 */ unsigned int m_NumMobyPiffs;
	/* 0x3c */ unsigned int m_MobyPiffsHeader_off;
	/* 0x40 */ unsigned int m_Particle_off;
	/* 0x44 */ unsigned int m_NumParticlePiffs;
	/* 0x48 */ unsigned int m_ParticlePiffsHeader_off;
	/* 0x4c */ unsigned int m_NumFxPiffs;
	/* 0x50 */ unsigned int m_FxPiffsHeader_off;
	/* 0x54 */ unsigned int m_ChromeTex;
	/* 0x58 */ unsigned int m_ChromePal;
	/* 0x5c */ unsigned int m_MainTex_off;
	/* 0x60 */ unsigned int m_ParticleTex_off;
	/* 0x64 */ unsigned int m_FxTex_off;
	/* 0x68 */ unsigned int m_NumMovies;
	/* 0x6c */ unsigned int m_Movie_offs[16];
	/* 0xac */ unsigned int m_LevelSettings_off;
	/* 0xb0 */ unsigned int m_NumSounds;
	/* 0xb4 */ unsigned int m_Sounds_offs[16];
};

/* retail render camera at the Camera label, seen as its leading quadwords: pos (0x00), rot (0x10), then the camera matrix (0x20) */
extern vec4 CameraQuads[] __asm__("Camera");
extern ViewContext VC __asm__("VC");
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));
extern "C" {
void sceVu0UnitMatrix(sceVu0FMATRIX m) __asm__("sceVu0UnitMatrix");
void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx) __asm__("sceVu0RotMatrixX");
void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry) __asm__("sceVu0RotMatrixY");
void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz) __asm__("sceVu0RotMatrixZ");
}

/* retail reaches level_base through the upper memory-slot label here */
extern MemSlotsUpper MemSlotsUpperView __asm__("D_0023AB10");

GAME_SECTION(Transition_GetDropshipTexture) int Transition_GetDropshipTexture(int level)
{
	int tex = 0;
	int index = level - 1;
	if (g_gameType == 0 && g_gameRules == 1) {
		index = level - 0x15;
	}
	switch (index) {
	case 0:
	case 1:
	case 3:
	case 4:
		tex = 0;
		break;
	case 5:
	case 7:
		tex = 1;
		break;
	case 6:
	case 9:
		tex = 2;
		break;
	case 10:
	case 12:
		tex = 3;
		break;
	case 13:
	case 14:
		tex = 4;
		break;
	}
	return tex;
}

GAME_SECTION(Transition_GetLandStalkerTexture) int Transition_GetLandStalkerTexture(int level)
{
	int index = level - 1;
	if (g_gameType == 0 && g_gameRules == 1) {
		index = level - 0x15;
	}
	switch (index) {
	case 0:
	case 1:
	case 3:
	case 4:
		return 0;
	case 5:
	case 7:
		return 1;
	case 6:
	case 9:
		return 2;
	case 10:
	case 12:
		return 3;
	case 13:
	case 14:
		return 4;
	}
	return 0;
}

GAME_SECTION(Transition_GetLevelTo) int Transition_GetLevelTo()
{
	return g_LevelTransitions_LevelTo;
}

GAME_SECTION(Transition_GetLevelFrom) int Transition_GetLevelFrom()
{
	return g_LevelTransitions_LevelFrom;
}

GAME_SECTION(Transition_LoadSoundBank) void Transition_LoadSoundBank(void *addr, int *handle, int sram_addr, int sram_size)
{
	*handle = -1;
	BankLoadFromEE_SpuLoc_CB((unsigned int)addr, sram_addr, sram_size, sound_BasicCB, (long)handle);
	do {
		FlushCache(0);
		sceGsSyncV(0);
		snd_FlushSoundCommands();
		if (g_gameType == 1) {
			VoiceProcess();
			nwUpdate();
		}
	} while (*handle == -1);
}

GAME_SECTION(Transition_PlaySound_cb) void Transition_PlaySound_cb(unsigned int ret_val_, unsigned long data_)
{
	*(int *)(int)data_ = ret_val_;
}

GAME_SECTION(Transition_PlaySound) void Transition_PlaySound(int SoundId_)
{
	if (SoundId_ >= 0 && SoundId_ < (int)g_TransitionNumSounds) {
		int RemappedId = g_TransitionSoundIds[SoundId_];
		g_TransitionSoundHandles[RemappedId] = -1;
		snd_StartCaching();
		snd_PlaySoundVolPanPMPB_CB(g_TransitionSoundBanks[RemappedId], 0, 0x400, 0, 0, 0, Transition_PlaySound_cb,
			(long)&g_TransitionSoundHandles[RemappedId]);
		snd_SendCache();
		snd_FlushSoundCommands();
	}
}

GAME_SECTION(Transition_UnloadSounds) void Transition_UnloadSounds()
{
	unsigned int i;
	snd_StartCaching();
	for (i = 0; i < g_TransitionNumSounds; i++) {
		snd_UnloadBank(g_TransitionSoundBanks[i]);
	}
	snd_SendCache();
	while (snd_FlushSoundCommands()) {
		if (g_gameType == 1) {
			VoiceProcess();
			nwUpdate();
		}
	}
	snd_ResolveBankXREFS();
}

extern unsigned char LevelFogR __asm__("LevelFogR");
extern unsigned char LevelFogG __asm__("LevelFogG");
extern unsigned char LevelFogB __asm__("LevelFogB");
extern float LevelFogNearDist __asm__("LevelFogNearDist");
extern float LevelFogFarDist __asm__("LevelFogFarDist");
extern float LevelFogNearIntensity __asm__("LevelFogNearIntensity");
extern float LevelFogFarIntensity __asm__("LevelFogFarIntensity");
void SetBackgroundColor(int, int, int) __asm__("SetBackgroundColor");
void Transition_LoadWad(bool bNeedShip_, bool bNeedRatchet_) __asm__("Transition_LoadWad");
extern Hero *g_Hero[10] __asm__("g_Hero");
extern float ScreenFade[1] __asm__("ScreenFade");
extern float ScreenFlash[1] __asm__("ScreenFlash");
void InitMemSlots() __asm__("InitMemSlots");
void ResetLevelData() __asm__("ResetLevelData");
extern int GSbase __asm__("GSbase");
extern int GSloc __asm__("GSloc");
extern unsigned char MobyClassLookup[] __asm__("MobyClassLookup");
extern short MobyClassRef[] __asm__("MobyClassRef");
extern s128 MobyTexLookup[] __asm__("MobyTexLookup");
extern unsigned int MobyMipDists[] __asm__("MobyMipDists");
void InitViewContext() __asm__("InitViewContext");
void VU1_initChain() __asm__("VU1_initChain");
void AbortMissionLoad() __asm__("AbortMissionLoad");
extern wadinfo g_wad __asm__("D_001C2040");
void ParsePermGsRam(void *gsram, int normal_tex_cnt, int stash_tex_cnt, int *parse_data) __asm__("ParsePermGsRam");
/* proto: TfragTexCnt and TfragTexLocs, which retail reaches from TfragCnt and Blocks */
extern int TfragTexCnt __asm__("D_221D08");
extern int TfragTexLocs[] __asm__("D_323A80");
extern int MobyTexCnt __asm__("MobyTexCnt");
extern int MobyTexLocs[] __asm__("MobyTexLocs");
void ParseSky(char *data) __asm__("ParseSky");
extern unsigned long ChromeGsRegs[] __asm__("D_00241CE0");
extern int MobyClassIndex __asm__("MobyClassIndex");
void ParseMoby(char *data, short *tex_defs, char *tex_refs, int oClass) __asm__("ParseMoby");
void ParseTfrag(char *data, short *tex_defs) __asm__("ParseTfrag");
void ParseParticleTexs(int *part_defs, char *tex_base, int *tex_defs, int tex_cnt) __asm__("ParseParticleTexs");
extern char *EffectTexBase __asm__("EffectTexBase");
void ParseEffectTexs(int *, int) __asm__("ParseEffectTexs");
extern PointLight PointLights[] __asm__("PointLights");
extern PL_Data PointLightData[] __asm__("PointLightData");
void FastMemZero16(void *, int) __asm__("FastMemZero16");
void FastMemCopy16(void *, void *, int) __asm__("FastMemCopy16");
/* the default directional lights the scene starts from */
extern DirLight DefaultDirLights[16] __asm__("D_328850");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
void InitMobyInstance(MobyInstance *, int, int) __asm__("InitMobyInstance");
/* the w the spawn positions load with */
extern float TransitionSpawnW[] __asm__("D_220984");
void SetMobyLights(moby *, int, int, int, int) __asm__("SetMobyLights");
extern MobyInstance *MobyInstancePermEnd __asm__("MobyInstancePermEnd");
extern MobyInstance *MobyInstanceEnd __asm__("MobyInstanceEnd");
extern int MobyVarsBlockCnt __asm__("MobyVarsBlockCnt");
extern char *MobyVars __asm__("MobyVars");
void *SetupMobyVars(int, void *) __asm__("SetupMobyVars");
int g_TransitionGameplaySize __asm__("D_220958") GAME_GP_DATA = 0;
extern PartInstance *PartInstances __asm__("PartInstances");
/* the particle slots in use (retail reaches it from modeStack) */
extern unsigned char PartUsedBits[] __asm__("D_2700C0");
extern unsigned short *g_pLightCuboids __asm__("g_pLightCuboids");
extern int g_LightCuboidCnt __asm__("D_2213B4");
extern void *g_pLightCuboidMats __asm__("g_pLightCuboidMats");
extern float TfragDrawDist __asm__("D_221D30");
extern int MobyVarListSize __asm__("D_221434");
extern int PartClipDist __asm__("PartClipDist");

typedef struct trTexDef {
	/* 0x00 */ int offset;
	/* 0x04 */ unsigned short width;
	/* 0x06 */ unsigned short height;
	/* 0x08 */ int pad[2];
} trTexDef_t;
typedef struct trClassDef {
	/* 0x00 */ int offset;
	/* 0x04 */ int oClass;
	/* 0x08 */ int linked;
	/* 0x0c */ int pad;
	/* 0x10 */ int texRefs[4];
} trClassDef_t;
typedef struct trSpawn {
	/* 0x00 */ int oClass;
	/* 0x04 */ float x;
	/* 0x08 */ float y;
	/* 0x0c */ float z;
	/* 0x10 */ float rot[3];
	/* 0x1c */ float scale;
	/* 0x20 */ int lights;
	/* 0x24 */ int color;
} trSpawn_t;
typedef struct trFog {
	/* 0x00 */ int backR;
	/* 0x04 */ int backG;
	/* 0x08 */ int backB;
	/* 0x0c */ int fogR;
	/* 0x10 */ int fogG;
	/* 0x14 */ int fogB;
	/* 0x18 */ float nearDist;
	/* 0x1c */ float farDist;
	/* 0x20 */ float nearIntensity;
	/* 0x24 */ float farIntensity;
} trFog_t;

static inline void tlwKeepAlive()
{
	if (g_gameType == 1) {
		VoiceProcess();
		nwUpdate();
	}
}
#define TLW_PAIR_CONST(loWord, hiWord) __extension__({ s128 pair_; int hi_, lo_; \
	__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %0, %1" : "=r"(hi_), "=r"(lo_), "=r"(pair_) : "i"(hiWord), "i"(loWord)); \
	pair_; })
#define TLW_JOIN(xy, zw) __extension__({ s128 v_; __asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy)); v_; })
#define TLW_LOAD_PAIR(lo, hi) __extension__({ s128 pair_; int hi_, lo_; \
	__asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2" : "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#X"(hi)); \
	pair_; })
static inline s128 tlwSetXyz(s128 v, s128 xyz)
{
	__asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
	return v;
}
static inline s128 tlwQuadFloats(float lo, float hi)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo));
	return pair;
}
static inline s128 tlwZAndZero(float z)
{
	s128 pair;
	int a, b;
	__asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,!F"(0.0f), "r,r"(z));
	return pair;
}
static inline float tlwVecX(s128 v)
{
	float r;
	__asm__("mtc1 %1, %0" : "=f"(r) : "r"(v));
	return r;
}
#define TLW_CALL_C60(angle, vf15) __extension__({ s128 lanes_; \
	__asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); \
	__asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); \
	__asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_), "=h"(vf15) : "h"(vf15) : "vf15", "lo"); \
	lanes_; })
static inline void tlwLanesXy(s128 lanes, float *pair)
{
	s128 y;
	pair[0] = tlwVecX(lanes);
	__asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes));
	pair[1] = tlwVecX(y);
}
#define TLW_SIN_COS(angle, pair, vf15) tlwLanesXy(TLW_CALL_C60(angle, vf15), pair)
static inline int tlwPlzcw(int x)
{
	int r;
	__asm__("plzcw %0, %1" : "=r"(r) : "r"(x));
	return r;
}
static inline void tlwEulerBasis(moby *pMoby, const float *angle)
{
	float sc[2];
	int vf15;
	float sx, cx, sy, cy, sz, cz, sxsy, cxsy;

	TLW_SIN_COS(angle[0], sc, vf15);
	sx = sc[0];
	cx = sc[1];
	TLW_SIN_COS(angle[1], sc, vf15);
	sy = sc[0];
	cy = sc[1];
	TLW_SIN_COS(angle[2], sc, vf15);
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	pMoby->rMtx.m_v0.v = TLW_JOIN(tlwQuadFloats(cy * cz, cy * sz), tlwZAndZero(-sy));
	pMoby->rMtx.m_v1.v = TLW_JOIN(tlwQuadFloats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), tlwZAndZero(cy * sx));
	pMoby->rMtx.m_v2.v = TLW_JOIN(tlwQuadFloats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), tlwZAndZero(cx * cy));
}

GAME_SECTION(Transition_LoadWad) void Transition_LoadWad(bool bNeedShip_, bool bNeedRatchet_)
{
	const float *pSpawnW;
	int i;
	int j;
	int k;
	Hero *pLoopHero;
	int size;
	int n;
	int addr;
	long tex0lo, tex0hi;
	int *pMainData;
	MEMSLOTS *pSlots;
	char *data;
	char *base;
	char *textures;
	char *list;
	char *pHeap;

	for (j = 0, pLoopHero = g_Hero[0]; j < 10; pLoopHero = g_Hero[++j]) {
		if (pLoopHero != 0) {
			s128 xy = TLW_PAIR_CONST(0, 0);
			s128 zw = TLW_PAIR_CONST(0xbf800000, 0);

			pLoopHero->ground.gravity.v = tlwSetXyz(pLoopHero->ground.gravity.v, TLW_JOIN(xy, zw));
			pLoopHero->pMoby = 0;
		}
	}
	for (k = 0; k < 1; k++) {
		ScreenFade[k] = 1.0f;
		*(int *)&ScreenFlash[k] = 0;
	}
	vu1_bufSize = 0xe0000;
	InitMemSlots();
	tlwKeepAlive();
	ResetLevelData();
	GSbase = GSloc = GSmem.perm_bank;
	FastMemSet(MobyClassLookup, -1, 0x2800);
	FastMemSet(MobyClassRef, -1, 0x1e0);
	FastMemSet(MobyTexLookup, -1, 0xf00);
	FastMemSet(MobyMipDists, 0, 0xf0);
	InitViewContext();
	UpdateViewContext();
	VU1_initChain();
	tlwKeepAlive();
	AbortMissionLoad();
	Fs::Sync(1);
	Fs::LoadAsync(0, (unsigned int)((char *)MemSlots.level_base + 0x400000), g_wad.space.transition_wads[Space.wad_index].offset + g_wad.space.sector,
		g_wad.space.transition_wads[Space.wad_index].length, 0, 0, 0);
	tlwKeepAlive();
	FadeToBlack(6, 0);
	tlwKeepAlive();
	while (Fs::IsLoading()) {
		sceGsSyncV(0);
		Fs::Update(NtscPalFrameTimeInSecondsFloat);
		tlwKeepAlive();
	}
	size = FastDecompress((char *)MemSlots.level_base + 0x400000, MemSlots.level_base);
	tlwKeepAlive();
	pSpawnW = TransitionSpawnW;
	pMainData = (int *)MemSlots.level_base;
	pHeap = (char *)pMainData + size;
	data = (char *)pMainData + pMainData[2];
	textures = (char *)pMainData + pMainData[1];
	base = data + pMainData[23];
	MemSlots.level_gameplay = pHeap;
	g_TransitionFlags = pMainData[0];
	ParsePermGsRam(textures, pMainData[4], 0, (int *)((char *)pMainData + pMainData[5]));
	if (g_TransitionFlags & 2) {
		trTexDef_t *t = (trTexDef_t *)((char *)pMainData + pMainData[8]);
		int count = pMainData[7];

		TfragTexCnt = count;
		for (i = 0; i < count; i++) {
			addr = (int)base + t[i].offset;
			TfragTexLocs[i] = addr + ((30 - tlwPlzcw(t[i].width)) << 28);
		}
	}
	if (g_TransitionFlags & 4) {
		trTexDef_t *t = (trTexDef_t *)((char *)pMainData + pMainData[15]);
		int count = pMainData[14];

		MobyTexCnt = count;
		for (i = 0; i < count; i++) {
			addr = (int)base + t[i].offset;
			MobyTexLocs[i] = addr + ((30 - tlwPlzcw(t[i].width)) << 28);
		}
	}
	if (g_TransitionFlags & 1) {
		ParseSky(data + pMainData[9]);
	}
	tlwKeepAlive();
	addr = (unsigned int)(GSmem.stash_mobys + pMainData[21] * 4) >> 8;
	tex0lo = (long)addr | 0x1db08000;
	tex0hi = ((long)(int)((unsigned int)(GSmem.perm_bank + pMainData[22]) >> 8) << 37) | ((long)0xb800 << 19);
	ChromeGsRegs[0] = (tex0lo | tex0hi) | ((long)-1 << 63);
	ChromeGsRegs[1] = 0xffa0000000e0;
	ChromeGsRegs[2] = 0x0040000400004000;
	if (g_TransitionFlags & 4) {
		trClassDef_t *entry;

		MobyClassIndex = 0;
		for (i = 0, entry = (trClassDef_t *)((char *)pMainData + pMainData[12]); i < pMainData[10]; i++, entry++) {
			char *model = entry->offset ? data + entry->offset : 0;

			if (entry->linked == 0) {
				ParseMoby(model, (short *)((char *)pMainData + pMainData[15]), (char *)entry->texRefs, entry->oClass);
			}
		}
	}
	tlwKeepAlive();
	if (g_TransitionFlags & 2) {
		ParseTfrag((char *)(MemSlots.level_tfrag = data + pMainData[6]), (short *)((char *)pMainData + pMainData[8]));
	}
	tlwKeepAlive();
	if (g_TransitionFlags & 0x10) {
		ParseParticleTexs((int *)((char *)pMainData + pMainData[16]), data + pMainData[24], (int *)((char *)pMainData + pMainData[18]), pMainData[17]);
	}
	list = (char *)pMainData + pMainData[20];
	EffectTexBase = data + pMainData[25];
	ParseEffectTexs((int *)list, pMainData[19]);
	FastMemZero16(PointLights, 0x100);
	FastMemZero16(PointLightData, 0x180);
	FastMemZero16(DirLights, 0x400);
	FastMemCopy16(DirLights, DefaultDirLights, 0x40);
	tlwKeepAlive();
	if (g_TransitionFlags & 0xc) {
		int count = 0x40;
		moby *pMoby;
		trSpawn_t *spawn;
		int bytes;
		moby *spare;
		s128 xy, zw;

		n = pMainData[11];
		MobyInstances = (MobyInstance *)pHeap;
		bytes = (n + 0x40) << 8;
		FastMemSet(pHeap, 0, bytes);
		pHeap += bytes;
		spawn = (trSpawn_t *)((char *)pMainData + pMainData[13]);
		pMoby = MobyInstances;
		for (i = 0; i < n; i++) {
			InitMobyInstance(pMoby, spawn->oClass, 1);
			pMoby->drawDist = 0xff;
			pMoby->updateDist = 0xff;
			xy = TLW_LOAD_PAIR(spawn->x, spawn->y);
			zw = TLW_LOAD_PAIR(spawn->z, *pSpawnW);
			pMoby->pos.v = tlwSetXyz(pMoby->pos.v, TLW_JOIN(xy, zw));
			pMoby->rot.x = spawn->rot[0];
			pMoby->rot.y = spawn->rot[1];
			pMoby->rot.z = spawn->rot[2];
			if (pMoby->pClass != 0) {
				pMoby->scale = spawn->scale * pMoby->pClass->gScale;
			} else {
				pMoby->scale = spawn->scale;
			}
			tlwEulerBasis(pMoby, &pMoby->rot.x);
			SetMobyLights(pMoby, spawn->lights, 0, 0, 0);
			*(int *)&pMoby->lights = spawn->color;
			SetMobyLights(pMoby, 0x303030, 0, 0, 0);
			tlwKeepAlive();
			spawn++;
			pMoby++;
		}
		MobyInstancePermEnd = MobyInstances + n;
		MobyInstanceEnd = MobyInstancePermEnd + count;
		MobyInstancePermEnd->state = 0xff;
		MobyVarsBlockCnt = count * 2;
		MobyVars = pHeap;
		pHeap = (char *)SetupMobyVars(0x40, pHeap + count * 128);
		spare = MobyInstancePermEnd + 1;
		for (i = 0; i < count; i++) {
			spare->state = 0xfe;
			spare++;
		}
	}
	if (g_TransitionFlags & 8) {
		vu1_bufSize = vu1_bufSize - 0x60000;
		g_TransitionGameplaySize = pMainData[26];
	}
	pHeap += 0x400;
	PartInstances = (PartInstance *)pHeap;
	pHeap += 0x20000;
	PartIndexTop = -1;
	PartIndexNext = 0;
	PartActiveCnt = 0;
	FastMemZero16(PartUsedBits, 0x200);
	g_TransitionNumSounds = pMainData[44];
	pSlots = &MemSlots;
	if (pMainData[43] != 0) {
		trFog_t *fog = (trFog_t *)((char *)pMainData + pMainData[43]);

		VC.backR = fog->backR;
		VC.backG = fog->backG;
		VC.backB = fog->backB;
		VC.fogR = fog->fogR;
		VC.fogG = fog->fogG;
		VC.fogB = fog->fogB;
		VC.fogNearDist = fog->nearDist;
		VC.fogFarDist = fog->farDist;
		VC.fogNearIntensity = fog->nearIntensity;
		VC.fogFarIntensity = fog->farIntensity;
		LevelFogR = *(unsigned char *)&VC.fogR;
		LevelFogG = *(unsigned char *)&VC.fogG;
		LevelFogB = *(unsigned char *)&VC.fogB;
		LevelFogNearDist = VC.fogNearDist;
		LevelFogFarDist = VC.fogFarDist;
		LevelFogNearIntensity = VC.fogNearIntensity;
		LevelFogFarIntensity = VC.fogFarIntensity;
		SetBackgroundColor(VC.backR, VC.backG, VC.backB);
		UpdateFog(0);
	}
	g_LightCuboidCnt = 0;
	g_pLightCuboids = 0;
	g_pLightCuboidMats = 0;
	tlwKeepAlive();
	ResetDrawGlobals();
	pSlots->level_end = pHeap;
	TfragDrawDist = 983040.0f;
	MobyVarListSize = 0x3c0;
	PartClipDist = 0x7d0000;
}

void Transition_LoadSounds(int NumSounds_, int *pSoundIds_) __asm__("Transition_LoadSounds");
GAME_SECTION(Transition_LoadSounds) void Transition_LoadSounds(int NumSounds_, int *pSoundIds_)
{
	TrHdr *pHdr = (TrHdr *)MemSlotsUpperView.level_base;
	char *pMainData = (char *)pHdr + pHdr->main_offset;
	int SoundIds[16];
	int i;
	int sram_addr;
	for (i = 0; i < 16; i++) {
		g_TransitionSoundIds[i] = -1;
		g_TransitionSoundHandles[i] = -1;
	}
	if (!pSoundIds_) {
		for (i = 0; i < NumSounds_; i++) SoundIds[i] = i;
		pSoundIds_ = SoundIds;
	}
	Sound.handles[0x83] = -1;
	sram_addr = 0x5040;
	for (i = 0; i < NumSounds_; i++) {
		int Id = pSoundIds_[i];
		char *pHeaders = (char *)&((TrSFXBlock *)pMainData)->hdr;
		int sram_size;
		g_TransitionSoundIds[Id] = i;
		sram_size = ((TrSFXHeader *)(pHeaders + pHdr->sound_offsets[Id]))->sram_size;
		Transition_LoadSoundBank(pMainData + pHdr->sound_offsets[Id], (int *)&g_TransitionSoundBanks[i], sram_addr, sram_size);
		sram_addr += sram_size;
	}
	snd_ResolveBankXREFS();
}

GAME_SECTION(Transition_LoadPlanetTex) void Transition_LoadPlanetTex(int PlanetId_, int &Size_, void *pPlanetTex_)
{
	char *pBase = (char *)MemSlots.level_base + ((int *)MemSlots.level_base)[3];
	int nPlanetTextures = ((int *)pBase)[0];
	unsigned int *PlanetTex_offs = (unsigned int *)(pBase + 0x10);
	if (PlanetId_ >= 36 || PlanetTexLookup[PlanetId_] == -1 || PlanetTexLookup[PlanetId_] >= nPlanetTextures || PlanetTex_offs[PlanetTexLookup[PlanetId_]] == 0) PlanetId_ = 0;
	Size_ = FastDecompress(pBase + PlanetTex_offs[PlanetTexLookup[PlanetId_]], pPlanetTex_);
}

GAME_SECTION(Transition_InitPlanetTex) void Transition_InitPlanetTex(void *pPlanetTex_, unsigned long &Tex0_)
{
	Tex0_ = QueuePifLoad((PifHeader *)pPlanetTex_);
}

GAME_SECTION(Transition_ParseMovie) void Transition_ParseMovie(int MovieId_)
{
	t_TransitionHdr *pHdr;
	void *pMainData;
	void *pMovieData;
	void *pChunkData;
	unsigned int *pi;
	int cChunk;
	FastMemSet(&Scene, 0, sizeof(Scene));
	Scene.mem_chunk_uncomp = (char *)MemSlots.vu1_chain[0] + vu1_bufSize;
	Scene.mem_chunk_comp = (char *)MemSlots.vu1_chain[1] + vu1_bufSize;
	pHdr = (t_TransitionHdr *)MemSlots.level_base;
	pMainData = (char *)pHdr + pHdr->m_Main_off;
	pMovieData = (char *)pMainData + pHdr->m_Movie_offs[MovieId_];
	pChunkData = (char *)pMovieData + 0x800;
	pi = (unsigned int *)pMovieData;
	for (cChunk = 0; cChunk < 0x44 && pi[1]; cChunk++) {
		Scene.chunks[cChunk] = (char *)pChunkData + pi[0];
		pi += 2;
	}
}

GAME_SECTION(Transition_CleanupMovie) void Transition_CleanupMovie()
{
	int cActor;
	for (cActor = 0; cActor < Scene.actor_cnt; cActor++) {
		moby *pMoby = Scene.actors[cActor];
		if (pMoby) {
			pMoby->pVar = 0;
			DeleteMoby(pMoby);
			Scene.actors[cActor] = 0;
		}
	}
}

GAME_SECTION(Transition_Draw) void Transition_Draw(int bLevelLoadAlmostDone_)
{
	ComposeCameraMatrix();
	ResetGsRegisters();
	active_vu1_mpg = -1;
	if (g_fnTransitionDraw) {
		g_fnTransitionDraw(bLevelLoadAlmostDone_);
	}
	Transition_PostDraw();
	AA_BlurPass();
}

GAME_SECTION(Transition_PostDraw) void Transition_PostDraw()
{
	int ROT_ARROW_SPEED;
	float width;
	if ((unsigned int)(g_memcard.stage - 0xf) < 2 || g_memcard.nextstage == 0xf || (memcard_icon_delay && g_lastlevelnum >= 0)) {
		SetupGifPaging(1);
		ROT_ARROW_SPEED = 55;
		width = 272.0f;
		VU1_addGSregister(0x42, 0x8000000044, 0);
		VU1_addGSregister(0x47, 0x3004b, 0);
		DrawSprite(0x1a9, 0xfa, 0x40, 0x40, 0, 0, 0x40, 0x40, 0x80808080, GetEffectTex(3, 1));
		Hud_DrawRotatedSprite16(7312.0f, 4512.0f, width, width, (float)(gsFrame % ROT_ARROW_SPEED) * -6.2831855f / (float)ROT_ARROW_SPEED, 0x40, 0x40, GetEffectTex(4, 1));
		DoGifPaging();
		if ((unsigned int)(g_memcard.stage - 0xf) < 2 || g_memcard.nextstage == 0xf) {
			memcard_icon_delay = 30;
		} else {
			memcard_icon_delay--;
		}
	}
	VU1_addGSregister(0x42, 0x8000000044, 0);
	DrawScreenOverlay(0, 0, 0, (int)(g_TransitionFade * 128.0f));
}

GAME_SECTION(Transition_Update) bool Transition_Update(bool bLevelLoadAlmostDone_)
{
	gameMode = 6;
	Space.timer++;
	register bool bDone __asm__("$17") = g_fnTransitionUpdate();
	if (g_TransitionFlags & 0x10) {
		UpdateParts();
	}
	if (g_fnTransitionPostUpdate) {
		g_fnTransitionPostUpdate(bLevelLoadAlmostDone_);
	}
	worldUpdateTime++;
	return bDone;
}

GAME_SECTION(Transition_DefaultDraw) void Transition_DefaultDraw(bool bLevelLoadAlmostDone_)
{
	g_ActiveDrawPane = 0;
	g_ActiveDrawFrustum = GetScreenFrustumIndex(0);
	g_BloomFlag = 0;
	UpdateViewContext();
	ComposeCameraMatrix();
	if (g_TransitionFlags & 1) {
		Transition_DrawSky();
	}
	if (g_TransitionFlags & 2) {
		DrawTfrag();
		Vif1ChainCmd(0x2010000);
	}
	if (pRegistered_PreDraws) {
		VU1_gsRegsEffects();
		SetupGifPaging(1);
		ExecuteDrawFunctions(pRegistered_PreDraws);
		DoGifPaging();
		VU1_gsRegsNormal();
	}
	if (g_TransitionFlags & 0xc) {
		DrawMobys();
		Vif1ChainCmd(0x2080000);
	}
	SetupGifPaging(1);
	if (pRegistered_MobyDraws) {
		ExecuteDrawFunctions(pRegistered_MobyDraws);
	}
	VU1_gsRegsEffects();
	VU1_addGSregister(8, 5, 0);
	VU1_addGSregister(0x47, 0x53001, 0);
	FlushCache(0);
	PartProc();
	active_vu1_mpg = 9;
	VU1_addGSregister(0x47, 0x5360b, 0);
	VU0_loadMicroProgram(_dma_vu0);
	FlushCache(0);
	if (g_TransitionFlags & 2) {
		VU1_syncChain(2);
		Math::PreserveRegs();
		LightTfrags(LightTfragsData);
		Math::RestoreRegs();
		PatchTfragGifs();
	}
	if (g_TransitionFlags & 0xc) {
		VU1_syncChain(0x10);
		PatchMobyGifs();
	}
	DoGifPaging();
	if (pRegistered_PostDraws) {
		PrepForEffectsRendering(&IntFXReg);
		SetupGifPaging(1);
		ExecuteDrawFunctions(pRegistered_PostDraws);
		DoGifPaging();
		CleanUpAfterEffectsRendering(&IntFXReg);
	}
	UpdateFog(0);
	PostEffects_FrameInit_new();
	PostEffects_RegisterEngineInit();
	if (g_BloomFlag) {
		PostEffects_BloomCreate_new();
		PostEffects_BloomApply_new();
	}
	if (g_DofFlag) {
		PostEffects_DofCreate_new();
		g_DofFlag = 0;
	}
	PostEffects_RegisterEngineCleanup();
}

GAME_SECTION(Transition_DrawSky) void Transition_DrawSky()
{
	SetupSkyGifPaging();
	SkyLevelGeneric();
	DoSkyGifPaging();
	VU1_addGSregister(0x47, 0x5360b, 0);
	VU1_addGSregister(0x4e, (GSmem.zbuf >> 0xd) | 0x1000000, 0);
}

GAME_SECTION(Transition_SetupForFrontend) void Transition_SetupForFrontend()
{
	int i;
	FastMemSet(OcclVisibility, -1, 0x80);
	if (g_gameType == 1) {
		mode_requestChange(6, 2, 0, 0, 0);
		mode_doChange();
	} else {
		gameMode = 6;
	}
	CollOutput.call_cnt |= 0x80000000;
	if (g_gameType == 0) {
		MobyResetAnimLayerCache();
	}
	FlushCache(0);
	snd_SetReverbEx(2, 0, 0, 0, 0);
	snd_SendCache();
	snd_FlushSoundCommands();
	sound_StopAllSounds();
	music_Stop();
	Music.off = 1;
	for (i = 0; i < 0x84; i++) {
		if (Sound.handles[i]) {
			snd_UnloadBank((void *)Sound.handles[i]);
			snd_ResolveBankXREFS();
			LevelSounds = 0;
			Sound.handles[i] = 0;
		}
	}
	while (g_memcard.stage > 2 || g_memcard.nextstage >= 0) {
		memcard_Update();
		UpdateMCState();
	}
	if (g_memcard.autosave) {
		g_memcard.autosave = 0;
	}
	if (g_memcard.memcards[0].saveslot >= 0) {
		g_memcard.memcards[0].saveslot = -1;
	}
	MCSTATE_ClearCommand(0);
	Music.off = 0;
	music_Sync(1);
	while (snd_FlushSoundCommands()) {
		if (g_gameType == 1) {
			VoiceProcess();
			nwUpdate();
		}
	}
	Music.off = 1;
	FadeToBlack(6, 0);
	Level = g_newlevelnum;
	LoadFrontData();
	Fs::Sync(1);
	Music.off = 0;
	DMAC_VIF1_Disable();
}

struct TransitionLookup { // 0x10
	/* 0x00 */ short levelFrom;
	/* 0x02 */ short levelTo;
	/* 0x04 */ int type;
	/* 0x08 */ int arg0;
	/* 0x0c */ int arg1;
};
typedef void (*fnTransition_Init)(int, int);
struct TransitionType { // 0x18
	/* 0x00 */ int wadIndex;
	/* 0x04 */ fnTransition_Init pInit;
	/* 0x08 */ fnTransition_Update pUpdate;
	/* 0x0c */ fnTransition_PostUpdate pPostUpdate;
	/* 0x10 */ fnTransition_Draw pDraw;
	/* 0x14 */ fnTransition_Post pPost;
};
extern TransitionLookup TransitionLookups[0x66] __asm__("D_3DB8B0");
extern TransitionType TransitionTypes[] __asm__("D_3DB820");
fnTransition_Init g_fnTransitionInit __asm__("D_220934") GAME_GP_DATA = 0;
int g_TransitionInitArg0 __asm__("D_220948") GAME_GP_DATA = 0;
int g_TransitionInitArg1 __asm__("D_22094C") GAME_GP_DATA = 0;
extern unsigned char g_bTransitionMoviePlayed __asm__("D_2209B4");
extern char g_TransitionLevelName[0x40] __asm__("D_3DB7E0");
extern int pendingGameMode __asm__("pendingGameMode");
extern ArmorLoadDef ArmorLoad __asm__("ArmorLoad");
extern unsigned char g_BotTexIndex __asm__("D_171BA4");
extern int g_preload_landstalker_texture __asm__("g_preload_landstalker_texture");
extern int g_preload_dropship_texture __asm__("D_21DD5C");
extern vec4 g_TransitionGroundGravity __asm__("D_220990");
extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
extern "C" char *strncpy(char *, const char *, unsigned int);
void InitMemSlots() __asm__("InitMemSlots");
void LoadArmor(int, int) __asm__("LoadArmor");
void LoadBotTextures(int) __asm__("LoadBotTextures");
void LoadLandStalkerTextures(int) __asm__("LoadLandStalkerTextures");
void LoadDropshipTextures(int) __asm__("LoadDropshipTextures");
void FlushCache(int) __asm__("FlushCache");
char *msg_string(int) __asm__("msg_string");
void wad_GetLevelHeaders(int, char *) __asm__("wad_GetLevelHeaders");

/* Before a level transition: plays the opening movie when due, preloads the armor and vehicle
   textures for the new level, shuts down sound, picks the transition for this level pair and
   resets fog and camera for it. */
/* Not byte-exact yet: 335 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Transition_Pre) bool Transition_Pre()
{
	int lvl;
	int i;
	int type;
	int reserve;
	TransitionLookup *pLookup;
	TransitionType *pType;

	FastMemSet(OcclVisibility, -1, 0x80);
	if (g_gameType == 1) {
		mode_requestChange(6, 2, 0, 0, 0);
		mode_doChange();
	} else {
		gameMode = 6;
		g_bTransitionMoviePlayed = 0;
		if ((g_newlevelnum == 1 || g_newlevelnum == 0x15) && (MoviesPlayedRecord[0] & 4) == 0) {
			strncpy(g_TransitionLevelName, msg_string(GetLevelDef(ConvertLevelIndex(Transition_GetLevelTo()))->name_tag), 0x40);
			pendingGameMode = 6;
			g_SpaceScene = 2;
			Transition_DoMovieMpeg();
			g_bTransitionMoviePlayed = 1;
			pendingGameMode = -2;
			g_SpaceScene = 0;
		}
		lvl = g_newlevelnum;
		if ((unsigned int)(lvl - 1) < 0x27) {
			int oldLevel = Level;
			int tex;
			Level = lvl;
			InitMemSlots();
			Level = oldLevel;
			ArmorLoad.armor_ram_base = (int *)MemSlots.perm_armor;
			if (ArmorLoad.armor_index != HeroSave.ArmorLevel)
				LoadArmor(HeroSave.ArmorLevel, 0);
			if (g_newlevelnum >= 0x14) {
				ArmorLoad.armor2_ram_base = (int *)MemSlots.perm_armor2;
				if (ArmorLoad.armor2_index != 5)
					LoadArmor(HeroSave.ArmorLevel2, 1);
			} else {
				ArmorLoad.armor2_index = -1;
				MemSlots.perm_base = MemSlots.perm_armor;
				ArmorLoad.armor2_ram_base = 0;
			}
			if (ArmorLoad.bot_tex_index != g_BotTexIndex)
				LoadBotTextures(g_BotTexIndex);
			tex = Transition_GetLandStalkerTexture(g_newlevelnum);
			g_preload_landstalker_texture = tex;
			if (ArmorLoad.landstalker_tex_index != tex)
				LoadLandStalkerTextures(tex);
			tex = Transition_GetDropshipTexture(g_newlevelnum);
			g_preload_dropship_texture = tex;
			if (ArmorLoad.dropship_tex_index != tex)
				LoadDropshipTextures(tex);
		} else {
			ArmorLoad.armor_index = -1;
			ArmorLoad.armor2_index = -1;
			ArmorLoad.armor2_ram_base = 0;
			ArmorLoad.armor_ram_base = 0;
		}
	}
	CollOutput.call_cnt |= 0x80000000;
	if (!g_gameType)
		MobyResetAnimLayerCache();
	FlushCache(0);
	snd_SetReverbEx(2, 0, 0, 0, 0);
	snd_SendCache();
	snd_FlushSoundCommands();
	sound_StopAllSounds();
	NetUpdate();
	music_Stop();
	Music.off = 1;
	for (i = 0; i < 0x84; i++) {
		if (Sound.handles[i]) {
			snd_UnloadBank((void *)Sound.handles[i]);
			snd_ResolveBankXREFS();
			LevelSounds = 0;
			Sound.handles[i] = 0;
		}
	}
	Space.timer = -1;
	Space.movie_index = -1;
	Space.wad_index = -1;
	Space.ship_trans = 0;
	Space.state = 0;
	g_SpaceScene = 0;
	{
		int from = Level;
		int to = g_newlevelnum;
		g_LevelTransitions_LevelFrom = from;
		g_LevelTransitions_LevelTo = to;
		pLookup = TransitionLookups;
		for (i = 0; i < 0x66; i++, pLookup++) {
			if (pLookup->levelFrom == -1 && pLookup->levelTo == to)
				break;
			if (pLookup->levelFrom == from && (pLookup->levelTo == -1 || pLookup->levelTo == to))
				break;
		}
	}
	type = 0;
	g_TransitionInitArg1 = 0;
	g_TransitionInitArg0 = 0;
	if (i < 0x66) {
		g_TransitionInitArg1 = pLookup->arg1;
		g_TransitionInitArg0 = pLookup->arg0;
		type = pLookup->type;
	}
	pType = &TransitionTypes[type];
	g_fnTransitionInit = 0;
	g_fnTransitionUpdate = 0;
	g_fnTransitionPostUpdate = 0;
	g_fnTransitionDraw = (fnTransition_Draw)Transition_DefaultDraw;
	g_fnTransitionPost = 0;
	if (pType->pInit)
		g_fnTransitionInit = pType->pInit;
	if (pType->pUpdate)
		g_fnTransitionUpdate = pType->pUpdate;
	if (pType->pPostUpdate)
		g_fnTransitionPostUpdate = pType->pPostUpdate;
	if (pType->pDraw)
		g_fnTransitionDraw = pType->pDraw;
	if (pType->pPost)
		g_fnTransitionPost = pType->pPost;
	VC.fogB = 0x10;
	VC.fogR = 0;
	VC.fogG = 0;
	VC.fogNearDist = 0.0f;
	Space.wad_index = pType->wadIndex;
	LevelFogR = VC.fogR;
	LevelFogG = VC.fogG;
	LevelFogB = VC.fogB;
	LevelFogNearDist = VC.fogNearDist;
	LevelFogFarDist = 524288.0f;
	LevelFogNearIntensity = 255.0f;
	LevelFogFarIntensity = 128.0f;
	VC.fogFarDist = 524288.0f;
	VC.fogNearIntensity = 255.0f;
	VC.fogFarIntensity = 128.0f;
	SetBackgroundColor(0, 0, 0);
	{
		s128 g = g_TransitionGroundGravity.v;
		GameCamera[0].camHeroData.groundGravity.v = 0;
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(g) : "j"(vecFromBits(0xbf800000)));
		GameCamera[0].camHeroData.groundGravity.v = g;
	}
	reserve = 0;
	if (g_newlevelnum == 0 || (g_gameType == 1 && g_newlevelnum != -1))
		reserve = 0x200000;
	MemSlots.perm_base = (void *)(((int)MemSlots.perm_base - reserve) & ~0x3f);
	CollOutput.call_cnt |= 0x80000000;
	MemSlots.perm_skin = MemSlots.perm_base;
	Level = g_newlevelnum;
	LevelLoadState = 0;
	wad_GetLevelHeaders(g_newlevelnum, MemSlotsUpperView.GeneralScratchBuffer);
	NetUpdate();
	Transition_SetupMidSceneOrMovie();
	if (g_fnTransitionInit)
		g_fnTransitionInit(g_TransitionInitArg0, g_TransitionInitArg1);
	return 1;
}

GAME_SECTION(Transition_Post) void Transition_Post()
{
	if (!g_bLevelLoadComplete) {
		do {
			FlushCache(0);
			sceGsSyncV(0);
			if (g_gameType == 1) {
				VoiceProcess();
				nwUpdate();
			}
			memcard_Update();
			UpdateMCState();
			g_bLevelLoadComplete = LoadLevelData() != 0;
		} while (!g_bLevelLoadComplete);
	}
	while (g_memcard.stage != 2 || g_memcard.nextstage >= 0) {
		FlushCache(0);
		sceGsSyncV(0);
		memcard_Update();
		UpdateMCState();
		if (g_gameType == 1) {
			VoiceProcess();
			nwUpdate();
		}
	}
	Transition_UnloadSounds();
	while (Fs::IsLoading()) {
		sceGsSyncV(0);
		Fs::Update(NtscPalFrameTimeInSecondsFloat);
		if (g_gameType == 1) {
			VoiceProcess();
			nwUpdate();
		}
	}
	Music.off = 0;
	DMAC_VIF1_Disable();
	if (g_fnTransitionPost) {
		g_fnTransitionPost();
	}
	ResetDrawGlobals();
	if (g_gameType == 1) {
		VoiceProcess();
		nwUpdate();
	}
}

GAME_SECTION(Transition_DoTransition) bool Transition_DoTransition()
{
	bool bTransitionDone;
	if (g_gameType != 1 && !InFrontEnd) {
		memcard_Save(0, g_newlevelnum);
	}
	NetUpdate();
	if (g_newlevelnum < 0) {
		Transition_SetupForFrontend();
		return true;
	}
	NetUpdate();
	Transition_Pre();
	NetUpdate();
	g_bLevelLoadAlmostDone = false;
	g_bLevelLoadComplete = false;
	bTransitionDone = false;
	while (!bTransitionDone) {
		VU1_sendChain();
		VU1_swapChain();
		PutDrawBufferSmall();
		if (g_bTransitionBlur) {
			Transition_DisplayPassBlur();
		} else {
			AA_DisplayPass(1);
		}
		PutDrawBufferLarge();
		ClearDrawBufferLarge(0);
		ResetDrawGlobals();
		UpdatePad();
		NetUpdate();
		bTransitionDone = Transition_Update(g_bLevelLoadAlmostDone);
		OcclUpdate = 0;
		UpdateOcclusion();
		Transition_Draw(g_bLevelLoadAlmostDone);
		memcard_Update();
		UpdateMCState();
		VU1_syncChain(1);
		sceGsSyncV(0);
		gsFrame++;
		if (g_SpaceScene == 0) {
			g_bLevelLoadComplete = LoadLevelData() != 0;
		}
		g_bLevelLoadAlmostDone = LevelLoadState > 9;
	}
	NetUpdate();
	if (!g_bTransitionKeepLastFrame) {
		FadeToBlack(6, 0);
	}
	NetUpdate();
	Transition_Post();
	return true;
}

GAME_SECTION(Transition_UpdateMovieCamera) bool Transition_UpdateMovieCamera()
{
	vec4f *pvPos;
	vec4f *pvRot;
	sceVu0FMATRIX cMtx;
	pvPos = (vec4f *)&Scene.cam_path[Scene.cframe * 2];
	pvRot = pvPos + 1;
	bool bCut = ((unsigned char *)pvPos)[0xc] != 0;
	VC.xratio = pvRot->w;
	UpdateViewContext();
	CameraQuads[0] = *(vec4 *)pvPos;
	sceVu0UnitMatrix(cMtx);
	sceVu0RotMatrixX(cMtx, cMtx, pvRot->x);
	sceVu0RotMatrixY(cMtx, cMtx, pvRot->y);
	sceVu0RotMatrixZ(cMtx, cMtx, pvRot->z);
	((float *)CameraQuads)[8] = -cMtx[2][0];
	((float *)CameraQuads)[12] = -cMtx[0][0];
	((float *)CameraQuads)[16] = cMtx[1][0];
	((float *)CameraQuads)[9] = -cMtx[2][1];
	((float *)CameraQuads)[13] = -cMtx[0][1];
	((float *)CameraQuads)[17] = cMtx[1][1];
	((float *)CameraQuads)[10] = -cMtx[2][2];
	((float *)CameraQuads)[14] = -cMtx[0][2];
	((float *)CameraQuads)[18] = cMtx[1][2];
	return bCut;
}

/* g_TransitionClank*: statics in the prototype. GlowPos is a vec4 there; as an int its address loads as one la, as in retail */
extern int g_TransitionClankGlowPos __asm__("D_221F10");
extern int g_TransitionClankGlowColor __asm__("D_221F30");
extern float g_TransitionClankGlowSize __asm__("D_221F34");
extern float g_TransitionClankGlowOfs __asm__("D_221F38");
extern float g_TransitionClankLightAng __asm__("D_221F3C");
void MB_DrawGlowFX(vec4 pos, int rgba, float scale, float pushForward) __asm__("MB_DrawGlowFX");
void Transition_DrawClankEffects(MobyInstance *pMoby_) __asm__("Transition_DrawClankEffects");
GAME_SECTION(Transition_DrawClankEffects) void Transition_DrawClankEffects(MobyInstance *pMoby_)
{
	MB_DrawGlowFX(*(vec4 *)&g_TransitionClankGlowPos, g_TransitionClankGlowColor, g_TransitionClankGlowSize, g_TransitionClankGlowOfs);
}

int FastTweenColor(int, int, float) __asm__("FastTweenColor");
float FastSin(float) __asm__("FastSin");
GAME_SAVE_GPR128_PRIMER(transition_SaveGpr128Primer);
void Transition_MovieRobotEyeGlow(moby *pMoby, int rBase, int gBase, int bBase, int aBase, int rAmp, int gAmp, int bAmp, int glowTimer) __asm__("Transition_MovieRobotEyeGlow") GAME_SAVE_GPR128;
/* Not byte-exact yet: 2 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Transition_MovieRobotEyeGlow) void Transition_MovieRobotEyeGlow(moby *pMoby, int rBase, int gBase, int bBase, int aBase, int rAmp, int gAmp, int bAmp, int glowTimer)
{
	float t;
	float f;
	int rGlow;
	int gGlow;
	int bGlow;
	t = (float)(worldUpdateTime % glowTimer) / (float)glowTimer;
	f = FastSin((t + t) * 3.1415927f + -3.1415927f);
	rGlow = (int)(f * rAmp) + rAmp / 2;
	gGlow = (int)(f * gAmp) + gAmp / 2;
	bGlow = (int)(f * bAmp) + bAmp / 2;
	pMoby->glow_rgba = FastTweenColor(pMoby->glow_rgba, aBase << 24 | (bBase + bGlow) << 16 | (gBase + gGlow) << 8 | (rBase + rGlow), 0.05f);
}

void Transition_MovieRobotEyeGlow(MobyInstance *pMoby, int a, int b, int c, int d, int e, int f, int g, int h) __asm__("Transition_MovieRobotEyeGlow");
void GetMobyJointWorld(MobyInstance *pMoby, int joint, vec4 &pos) __asm__("GetMobyJointWorld");
float FastAddRots(float, float) __asm__("FastAddRots");
float FastSin(float) __asm__("FastSin");
void RegisterDrawFunction(void *&, void (*)(moby *), MobyInstance *) __asm__("RegisterDrawFunction");
void Transition_UpdateClankEffects(MobyInstance *pMoby) __asm__("Transition_UpdateClankEffects");
GAME_SECTION(Transition_UpdateClankEffects) void Transition_UpdateClankEffects(MobyInstance *pMoby)
{
	vec4 pos;
	float s;
	pMoby->modeBits |= 0x10;
	Transition_MovieRobotEyeGlow(pMoby, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 100);
	GetMobyJointWorld(pMoby, pMoby->oClass == 10, pos);
	g_TransitionClankLightAng = FastAddRots(g_TransitionClankLightAng, 0.0669042915f);
	s = FastSin(g_TransitionClankLightAng);
	*(vec4 *)&g_TransitionClankGlowPos = pos;
	g_TransitionClankGlowSize = 0.04f;
	g_TransitionClankGlowOfs = 0.07f;
	g_TransitionClankGlowColor = ((int)((s * 0.5f + 0.5f) * 13.0f) + 0x17) << 24 | 0xc0;
	RegisterDrawFunction(pRegistered_MobyDraws, Transition_DrawClankEffects, pMoby);
}

void AnimEvaluateResolve(moby *) __asm__("AnimEvaluateResolve");
void PostUpdateMoby(moby *) __asm__("PostUpdateMoby");
static inline s128 movieFloatVec(float f)
{
	register int pinned __asm__("$2") = *(int *)&f;
	s128 v;
	VU0_OP("qmtc2.ni %1, %0" : "=j"(v) : "r"(pinned));
	return v;
}
void Transition_UpdateMovieMobys() __asm__("Transition_UpdateMovieMobys");
/* Not byte-exact yet: 94 instruction words differ from retail (register allocation: retail keeps pMoby in $16, the index in $17 and 0xff hoisted in $19). */
GAME_SECTION(Transition_UpdateMovieMobys) void Transition_UpdateMovieMobys()
{
	int cActor = 0;
	if (Scene.actor_cnt <= 0) return;
loop:
	{
		moby *pMoby = Scene.actors[cActor];
		int ifrm;
		float intp;
		vec4 *ptrans;
		pMoby->animSeqT = (float)Scene.cframe * 0.5f;
		AnimEvaluateResolve(pMoby);
		ifrm = Scene.cframe >> 1;
		ptrans = (vec4 *)pMoby->pVar + ifrm;
		intp = pMoby->animSeqT - (float)ifrm;
		{
			s128 b = vecLoadFree(ptrans[1].v);
			s128 a = vecLoadFree(ptrans[0].v);
			b = vecScale3Free(b, movieFloatVec(intp));
			a = vecScale3Free(a, movieFloatVec(1.0f - intp));
			a = vecAdd3Free(a, b);
			pMoby->pos.v = a;
		}
		if (pMoby->oClass == 0x2567) {
			vec4a ofs;
			*(s128 *)&ofs = 0;
			ofs.x = -4.0f;
			ofs.y = 4.0f;
			ofs.z = 8.0f;
			pMoby->pos.v = vecAdd3Free(vecLoadFree(pMoby->pos.v), vecLoadFree(*(s128 *)&ofs));
		}
		pMoby->drawDist = 0x1ff;
		pMoby->lod_trans = 0xff;
		if ((signed char)pMoby->state < 0) {
			pMoby->lSeq = 0xff;
		} else if (pMoby->pUpdate == 0) {
			pMoby->lSeq = 0xff;
		} else if (pMoby->modeBits & 2) {
			pMoby->lSeq = 0xff;
		} else {
			((void (*)(moby *))pMoby->pUpdate)(pMoby);
			pMoby->lSeq = 0xff;
		}
		PostUpdateMoby(pMoby);
		if (pMoby->oClass == 10) Transition_UpdateClankEffects(pMoby);
	}
	if (++cActor < Scene.actor_cnt) goto loop;
}

GAME_SECTION(Transition_UpdateMovie) bool Transition_UpdateMovie()
{
	bool done;
	VU0_loadMicroProgram(_dma_1);
	if (g_gameType == 1) {
		return false;
	}
	done = false;
	Scene.cframe++;
	Scene.iframe++;
	if (Scene.iframe == 1) {
		Transition_PlaySound(Space.movie_index);
	}
	if (Scene.iframe <= Scene.frame_cnt) {
		if (Scene.cframe >= 0x60) {
			Scene.ichunk++;
			ParseSpaceSceneChunk(Scene.ichunk);
		}
		Transition_UpdateMovieCamera();
		Transition_UpdateMovieMobys();
	} else {
		g_TransitionNumMoviesPlayed++;
		done = true;
	}
	return done;
}

GAME_SECTION(Transition_SetupMovieIds) void Transition_SetupMovieIds(int NumMovies_, int *pMovieIds_, int FinalMovieId_)
{
	int i;
	for (i = 0; i < 0x10; i++) {
		if (i < NumMovies_) {
			g_TransitionMovieIds[i] = pMovieIds_[i];
		} else {
			g_TransitionMovieIds[i] = -1;
		}
		g_TransitionMoviePlayedLa[i] = 0;
	}
	g_TransitionFinalMovieId = FinalMovieId_;
	g_TransitionNumMovieIds = NumMovies_;
}

GAME_SECTION(Transition_ResetPlayedMovies) void Transition_ResetPlayedMovies()
{
	int i = 0xf;
	unsigned char *p = &g_TransitionMoviePlayedLa[0xf];
	do {
		*p = 0;
		i--;
		p--;
	} while (i >= 0);
}

GAME_SECTION(Transition_GetMovieId) int Transition_GetMovieId()
{
	int i;
	int PrevMovieId;
	int Id;
	for (i = 0; i < g_TransitionNumMovieIds; i++) {
		if (i != g_TransitionFinalMovieId && !g_TransitionMoviePlayedLa[i]) break;
	}
	if (i == g_TransitionNumMovieIds) {
		Transition_ResetPlayedMovies();
	}
	PrevMovieId = Space.movie_index;
	do {
		Id = MB_rand(g_TransitionNumMovieIds);
	} while (Id == PrevMovieId || g_TransitionMoviePlayedLa[Id]);
	g_TransitionMoviePlayedLa[Id] = 1;
	return g_TransitionMovieIds[Id];
}

GAME_SECTION(Transition_SetupFirstMovie) void Transition_SetupFirstMovie(int MovieId_)
{
	Transition_ParseMovie(MovieId_);
	Space.movie_index = MovieId_;
	Space.movie_cnt = 0;
	ParseSpaceSceneChunk(0);
}

GAME_SECTION(Transition_SetupNextMovie) void Transition_SetupNextMovie(int MovieId_)
{
	Transition_ParseMovie(MovieId_);
	Space.movie_index = MovieId_;
	ParseSpaceSceneChunk(0);
	Transition_UpdateMovieMobys();
}

JUNK_ASM(func_004F4FF0,
	"\tlw $2, 0x14($3)\n"
	"\tnop\n"
	"\tlw $2, 0x74($3)\n"
	"\tnop\n");

GAME_SECTION(Transition_GetNumMoviesPlayed) int Transition_GetNumMoviesPlayed()
{
	return g_TransitionNumMoviesPlayed;
}

GAME_SECTION(Transition_ResetParticles) void Transition_ResetParticles()
{
	PartIndexNext = 0;
	PartIndexTop = -1;
	PartActiveCnt = 0;
}

GAME_SECTION(Transition_UpdateScreenFade) void Transition_UpdateScreenFade(int CurrentTime_, int EndTime_, int FadeUpTime_, int FadeDownTime_)
{
	EndTime_ = EndTime_ - 1;
	if (CurrentTime_ <= 0 || CurrentTime_ >= EndTime_) {
		g_TransitionFade = 0.0f;
	} else if (CurrentTime_ <= FadeUpTime_) {
		g_TransitionFade = (float)CurrentTime_ / (float)FadeUpTime_;
	} else if (CurrentTime_ > EndTime_ - FadeDownTime_) {
		g_TransitionFade = (float)(EndTime_ - CurrentTime_) / (float)FadeDownTime_;
	} else {
		g_TransitionFade = 1.0f;
	}
	g_TransitionFade = 1.0f - g_TransitionFade;
}

GAME_SECTION(Transition_SetScreenFade) void Transition_SetScreenFade(float Fade_)
{
	g_TransitionFade = Fade_;
}

GAME_SECTION(Transition_QueueMidSceneOrMovie) bool Transition_QueueMidSceneOrMovie(int levelFrom, int levelTo, int id)
{
	int any = -1;
	unsigned int mask;
	int cell;
	if (levelFrom != any && Transition_GetLevelFrom() != levelFrom) {
		return false;
	}
	if (levelTo != any && Transition_GetLevelTo() != levelTo) {
		return false;
	}
	cell = (unsigned int)id >> 5;
	mask = 1 << (id & 0x1f);
	if (MoviesPlayedRecord[cell] & mask) {
		return false;
	}
	g_SpaceScene = id;
	return true;
}

GAME_SECTION(Transition_SetupMidSceneOrMovie) void Transition_SetupMidSceneOrMovie()
{
	if (GetPoints() >= 5000 && GetGreenBadges() >= 2) {
		Transition_QueueMidSceneOrMovie(-1, -1, 7);
	}
	if (GetPoints() >= 10000 && GetGreenBadges() >= 3) {
		Transition_QueueMidSceneOrMovie(-1, -1, 9);
	}
	if (GetBlueBadges() > 0) {
		Transition_QueueMidSceneOrMovie(-1, -1, 0xd);
	}
	if (GetPoints() >= 50000 && GetBlueBadges() >= 2) {
		Transition_QueueMidSceneOrMovie(-1, -1, 0xc);
	}
	if (GetGoldBadges() > 0) {
		Transition_QueueMidSceneOrMovie(-1, -1, 0xe);
	}
	if (GetPoints() >= 100000 && GetGoldBadges() >= 2) {
		Transition_QueueMidSceneOrMovie(-1, -1, 0xf);
	}
	if (Transition_GetLevelTo() == 0xb || Transition_GetLevelTo() == 0x1f) {
		Transition_QueueMidSceneOrMovie(-1, -1, 10);
	}
	if (GetPoints() >= 150000 && GetBlackBadges() >= 2) {
		Transition_QueueMidSceneOrMovie(-1, -1, 0x12);
	}
	if (HeroSave.progressionArmorLevel >= 4) {
		Transition_QueueMidSceneOrMovie(-1, -1, 0x14);
	}
}

GAME_SECTION(Transition_UpdateMidSceneOrMovie) void Transition_UpdateMidSceneOrMovie()
{
	if (g_SpaceScene) {
		Music.off = 0;
		if (g_SpaceScene < 0x19) {
			Transition_DoMovieMpeg();
		} else {
			Transition_DoMovieNpc();
		}
		Music.off = 1;
		gameMode = 6;
		g_SpaceScene = 0;
	}
}

GAME_SECTION(Transition_DoMovieMpeg) void Transition_DoMovieMpeg()
{
	mode_movieInit(g_SpaceScene);
	JointCacheNumEntries = 0;
	UpdateModeMovie(0, 0, 0, 0, (char *)MemSlots.perm_base - 0x2c0000, 0x2c0000);
	mode_movieUnInit();
}

GAME_SECTION(Transition_DoMovieNpc) void Transition_DoMovieNpc()
{
}

GAME_SECTION(Transition_SetKeepLastFrame) void Transition_SetKeepLastFrame(int bKeep_)
{
	g_bTransitionKeepLastFrame = bKeep_;
}

GAME_SECTION(Transition_DisplayPassBlur) void Transition_DisplayPassBlur()
{
	(*vu1_bufPtr)[0] = 0x30000002;
	(*vu1_bufPtr)[1] = (unsigned int)gs_regs_blur_copy;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000002;
	vu1_bufPtr++;
	(*vu1_bufPtr)[0] = 0x30000029;
	(*vu1_bufPtr)[1] = (unsigned int)aaDisplayRegs;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000029;
	vu1_bufPtr++;
	(*vu1_bufPtr)[0] = 0x30000003;
	(*vu1_bufPtr)[1] = (unsigned int)gs_regs_normal;
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0x50000003;
	vu1_bufPtr++;
}
