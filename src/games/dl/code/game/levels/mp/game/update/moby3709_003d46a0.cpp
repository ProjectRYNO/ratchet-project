// Level image mp, .text piece game/update/moby3709_003d46a0 at 0x003d46a0 (0x1e170 bytes).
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
#include "guber/Hero.h"
#include "guber/LocalHero.h"
#include "guber/GadgetBox.h"
#include "guber/GameController.h"
#include "globals.h"
#include "network/nw.h"
#include "network/nwObjects.h"
#include "update/fxuEuler.h"
#include "levels/include/update/moby3709.h"

/* Unnamed game data the code below reads; names are the split's placeholders. */
extern s32 D_172378[] __asm__("D_172378");
extern const u32 D_2204B0 __asm__("D_2204B0");
extern s32 D_380048[] __asm__("D_380048");
extern s32 D_3980C8[][2] __asm__("D_3980C8");
extern levelTeamTable_t *D_36DC58[] __asm__("D_36DC58");
extern s32 D_21DDB8[1] __asm__("D_21DDB8");
extern GameData g_GameControllerData __asm__("g_GameControllerData");
extern COLLOUTPUT CollOutput __asm__("CollOutput");

/* $gp data of the image (GAME_GP_DATA becomes a reference to the retail bytes). */
s32 D_220E88 __asm__("D_220E88") GAME_GP_DATA = 0;
s32 D_220E98 __asm__("D_220E98") GAME_GP_DATA = 0;
float D_220E10 __asm__("D_220E10") GAME_GP_DATA = 0;

s32 func_003CF8D8(MobyInstance *) __asm__("func_003CF8D8");
void func_003CF900(MobyInstance *, u8) __asm__("func_003CF900");
s32 func_003CF9E8(MobyInstance *) __asm__("func_003CF9E8");
void func_003CFA10(MobyInstance *) __asm__("func_003CFA10");
void func_003D4268(MobyInstance *, s32) __asm__("func_003D4268");
void func_0042E9F0(void *, void *, s32, u32, float, float, float, float, float, float) __asm__("func_0042E9F0");
void m8309SetControl(MobyInstance *pMoby, u8 value) __asm__("func_003D4738");
MobyInstance *m6695FindTarget(MobyInstance *pMoby, vec4 *pos) __asm__("func_003D6530");
MobyInstance *m9838Find(s32 id) __asm__("func_003E2B38");

bool levelIsClass3262(MobyInstance *pMoby) __asm__("func_003D9470");
bool levelIsClass6727(MobyInstance *pMoby) __asm__("func_003D9480");
s32 levelGetMobyIndex(void *pUnused, MobyInstance *pMoby) __asm__("func_003E06E8");
s32 GetGadgetAmmo(GadgetBox *pBox, s32 rootID) __asm__("GetGadgetAmmo");
s16 GetGadgetMaxAmmo(GadgetBox *pBox, s32 rootID) __asm__("GetGadgetMaxAmmo");
u64 HasGadget(GadgetBox *pBox, s32 rootID) __asm__("HasGadget");
s32 MB_rand(s32 range) __asm__("MB_rand");
LocalHero *GB_GetLocalHeroFromSlot(s32 slot) __asm__("GB_GetLocalHeroFromSlot");
float FastArcTan(float, float) __asm__("FastArcTan");
float FastAddRots(float, float) __asm__("FastAddRots");
float OrganicDeltAng(float &val, float target, float &speed, float accel, float deccel, float limit, s32 turnDir) __asm__("OrganicDeltAng");
MobyInstance *CreateMoby(s32 mClass, s32 var_size) __asm__("CreateMoby");
void MB_SpawnInit(MobyInstance *pMoby, MobyInstance *pParent) __asm__("MB_SpawnInit");
void PostUpdateMoby(MobyInstance *pMoby) __asm__("PostUpdateMoby");
float GetGroundZ(s128 pos, s32 flags, float startHeight, MobyInstance *pSkip, float defaultLength) __asm__("GetGroundZ");
float FastSubRots(float, float) __asm__("FastSubRots");
void func_0050B228(MobyInstance *, void *, s32, float, float) __asm__("func_0050B228");
void m9838Update(MobyInstance *pMoby) __asm__("func_003E2C68");
s32 func_003CF948(MobyInstance *) __asm__("func_003CF948");
void func_003CF970(MobyInstance *, s32, s32) __asm__("func_003CF970");
void MB_snapAnim(MobyInstance *pMoby, s32 seq, float frm) __asm__("MB_snapAnim");
bool EventExists(MobyInstance *pMoby, s32 eventID) __asm__("func_003DF508");
void m4291SendEvent(MobyInstance *pMoby, s32 type, vec4 *pPos, float value, s32 arg0, s32 arg1) __asm__("func_003DF440");
s32 CollLine_Fix(vec4 *start, vec4 *end, s32 flags, MobyInstance *pIgnore, void *pOut) __asm__("CollLine_Fix");
void func_003E2260(MobyInstance *pMoby, s128 pos) __asm__("func_003E2260");
void func_003EC3D8(float angle, vec4 *pPos, s32 arg0, s32 arg1, MobyInstance *pMoby) __asm__("func_003EC3D8");
void func_003F09D8(MobyInstance *pMoby, float x, float y) __asm__("func_003F09D8");
void func_003D9490(MobyInstance *pMoby) __asm__("func_003D9490");
s32 func_003E3060(MobyInstance *pMoby) __asm__("func_003E3060");
float FastWrapRot(float) __asm__("FastWrapRot");
s32 MB_FastBsphereCheck(s128 bSphere, float drawDist, float *pClosestDistSqr) __asm__("MB_FastBsphereCheck");
extern short *MobyGroupData[272] __asm__("MobyGroupData");
extern s32 MobyGroupCnt __asm__("MobyGroupCnt");
s32 CollMobysSphere_Fix(vec4 *pPos, s32 flags, MobyInstance *pIgnore, void *pOut, float radius) __asm__("CollMobysSphere_Fix");
void m6755Respawn(MobyInstance *pMoby) __asm__("func_003D9618");
void func_005F2EE0(Hero *pHero, vec4 *pPos, MobyInstance *pMoby, s32 arg, float value) __asm__("func_005F2EE0");
void m4291HeroEnter(MobyInstance *pMoby, Hero *pHero) __asm__("func_003E00A0");
extern nwGameOptions_t *g_NW_GameOptions __asm__("g_NW_GameOptions");
extern s32 g_gameType __asm__("g_gameType");
void m6695SendShot(MobyInstance *pMoby, s32 arg0, s32 arg1, s32 flags, s32 arg2, s32 sendTo, float value) __asm__("func_003D7198");
void func_003D4420(MobyInstance *pMoby, s32 arg) __asm__("func_003D4420");
update8309_t *func_00616C98(MobyInstance *pMoby) __asm__("func_00616C98");
extern float ScreenFlash[] __asm__("ScreenFlash");
s32 FastDecTimer(s32 &timer) __asm__("FastDecTimer");
void func_003DEDC0(s128 pos, float scale) __asm__("func_003DEDC0");
void func_003DEF30(s128 pos, float scale) __asm__("func_003DEF30");
void func_003DF088(s128 pos, float scale) __asm__("func_003DF088");
bool m4291IsEventData(MobyInstance *pMoby, char *pData) __asm__("func_003DF570");
void m4291SendEvent10(MobyInstance *pMoby, s32 value) __asm__("func_003DF528");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern LocalHero g_LocalHero[] __asm__("g_LocalHero");
bool Help_QueueMessageRepeat(s16 textID, s16 voiceID, u32 delay, s32 priority) __asm__("Help_QueueMessageRepeat__FssUii");
void GB_SetNodesOwnedList(s32 uid, s32 time, s32 nodes) __asm__("GB_SetNodesOwnedList__Fiii");
void m6695ReleaseHero(MobyInstance *pMoby, s32 send) __asm__("func_003D7340");
void m6755UpdateJoints(MobyInstance *pMoby, update6755_t *pVars) __asm__("func_003DBFB8");
struct PartInstance *SpawnPart_097(vec4 &pos, vec4 &vel, s32 frames, s32 rgb, s32 rotSp, s32 initAlpha, s32 endAlpha, float initScale, float endScale, float gravity, s32 texID) __asm__("SpawnPart_097");
float MB_randRange(float min, float max) __asm__("MB_randRange");

