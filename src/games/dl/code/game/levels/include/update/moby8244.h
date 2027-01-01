#ifndef LEVELS_UPDATE_MOBY8244_H
#define LEVELS_UPDATE_MOBY8244_H

/*
 * Multiplayer moby code that the mp image keeps in its game/update/moby8244 piece
 * (code/game/levels/mp/game/update/moby8244.cpp). Besides boot's moby8244 and moby8263
 * code, the piece holds the update code of the mp classes whose update functions lie
 * in it (lvl.vtbl): 8306, 8311, 8327, 8340, 8363, 8376, 8402, 8418, 8419, 8424/8425,
 * 8441, 8442, 8454, 8459, 9210, 9261, 9278, 9301, 9337, 9396, 9453 and 9454. The
 * prototype build has none of the mp-only classes, so their layouts are derived from
 * the retail assembly and hold only the fields the code reaches.
 */

#include "types.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "group_control.h"
#include "path.h"
#include "FXUtil.h"
#include "guber/GuberEvent.h"
#include "guber/Hero.h"
#include "guber/RemoteHero.h"
#include "fastfunc.h"
#include "partfunc.h"
#include "gameglobals.h"
#include "guber/Gadget.h"
#include "guber/GadgetBox.h"

struct Hero;
struct LocalHero;

/* FX drawing interface (dltypes.txt). */
struct FXRegistrySystemInterface { // 0x10
	/* 0x0 */ vec4 *stripXYZ;
	/* 0x4 */ s32 *stripRGBA;
	/* 0x8 */ st_t *stripST;
	/* 0xc */ void *pFreeScratchPadMemory;

	void SetBlendMode(s32 blendMode, s32 clamp, s32 fogMode) __asm__("SetBlendMode");
	void SetTexture(s32 texture) __asm__("SetTexture");
	void DrawStrip(s32 numVerts, s32 clipped, s32 textured) __asm__("DrawStrip");
};

/* Multiplayer game options (dltypes.txt). gameFlags is read unsigned by the level code. */
typedef struct tNW_GameOptions { // 0x58
	/* 0x00 */ u8 gameFlags[59];
	/* 0x3c */ u32 weaponFlags;
	/* 0x40 */ s8 pointValues[11];
	/* 0x4b */ u8 upgradeTimerMultipliers[11];
} tNW_GameOptions_t;

/* Effect utility interface (dltypes.txt): an empty object, so it is small data. */
struct FXUtilsInterface {
};

/* pVar of moby class 8311. */
typedef struct update8311 { // 0x1c
	/* 0x00 */ u8 pad00[0x18];
	/* 0x18 */ s32 cuboid;
} update8311_t;

/* pVar of moby class 8327. */
typedef struct update8327 { // 0x128
	/* 0x000 */ u8 pad000[0x64];
	/* 0x064 */ s32 i64;
	/* 0x068 */ u8 pad068[0x9c];
	/* 0x104 */ s32 seconds;
	/* 0x108 */ u8 flag;
	/* 0x109 */ u8 started;
	/* 0x10a */ u8 b10a;
	/* 0x10b */ u8 b10b;
	/* 0x10c */ u8 pad10c[0x4];
	/* 0x110 */ s32 cuboid;
	/* 0x114 */ s16 timer;
	/* 0x116 */ s16 elapsed;
	/* 0x118 */ float rotZ;
	/* 0x11c */ s32 spin;
	/* 0x120 */ float spinDir;
	/* 0x124 */ s32 overrideSeconds;
} update8327_t;

/* pVar of moby class 8363. */
typedef struct update8363 { // 0x210
	/* 0x000 */ u8 shared[0x40];
	/* 0x040 */ u8 attached[4];
	/* 0x044 */ u8 pad044[0x4];
	/* 0x048 */ u16 h48;
	/* 0x04a */ s16 h4a;
	/* 0x04c */ float f4c;
	/* 0x050 */ u8 pad050[0x8];
	/* 0x058 */ float f58;
	/* 0x05c */ u8 pad05c[0x4];
	/* 0x060 */ float flicker[4];
	/* 0x070 */ float flickerT[4];
	/* 0x080 */ float flickerRate[4];
	/* 0x090 */ float f90;
	/* 0x094 */ s32 i94;
	/* 0x098 */ s32 i98;
	/* 0x09c */ u8 pad09c[0x14];
	/* 0x0b0 */ vec4 dir;
	/* 0x0c0 */ u8 pad0c0[0x10];
	/* 0x0d0 */ vec4 drift[4];
	/* 0x110 */ Manipulator manips[4];
} update8363_t;

