#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "LocalHero.h"
#include "../mobyupd.h"
#include "../network/nw.h"

extern LocalHero g_LocalHero[];
extern Hero *g_Hero[];
extern int g_gameType;
extern int Level;
extern tNW_Info g_nwInfo;
extern u32 kGidObjectTypeMask;
extern u32 kGidObjectTypeShift;
Guber *GetObject(MobyInstance *) __asm__("GetObject___dupe3");
mobyfuncs *GetMobyFunctions(MobyInstance *) __asm__("GetMobyFunctions");

LocalHero *GB_GetLocalHeroFromSlot(int slot) __asm__("GB_GetLocalHeroFromSlot");
Hero *GB_GetSingleHero() __asm__("GB_GetSingleHero");
LocalHero *GB_GetLocalBotFromSlot(int slot) __asm__("GB_GetLocalBotFromSlot");
Hero *GB_GetHeroFromPlayerIndex(int playerIdx) __asm__("GB_GetHeroFromPlayerIndex");
LocalHero *GB_GetLocalHeroFromHero(Hero *pHero) __asm__("GB_GetLocalHeroFromHero");
Hero *GB_GetHeroFromUID(u32 uid) __asm__("GB_GetHeroFromUID");
bool GB_IsMobyAHero(MobyInstance *pMoby) __asm__("GB_IsMobyAHero");
Hero *GB_GetHeroMobyController(MobyInstance *pMoby) __asm__("GB_GetHeroMobyController");
void GB_AssignLocalPlayerToWeapon(MobyInstance *pMoby, Hero **ppHero) __asm__("GB_AssignLocalPlayerToWeapon");
float GB_GetDistSquaredToClosestPlayer3D(vec4 &, Hero **) __asm__("GB_GetDistSquaredToClosestPlayer3D");
bool GB_IsCoopLevel() __asm__("GB_IsCoopLevel");
Guber *GB_GetDamager(MobyInstance *pMoby) __asm__("GB_GetDamager");
Hero *GB_GetHeroDamager(MobyInstance *pMoby) __asm__("GB_GetHeroDamager");
int GB_IsClientAlive(int index) __asm__("GB_IsClientAlive");

GAME_SECTION(GB_GetLocalHeroFromSlot) LocalHero *GB_GetLocalHeroFromSlot(int slot)
{
	return g_LocalHero + slot;
}

GAME_SECTION(GB_GetSingleHero) Hero *GB_GetSingleHero()
{
	return g_LocalHero;
}

GAME_SECTION(GB_GetLocalBotFromSlot) LocalHero *GB_GetLocalBotFromSlot(int slot)
{
	return 0;
}

GAME_SECTION(GB_GetHeroFromPlayerIndex) Hero *GB_GetHeroFromPlayerIndex(int playerIdx)
{
	return g_Hero[playerIdx];
}

GAME_SECTION(GB_GetLocalHeroFromHero) LocalHero *GB_GetLocalHeroFromHero(Hero *pHero)
{
	Hero *result = pHero;
	if (!result) goto fail;
	if (!result->isLocal) goto fail;
	return (LocalHero *)result;
fail:
	return 0;
}

JUNK_ASM(func_00510C50, "\taddiu $2, $0, -0x1\n\tnop\n");

GAME_SECTION(GB_GetHeroFromUID) Hero *GB_GetHeroFromUID(u32 uid)
{
	Hero *pLoopHero;
	for (int i = 0; pLoopHero = g_Hero[i], i < 10; ++i) {
		if (pLoopHero) {
			Hero *pHero = g_Hero[i];
			if (pHero && pHero->UID == uid) return pHero;
		}
	}
	return 0;
}

GAME_SECTION(GB_IsMobyAHero) bool GB_IsMobyAHero(MobyInstance *pMoby)
{
	if (g_gameType != 1) {
		if (pMoby->oClass == 0x171c || pMoby->oClass == 0x23f7) return true;
	}
	if (pMoby->netObject) {
		Guber *pObj = GetObject(pMoby);
		if (pObj) {
			u8 objectType = pObj->gid.ObjectType;
			return objectType == 0;
		} else return false;
	}
	else return false;
}

JUNK_ASM(func_00510D18, "\tsw $2, 0($28)\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\tnop\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n");