GAME_SECTION(M3709_MakeHeroControlled) void M3709_MakeHeroControlled(MobyInstance *pMoby, s32 value)
{
	((update8309_t *)pMoby->pVar)->field_2fc = value;
}

GAME_SECTION(func_003D46B0) u8 m8309GetField2e4(MobyInstance *pMoby)
{
	return ((update8309_t *)pMoby->pVar)->field_2e4;
}

GAME_SECTION(func_003D46C0) void m8309SetControlAll(u8 value)
{
	MobyInstance *m;
	for (m = MobyInstances; m != MobyInstanceEnd; m++) {
		if (m->oClass == 0x2075)
			m8309SetControl(m, value);
	}
}

GAME_SECTION(func_003D4738) void m8309SetControl(MobyInstance *pMoby, u8 value)
{
	update8309_t *pVars = (update8309_t *)pMoby->pVar;
	if (func_003CF8D8(pMoby) == 0) {
		func_003CF900(pMoby, value);
		pVars->field_2dd = value;
	}
}

GAME_SECTION(func_003D4790) void m8309Release(MobyInstance *pMoby)
{
	update8309_t *pVars = (update8309_t *)pMoby->pVar;
	if (pVars->field_2dd) {
		func_003D4268(pMoby, 1);
		return;
	}
	if (pVars->field_2fc == 0) {
		void (**pInterface)(MobyInstance *) = (void (**)(MobyInstance *))MobyGetInterface(0x277e, 0, 4);
		if (pInterface && *pInterface)
			(*pInterface)(pMoby);
	}
	M3709_MakeHeroControlled(pMoby, 0x78);
}

GAME_SECTION(func_003D4810) s32 m8309CountIdle(void)
{
	s32 count = 0;
	MobyInstance *m;
	for (m = MobyInstances; m != MobyInstanceEnd; m++) {
		if (m->oClass == 0x2075) {
			update8309_t *pVars = (update8309_t *)m->pVar;
			if (!pVars->field_2dd && !pVars->field_2df && pVars->field_2e4 == 10)
				count++;
		}
	}
	return count;
}

GAME_SECTION(func_003D4888) s32 m8309StartRandom(void)
{
	MobyInstance *pReady[16];
	s32 count = 0;
	s32 started = 0;
	bool allArmed = 1;
	MobyInstance *m;
	for (m = MobyInstances; m != MobyInstanceEnd; m++) {
		if (m->oClass != 0x2075)
			continue;
		update8309_t *pVars = (update8309_t *)m->pVar;
		if (pVars->field_2e0 == 0) {
			allArmed = 0;
			break;
		}
		if (pVars->field_2df)
			continue;
		if (pVars->field_2dd)
			pReady[count++] = m;
	}
	if (!allArmed)
		return 0;
	if (count) {
		m8309SetControl(pReady[MB_rand(count)], 0);
		started = 1;
	}
	return started;
}

static inline void levelMobyShow(MobyInstance *m)
{
	m->modeBits &= ~0x41;
	m->modeBits |= m->pClass->mode_bits & 0x1000;
	m->collData = (int *)m->pClass->collision;
}

GAME_SECTION(func_003D4948) void m8309Capture(MobyInstance *pMoby)
{
	update8309_t *pVars = (update8309_t *)pMoby->pVar;
	s32 i;
	if (!pVars->field_2e7) {
		func_003D4420(pMoby, 0);
		if (g_NW_GameOptions->gameFlags[0xd]) {
			for (i = 0; i < 2; i++) {
				s32 index = i == 0 ? pVars->field_2b8 : pVars->field_2f8;
				if (index == -1)
					continue;
				MobyInstance *m = &MobyInstances[index];
				if (!m)
					continue;
				levelMobyInterface7_t *pIface = (levelMobyInterface7_t *)MobyGetInterface(m->oClass, 7, 0xc);
				if (pIface)
					pIface->detach(m);
				levelMobyShow(m);
			}
		}
		return;
	}
	pVars->field_0 = pVars->field_2e4 == 0 ? -1.0f : 1.0f;
	func_003D4420(pMoby, 0);
	if (pVars->pLinkA) {
		update9838Link_t *pLink = (update9838Link_t *)pVars->pLinkA->pVar;
		if (pLink) {
			pLink->field_0 = pVars->field_0;
			pLink->dir = pVars->field_0;
			pLink->field_4 = pLink->field_8 = pVars->field_2e4;
		}
	}
	if (pVars->pLinkB && pVars->pLinkB->pVar)
		((update8309LinkB_t *)pVars->pLinkB->pVar)->field_c = 1.0f;
	if (!((u8 *)g_NW_GameOptions->gameFlags)[0x20]) {
		s32 index = pVars->field_2d4;
		if (index != -1)
			levelMobyShow((MobyInstance *)((u8 *)MobyInstances + (index << 8)));
	}
	{
		s32 index = pVars->field_2d0;
		if (index != -1)
			levelMobyShow((MobyInstance *)((u8 *)MobyInstances + (index << 8)));
	}
	if (pVars->field_2bc != -1) {
		MobyInstance *m = &MobyInstances[pVars->field_2bc];
		if (m->subState == 8) {
			m->subState = 7;
			update8309_t *pOther = func_00616C98(m);
			if (pOther)
				pOther->field_2d0 = 1;
		}
	}
	if (g_NW_GameOptions->gameFlags[0xd]) {
		for (i = 0; i < 2; i++) {
			s32 index = i == 0 ? pVars->field_2b8 : pVars->field_2f8;
			if (index == -1)
				continue;
			MobyInstance *m = &MobyInstances[index];
			if (!m)
				continue;
			levelMobyInterface7_t *pIface = (levelMobyInterface7_t *)MobyGetInterface(m->oClass, 7, 0xc);
			if (pIface && pVars->field_2e4 != 10)
				pIface->attach(m);
			levelMobyShow(m);
		}
	}
	if (pVars->field_2e4 != 10) {
		g_GameControllerData.teamStats.teamUpgradesLevel1[pVars->field_2e4] = 1;
		g_GameControllerData.teamStats.teamUpgradesLevel3[pVars->field_2e4] = 1;
	}
}