/* pVar of the moby that spawns class 8363 (func_0042ABD8 copies its first 0x40 bytes). */
typedef struct update8363Parent { // 0x68
	/* 0x00 */ u8 shared[0x40];
	/* 0x40 */ u8 pad40[0x4];
	/* 0x44 */ u16 h44;
	/* 0x46 */ u8 pad46[0x1e];
	/* 0x64 */ s32 i64;
} update8363Parent_t;

/* pVar of moby class 8376 (fields read by this piece; full size not known). */
typedef struct update8376 {
	/* 0x00 */ u8 pad00[0xc];
	/* 0x0c */ s16 life;
	/* 0x0e */ u8 toggle;
	/* 0x0f */ u8 toggleTimer;
	/* 0x10 */ u8 pad10[0xd];
	/* 0x1d */ u8 active;
	/* 0x1e */ u8 pad1e;
	/* 0x1f */ u8 hasDir;
	/* 0x20 */ s32 i20;
	/* 0x24 */ float f24;
	/* 0x28 */ float f28;
	/* 0x2c */ float rot;
	/* 0x30 */ s32 rgba0;
	/* 0x34 */ s32 rgba1;
	/* 0x38 */ float f38;
	/* 0x3c */ float f3c;
	/* 0x40 */ u8 pad40[0x20];
	/* 0x60 */ vec4 color;
	/* 0x70 */ vec4 dir;
} update8376_t;

/* pVar of moby class 8418. */
typedef struct update8418 { // 0x18
	/* 0x00 */ float alpha;
	/* 0x04 */ float alphaStep;
	/* 0x08 */ float f08;
	/* 0x0c */ float f0c;
	/* 0x10 */ s16 timer;
	/* 0x12 */ u8 pad12[0x2];
	/* 0x14 */ float scaleMul;
} update8418_t;

/* pVar of moby class 8419 (fields read by this piece; full size not known). */
typedef struct update8419 {
	/* 0x00 */ u8 pad00[0x40];
	/* 0x40 */ u8 hit;
	/* 0x41 */ u8 pad41[0x7];
	/* 0x48 */ float grow;
	/* 0x4c */ u8 pad4c[0x4];
	/* 0x50 */ float growDecay;
	/* 0x54 */ float targetScale;
	/* 0x58 */ float f58;
	/* 0x5c */ float f5c;
	/* 0x60 */ float f60;
	/* 0x64 */ u8 pad64[0x4];
	/* 0x68 */ s32 i68;
	/* 0x6c */ s32 i6c;
	/* 0x70 */ vec4 vel;
	/* 0x80 */ vec4 dir;
} update8419_t;

/* pVar of moby classes 8424 and 8425. */
typedef struct update8424 { // 0x90
	/* 0x00 */ u8 pad00[0x8c];
	/* 0x8c */ s32 flags;
} update8424_t;

/* pVar as func_004305A0 moves it (fields read by this piece; update8424_t.flags overlaps accel.w). */
typedef struct update8425 {
	/* 0x00 */ u8 pad00[0x70];
	/* 0x70 */ vec4 vel;
	/* 0x80 */ vec4 accel;
	/* 0x90 */ vec4 lastPos;
} update8425_t;

/* pVar of moby class 9278. */
typedef struct update9278 { // 0x44
	/* 0x00 */ s32 id;
	/* 0x04 */ MobyInstance *pChild;
	/* 0x08 */ s16 ammo;
	/* 0x0a */ s16 respawn;
	/* 0x0c */ s32 delay;
	/* 0x10 */ s32 time;
	/* 0x14 */ u32 uid;
	/* 0x18 */ float f18;
	/* 0x1c */ float f1c;
	/* 0x20 */ MobyInstance *pChild2;
	/* 0x24 */ u8 pad24[0xc];
	/* 0x30 */ void *parts[4];
	/* 0x40 */ float scale;
} update9278_t;