GAME_SECTION(GB_GetDistSquaredToClosestPlayer3D) float GB_GetDistSquaredToClosestPlayer3D(vec4 &pos, Hero **pClosestHero)
{
	float distCompare = 9999.0f;
	Hero *pHero;
	for (int i = 0; pHero = g_Hero[i], i < 10; ++i) {
		if (pHero) {
			s128 one, delta, acc;
			float dist;
			s128 lenSq[1];
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
			VU0_OP("vsub.xyz %0, %1, %2" : "=j"(delta) : "j"(pHero->pos.v), "j"(pos.v) : "memory");
			VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(delta));
			VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(delta));
			VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(delta) : "j"(one), "j"(acc));
			s128 bits;
			VU0_OP("qmfc2.ni %0, %1" : "=r"(bits) : "j"(delta) : "memory");
			dist = vecLowFloat(bits);
			lenSq[0] = delta;
			if (dist < distCompare) {
				distCompare = dist;
				if (pClosestHero) *pClosestHero = pHero;
			}
		}
	}
	return distCompare;
}

JUNK_ASM(func_00510DD8, "\tlw $2, 0xe0($4)\n\tnop\n");

GAME_SECTION(GB_GetHeroMobyController) Hero *GB_GetHeroMobyController(MobyInstance *pMoby)
{
	Hero *pHero;
	if (pMoby) pHero = ((Hero *(*)(MobyInstance *))GetMobyFunctions(pMoby)->getMpController)(pMoby);
	else pHero = 0;
	return pHero;
}

GAME_SECTION(GB_AssignLocalPlayerToWeapon) void GB_AssignLocalPlayerToWeapon(MobyInstance *pMoby, Hero **ppHero)
{
	Hero *pLoopHero;
	for (int i = 0; pLoopHero = g_Hero[i], i < 10; ++i) {
		if (pLoopHero) {
			Hero *pHero = g_Hero[i];
			if (pHero && pHero->gadgets[0].pMoby == pMoby) {
				*ppHero = pHero;
				pMoby->netObject = (void *)pHero->UID;
				return;
			}
			if (pMoby->oClass == 0x1094) {
				pHero = g_Hero[i];
				if (pHero && pHero->gadgets[0].pMoby2 == pMoby) {
					*ppHero = pHero;
					pMoby->netObject = (void *)pHero->UID;
					return;
				}
			}
		}
	}
	*ppHero = 0;
}

JUNK_ASM(func_00510EA8, "\taddiu $29, $29, 0x50\n\tnop\n");

GAME_SECTION(GB_IsCoopLevel) bool GB_IsCoopLevel()
{
	return (u32)(Level - 21) < 15;
}

JUNK_ASM(func_00510EC8, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x50\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n");

GAME_SECTION(GB_GetDamager) Guber *GB_GetDamager(MobyInstance *pMoby)
{
	Guber *pObj = 0;
	if (GetMobyFunctions(pMoby)) {
		pObj = ((Guber *(*)(MobyInstance *))GetMobyFunctions(pMoby)->getParentPlayer)(pMoby);
		if (pObj) return pObj;
	}
	// Retail bounds the ancestor search to eight links; the prototype loop is unbounded.
	pMoby = (pMoby->pParent ?
		(pMoby->pParent->pParent ?
		(pMoby->pParent->pParent->pParent ?
		(pMoby->pParent->pParent->pParent->pParent ?
		(pMoby->pParent->pParent->pParent->pParent->pParent ?
		(pMoby->pParent->pParent->pParent->pParent->pParent->pParent ?
		(pMoby->pParent->pParent->pParent->pParent->pParent->pParent->pParent ?
		(pMoby->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent ? pMoby->pParent->pParent->pParent->pParent->pParent->pParent->pParent->pParent
		: pMoby->pParent->pParent->pParent->pParent->pParent->pParent->pParent)
		: pMoby->pParent->pParent->pParent->pParent->pParent->pParent)
		: pMoby->pParent->pParent->pParent->pParent->pParent)
		: pMoby->pParent->pParent->pParent->pParent)
		: pMoby->pParent->pParent->pParent)
		: pMoby->pParent->pParent)
		: pMoby->pParent)
		: pMoby);
	mobyfuncs *pFuncs = GetMobyFunctions(pMoby);
	if (pFuncs) pObj = ((Guber *(*)(MobyInstance *))pFuncs->getMpObject)(pMoby);
	return pObj;
}

GAME_SECTION(GB_GetHeroDamager) Hero *GB_GetHeroDamager(MobyInstance *pMoby)
{
	Guber *pObj = GB_GetDamager(pMoby);
	if (pObj && ((pObj->UID & kGidObjectTypeMask) >> kGidObjectTypeShift) == 0) return (Hero *)pObj;
	return 0;
}

GAME_SECTION(GB_IsClientAlive) int GB_IsClientAlive(int index)
{
	for (int i = 0; i < g_nwInfo.NumClients; ++i) if (g_nwInfo.ClientIndex[i] == index) return 1;
	return 0;
}