GAME_SECTION(func_003D4C78) s32 m8309CountFlag2e7(void)
{
	s32 count = 0;
	MobyInstance *m;
	for (m = MobyInstances; m != MobyInstanceEnd; m++) {
		if (m->oClass == 0x2075 && ((update8309_t *)m->pVar)->field_2e7)
			count++;
	}
	return count;
}

GAME_SECTION(func_003D4CD0) s32 m8309ClaimHomeNodes(void)
{
	s32 claimed = 0;
	s32 i;
	if (g_GameControllerData.allYourBaseGameData) {
		for (i = 0; i < 2; i++) {
			s32 index = g_GameControllerData.allYourBaseGameData->homeNodeMobys[i];
			if (index == -1)
				continue;
			MobyInstance *m = &MobyInstances[index];
			if (!m || m->oClass != 0x2075)
				continue;
			if (func_003CF948(m) == 0) {
				func_003CF970(m, 1, i);
				/* Retail writes these through the moby pointer itself, not its pVar. */
				((update8309_t *)m)->field_2e7 = 1;
				((update8309_t *)m)->field_2e6 = i;
				((update8309_t *)m)->field_2e5 = i;
				((update8309_t *)m)->field_2e4 = i;
			}
			claimed = 1;
		}
	}
	return claimed;
}

GAME_SECTION(func_003D4DC0) s32 m8309TryStart(MobyInstance *pMoby)
{
	// fake match: register pinning
	register s32 started __asm__("$18") = 0;
	register update8309_t *pVars __asm__("$17") = (update8309_t *)pMoby->pVar;
	if (pVars->field_2e0 == 0)
		return 0;
	if (func_003CF9E8(pMoby) == 0) {
		started = 1;
		func_003CFA10(pMoby);
		pVars->field_2df = 1;
	}
	return started;
}

GAME_SECTION(func_003D4E30) bool m8309IsStarted(MobyInstance *pMoby)
{
	return ((update8309_t *)pMoby->pVar)->field_2df != 0;
}

GAME_SECTION(func_003D4E40) void levelSendEvent0(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, 0, 0, 0xfa);
	s32 data = value;
	write(pEvent, (char *)&data, 4);
}

GAME_SECTION(func_003D4E88) void levelSendEvent1(MobyInstance *pMoby)
{
	CreateEvent(pMoby, 1, 0, 0xfa);
}

GAME_SECTION(func_003D4EB0) bool levelHasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, 0) != 0;
}

GAME_SECTION(func_003D4ED8) bool levelHasEvent1(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 1, 0) != 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D4F00);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D5060);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D5710);

/* A store of $v1 with no setup: hand-written leftover, kept as its retail instructions. */
GAME_SECTION(func_003D5B30) void func_003D5B30(void)
{
	__asm__ volatile(".set noreorder\n\tsw $3,0($5)\n\tnop\n.set reorder" : : : "memory");
}

SAME_AS_BOOT(func_003D5B40, func_0043D930);

GAME_SECTION(func_003D5B48) void m9559Init(MobyInstance *pMoby)
{
	MobyClass *pClass = pMoby->pClass;
	update9559_t *pVars = (update9559_t *)pMoby->pVar;
	update9559Owner_t *pOwner = &pVars->owner;
	pMoby->modeBits &= ~0x41;
	pMoby->modeBits |= pClass->mode_bits & 0x1000;
	pMoby->collData = (int *)pClass->collision;
	pMoby->collDamage = 0xff;
	pOwner->active = 0;
	pOwner->startTime = D_172378[0];
	pVars->owner.uid = D_2204B0;
	pVars->field_50 = (float)pVars->field_54;
	pVars->pTarget = 0;
	pVars->field_210 = D_21DDB8[0] + 0x3c;
	pVars->turnSpeed = 0;
	pVars->field_214 = 0;
	pVars->field_230 = 1.0f;
	pVars->field_218 = 15.0f;
	pVars->field_234 = 0x21c;
	pVars->field_238 = 0x5a;
	pVars->field_21c = -2;
	MB_snapAnim(pMoby, 0, pVars->turnSpeed);
	pMoby->animSpeed = 1.0f;
	if (pMoby->state)
		MB_setState(pMoby, 1, -1);
	if (pMoby->oClass == 0x2557) {
		*(s128 *)&pMoby->rot = 0;
		pMoby->rot.z = pVars->baseYaw;
	}
}

GAME_SECTION(func_003D5C70) void m9559Reset(MobyInstance *pMoby)
{
	update9559_t *pVars = (update9559_t *)pMoby->pVar;
	update9559Owner_t *pOwner = &pVars->owner;
	pMoby->collData = 0;
	pMoby->modeBits = (pMoby->modeBits | 0x41) & ~0x1000;
	sound_KillByMoby(pMoby, 1);
	pOwner->active = 1;
	pOwner->startTime = D_172378[0];
	pVars->pTarget = 0;
	pVars->field_50 = 0;
	pVars->owner.uid = D_2204B0;
	MB_setState(pMoby, 6, -1);
}

GAME_SECTION(func_003D5D00) bool m9559CanRespawn(MobyInstance *pMoby)
{
	update9559_t *pVars = (update9559_t *)pMoby->pVar;
	bool ok = 1;
	if ((pMoby->modeBits & 0x41) != 0x41 || (pMoby->modeBits & 0x1000) || pMoby->collData)
		ok = 0;
	if (pVars->field_50 > 0.0f)
		ok = 0;
	if (pVars->respawnDelay <= 0) {
		ok = 0;
	} else if ((float)pVars->respawnTime > 0.0f) {
		if (!(D_172378[0] - pVars->respawnTime > pVars->respawnDelay))
			ok = 0;
	} else {
		ok = 0;
	}
	return ok;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D5DA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D6530);

