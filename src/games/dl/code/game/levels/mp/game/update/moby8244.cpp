// Level image mp, .text piece game/update/moby8244 at 0x00422d90 (0x1c178 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

#include "mathfunc_inline.h"
#include "levels/include/update/moby8244.h"

/* Functions of this piece that are still assembly. */
void func_00426C60(MobyInstance *pMoby) __asm__("func_00426C60");
void func_0042AE50(vec4 pos, float width0, float width1, float length) __asm__("func_0042AE50");
void func_0042C6A0(MobyInstance *pMoby) __asm__("func_0042C6A0");
void func_0042E920(MobyInstance *pMoby, float scale0, float scale1) __asm__("func_0042E920");
void func_0043A960(MobyInstance *pMoby) __asm__("func_0043A960");
void func_0043DC48(MobyInstance *pMoby, update9453_t *pVar) __asm__("func_0043DC48");

void func_0043E120(MobyInstance *pMoby) __asm__("func_0043E120");
bool m9278CanPickup(Hero *pHero, MobyInstance *pMoby) __asm__("func_0043A718");
bool func_0042B770(MobyInstance *pMoby, vec4 offset) __asm__("func_0042B770");
vec4 func_0042BA58(MobyInstance *pMoby) __asm__("func_0042BA58");
s32 func_0042F998(MobyInstance *pMoby, vec4 sphere, s16 *pFlag, float radius, float f) __asm__("func_0042F998");

/* Functions after this piece (still assembly). */
void func_0043F018(MobyInstance *pMoby) __asm__("func_0043F018");
void func_0043F1D0(MobyInstance *pMoby) __asm__("func_0043F1D0");
void func_0043F380(MobyInstance *pMoby) __asm__("func_0043F380");
void func_0043F748(MobyInstance *pMoby) __asm__("func_0043F748");
void func_0043F9A8(MobyInstance *pMoby) __asm__("func_0043F9A8");

/* Functions of this piece in C, in image order. */
bool m8327IsState6(MobyInstance *pMoby);
bool m9278HasCount(MobyInstance *pMoby);
bool m9278NoCount(MobyInstance *pMoby);
s32 m9278LookupId(s32 id);
void m9278Release(MobyInstance *pMoby);
bool m9453DrawFirst(update9453_t *pVar);
void m9453ScrollUV(MobyInstance *pMoby, update9453_t *pVar);
float m8327Progress(MobyInstance *pMoby);
bool m9278GiveWeapon(MobyInstance *pMoby, Hero *pHero) __asm__("func_0043BB28");
void m9278Stop(MobyInstance *pMoby, s32 unused0, s32 unused1);
void m9278DeleteParts(MobyInstance *pMoby);
bool m9278HasEvent1(MobyInstance *pMoby);
void m8363UpdateAttached(MobyInstance *pMoby);

void func_00450948(s32 arg) __asm__("func_00450948");
s32 func_004508C8(void) __asm__("func_004508C8");
void func_0042F518(MobyInstance *pMoby) __asm__("func_0042F518");
s32 func_00450A58(MobyInstance *pMoby) __asm__("func_00450A58");
void func_0050B1F8(MobyInstance *pMoby, s32 rgba) __asm__("func_0050B1F8");
void func_0042A918(MobyInstance *pMoby, vec4 dir, s32 arg) __asm__("func_0042A918");

extern vec2 D_00385EE8[4] __asm__("D_385EE8");

/* Fractional part. */
static inline float frac(float x)
{
	return x - (float)(s32)x;
}

/* v.w as a float: pcpyud, prot3w, then mtc1 of the low word, in one block. */
static inline float vecWFloat(s128 v)
{
	float res;
	s128 hi, t;
	MMI_OP("pcpyud %1, %3, %3\n\tprot3w %2, %1\n\tmtc1 %2, %0" : "=f"(res), "=&r"(hi), "=&r"(t) : "r"(v));
	return res;
}