/* pVar of moby class 9453. */
typedef struct update9453 { // 0x270
	/* 0x000 */ vec4 points[32];
	/* 0x200 */ s32 area;
	/* 0x204 */ u8 pad204[0x13];
	/* 0x217 */ u8 flags;
	/* 0x218 */ u8 pad218[0x8];
	/* 0x220 */ float scrollSpeed;
	/* 0x224 */ float scrollU;
	/* 0x228 */ union {
		/* 0x228 */ float scrollV;
		/* 0x228 */ u64 bits;
	};
	/* 0x230 */ u8 pad230[0x14];
	/* 0x244 */ float wobble;
	/* 0x248 */ s32 wobblePeriod;
	/* 0x24c */ u8 pad24c[0x4];
	/* 0x250 */ vec2 uv[4];
} update9453_t;

/* pVar of moby class 9454. */
typedef struct update9454 { // 0x20
	/* 0x00 */ s32 keep;
	/* 0x04 */ s32 timer;
	/* 0x08 */ MobyInstance *pAttachA;
	/* 0x0c */ MobyInstance *pAttachB;
	/* 0x10 */ s32 light;
	/* 0x14 */ s32 targetClass;
	/* 0x18 */ MobyInstance *pTarget;
	/* 0x1c */ u8 *pActive;
} update9454_t;

/* Id -> value table searched by func_0043A5A8. */
typedef struct idPair { // 0x8
	/* 0x00 */ s32 id;
	/* 0x04 */ s32 value;
} idPair_t;

/* Id -> data table searched by func_0043BDA0. */
typedef struct idEntry { // 0xc
	/* 0x00 */ s32 id;
	/* 0x04 */ s32 data[2];
} idEntry_t;

void MB_setState(MobyInstance *pMoby, s32 state, s32 arg) __asm__("MB_setState");
void DeleteMoby(MobyInstance *pMoby) __asm__("DeleteMoby");
MobyInstance *CreateMoby(s32 oClass, s32 arg) __asm__("CreateMoby");
void PostUpdateMoby(MobyInstance *pMoby) __asm__("PostUpdateMoby");
void DeletePart(void *pPart) __asm__("DeletePart");
float MB_randRange(float min, float max) __asm__("MB_randRange");
s32 MB_randRangeInt(s32 min, s32 max) __asm__("MB_randRangeInt");
s32 MB_rand(s32 range) __asm__("MB_rand");
s32 FastDecTimer(s16 &timer) __asm__("FastDecTimer___dupe2");
s32 FastDecTimer(u8 &timer) __asm__("FastDecTimer___dupe4");
s32 FastDecTimer(s32 &timer) __asm__("FastDecTimer");
s32 GB_IsWeaponEnabled(s32 weapon) __asm__("GB_IsWeaponEnabled");
void MB_SpawnInit(MobyInstance *pMoby, MobyInstance *pParent) __asm__("MB_SpawnInit");
void MB_AttachMobyToJoint(MobyInstance *pMoby, MobyInstance *pAttach, s32 joint, s32 arg) __asm__("MB_AttachMobyToJoint");
void BangelizeWeapons(MobyInstance *pMoby, s32 weapon, s32 arg) __asm__("BangelizeWeapons");
void MB_InitCommandVars(MobyInstance *pMoby, s32 command, bool arg0, bool arg1, void *pData) __asm__("MB_InitCommandVars__FP12MobyInstance12CommandTypesbT2Pv");
s32 sound_MobyPlay(s32 sound, s32 flags, MobyInstance *pMoby) __asm__("sound_MobyPlay");
s16 sound_MobyPlay(s32 sound, s32 flags, MobyInstance *pMoby, s32 arg) __asm__("sound_MobyPlay___dupe2");
void *_MB_damage(MobyInstance *pMoby, s32 damageMask, s32 noClearDamage) __asm__("_MB_damage");
void MB_BlowCorn(MobyInstance *pMoby, s32 cornMask, vec4 momentum, float minXY_mps, float maxXY_mps,
	float minZ_mps, float maxZ_mps, u8 sound, float gravity, float rotSpeed, s32 chunkTimer,
	bool ignoreCPU, s32 flameMode, s32 flamePercent, float flameScale, s32 lightningMode,
	s32 lightningStrands, float strandWidthScale, MobyInstance *pParent, s32 flags) __asm__("MB_BlowCorn");