GAME_SECTION(func_003D6940) u32 m6695GetTargetUid(MobyInstance *pMoby, s32 force)
{
	update9559_t *pVars = (update9559_t *)pMoby->pVar;
	u32 uid = pVars->owner.uid;
	if (pVars->field_21c == -2)
		return D_2204B0;
	vec4 pos;
	u32 noUid = D_2204B0;
	s128 p = vecLoadFree(pMoby->pos.v);
	pos.v = p;
	p = vecAddZ(p, vecFromBitsFree(0x3f000000));
	pos.v = p;
	if (uid == noUid || force) {
		MobyInstance *pTarget = m6695FindTarget(pMoby, &pos);
		if (pTarget)
			return GetUID(pTarget);
	}
	return D_2204B0;
}

SHARED(func_003D69C8, func_003D69C8);

GAME_SECTION(func_003D69E8) void m6695TurnToTarget(MobyInstance *pMoby)
{
	update9559_t *pVars = (update9559_t *)pMoby->pVar;
	MobyInstance *pTarget = pVars->pTarget;
	if (!pTarget)
		return;
	s128 to = pTarget->pos.v;
	s128 from = pMoby->pos.v;
	float ang = FastArcTan(vecXFloat(to) - vecXFloat(from), vecYFloat(to) - vecYFloat(from));
	float ofs;
	if (pMoby->oClass == 0x20c7 || pMoby->oClass == 0x2107)
		ofs = D_220E10 * 0.017453292f;
	else
		ofs = 0;
	ang = FastAddRots(ang, ofs);
	OrganicDeltAng(pMoby->rot.z, ang, pVars->turnSpeed, 0.0034906587f, 0.0034906587f, 0.20943953f, 0);
}

SAME_AS_BOOT(func_003D6AC0, InitForCheats);
SAME_AS_BOOT(func_003D6AC8, GetCurrentFrameRate);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D6AD0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D6F20);

GAME_SECTION(func_003D7198) void m6695SendShot(MobyInstance *pMoby, s32 arg0, s32 arg1, s32 flags, s32 arg2, s32 sendTo, float value)
{
	/* Only the first byte is sent; retail's frame has room for 16. */
	u8 data3[16];
	update9559_t *pVars = (update9559_t *)pMoby->pVar;
	guberEvent_t *pEvent = CreateEvent(pMoby, 0, 0, sendTo);
	float data0 = value;
	write(pEvent, (char *)&data0, 4);
	s32 data1 = arg2;
	write(pEvent, (char *)&data1, 4);
	s32 data2 = pVars->field_10;
	write(pEvent, (char *)&data2, 4);
	data3[0] = flags;
	write(pEvent, (char *)data3, 1);
	s32 data4 = arg0;
	write(pEvent, (char *)&data4, 4);
	s32 data5 = arg1;
	write(pEvent, (char *)&data5, 4);
}

GAME_SECTION(func_003D7290) void m6695SendTarget(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent;
	if (value == -1)
		pEvent = CreateEvent(pMoby, 1, 0, 0xfa);
	else
		pEvent = CreateEvent(pMoby, 1, 0, -1);
	s32 data = value;
	write(pEvent, (char *)&data, 4);
	s32 time = D_172378[0];
	write(pEvent, (char *)&time, 4);
}

GAME_SECTION(func_003D7318) bool m6695HasEvent1(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 1, 0) != 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D7340);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D7510);

GAME_SECTION(func_003D9430) bool levelHasInterface6(MobyInstance *pMoby)
{
	s32 *pInterface = (s32 *)MobyGetInterface(pMoby->oClass, 6, 0xd0);
	if (pInterface && *pInterface == 1)
		return 1;
	return 0;
}

GAME_SECTION(func_003D9470) bool levelIsClass3262(MobyInstance *pMoby)
{
	return pMoby->oClass == 0xcbe;
}

GAME_SECTION(func_003D9480) bool levelIsClass6727(MobyInstance *pMoby)
{
	return pMoby->oClass == 0x1a47;
}

GAME_SECTION(func_003D9490) void m6755ResetTurret(MobyInstance *pMoby)
{
	update6755_t *pVars = (update6755_t *)pMoby->pVar;
	float yaw;
	if (!pVars)
		return;
	*(s128 *)&pMoby->rot = 0;
	yaw = pVars->baseYaw;
	pMoby->rot.z = yaw;
	fxuEulerRows(pMoby, pMoby->rot);
	pVars->turretPitch = 0.0f;
	pVars->turretYaw = yaw;
	pVars->joint0.target = yaw;
	pVars->joint0.field_48 = yaw;
	pVars->joint1.angle = pVars->turretPitch;
	pVars->joint1.field_40 = pVars->turretPitch;
	if (pMoby->state)
		m6755UpdateJoints(pMoby, pVars);
}

GAME_SECTION(func_003D9618) void m6755Respawn(MobyInstance *pMoby)
{
	update6755_t *pVars = (update6755_t *)pMoby->pVar;
	update9559Owner_t *pOwner = &pVars->owner;
	pMoby->modeBits &= ~0x41;
	pMoby->modeBits |= pMoby->pClass->mode_bits & 0x1000;
	pMoby->collData = (int *)pMoby->pClass->collision;
	if (pVars->pChild) {
		pVars->pChild->modeBits |= 0x41;
		pVars->pChild->modeBits &= ~0x1000;
		pVars->pChild->collData = 0;
		sound_KillByMoby(pVars->pChild, 1);
	}
	pMoby->collDamage = 0xff;
	pOwner->active = 0;
	pOwner->startTime = D_172378[0];
	pVars->owner.uid = D_2204B0;
	pVars->field_310 = 0;
	pVars->field_50 = (float)pVars->field_54;
	pVars->field_314 = D_21DDB8[0] + 60;
	if (pVars->baseIndex >= 0) {
		if (!levelIsClass3262(&MobyInstances[pVars->baseIndex]))
			levelIsClass6727(&MobyInstances[pVars->baseIndex]);
	}
	MB_snapAnim(pMoby, 0, 0.0f);
	pMoby->animSpeed = 1.0f;
	if (pMoby->state)
		MB_setState(pMoby, 1, -1);
	if ((u16)pMoby->oClass - 0x2555u < 2)
		func_003D9490(pMoby);
}

GAME_SECTION(func_003D9778) void m6755RespawnGroup(s32 group)
{
	if (group == 0xff)
		return;
	short *p = MobyGroupData[group];
	u8 g = group;
	while (g != 0xff && !(MobyGroupCnt < group) && p && (p[-1] >= 0 || p == MobyGroupData[group])) {
		MobyInstance *pMoby = &MobyInstances[*p & 0x7fff];
		if (!pMoby)
			return;
		update6755_t *pVars = (update6755_t *)pMoby->pVar;
		if (!CollMobysSphere_Fix(&pMoby->pos, 1, 0, 0, 0.75f)) {
			m6755Respawn(pMoby);
			if (pVars->field_320) {
				MB_setState(pMoby, 3, -1);
			} else {
				MB_snapAnim(pMoby, 0, 0.0f);
				pMoby->animSpeed = 1.0f;
				MB_setState(pMoby, 1, -1);
			}
		} else {
			MB_setState(pMoby, 9, -1);
		}
		p++;
	}
}