/* Sine and cosine of angle into pair[0] and pair[1]. */
static inline void sinCosPair(float angle, float *pair)
{
	register s128 arg __asm__("vf15");
	s128 lanes;
	FLOAT_BITS_REG(lanes, angle);
	arg = vecFromBitsFree(lanes);
	VU0_ASM("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(lanes), "+j"(arg) : "i"(VU0_SIN_COS));
	pair[0] = vecLowFloat(lanes);
	pair[1] = vecLowFloat(wordsYzxFree(lanes));
}

/* Sound tables (game/update) returned by the class sound callbacks. */
s32 D_00221608[2] __asm__("D_221608") GAME_GP_DATA = {0};
s32 D_00221670[2] __asm__("D_221670") GAME_GP_DATA = {0};
s32 D_00221678[2] __asm__("D_221678") GAME_GP_DATA = {0};
s32 D_002216F0[2] __asm__("D_2216F0") GAME_GP_DATA = {0};
s32 D_002216F8[2] __asm__("D_2216F8") GAME_GP_DATA = {0};
s32 D_002217B0[2] __asm__("D_2217B0") GAME_GP_DATA = {0};
extern s32 D_00383900[] __asm__("D_383900");
extern vec2 D_00221798 __asm__("D_00221798");
extern vec2 D_002217A0 __asm__("D_002217A0");
extern idPair_t D_00385D10[18] __asm__("D_385D10");
extern idEntry_t D_00385DC8[16] __asm__("D_385DC8");
s32 func_005086E0(vec4 pos) __asm__("func_005086E0");
s32 func_004F7100(MobyInstance *pMoby) __asm__("func_004F7100");
extern s32 D_00385DA0[] __asm__("D_385DA0");
extern s32 D_00172378[] __asm__("D_00172378");
extern float D_002217E8 __asm__("D_002217E8");
void func_005401C8(void *pHud, s32 textID, s32 count) __asm__("func_005401C8");

/* The hero's virtual function at vtable slot 0x4c (returns its HUD). */
static inline void *heroVirtual4C(Hero *pHero)
{
	return ((void *(**)(Hero *))pHero->__vtable)[0x13](pHero);
}
void func_0041CB38(vec4 pos, vec4 vel, float f0, float f1, float f2, MobyInstance *pMoby, s32 a, s32 b, s32 c, s32 d, s32 e) __asm__("func_0041CB38");

SAME_AS_BOOT(Sticky_Init, Sticky_Init);
SAME_AS_BOOT(func_00422DB8, Sticky_UpdatePos_NearestPrim);
SAME_AS_BOOT(Sticky_StickingState, Sticky_StickingState);
SAME_AS_BOOT(func_004230B8, Sticky_StickingState___dupe2);
SAME_AS_BOOT(Sticky_StuckState, Sticky_StuckState);
SAME_AS_BOOT(UpdateMoby_8244__FP12MobyInstance, UpdateMoby_8244);
GAME_SECTION(func_00423CB8) s32 *m8244GetSounds(MobyInstance *pMoby, s32 idx, s32 *pCount)
{
	if (idx == 0) {
		*pCount = 4;
		return D_00221608;
	}
	return 0;
}

SAME_AS_BOOT(func_00423CD8, M8244_UpdatePosition);
SAME_AS_BOOT(func_00423D68, SpawnMoby_8263);
SAME_AS_BOOT(func_00424000, M8263_DrawGroundRing);
SAME_AS_BOOT(func_004240A0, M8263_SetupLightningRingVerts);
SAME_AS_BOOT(func_004241B8, M8263_InitLightningRing);
SAME_AS_BOOT(func_004242A0, M8263_UpdateLightningRing);
SAME_AS_BOOT(func_004242F8, M8263_DrawLightningRing);
SAME_AS_BOOT(func_00424328, M8263_DrawPinchDistortion);
SAME_AS_BOOT(func_00424430, M8263_Stage1_A_RegFX);
SAME_AS_BOOT(func_00424498, mode_creditsInit);
SAME_AS_BOOT(func_004244B8, M8263_Stage2_A_FX);
SAME_AS_BOOT(func_004246F0, M8263_Stage2_B_FX);
SAME_AS_BOOT(func_004249A0, M8263_Stage3_A_RegFX);
SAME_AS_BOOT(func_00424AF8, M8263_LoadExplodeTarget);
SAME_AS_BOOT(func_00424BF0, M8263_ExplodeTargetFX);
SAME_AS_BOOT(func_00424C68, M8263_ProcessTargets);
SAME_AS_BOOT(UpdateMoby_8263__FP12MobyInstance, UpdateMoby_8263);
SAME_AS_BOOT(func_00424FE8, M8263_DrawParticles);
SAME_AS_BOOT(func_00425298, M8263_DrawScreenFlash);
SAME_AS_BOOT(func_004252E8, M8263_DrawShrinkingRings);
GAME_SECTION(func_004256D0) s32 *m8306GetSounds(MobyInstance *pMoby, s32 idx, s32 *pCount)
{
	switch (idx) {
	case 4:
		*pCount = 4;
		return D_00221670;
	case 0x13:
		*pCount = 12;
		return D_00221678;
	}
	return 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00425710);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00426190);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_004263E0);
GAME_SECTION(func_00426570) bool m8311IsIdle(MobyInstance *pMoby)
{
	return (u32)(pMoby->state - 1) >= 2;
}

GAME_SECTION(func_00426588) void m8311SetState1(MobyInstance *pMoby)
{
	MB_setState(pMoby, 1, -1);
}

GAME_SECTION(func_004265A8) void m8311SetState3(MobyInstance *pMoby)
{
	MB_setState(pMoby, 3, -1);
}

GAME_SECTION(func_004265C8) void m8311GetCuboidPos(MobyInstance *pMoby, vec4 *pPos)
{
	update8311_t *pVar = (update8311_t *)pMoby->pVar;
	if (pVar->cuboid != -1) *pPos = Cuboids[pVar->cuboid].pos;
	pPos->v = vecMaxZ(pPos->v, wordsFromFloat(((vec4f *)&pMoby->pos)->z));
}

GAME_SECTION(func_00426610) s32 *m8311GetSounds(MobyInstance *pMoby, s32 idx, s32 *pCount)
{
	switch (idx) {
	case 0xc:
		*pCount = 0x28;
		return D_00383900;
	case 0x14:
		*pCount = 8;
		return D_002216F0;
	case 0x13:
		*pCount = 12;
		return D_002216F8;
	}
	return 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00426680);
GAME_SECTION(func_00426C60) s32 m8327Init(MobyInstance *pMoby)
{
	update8327_t *pVar;
	if (pMoby->state != 0) return 0;
	pVar = (update8327_t *)pMoby->pVar;
	MB_InitCommandVars(pMoby, 5, 1, 1, 0);
	pVar->timer = 0;
	pVar->elapsed = 0;
	pVar->rotZ = ((vec4f *)&pMoby->rot)->z;
	pVar->spin = 0;
	pVar->i64 = 0;
	pVar->spinDir = 1.0f;
	if (func_004F7100(pMoby)) pVar->started = 1;
	if (pVar->b10b) {
		if (pVar->started) {
			pVar->elapsed = (s32)((float)pVar->seconds * 60.0f);
			MB_setState(pMoby, 2, -1);
			return 1;
		}
	} else if (pVar->started) {
		MB_setState(pMoby, 4, -1);
		return 1;
	}
	if (pVar->b10a) MB_setState(pMoby, 6, -1);
	else MB_setState(pMoby, 5, -1);
	return 1;
}

GAME_SECTION(func_00426D70) void m8327UpdateGlow(MobyInstance *pMoby)
{
	float t;
	s32 c0, c1;
	if (!pMoby->drawn) return;
	t = m8327Progress(pMoby);
	if (t < 1.0f) t *= 0.65f;
	if (pMoby->state != 6 && pMoby->state != 3) {
		c0 = FastTweenColor(0xff7fff7f, 0xff00ff00, t);
		c1 = FastTweenColor(0x4f4f4f4f, 0x4f004f00, t);
	} else {
		c0 = FastTweenColor(0x1f, 0x2f2f2f2f, t);
		c1 = FastTweenColor(0x1f, 0x1f1f1f1f, t);
	}
	pMoby->glow_rgba = FastTweenColor(c0, c1, fastAbs(1.0f - (float)(worldUpdateTime % 60) / 30.0f));
}