void RegisterDrawFunction(void *&, void (*)(MobyInstance *), MobyInstance *) __asm__("RegisterDrawFunction");
guberEvent_t *CreateEvent(MobyInstance *, s32, s32, s32) __asm__("CreateEvent__9GuberMobyP12MobyInstanceiii");
guberEvent_t *FindEvent(MobyInstance *, s32, bool) __asm__("FindEvent__9GuberMobyP12MobyInstanceib");
void read(guberEvent_t *pEvent, char *pDest, u32 size) __asm__("read___dupe2");
s32 FastTweenColor(s32 c0, s32 c1, float t) __asm__("FastTweenColor");
float FastAddRots(float a, float b) __asm__("FastAddRots");
float Lerp(float a, float b, float t) __asm__("Lerp___dupe2");
void OrganicDeltAng(float *pAng, float target, float accel, float decel, float speed, s32 *pState, s32 dir) __asm__("OrganicDeltAng");
void MB_randSphere(vec4 *pOut, float min, float max) __asm__("MB_randSphere");
Hero *GB_GetHeroFromUID(u32 uid) __asm__("GB_GetHeroFromUID");
void sound_LevelPlay(u32 sound, u32 flags, MobyInstance *pMoby, s32 arg) __asm__("sound_LevelPlay__FUiUiP12MobyInstancei");
u64 HasGadget(GadgetBox *pBox, s32 rootID) __asm__("HasGadget");
s32 GetGadgetAmmo(GadgetBox *pBox, s32 rootID) __asm__("GetGadgetAmmo");
s16 GetGadgetMaxAmmo(GadgetBox *pBox, s32 rootID) __asm__("GetGadgetMaxAmmo");
void MakeGadgetAvailable(Hero *pHero, s32 rootID, s32 level, s32 arg) __asm__("MakeGadgetAvailable");
void SetGadgetAmmo(GadgetBox *pBox, s32 rootID, s32 ammo) __asm__("SetGadgetAmmo");
void Help_QueueMessageOnce(s32 textID, s32 voiceID, s32 priority) __asm__("Help_QueueMessageOnce");
void GUI_PrintPrompt(void *pHud, s32 textID) __asm__("GUI_PrintPrompt___dupe2");
void sound_SetOffset(short channel, s128 *pOffset) __asm__("sound_SetOffset");
void GetMobyJointWorld(MobyInstance *pMoby, s32 joint, vec4 &pos) __asm__("GetMobyJointWorld");
PartInstance *SpawnPart_097(vec4 &pos, vec4 &vel, s32 frames, s32 rgb, s32 rotSp, s32 initAlpha, s32 endAlpha,
	float initScale, float endScale, float gravity, s32 texID) __asm__("SpawnPart_097");
void DeletePointLight(s32 light) __asm__("DeletePointLight");
void FastMemCopy(void *pDest, const void *pSrc, s32 size) __asm__("FastMemCopy");
void AttachManipulator(MobyInstance *pMoby, s32 animJoint, Manipulator *pManip) __asm__("AttachManipulator");
float FastCos(float angle) __asm__("FastCos");

extern Cuboid *Cuboids __asm__("Cuboids");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern s32 g_gameType __asm__("g_gameType");
extern s32 worldUpdateTime __asm__("worldUpdateTime");
extern Hero *g_Hero[10] __asm__("g_Hero");
/* Declared small data: retail reloads these in each loop pass. */
extern s32 worldUpdateTimeSmall __asm__("worldUpdateTime") __attribute__((section(".sdata")));
extern float NtscPalFrameTimeInSecondsFloat __asm__("NtscPalFrameTimeInSecondsFloat") __attribute__((section(".sdata")));
extern void *pRegistered_MobyDraws __asm__("pRegistered_MobyDraws");
extern void *pRegistered_PreDraws __asm__("pRegistered_PreDraws");
extern void *pRegistered_PostDraws __asm__("pRegistered_PostDraws");
/* Declared small data: retail builds its address afresh in each loop pass. */
extern vec4 ZeroVec __asm__("ZeroVec") __attribute__((section(".sdata")));
/* Declared small data: retail builds its address afresh for each call instead of keeping it in a register. */
extern FXRegistrySystemInterface FXReg __asm__("FXReg") __attribute__((section(".sdata")));
extern FXUtilsInterface FXUtil __asm__("D_2225A8");
extern tNW_GameOptions_t *g_NW_GameOptions __asm__("g_NW_GameOptions");
extern AreaList *GameplayAreaList __asm__("GameplayAreaList");
extern Path *Paths[254] __asm__("Paths");
extern COLL_DAM_OUT CollDamage[64] __asm__("CollDamage");

#endif /* LEVELS_UPDATE_MOBY8244_H */