GAME_SECTION(func_003D98F0) void m6755Reset(MobyInstance *pMoby)
{
	update6755_t *pVars = (update6755_t *)pMoby->pVar;
	update9559Owner_t *pOwner = &pVars->owner;
	pMoby->collData = 0;
	pMoby->modeBits = (pMoby->modeBits | 0x41) & ~0x1000;
	sound_KillByMoby(pMoby, 1);
	if (pVars->pChild) {
		pVars->pChild->modeBits |= 0x41;
		pVars->pChild->modeBits &= ~0x1000;
		pVars->pChild->collData = 0;
		sound_KillByMoby(pVars->pChild, 1);
	}
	pOwner->active = 1;
	pOwner->startTime = D_172378[0];
	pVars->field_310 = 0;
	pVars->field_50 = 0;
	pVars->owner.uid = D_2204B0;
	MB_setState(pMoby, 7, -1);
}

GAME_SECTION(func_003D99B8) bool m6755CanRespawn(MobyInstance *pMoby)
{
	update6755_t *pVars = (update6755_t *)pMoby->pVar;
	bool ok = 1;
	if ((pMoby->modeBits & 0x41) != 0x41 || (pMoby->modeBits & 0x1000) || pMoby->collData)
		ok = 0;
	if (pVars->field_50 > 0.0f)
		ok = 0;
	if (pVars->respawnDelay <= 0) {
		ok = 0;
	} else if ((float)pVars->respawnTime > 0.0f) {
		if (!(D_172378[0] - pVars->respawnTime > pVars->respawnDelay))
			ok = 0;
	} else {
		ok = 0;
	}
	return ok;
}

GAME_SECTION(func_003D9A58) void m6755SetScale(MobyInstance *pMoby, float scale)
{
	update6755_t *pVars = (update6755_t *)pMoby->pVar;
	pMoby->scale = pMoby->pClass->gScale * scale;
	MobyInstance *pChild = pVars->pChild;
	if (pChild)
		pChild->scale = pChild->pClass->gScale * scale;
}

GAME_SECTION(func_003D9A90) s32 m6755GetTeam(update6755_t *pVars)
{
	s32 team = -1;
	if (pVars->baseIndex >= 0) {
		if (levelIsClass3262(&MobyInstances[pVars->baseIndex]))
			team = D_36DC58[0]->team3262[((update3262_t *)MobyInstances[pVars->baseIndex].pVar)->slot];
		else if (levelIsClass6727(&MobyInstances[pVars->baseIndex]))
			team = D_36DC58[0]->team6727[((update6727_t *)MobyInstances[pVars->baseIndex].pVar)->slot];
	} else {
		team = pVars->team;
	}
	return team;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D9B68);

GAME_SECTION(func_003D9CC8) void m6755SendEvent0(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, 0, 0, 0xfa);
	s32 data = value;
	write(pEvent, (char *)&data, 4);
}

GAME_SECTION(func_003D9D10) void m6755SendEvent1(MobyInstance *pMoby)
{
	CreateEvent(pMoby, 1, 0, 0xfa);
	guberEvent_t *pEvent = FindEvent(pMoby, 2, 0);
	if (pEvent && pEvent->msgSendPending)
		CancelEvent(pEvent);
}

GAME_SECTION(func_003D9D70) bool m6755HasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, 0) != 0;
}

GAME_SECTION(func_003D9D98) bool m6755HasEvent1(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 1, 0) != 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003D9DC0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DA6D0);

/* A store of $v1 with no setup: hand-written leftover, kept as its retail instructions. */
GAME_SECTION(func_003DAC08) void func_003DAC08(void)
{
	__asm__ volatile(".set noreorder\n\tsw $3,0($5)\n\tnop\n.set reorder" : : : "memory");
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DAC18);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DBAC0);

GAME_SECTION(func_003DBFB8) void m6755UpdateJoints(MobyInstance *pMoby, update6755_t *pVars)
{
	float accel = 0.01f;
	float limit = 0.2f;
	pVars->joint0.target = FastSubRots(pVars->turretYaw, pMoby->rot.z);
	func_0050B228(pMoby, &pVars->joint0, 0, 0.03f, 0.3f);
	pVars->joint1.angle = pVars->turretPitch;
	func_0050B228(pMoby, &pVars->joint1, 2, accel, limit);
	if (pVars->pChild) {
		pVars->joint2.angle = pVars->turretPitch * 0.35f;
		func_0050B228(pMoby, &pVars->joint2, 3, accel, limit);
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DC0A0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DC2E8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DC5C8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DC898);

GAME_SECTION(func_003DCB50) void m5000SetState(MobyInstance *pMoby, s32 state)
{
	update5000_t *pVars = (update5000_t *)pMoby->pVar;
	if (pVars->state != state) {
		pVars->state = state;
		pVars->stateTime = 0;
		pVars->stateParam0 = D_3980C8[state][0];
		pVars->stateParam1 = D_3980C8[state][1];
		pMoby->modeBits2 = (pMoby->modeBits2 & 0x87ff) | (state << 11);
	}
}

GAME_SECTION(func_003DCBA8) void *m5000GetNetTable(MobyInstance *pMoby, s32 type, s32 *pCount)
{
	if (type == 0) {
		*pCount = 4;
		return &D_220E88;
	}
	return 0;
}

SAME_AS_BOOT(func_003DCBC8, CS_BallsType_Move);

GAME_SECTION(func_003DCBD0) bool levelHeroAmmoFull(Hero *pHero)
{
	bool full = 1;
	s32 i;
	for (i = 1; i < 20; i++) {
		s16 max = GetGadgetMaxAmmo(pHero->pGadgetBox, i);
		max = max < 0 ? 0 : max;
		if ((u8)HasGadget(pHero->pGadgetBox, i) && GetGadgetAmmo(pHero->pGadgetBox, i) < max) {
			full = 0;
			break;
		}
	}
	return full;
}

GAME_SECTION(func_003DCC80) bool m5000HasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, 0) != 0;
}

GAME_SECTION(func_003DCCA8) void m5000SendEvent0(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, 0, 0, 0xfa);
	if (pEvent) {
		s32 data = value;
		write(pEvent, (char *)&data, 4);
	}
}

SAME_AS_BOOT(func_003DCCF0, InitForCheats);
SAME_AS_BOOT(func_003DCCF8, GetCurrentFrameRate);

GAME_SECTION(func_003DCD00) void m5000HandleEvent(MobyInstance *pMoby, guberEvent_t *pEvent)
{
	// fake match: register pinning
	register update5000_t *pVars __asm__("$17") = (update5000_t *)pMoby->pVar;
	if (pEvent->netEvent.eventID == 0 && pMoby->state != 2) {
		u32 uid;
		read(pEvent, (char *)&uid, 4);
		Hero *pHero = GB_GetHeroFromUID(uid);
		s32 time;
		pVars->used = 1;
		time = D_172378[0];
		pVars->pHero = pHero;
		pVars->stateTime = time;
		sound_MobyPlay(0, 0, pMoby);
		MB_setState(pMoby, 2, -1);
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DCD98);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DD508);