GAME_SECTION(func_00426EB0) void m8327UpdateSpin(MobyInstance *pMoby, bool hold)
{
	update8327_t *pVar = (update8327_t *)pMoby->pVar;
	float target;
	if (pMoby->state == 6 && pVar->b10a) return;
	if (pMoby->state == 1) pVar->spinDir += 1440.0f;
	else if (pMoby->state == 2) pVar->spinDir -= 1440.0f;
	pVar->spinDir = (pVar->spinDir <? 1.0f) >? -1.0f;
	if (hold) target = pVar->rotZ;
	else target = FastAddRots(((vec4f *)&pMoby->rot)->z, (pVar->spinDir >= 0.0f) ? 50.265484f : -50.265484f);
	float speed = Lerp(360.0f, 1440.0f, m8327Progress(pMoby));
	OrganicDeltAng(&((vec4f *)&pMoby->rot)->z, target, 0.0069813174f, 0.0069813174f,
		speed * fastAbs(pVar->spinDir) * 0.017453292f * (1.0f / 60.0f),
		&pVar->spin, (pVar->spinDir >= 0.0f) ? 1 : -1);
}

GAME_SECTION(func_00427020) void m8327Resume(void *pUnused, MobyInstance *pMoby)
{
	update8327_t *pVar = (update8327_t *)pMoby->pVar;
	if (pMoby->state != 0 && pMoby->state != 4 && pMoby->state != 6) {
		MB_setState(pMoby, 1, -1);
		if (pMoby->prevState == 2) {
			pVar->timer = (s32)((float)pVar->seconds * 60.0f) - pVar->elapsed;
		} else if (pMoby->prevState == 5) {
			pVar->timer = (s32)((float)pVar->seconds * 60.0f);
		}
	}
}

GAME_SECTION(func_004270D8) void m8327SetState6(MobyInstance *pMoby)
{
	if (pMoby->state == 0) func_00426C60(pMoby);
	if (pMoby->state != 4) MB_setState(pMoby, 6, -1);
}

GAME_SECTION(func_00427128) void m8327SetState5(MobyInstance *pMoby)
{
	if (pMoby->state == 0) func_00426C60(pMoby);
	if (pMoby->state != 4) MB_setState(pMoby, 5, -1);
}

GAME_SECTION(func_00427178) bool m8327IsState4(MobyInstance *pMoby)
{
	return pMoby->state == 4;
}

GAME_SECTION(func_00427188) bool m8327IsState1(MobyInstance *pMoby)
{
	return pMoby->state == 1;
}

GAME_SECTION(func_00427198) bool m8327IsState6(MobyInstance *pMoby)
{
	return pMoby->state == 6;
}

GAME_SECTION(func_004271A8) u8 m8327IsNotState6(MobyInstance *pMoby)
{
	u8 r = m8327IsState6(pMoby);
	return r ^ 1;
}

GAME_SECTION(func_004271D0) float m8327Progress(MobyInstance *pMoby)
{
	update8327_t *pVar = (update8327_t *)pMoby->pVar;
	s32 st = pMoby->state;
	u8 s = st;
	if (s == 5 || s == 0 || s == 6) return 0.0f;
	if (s == 4) return 1.0f;
	if ((u32)(st - 2) < 2) {
		if (pVar->overrideSeconds == -1) return (float)pVar->elapsed / (float)(s32)((float)pVar->seconds * 60.0f);
		return (float)pVar->elapsed / (float)(s32)((float)pVar->overrideSeconds * 60.0f);
	}
	if (s == 1) return 1.0f - (float)pVar->timer / (float)(s32)((float)pVar->seconds * 60.0f);
	return 1.0f - (float)pVar->timer / (float)(s32)((float)pVar->seconds * 60.0f);
}

GAME_SECTION(func_00427328) void m8327SetState4(MobyInstance *pMoby)
{
	if (pMoby->state != 0 && pMoby->state != 4) MB_setState(pMoby, 4, -1);
}

GAME_SECTION(func_00427358) bool m8327Flag(MobyInstance *pMoby)
{
	return ((update8327_t *)pMoby->pVar)->flag != 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00427368);
GAME_SECTION(func_00427450) void UpdateMoby_8327(MobyInstance *pMoby)
{
	void *pDam;
	if (pMoby->state == 0) MB_setState(pMoby, 1, -1);
	if (pMoby->collDamage == 0xff || CollDamage[pMoby->collDamage].pMoby != pMoby) pDam = 0;
	else pDam = _MB_damage(pMoby, 0x0fffffff, 0);
	if (pDam) {
		vec4 zero;
		zero.v = 0;
		sound_MobyPlay(0, 0, pMoby);
		MB_BlowCorn(pMoby, -1, zero, 3.0f, 6.0f, 3.0f, 6.0f, 0xff, -1.0f, -1.0f, 180, false, 0, 35, 1.0f, 0, 3, 1.0f, 0, 0);
		DeleteMoby(pMoby);
	}
}