GAME_SECTION(func_003DDB08) void m5614SetState(MobyInstance *pMoby, s32 state)
{
	update5000_t *pVars = (update5000_t *)pMoby->pVar;
	if (pVars->state != state) {
		pVars->state = state;
		pVars->stateTime = 0;
		pVars->stateParam0 = D_3980C8[state][0];
		pVars->stateParam1 = D_3980C8[state][1];
		pMoby->modeBits2 = (pMoby->modeBits2 & 0x87ff) | (state << 11);
	}
}

GAME_SECTION(func_003DDB60) void *m5614GetNetTable(MobyInstance *pMoby, s32 type, s32 *pCount)
{
	if (type == 0) {
		*pCount = 4;
		return &D_220E98;
	}
	return 0;
}

SAME_AS_BOOT(func_003DDB80, CS_BallsType_Move);

GAME_SECTION(func_003DDB88) bool m5614HasEvent0(MobyInstance *pMoby)
{
	return FindEvent(pMoby, 0, 0) != 0;
}

GAME_SECTION(func_003DDBB0) void m5614SendEvent0(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, 0, 0, 0xfa);
	if (pEvent) {
		s32 data = value;
		write(pEvent, (char *)&data, 4);
	}
}

SAME_AS_BOOT(func_003DDBF8, InitForCheats);
SAME_AS_BOOT(func_003DDC00, GetCurrentFrameRate);

GAME_SECTION(func_003DDC08) void m5614HandleEvent(MobyInstance *pMoby, guberEvent_t *pEvent)
{
	// fake match: register pinning
	register update5000_t *pVars __asm__("$17") = (update5000_t *)pMoby->pVar;
	if (pEvent->netEvent.eventID == 0 && pMoby->state != 2) {
		u32 uid;
		read(pEvent, (char *)&uid, 4);
		Hero *pHero = GB_GetHeroFromUID(uid);
		s32 time;
		pVars->used = 1;
		time = D_172378[0];
		pVars->pHero = pHero;
		pVars->stateTime = time;
		sound_MobyPlay(0, 0, pMoby);
		MB_setState(pMoby, 2, -1);
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DDCA0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DE410);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DEA10);

GAME_SECTION(func_003DEDC0) void m4291SpawnSteam(vec4 origin, float scale)
{
	float sc[2];
	vec4 pos;
	vec4 vel;
	float speed;
	s128 pair;
	s128 off;
	MB_randRange(0.1f, 0.2f);
	speed = scale * 0.8f;
	pair = fxuSinCos(MB_randRange(0.0f, 6.2831853f));
	sc[0] = vecLowFloat(pair);
	sc[1] = vecLowFloat(__builtin_prot3w(pair));
	off = wordsJoinLowFree(wordsZeroPair(), floatsJoinXy(sc[1] * speed, sc[0] * speed));
	pos.v = vecCopyXyzFree(pos.v, off);
	pos.v = vecAdd3Free(pos.v, origin.v);
	pos.v = vecAddZFree(pos.v, WORDS_CONST_X(0x40566666));
	vel.v = vecSetXFree(vel.v, WORDS_CONST_X(0));
	vel.v = vecSetYFree(vel.v, WORDS_CONST_X(0));
	vel.v = vecSetZFree(vel.v, WORDS_CONST_X(0xbdcccccd));
	SpawnPart_097(pos, vel, 20, 0x50ffff, 1, 0, 0x40, 21000.0f, 42000.0f, 0.0055555557f, 2);
}

SHARED(func_003DEF30, func_003DEF30);
SHARED(func_003DF088, func_003DF088);
SAME_AS_BOOT(func_003DF430, InitForCheats);
SAME_AS_BOOT(func_003DF438, GetCurrentFrameRate);

GAME_SECTION(func_003DF440) void m4291SendEvent(MobyInstance *pMoby, s32 type, vec4 *pPos, float value, s32 arg0, s32 arg1)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, type, 0, -1);
	s32 data0 = type;
	write(pEvent, (char *)&data0, 4);
	write(pEvent, (char *)pPos, 0x10);
	float data1 = value;
	write(pEvent, (char *)&data1, 4);
	s32 data2 = arg0;
	write(pEvent, (char *)&data2, 4);
	s32 data3 = arg1;
	write(pEvent, (char *)&data3, 4);
}

SAME_AS_BOOT(func_003DF508, EventExists);

GAME_SECTION(func_003DF528) void m4291SendEvent10(MobyInstance *pMoby, s32 value)
{
	guberEvent_t *pEvent = CreateEvent(pMoby, 10, 0, 0xfa);
	if (pEvent) {
		s32 data = value;
		write(pEvent, (char *)&data, 4);
	}
}

GAME_SECTION(func_003DF570) bool m4291IsEventData(MobyInstance *pMoby, char *pData)
{
	guberEvent_t *pEvent = FindEvent(pMoby, 10, 0);
	return pEvent && pEvent->netEvent.netData == pData;
}

GAME_SECTION(func_003DF5B8) bool m4291IsHeroInside(MobyInstance *pMoby, s32 i)
{
	update4291_t *pVars = (update4291_t *)pMoby->pVar;
	Hero *pHero = g_Hero[i];
	bool inside = 0;
	if (pHero) {
		if (pHero->state == 0x66)
			inside = pHero->walkToPos.walkToTeleport != 0;
		if (pVars->heroInside[i])
			inside = 1;
	}
	return inside;
}

GAME_SECTION(func_003DF608) void m4291HandleEvent(MobyInstance *pMoby, guberEvent_t *pEvent)
{
	update4291_t *pVars = (update4291_t *)pMoby->pVar;
	u32 type = pEvent->netEvent.eventID;
	if (type < 10) {
		s32 slot;
		vec4 pos;
		float value;
		s32 inBase;
		s32 baseIndex;
		read(pEvent, (char *)&slot, 4);
		read(pEvent, (char *)&pos, 0x10);
		read(pEvent, (char *)&value, 4);
		read(pEvent, (char *)&inBase, 4);
		read(pEvent, (char *)&baseIndex, 4);
		if (g_Hero[slot]) {
			func_005F2EE0(g_Hero[slot], &pos, &MobyInstances[baseIndex], 0x3e, value);
			g_Hero[slot]->inBaseHack = inBase;
			pVars->heroInside[slot] = 0x3c;
			pVars->heroBase[slot] = baseIndex;
			m4291HeroEnter(pMoby, g_Hero[slot]);
		}
	} else if (type == 10) {
		s32 slot;
		read(pEvent, (char *)&slot, 4);
		pVars->heroInside[slot] = -0x3c;
	}
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DF780);

GAME_SECTION(func_003DF8B0) bool levelIsTeamMoby(s32 slot, MobyInstance *pMoby, MobyInstance *pOther)
{
	bool same = 0;
	if (!pMoby)
		return 0;
	LocalHero *pHero = GB_GetLocalHeroFromSlot(slot);
	if (!pHero)
		return 0;
	s32 team = pHero->mpTeam;
	switch (pMoby->oClass) {
	case 0x2075: {
		s32 index = levelGetMobyIndex(pOther, pMoby);
		if (index >= 0 && &MobyInstances[index] != pOther) {
			s32 mobyTeam = ((update8309_t *)pMoby->pVar)->field_2e4;
			same = mobyTeam == team;
		}
		break;
	}
	case 0x10c3:
		if (pMoby != pOther) {
			s32 mobyTeam = ((update4291_t *)pMoby->pVar)->team;
			same = mobyTeam == team;
		}
		break;
	}
	return same;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003DF978);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E00A0);

JUNK_ASM(func_003E06E0, "\tsh $2,0x34($4)\n");

GAME_SECTION(func_003E06E8) s32 levelGetMobyIndex(void *pUnused, MobyInstance *pMoby)
{
	s32 index = -1;
	if (!pMoby)
		return -1;
	if (pMoby->oClass == 0x2075) {
		index = ((update8309_t *)pMoby->pVar)->index;
	} else {
		s32 i = 0;
		MobyInstance *m;
		for (m = MobyInstances; m != MobyInstanceEnd; m++, i++) {
			if (m == pMoby) {
				index = i;
				break;
			}
		}
	}
	return index;
}

SHARED(func_003E0760, func_003E0760);
SHARED(func_003E0908, func_003E0908);
SHARED(func_003E1150, func_003E1150);
SHARED(func_003E1380, func_003E1380);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E1918);

GAME_SECTION(func_003E2158) MobyInstance *m7033Spawn(MobyInstance *pParent, s128 from, s128 to, s32 arg0, s32 arg1, float speed, float scale, float life)
{
	MobyInstance *pMoby = CreateMoby(0x1b79, 0x80);
	if (pMoby) {
		pMoby->updateDist = 0xff;
		pMoby->drawDist = 0xff;
		pMoby->drawn = 1;
		pMoby->state = 0;
		pMoby->pParent = pParent;
		update7033_t *pVars = (update7033_t *)pMoby->pVar;
		pMoby->lights = pParent->lights;
		pMoby->pos.v = pVars->from;
		pVars->life = life;
		pVars->from = from;
		pVars->to = to;
		pVars->speed = speed;
		pVars->arg0 = arg0;
		pVars->arg1 = arg1;
		pVars->field_38 = 0;
		pVars->field_34 = 0;
		pMoby->scale = scale;
	}
	return pMoby;
}

GAME_SECTION(func_003E2240) void func_003E2240(MobyInstance *pMoby)
{
	func_003E2260(pMoby, ((vec4 *)pMoby->pVar)->v);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E2260);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E27B8);
SAME_AS_BOOT(func_003E29F0, InitForCheats);

GAME_SECTION(func_003E29F8) MobyInstance *m9838Spawn(s128 pos, s32 id, s32 team)
{
	MobyInstance *pMoby = CreateMoby(0x2075, 0x2a0);
	if (pMoby) {
		MB_SpawnInit(pMoby, 0);
		pMoby->oClass = 0x266e;
		pMoby->lod_trans = 0xf;
		pMoby->pUpdate = (void *)m9838Update;
		pMoby->lod_trans2 = 0x1e;
		float z = GetGroundZ(pos, 0, 1.0f, 0, 32.0f) + 0.15f;
		update9838_t *pVars = (update9838_t *)pMoby->pVar;
		register int bits __asm__("$4") = floatBits(z);
		register int zBits __asm__("$2") = bits;
		register s128 zv __asm__("vf2");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(zv) : "r"(zBits));
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(pos) : "j"(zv));
		pMoby->pos.v = vecToGprFree(pos);
		if (pVars) {
			pVars->id = id;
			pVars->team = team;
		}
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}

GAME_SECTION(func_003E2AE0) void m9838SetId(MobyInstance *pMoby, s32 id)
{
	update9838_t *pVars = (update9838_t *)pMoby->pVar;
	if (pVars && pVars->id != id) {
		pVars->id = id;
		if (pVars->pLinked) {
			update9838Link_t *pLink = (update9838Link_t *)pVars->pLinked->pVar;
			if (pLink) {
				pLink->id1 = id;
				pLink->id0 = id;
			}
		}
	}
}

GAME_SECTION(func_003E2B20) s32 m9838GetId(MobyInstance *pMoby)
{
	update9838_t *pVars = (update9838_t *)pMoby->pVar;
	s32 id = 10;
	if (pVars)
		id = pVars->id;
	return id;
}

GAME_SECTION(func_003E2B38) MobyInstance *m9838Find(s32 id)
{
	MobyInstance *pFound = 0;
	MobyInstance *m;
	for (m = MobyInstances; m < MobyInstanceEnd; m++) {
		if (m->oClass == 0x266e && m->pVar && ((update9838_t *)m->pVar)->id == id) {
			pFound = m;
			break;
		}
	}
	return pFound;
}

GAME_SECTION(func_003E2B98) void m9838SetDirForward(s32 id)
{
	MobyInstance *m = m9838Find(id);
	if (m) {
		update9838_t *pVars = (update9838_t *)m->pVar;
		if (pVars && pVars->pLinked) {
			update9838Link_t *pLink = (update9838Link_t *)pVars->pLinked->pVar;
			if (pLink)
				pLink->dir = 1.0f;
		}
	}
}

GAME_SECTION(func_003E2BF0) void m9838SetDirBack(s32 id)
{
	MobyInstance *m = m9838Find(id);
	if (m) {
		update9838_t *pVars = (update9838_t *)m->pVar;
		if (pVars && pVars->pLinked) {
			update9838Link_t *pLink = (update9838Link_t *)pVars->pLinked->pVar;
			if (pLink)
				pLink->dir = -1.0f;
		}
	}
}

GAME_SECTION(func_003E2C48) void *m9838GetNetTable(MobyInstance *pMoby, s32 type, s32 *pCount)
{
	if (type == 0) {
		*pCount = 0x18;
		return D_380048;
	}
	return 0;
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E2C68);

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003E3060);