GAME_SECTION(func_00427550) MobyInstance *SpawnMoby_8327(MobyInstance *pParent)
{
	MobyInstance *pMoby = CreateMoby(0x2087, 0);
	if (pMoby) {
		pMoby->updateDist = pParent->updateDist;
		pMoby->drawDist = pParent->drawDist;
		pMoby->drawn = 1;
		pMoby->lights = pParent->lights;
		pMoby->pos = pParent->pos;
		*(vec4 *)&pMoby->rot = *(vec4 *)&pParent->rot;
		pMoby->pParent = pParent;
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}

SAME_AS_BOOT(func_004275D0, M8340_FX_SpawnElecParts);
SAME_AS_BOOT(func_00427748, M8340_FX_FireParts);
SAME_AS_BOOT(func_00427790, M8340_FX_SpawnSparks);
SAME_AS_BOOT(func_00427980, M8340_FX_UpdateTangent);
SAME_AS_BOOT(func_00427B00, M8340_FX_UpdateGunStrand);
SAME_AS_BOOT(func_00427C58, M8340_FX_UpdateGroundStrand);
SAME_AS_BOOT(func_00427F08, M8340_FX_ResetAirStrand);
SAME_AS_BOOT(func_00428058, M8340_FX_UpdateAirStrand);
SAME_AS_BOOT(M8340_FX_UpdateReadyLightning__FP12MobyInstance, FUN_0041d388);
SAME_AS_BOOT(func_00428348, M4249_FX_InitStrand);
SAME_AS_BOOT(func_004283D8, M8340_FX_InitLightning);
SAME_AS_BOOT(func_00428490, M8340_DrawGroundArc);
SAME_AS_BOOT(func_004285D8, M8340_DrawGroundArcs);
SAME_AS_BOOT(func_00428648, M8340_DrawBeams);
SAME_AS_BOOT(func_00428730, M8340_DrawShell);
SAME_AS_BOOT(func_00428880, M8340_PostFX_Draw);
SAME_AS_BOOT(func_004289F0, M8340_FX_UpdateFiringLightning);
SAME_AS_BOOT(func_00428D70, M8340_FX_MineBasic);
SAME_AS_BOOT(func_00429068, M8340_DetonateLoadedMine);
SAME_AS_BOOT(M8340_UpdateMinePos__FP12MobyInstance, FUN_0041e3b0);
SAME_AS_BOOT(func_00429800, M8340_CalcTrajectory);
SAME_AS_BOOT(UpdateMoby_8340__FP12MobyInstance, FUN_0041eda0);
SAME_AS_BOOT(func_0042A6F0, M8340_UpdateShotTargeting);
GAME_SECTION(func_0042A8F8) void m8363SetState7(MobyInstance *pMoby)
{
	MB_setState(pMoby, 7, -1);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042A918);
GAME_SECTION(func_0042ABD8) MobyInstance *m8363Spawn(MobyInstance *pParent, Hero *pHero, vec4 dir, s32 arg, float f)
{
	MobyInstance *pNew = CreateMoby(0x20ab, 0x210);
	if (!pNew) return 0;
	if (!pParent) return 0;
	update8363Parent_t *pSrc = (update8363Parent_t *)pParent->pVar;
	pNew->updateDist = pParent->updateDist;
	update8363_t *pVar = (update8363_t *)pNew->pVar;
	pNew->drawDist = pParent->drawDist;
	pNew->alpha = pParent->alpha;
	pNew->glow_rgba = pParent->glow_rgba;
	pNew->drawn = 1;
	pNew->modeBits |= 4;
	pNew->pParent = pHero->pMoby;
	func_00450948(pSrc->i64);
	pVar->i94 = func_00450A58(pNew);
	func_0050B1F8(pNew, pNew->glow_rgba);
	MB_setState(pNew, 4, -1);
	pNew->scale = pNew->pClass->gScale * (pParent->scale / pParent->pClass->gScale);
	pNew->pos = pParent->pos;
	pVar->dir = dir;
	pVar->h48 = pSrc->h44;
	pVar->f90 = f;
	pVar->i98 = arg;
	pVar->h4a = 0;
	FastMemCopy(pVar, pSrc, 0x40);
	mtx3 *pD = &pNew->rMtx;
	mtx3 *pS = &pParent->rMtx;
	pD->m_v0 = pS->m_v0;
	pD->m_v1 = pS->m_v1;
	pD->m_v2 = pS->m_v2;
	func_0042A918(pNew, pVar->dir, 1);
	for (s32 i = 0; i < 4; i++) {
		pVar->flickerT[i] = (float)i * 0.25f;
		pVar->flickerRate[i] = MB_randRange(D_00221798.x, D_00221798.y) * 0.016666668f;
		pVar->flicker[i] = MB_randRange(D_002217A0.x, D_002217A0.y);
	}
	for (s32 i = 0; i < 4; i++) {
		pVar->attached[i] = 1;
		if (!pVar->manips[i].state) AttachManipulator(pNew, i, &pVar->manips[i]);
	}
	PostUpdateMoby(pNew);
	pNew->bSphere.rad = pParent->bSphere.rad;
	return pNew;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042AE50);
GAME_SECTION(func_0042B3B8) void m8363DrawStrip(vec4 &pos, float width, float length)
{
	func_0042AE50(pos, width, width, length);
	FXReg.SetTexture(-2);
	FXReg.SetBlendMode(2, 2, 1);
	FXReg.DrawStrip(0xb, 1, 1);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042B420);
GAME_SECTION(func_0042B5A0) void m8363UpdateFlicker(MobyInstance *pMoby)
{
	update8363_t *pVar = (update8363_t *)pMoby->pVar;
	s32 i;
	for (i = 0; i < 4; i++) {
		pVar->flickerT[i] += pVar->flickerRate[i];
		if (pVar->flickerT[i] >= 1.0f) {
			pVar->flickerT[i] = 0.0f;
			pVar->flickerRate[i] = MB_randRange(D_00221798.x, D_00221798.y) * (1.0f / 60.0f);
			pVar->flicker[i] = MB_randRange(D_002217A0.x, D_002217A0.y);
		}
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042B650);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042B770);
GAME_SECTION(func_0042B838) void m8363Detach(MobyInstance *pMoby, s32 i)
{
	update8363_t *pVar = (update8363_t *)pMoby->pVar;
	pVar->f58 = 1.0f;
	pVar->f4c = 1.0f;
	pVar->attached[i] = 0;
}

GAME_SECTION(func_0042B858) void m8363UpdateAttached(MobyInstance *pMoby)
{
	update8363_t *pVar = (update8363_t *)pMoby->pVar;
	vec4 joint;
	vec4 pos;
	s32 i;
	for (i = 0; i < 4; i++) {
		if (!pVar->attached[i]) {
			GetMobyJointWorld(pMoby, i, joint);
			continue;
		}
		register s128 drift __asm__("vf1") = pVar->drift[i].v;
		register s128 trans __asm__("vf2");
		register s128 k __asm__("vf3");
		register s128 big __asm__("a0");
		register s128 bits __asm__("a1");
		register s128 hi __asm__("v1");
		__asm__("li %0, %1" : "=r"(big) : "i"(0x44800000));
		trans = pVar->manips[i].trans.v;
		bits = drift;
		MMI_OP("pcpyud %0, %1, %1" : "=r"(hi) : "r"(bits));
		float t = vecYFloat(hi) * (1.0f / 60.0f);
		VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(wordsFromFloat(t)));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(drift) : "j"(k));
		VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(big));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(drift) : "j"(k));
		pos.v = vecAdd3Free(trans, drift);
		if (i == func_004508C8() && func_0042B770(pMoby, pos)) {
			m8363Detach(pMoby, i);
			return;
		}
		pVar->manips[i].trans = pos;
	}
}

GAME_SECTION(func_0042B978) void m8363Shrink(MobyInstance *pMoby)
{
	update8363_t *pVar = (update8363_t *)pMoby->pVar;
	if (pVar->f58 > 1.0f) {
		pVar->f58 -= 5e-05f;
		pVar->f58 = (pVar->f58 < 1.0f) ? 1.0f : pVar->f58;
		float side = pVar->f4c;
		if (pVar->f58 != 1.0f) {
			register s128 k __asm__("vf3");
			register s128 r0 __asm__("vf2");
			register s128 r1 __asm__("vf1");
			register s128 bits __asm__("v0");
			r0 = pMoby->rMtx.m_v0.v;
			r1 = pMoby->rMtx.m_v1.v;
			FLOAT_BITS_REG(bits, pVar->f58 * 1.0007f);
			__asm__("move %0, %0" : "+r"(bits));
			VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(bits));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r0) : "j"(k));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r1) : "j"(k));
			pMoby->rMtx.m_v0.v = r0;
			pMoby->rMtx.m_v1.v = r1;
		}
		if (side != 1.0f) {
			register s128 k __asm__("vf2");
			register s128 r2 __asm__("vf1");
			r2 = pMoby->rMtx.m_v2.v;
			VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(wordsFromFloat(side)));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(r2) : "j"(k));
			pMoby->rMtx.m_v2.v = r2;
		}
		pMoby->scale *= pVar->f58;
	}
	m8363UpdateAttached(pMoby);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042BA58);
GAME_SECTION(func_0042BBB0) s32 m8363CheckHit(MobyInstance *pMoby)
{
	if ((pMoby - MobyInstances + worldUpdateTime) % 10 > 0) return 0;
	vec4 sphere = func_0042BA58(pMoby);
	float rad = vecWFloat(sphere.v);
	pMoby->bSphere.rad = rad * 1024.0f * 1.5f;
	update8363_t *pVar = (update8363_t *)pMoby->pVar;
	return func_0042F998(pMoby, sphere, &pVar->h4a, rad, pVar->f90);
}
GAME_SECTION(func_0042BC50) void m8363PostUpdate(MobyInstance *pMoby, float scale)
{
	if (scale > 0.0f) scale = scale * 1024.0f * 1.5f;
	else scale = pMoby->bSphere.rad;
	PostUpdateMoby(pMoby);
	pMoby->bSphere.rad = scale;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042BCB8);
GAME_SECTION(func_0042C080) s32 *m8376GetSounds(MobyInstance *pMoby, s32 idx, s32 *pCount)
{
	if (idx == 0) {
		*pCount = 8;
		return D_002217B0;
	}
	return 0;
}

GAME_SECTION(func_0042C0A0) void UpdateMoby_8376(MobyInstance *pMoby)
{
	update8376_t *pVar = (update8376_t *)pMoby->pVar;
	pMoby->stateTimer++;
	if (!pMoby || pMoby->state == 0xfe || pMoby->state == 0xfd || !pMoby->pParent
		|| pMoby->pParent->state == 0xfe || pMoby->pParent->state == 0xfd || pMoby->stateTimer >= pVar->life) {
		DeleteMoby(pMoby);
		return;
	}
	if (FastDecTimer(pVar->toggleTimer)) {
		pVar->toggle ^= 1;
		pVar->toggleTimer = MB_randRangeInt(2, 4);
	}
	RegisterDrawFunction(pRegistered_MobyDraws, func_0042C6A0, pMoby);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042C178);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042C528);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042C6A0);
SHARED(func_0042E2E8, func_0042E2E8);
SAME_AS_BOOT(func_0042E390, InitForCheats);
SHARED(func_0042E398, func_0042E398);
SHARED(func_0042E438, func_0042E438);
SHARED(func_0042E668, func_0042E668);
SHARED(func_0042E888, func_0042E888);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042E920);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042E9F0);
GAME_SECTION(func_0042EB80) void UpdateMoby_8418(MobyInstance *pMoby)
{
	update8418_t *pVar = (update8418_t *)pMoby->pVar;
	switch (pMoby->state) {
	case 0: {
		float rad;
		pMoby->scale *= pVar->scaleMul;
		func_0042E920(pMoby, pVar->f08, pVar->f0c);
		pVar->alpha -= pVar->alphaStep;
		pMoby->alpha = (s32)pVar->alpha;
		rad = pMoby->bSphere.rad;
		PostUpdateMoby(pMoby);
		pMoby->bSphere.rad = rad;
		if (FastDecTimer(pVar->timer)) MB_setState(pMoby, 1, -1);
		break;
	}
	case 1:
		DeleteMoby(pMoby);
		break;
	}
}

GAME_SECTION(func_0042EC48) void m8419SetState7(MobyInstance *pMoby)
{
	MB_setState(pMoby, 7, -1);
}

GAME_SECTION(func_0042EC68) void m8419Delete(MobyInstance *pMoby)
{
	pMoby->pParent = 0;
	DeleteMoby(pMoby);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042EC88);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042EFA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042F260);
GAME_SECTION(func_0042F460) void m8419CheckFacing(MobyInstance *pMoby, vec4 dir, s32 boost)
{
	s128 d = dir.v;
	register s128 one __asm__("vf2");
	register s128 prod __asm__("vf1");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	float min = D_002217E8;
	update8419_t *pVar = (update8419_t *)pMoby->pVar;
	VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(prod) : "j"(pVar->dir.v), "j"(d));
	VU0_OP("vadday.x ACC, %1, %1y\n\tvmaddz.x %0, %0, %1z" : "+j"(one) : "j"(prod));
	float dot = vecLowFloat(one);
	s128 saved[1];
	saved[0] = one;
	if (dot <= min) {
		pVar->hit = 2;
		MB_setState(pMoby, 6, -1);
	} else {
		pVar->hit = 0;
		pVar->f58 = 1.003f;
		if (boost) pVar->f5c = dot * 1.07f;
		else pVar->f5c = 1.0f;
		MB_setState(pMoby, 8, -1);
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042F518);
GAME_SECTION(func_0042F870) void m8419Drift(MobyInstance *pMoby)
{
	float rel = pMoby->scale / pMoby->pClass->gScale;
	update8419_t *pVar = (update8419_t *)pMoby->pVar;
	float r = MB_randRange(0.375f, 0.625f);
	vec4 dot[1];
	s128 dir = pVar->dir.v;
	s128 one = vecOneFree();
	s128 prod = vecProductFree(pMoby->rMtx.m_v2.v, dir);
	s128 acc = accSum2Free(prod);
	dot[0].v = accAddZFree(one, prod, acc);
	rel *= rel;
	float speed = r * (1.0f - fastAbs(vecXFloatVu(dot[0].v)) + 0.1f);
	speed *= rel;
	if (pVar->hit) {
		if ((pMoby->UID + worldUpdateTime) % 5 == 0) func_0042F518(pMoby);
		if (pVar->hit) {
			register s128 vel __asm__("vf2") = pVar->vel.v;
			register s128 pos __asm__("vf1") = pMoby->pos.v;
			register s128 k __asm__("vf3");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(wordsFromFloat(speed * (1.0f / 60.0f))));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(vel) : "j"(k));
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(vel));
			pMoby->pos.v = pos;
		}
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042F998);
GAME_SECTION(func_0042FCE0) void m8419SpawnSpark(vec4 pos, MobyInstance *pMoby, float radius)
{
	vec4 p;
	vec4 zero;
	MB_randSphere(&p, radius * 0.3f, radius);
	p.v = vecAdd3Free(p.v, pos.v);
	zero.v = 0;
	func_0041CB38(p, zero, -100000.0f, 1.0f, -3.0f, pMoby, 2, 2, 1, 0x40, 2);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0042FD70);