GAME_SECTION(func_003E3210) void m9838UpdateFlag(MobyInstance *pMoby)
{
	s32 held = func_003E3060(pMoby);
	update9838_t *pVars = (update9838_t *)pMoby->pVar;
	if (pVars->pLinked) {
		update9838Link_t *pLink = (update9838Link_t *)pVars->pLinked->pVar;
		if (pLink) {
			if (held)
				pLink->field_14 = 0;
			else
				pLink->field_14 = 1;
		}
	}
	/* Keeps the branches above from taking the lui below into their delay slots. */
	__asm__ __volatile__("");
	register int wBits __asm__("$3") = 0x40600000;
	register long wHigh __asm__("$2");
	MMI_OP("dsll32 %0, %1, 0" : "=r"(wHigh) : "r"(wBits));
	s128 w;
	s128 sphere = vecLoad(pMoby->pos.v);
	MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(wHigh));
	sphere = vecCopyWFree(sphere, w);
	if (MB_FastBsphereCheck(sphere, 16.0f, 0) == -1)
		return;
	if (held)
		pVars->spin = FastWrapRot(FastAddRots(pVars->spin, 0.013089971f));
	pVars->joints[0].angle = pVars->spin;
	func_0050B228(pMoby, &pVars->joints[0], 0, 1.0f, 1.0f);
	float back = FastSubRots(6.2831853f, pVars->spin);
	s32 i;
	for (i = 0; i < 4; i++) {
		/* Retail reaches joints[i + 1] two ways: off + 0x100 for the angle, off + 0xa0 for the call. */
		s32 off = i * sizeof(update6755Joint_t);
		((update9838_t *)((u8 *)pVars + off))->joints[1].angle = back;
		func_0050B228(pMoby, (update6755Joint_t *)((u8 *)pVars + (off + 0xa0)), i + 1, 1.0f, 1.0f);
	}
	pMoby->animFlags = (pMoby->animFlags & 0x7f) | 0x20;
}

SHARED(func_003E3378, func_003E3378);
SHARED(func_003E3470, func_003E3470);
SAME_AS_BOOT(func_003E3518, GetCurrentFrameRate);
SAME_AS_BOOT(func_003E3520, GetCurrentFrameRate);

GAME_SECTION(func_003E3528) bool m8299IsAttached(MobyInstance *pMoby)
{
	return ((update8299_t *)pMoby->pVar)->pAttachMoby != 0;
}

SHARED(func_003E3538, func_003E3538);
SAME_AS_BOOT(func_003E3600, InitForCheats);
SAME_AS_BOOT(func_003E3608, InitForCheats);
SAME_AS_BOOT(func_003E3610, InitForCheats);
SHARED(func_003E3618, func_003E3618);
SHARED(func_003E40D0, func_003E40D0);
SHARED(func_003E4438, func_003E4438);
SHARED(func_003E4C58, func_003E4C58);
SHARED(func_003E50D0, func_003E50D0);
SAME_AS_BOOT(func_003E5808, func_00448F90);
SHARED(func_003E5810, func_003E5810);
SHARED(func_003E5DE8, func_003E5DE8);
SHARED(func_003E5DF8, func_003E5DF8);
SHARED(func_003E5FB8, func_003E5FB8);
SAME_AS_BOOT(func_003E6038, InitForCheats);
SHARED(func_003E6040, func_003E6040);
SHARED(func_003E6458, func_003E6458);
SHARED(func_003E6538, func_003E6538);
SHARED(func_003E6E10, func_003E6E10);
SHARED(func_003E7160, func_003E7160);
SHARED(func_003E7978, func_003E7978);
SHARED(func_003E8540, func_003E8540);
SHARED(func_003EA2F0, func_003EA2F0);
SHARED(func_003EA368, func_003EA368);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EA4D0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EA8C0);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003EB190);
SHARED(func_003EB720, func_003EB720);
SHARED(func_003EBF40, func_003EBF40);

GAME_SECTION(func_003EC398) void func_003EC398(MobyInstance *pMoby)
{
	update3657_t *pVars = (update3657_t *)pMoby->pVar;
	func_003EC3D8(pMoby->scale * 90.0f, &pMoby->pos, pVars->field_40, pVars->field_44, pMoby);
}

SHARED(func_003EC3D8, func_003EC3D8);
SHARED(func_003ECA18, func_003ECA18);
SHARED(func_003ECA88, func_003ECA88);
SHARED(func_003ECC10, func_003ECC10);
SHARED(func_003ECC18, func_003ECC18);
SHARED(func_003ED308, func_003ED308);
SHARED(func_003ED458, func_003ED458);

GAME_SECTION(func_003ED568) void levelSpawnEffect(void *a, void *b)
{
	func_0042E9F0(a, b, 0xc, 0x7f3070ff, 2.0f, 1.0f, 0.7f, 1.01f, 1.1f, 0.991f);
}

SHARED(func_003ED5D0, func_003ED5D0);
SHARED(func_003ED6C8, func_003ED6C8);
SHARED(func_003ED778, func_003ED778);
SHARED(func_003ED960, func_003ED960);
SHARED(func_003EDDE8, func_003EDDE8);

GAME_SECTION(func_003EEA38) void levelSetBangles3(MobyInstance *pMoby)
{
	pMoby->bangles |= 3;
}

SHARED(func_003EEA48, func_003EEA48);
SHARED(func_003EEA78, func_003EEA78);
SHARED(func_003EECE8, func_003EECE8);
SHARED(func_003EED80, func_003EED80);
SAME_AS_BOOT(func_003EEDA8, M4231_UpdateShotTargeting);
SHARED(func_003EEEC0, func_003EEEC0);
SHARED(func_003EEF48, func_003EEF48);
SHARED(UpdateMoby_4231__FP12MobyInstance, UpdateMoby_4231__FP12MobyInstance);
SHARED(func_003EF770, func_003EF770);
SHARED(func_003EFD78, func_003EFD78);
SAME_AS_BOOT(func_003F0790, func_0044D930);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F0798);
SHARED(func_003F09D8, func_003F09D8);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F0CC0);
SHARED(func_003F0F98, func_003F0F98);

GAME_SECTION(func_003F14B8) void func_003F14B8(MobyInstance *pMoby)
{
	float s = (float)((update4232_t *)pMoby->pVar)->field_f2 / 25.0f;
	func_003F09D8(pMoby, s, s);
}

INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/update/moby3709_003d46a0", func_003F14F8);
SAME_AS_BOOT(func_003F17C8, TransitionSpace_UpdateMobySpace);
SHARED(func_003F17F8, func_003F17F8);
SHARED(func_003F18B0, func_003F18B0);
SHARED(func_003F19D0, func_003F19D0);
SHARED(func_003F1B08, func_003F1B08);
SAME_AS_BOOT(func_003F1C58, M4234_UpdateShotTargeting);
SHARED(func_003F1D70, func_003F1D70);
SHARED(func_003F1DC0, func_003F1DC0);
SHARED(func_003F1EE0, func_003F1EE0);
SHARED(func_003F2308, func_003F2308);
SHARED(UpdateMoby_4234__FP12MobyInstance, UpdateMoby_4234__FP12MobyInstance);
SAME_AS_BOOT(func_003F26E8, GetFreeRocketMobyIndex);