GAME_SECTION(func_004305A0) void m8425Move(MobyInstance *pMoby)
{
	register update8425_t *pVar __asm__("$2") = (update8425_t *)pMoby->pVar;
	s128 bits;
	__asm__ volatile("li %0, %1" : "=r"(bits) : "i"(0x3b360b61));
	register s128 k __asm__("vf2");
	register s128 a __asm__("vf1");
	register s128 v __asm__("vf2");
	VU0_OP("qmtc2.ni %3, %0" : "=j"(k), "+r"(pMoby), "+r"(pVar) : "r"(bits));
	register s128 last __asm__("$5") = pMoby->pos.v;
	a = vecScale3(pVar->accel.v, k);
	pVar->lastPos.v = last;
	v = vecSub3(pVar->vel.v, a);
	pVar->vel.v = v;
	pMoby->pos.v = vecAdd3(pMoby->pos.v, v);
}

GAME_SECTION(func_004305E0) void UpdateMoby_8424(MobyInstance *pMoby)
{
	if (g_gameType == 1) {
		bool first;
		if (!(pMoby->triggers & 1)) {
			pMoby->triggers |= 1;
			first = true;
		} else {
			first = false;
		}
		if (first) {
			update8424_t *pVar = (update8424_t *)pMoby->pVar;
			if (pVar) pVar->flags |= 1;
		}
	}
}

SHARED(func_00430640, func_00430640);
SHARED(func_004306A0, func_004306A0);
SHARED(func_00430E60, func_00430E60);
SHARED(func_00430ED0, func_00430ED0);
SHARED(func_004310B8, func_004310B8);
SHARED(func_00431320, func_00431320);
SHARED(func_00431470, func_00431470);
SHARED(func_00431640, func_00431640);
SHARED(func_00431748, func_00431748);
SHARED(func_00431960, func_00431960);
SHARED(func_00431CA0, func_00431CA0);
SAME_AS_BOOT(func_00431D40, func_0043D930);
SHARED(func_00431D48, func_00431D48);
SHARED(func_00432098, func_00432098);
SHARED(func_00432198, func_00432198);
SHARED(func_00432828, func_00432828);
SAME_AS_BOOT(func_00432AB8, M8454_UpdateShotTargeting);
SHARED(func_00432B68, func_00432B68);
SHARED(func_00432D50, func_00432D50);
SHARED(func_00432E28, func_00432E28);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_00432F98);
SHARED(func_00433218, func_00433218);
SHARED(UpdateMoby_8454__FP12MobyInstance, UpdateMoby_8454__FP12MobyInstance);
SAME_AS_BOOT(func_00434428, func_0044D930);
SHARED(func_00434430, func_00434430);
SHARED(func_00434598, func_00434598);
SHARED(func_004348D8, func_004348D8);
SAME_AS_BOOT(func_00434960, func_00438C80);
SHARED(func_00434968, func_00434968);
SHARED(func_00434AB8, func_00434AB8);
SHARED(func_00434F20, func_00434F20);
SHARED(func_00435448, func_00435448);
SHARED(func_00436248, func_00436248);
SHARED(func_00436388, func_00436388);
SHARED(func_004368E0, func_004368E0);
SHARED(func_004369D0, func_004369D0);
SHARED(func_00436AA0, func_00436AA0);
SHARED(func_00436BC8, func_00436BC8);
SHARED(func_00436D90, func_00436D90);
SHARED(func_00436FB0, func_00436FB0);
SHARED(func_004370B0, func_004370B0);
SHARED(func_00437298, func_00437298);
SHARED(func_00437388, func_00437388);
SHARED(func_00437838, func_00437838);
SHARED(func_00437908, func_00437908);
SHARED(func_00437958, func_00437958);
SHARED(func_00437998, func_00437998);
SHARED(func_00437B58, func_00437B58);
SAME_AS_BOOT(func_00437E20, InitForCheats);
SHARED(func_00437E28, func_00437E28);
SHARED(func_00437F50, func_00437F50);
SHARED(func_00439CE0, func_00439CE0);
SHARED(func_00439FB0, func_00439FB0);
GAME_SECTION(func_0043A328) bool m9278HasCount(MobyInstance *pMoby)
{
	return ((update9278_t *)pMoby->pVar)->id > 0;
}

GAME_SECTION(func_0043A338) bool m9278NoCount(MobyInstance *pMoby)
{
	return ((update9278_t *)pMoby->pVar)->id < 1;
}

GAME_SECTION(func_0043A348) bool m9278HasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, 0) != 0;
}

GAME_SECTION(func_0043A370) void m9278SendEvent0(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, 0, 0, 0xfa);
	s32 v = value;
	write(pEvent, (char *)&v, 4);
}

GAME_SECTION(func_0043A3B8) bool m9278HasEvent1(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 1, 0) != 0;
}

GAME_SECTION(func_0043A3E0) void m9278SendEvent1(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, 1, 0, 0xfa);
	s32 v = value;
	write(pEvent, (char *)&v, 4);
}

GAME_SECTION(func_0043A428) bool m9278HasEvent2(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 2, 0) != 0;
}

GAME_SECTION(func_0043A450) void m9278SendEvent2(MobyInstance *pMoby)
{
	CreateEvent(pMoby, 2, 0, 0xfa);
}

GAME_SECTION(func_0043A478) void m9278HandleEvent(MobyInstance *pMoby, guberEvent_t *pEvent)
{
	update9278_t *pVar = (update9278_t *)pMoby->pVar;
	switch (pEvent->netEvent.eventID) {
	case 0:
		read(pEvent, (char *)pVar, 4);
		if (pVar->id == 0) {
			DeleteMoby(pMoby);
		} else {
			m9278Release(pMoby);
			func_0043A960(pMoby);
		}
		break;
	case 1: {
		u32 uid;
		Hero *pHero;
		read(pEvent, (char *)&uid, 4);
		pHero = GB_GetHeroFromUID(uid);
		pVar->uid = uid;
		if ((u32)(pMoby->state - 1) < 2) m9278GiveWeapon(pMoby, pHero);
		m9278Release(pMoby);
		m9278DeleteParts(pMoby);
		pVar->time = D_00172378[0];
		MB_setState(pMoby, 3, -1);
		break;
	}
	case 2:
		m9278Stop(pMoby, -1, 0);
		sound_LevelPlay(0x15, 0, pMoby, 0);
		break;
	}
}

GAME_SECTION(func_0043A5A8) s32 m9278LookupId(s32 id)
{
	s32 i;
	s32 r = 0;
	for (i = 0; i < 18; i++) {
		if (D_00385D10[i].id == id) {
			r = D_00385D10[i].value;
			break;
		}
	}
	return r;
}

GAME_SECTION(func_0043A608) s32 m9278PickWeapon(s32 exclude)
{
	s32 i;
	s32 id = 0;
	s32 count = 9;
	s32 j;
	if (!g_NW_GameOptions->gameFlags[0x21]) count = 8;
	for (i = 0; i < 16; i++) {
		id = D_00385DA0[MB_rand(count)];
		if (GB_IsWeaponEnabled(m9278LookupId(id)) && id != exclude) break;
		id = 0;
	}
	if (id == 0) {
		for (j = 0; j < count; j++) {
			id = D_00385DA0[j];
			if (GB_IsWeaponEnabled(m9278LookupId(id)) && id != exclude) break;
			id = 0;
		}
	}
	return id;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043A718);
GAME_SECTION(func_0043A858) void m9278AttachWeapon(MobyInstance *pMoby)
{
	update9278_t *pVar = (update9278_t *)pMoby->pVar;
	MobyInstance *pChild = pVar->pChild;
	s32 weapon;
	if (m9278NoCount(pMoby)) return;
	if (!pChild) return;
	weapon = m9278LookupId(pVar->id);
	if (!weapon) return;
	if (pChild->oClass == 0x2106) {
		pVar->pChild2 = CreateMoby(0x210b, 0);
		if (pVar->pChild2) {
			MB_SpawnInit(pVar->pChild2, pChild);
			pVar->pChild2->lights = pChild->lights;
			pVar->pChild2->lod_trans = 0;
			pVar->pChild2->lod_trans2 = 10;
			if (pChild->pVar) *(MobyInstance **)((u8 *)pChild->pVar + 0x33c) = pVar->pChild2;
			pVar->pChild2->scale = pVar->pChild2->pClass->gScale * (pVar->scale * 2.0f * 1.375f);
			MB_AttachMobyToJoint(pChild, pVar->pChild2, 1, 0);
		}
	}
	BangelizeWeapons(pChild, weapon, 0);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043A960);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043AC98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043AE70);
GAME_SECTION(func_0043B330) void m9278Release(MobyInstance *pMoby)
{
	update9278_t *pVar = (update9278_t *)pMoby->pVar;
	if (pVar->pChild) {
		if (m9278HasCount(pMoby)) {
			if (pVar->pChild->oClass == 0x2106) {
				DeleteMoby(pVar->pChild2);
				pVar->pChild2 = 0;
			}
			DeleteMoby(pVar->pChild);
			pVar->pChild = 0;
		} else {
			m9278NoCount(pMoby);
			pVar->pChild = 0;
		}
	}
	pVar->scale = 0.0f;
}

GAME_SECTION(func_0043B3B8) void m9278Stop(MobyInstance *pMoby, s32 unused0, s32 unused1)
{
	if (pMoby && pMoby->state != 0xfe && pMoby->state != 0xfd) {
		MB_setState(pMoby, 1, -1);
		m9278Release(pMoby);
		func_0043A960(pMoby);
	}
}

SAME_AS_BOOT(func_0043B410, InitForCheats);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043B418);
GAME_SECTION(func_0043B980) s32 m9278Think(MobyInstance *pMoby, s32 msg)
{
	update9278_t *pVar = (update9278_t *)pMoby->pVar;
	if (msg == 0) {
		s32 weapon = m9278LookupId(pVar->id);
		if (!weapon || !GB_IsWeaponEnabled(weapon)) {
			s32 id = m9278PickWeapon(pVar->id);
			if (!m9278HasEvent0(pMoby)) m9278SendEvent0(pMoby, id);
			return 0;
		}
		switch (pMoby->state) {
		case 1:
		case 2: {
			s128 saved[1];
			s128 one[1];
			s32 i;
			one[0] = vecOneFree();
			for (i = 0; i < 10; i++) {
				Hero *pHero = g_Hero[i];
				if (pHero) {
					s128 mp = pMoby->pos.v;
					s128 d = vecSub3(pHero->pos.v, mp);
					s128 sq = vecSquare(d);
					s128 o = vecLoad(one[0]);
					accSum2(sq);
					s128 sum = accAddZSelf(sq, o);
					float dist = vecXFloatVu(sum);
					saved[0] = sum;
					if (dist < 4.0f && m9278CanPickup(pHero, pMoby)) {
						m9278SendEvent1(pMoby, pHero->UID);
						return 0;
					}
				}
			}
			return 0;
		}
		case 3:
			if (pVar->respawn && pVar->delay > 0 && pVar->delay < D_00172378[0] - pVar->time) {
				if (!m9278HasEvent2(pMoby)) m9278SendEvent2(pMoby);
			}
			break;
		}
	}
	return 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043BB28);

GAME_SECTION(func_0043BDA0) s32 *m9278LookupEntry(s32 id)
{
	s32 i;
	s32 found = 0;
	for (i = 0; i < 16; i++) {
		if (D_00385DC8[i].id == id) {
			found = i;
			break;
		}
	}
	return D_00385DC8[found].data;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043BE08);
GAME_SECTION(func_0043C088) void m9278DeleteParts(MobyInstance *pMoby)
{
	update9278_t *pVar = (update9278_t *)pMoby->pVar;
	s32 i;
	for (i = 0; i < 4; i++) {
		if (pVar->parts[i]) {
			DeletePart(pVar->parts[i]);
			pVar->parts[i] = 0;
		}
	}
	pMoby->updateDist = (pVar->f1c > 0.0f) ? 0xff : 0x40;
}

SHARED(func_0043C110, func_0043C110);
SHARED(func_0043C228, func_0043C228);
SHARED(func_0043C390, func_0043C390);
SHARED(func_0043C478, func_0043C478);
SHARED(func_0043C580, func_0043C580);
SHARED(func_0043C600, func_0043C600);
SHARED(func_0043C620, func_0043C620);
SHARED(func_0043C648, func_0043C648);
SHARED(func_0043C6A0, func_0043C6A0);
SHARED(func_0043C6E0, func_0043C6E0);
SHARED(func_0043C718, func_0043C718);
SHARED(func_0043C770, func_0043C770);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043C7C0);
SHARED(func_0043CA40, func_0043CA40);
SHARED(func_0043CA80, func_0043CA80);
SHARED(func_0043CF68, func_0043CF68);
SAME_AS_BOOT(func_0043D068, M4249_FX_InitStrand);
SHARED(func_0043D0F8, func_0043D0F8);
SHARED(func_0043D120, func_0043D120);
SHARED(func_0043D178, func_0043D178);
SHARED(func_0043D1A8, func_0043D1A8);
SHARED(func_0043D248, func_0043D248);
SHARED(func_0043D328, func_0043D328);
SHARED(func_0043D6C0, func_0043D6C0);
SHARED(func_0043D708, func_0043D708);
SHARED(UpdateMoby_9396__FP12MobyInstance, UpdateMoby_9396__FP12MobyInstance);
GAME_SECTION(func_0043DB98) void UpdateMoby_9453(MobyInstance *pMoby)
{
	update9453_t *pVar = (update9453_t *)pMoby->pVar;
	if (g_gameType != 1 && !func_005086E0(pMoby->pos)) return;
	if (pMoby->state == 0) func_0043DC48(pMoby, pVar);
	m9453ScrollUV(pMoby, pVar);
	if (m9453DrawFirst(pVar)) RegisterDrawFunction(pRegistered_PreDraws, func_0043E120, pMoby);
	else RegisterDrawFunction(pRegistered_MobyDraws, func_0043E120, pMoby);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043DC48);
GAME_SECTION(func_0043DF90) void m9453ScrollUV(MobyInstance *pMoby, update9453_t *pVar)
{
	vec2 *pDir = D_00385EE8;
	float *pUV = &pVar->uv[0].x;
	s32 i;
	for (i = 0; i < 4; i++, pDir++) {
		float step = NtscPalFrameTimeInSecondsFloat * pVar->scrollSpeed;
		float u = frac(pUV[0] + (pDir->x * step + pVar->scrollU));
		float v = frac(pUV[1] + (pDir->y * step + pVar->scrollV));
		pUV[1] = v;
		pUV[0] = u;
		float amp = pVar->wobble;
		if (amp != 0.0f) {
			float sc[2];
			float ax = pDir->x * amp;
			float ay = pDir->y * amp;
			float t = (float)(worldUpdateTimeSmall % pVar->wobblePeriod) / (float)pVar->wobblePeriod;
			sinCosPair(((t - 0.5f) + (t - 0.5f)) * 3.1415927f, sc);
			u = frac(u + ax * sc[1]);
			v = frac(v + ay * sc[0]);
			pUV[1] = v;
			pUV[0] = u;
		}
		pUV += 2;
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043E120);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby8244", func_0043E230);
GAME_SECTION(func_0043EBF0) bool m9453DrawFirst(update9453_t *pVar)
{
	bool r = false;
	if (pVar->flags & 0x80) {
		r = true;
		if (pVar->bits & 0xffff00000000LL) r = false;
	}
	return r;
}

GAME_SECTION(UpdateMoby_9454__FP12MobyInstance) void UpdateMoby_9454(MobyInstance *pMoby)
{
	update9454_t *pVar = (update9454_t *)pMoby->pVar;
	if (pVar->pActive) *pVar->pActive = 1;
	MobyInstance *pTarget = pVar->pTarget;
	if (!pTarget || pTarget->state == 0xfe || pTarget->state == 0xfd || pTarget->oClass != pVar->targetClass) {
		*pVar->pActive = 0;
		pVar->timer = 0;
		MB_setState(pMoby, 4, -1);
	} else {
		GetMobyJointWorld(pTarget, 0, pMoby->pos);
	}
	switch (pMoby->state) {
	case 0:
		pMoby->state = 3;
		pVar->timer = 0x78;
		sound_MobyPlay(0x2e, 0x100, pMoby, 0x23f7);
		break;
	case 3: {
		vec4 pos;
		s32 i;
		if (!(pVar->timer & 7)) func_0043F1D0(pMoby);
		FastDecTimer(pVar->timer);
		func_0043F018(pMoby);
		GetMobyJointWorld(pVar->pTarget, 0, pos);
		for (i = 0; i < 2; i++) {
			s32 frames = MB_randRangeInt(10, 20);
			PartInstance *pPart = SpawnPart_097(pos, ZeroVec, frames, 0x72e3ec, MB_randRangeInt(-1, -3), 0x30, 0,
				31500.002f, 157500.0f, -0.00027777778f, 0);
			if (pPart) pPart->tex = PartClassTexs[0x68][MB_randRangeInt(0, 3)];
		}
		if (pVar->timer < 0x29) pMoby->state = 4;
		break;
	}
	case 4:
		if (FastDecTimer(pVar->timer) && !pVar->keep) {
			if (pVar->pAttachA) DeleteMoby(pVar->pAttachA);
			if (pVar->pAttachB) DeleteMoby(pVar->pAttachB);
			if (pVar->light != -1) DeletePointLight(pVar->light);
			*pVar->pActive = 0;
			DeleteMoby(pMoby);
			return;
		}
		break;
	}
	FastCos((1.0f - (float)pVar->timer / 120.0f) * 6.2831855f - 3.1415927f);
	func_0043F380(pMoby);
	func_0043F748(pMoby);
	RegisterDrawFunction(pRegistered_PostDraws, func_0043F9A8, pMoby);
}

