#include "common.h"
#include "game_section.h"
#include "Vehicle.h"
#include "GuberEvent.h"
#include "../react.h"
#include "../FXSpawn.h"

extern VehicleBase gVehicleBase[];
s32 gVehicleBaseCnt GAME_GP_DATA = 0;
extern s32 g_gameType;
extern s32 *gNumLocalHeroes;
extern LocalHero g_LocalHero[];
void *MobyGetInterface(s32, s32, s32) __asm__("MobyGetInterface___dupe2");
reactVars_t *MB_getReactVars(MobyInstance *) __asm__("MB_getReactVars");
void MB_EndColorFlash(MobyInstance *, FlashVars *) __asm__("MB_EndColorFlash");

bool FriendlyToTeam(VehicleBase *pVehicle, s32 team) __asm__("FriendlyToTeam___dupe2");

extern s32 *gNumLocalBots;
LocalHero *GB_GetLocalHeroFromSlot(s32) __asm__("GB_GetLocalHeroFromSlot");
LocalHero *GB_GetLocalBotFromSlot(s32) __asm__("GB_GetLocalBotFromSlot");

extern s32 g_gameRules;
void actuator_killWave(s32, PAD *) __asm__("actuator_killWave");
void GUI_SetHudPanelVisibility(s32, s32, bool) __asm__("GUI_SetHudPanelVisibility");

void Help_QueueMessageOnce(s16, s16, s32) __asm__("Help_QueueMessageOnce");

GAME_SECTION(GB_GetVehicle) VehicleBase *GB_GetVehicle(s32 i)
{
	VehicleBase *pVehicle = 0;
	if (i < gVehicleBaseCnt) pVehicle = &gVehicleBase[i];
	return pVehicle;
}

GAME_SECTION(GB_GetVehicleForMoby) VehicleBase *GB_GetVehicleForMoby(MobyInstance *pMoby)
{
	vehicleInterface_t *pInterface = (vehicleInterface_t *)MobyGetInterface(pMoby->oClass, 6, sizeof(vehicleInterface_t));
	if (!pInterface) goto fail;
	if (!pInterface->GetVehicleBase) goto fail;
	return pInterface->GetVehicleBase(pMoby);
fail:
	return 0;
}

JUNK_ASM(func_0053CCE0, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n");

GAME_SECTION(GB_VehicleSendMessage) void GB_VehicleSendMessage(VehicleBase *pVehicle, u32 uid, u16 flags, s32 client)
{
	if (flags == 6 || flags == 13) {
		if (pVehicle->explodeRequestSent) return;
		pVehicle->explodeRequestSent = 1;
	}
	if (!FindEvent(pVehicle, flags, false)) {
		guberEvent_t *event = CreateEvent(pVehicle, flags, 0, -1);
		u32 data = uid;
		write(event, (char *)&data, 4);
		event->netSendTo = client;
		pVehicle->timeSinceLastMessage = 0;
	}
}

GAME_SECTION(GB_VehicleAssignPassenger) void GB_VehicleAssignPassenger(VehicleBase *pVehicle, Hero *pHero)
{
	if (pVehicle->pCutScenePassenger != pHero) Teleport_VehiclePlayer(&FXSpawn, pHero, pHero->pos, false);
	if (pHero->isLocal) {
		actuator_killWave(0, pHero->pPad);
		s32 slot = ((s32 (*)(Hero *))((void **)pHero->__vtable)[19])(pHero);
		GUI_SetHudPanelVisibility(slot, 1, false);
		if (g_gameType == 0 && g_gameRules == 1) {
			slot = ((s32 (*)(Hero *))((void **)pHero->__vtable)[19])(pHero);
			GUI_SetHudPanelVisibility(slot, 8, false);
		}
	}
	pVehicle->pPassenger = pHero;
	pVehicle->pCutScenePassenger = 0;
	pHero->vehicleState = 6;
	pHero->pVehicle = pVehicle;
	pHero->pVehiclePending = 0;
	((s32 (*)(Hero *, s32, s32, s32, s32))((void **)pHero->__vtable)[15])(pHero, 0x31, 1, 0, 1);
	pVehicle->bPassengerInValidState = 1;
	if (!pVehicle->pDriver) pVehicle->pMoby->pParent = pHero->pMoby;
	pVehicle->flags &= ~0x400;
	if (pHero->mpTeam == 0) {
		pVehicle->pMoby->triggers |= 0x10;
		pVehicle->pMoby->triggers &= ~8;
	}
	else if (pHero->mpTeam == 1) {
		pVehicle->pMoby->triggers |= 8;
		pVehicle->pMoby->triggers &= ~0x10;
	}
	pHero->pMoby->collData = 0;
	if (pHero->isLocal || !(pVehicle->flags & 0x4000000)) pHero->invisible = 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Vehicle", GB_VehicleExitPassenger);

GAME_SECTION(GB_VehicleAssignDriver) void GB_VehicleAssignDriver(VehicleBase *pVehicle, Hero *pHero)
{
	if (pVehicle->pCutSceneDriver != pHero) {
		if (g_gameType == 1 || pVehicle->pMoby->oClass != 0x2054) Teleport_VehiclePlayer(&FXSpawn, pHero, pHero->pos, false);
		if (g_gameType == 1 && pVehicle->pMoby->oClass == 0x2054) Teleport_VehiclePlayer(&FXSpawn, pHero, pHero->pos, true);
	}
	if (pHero->isLocal) {
		actuator_killWave(0, pHero->pPad);
		s32 slot = ((s32 (*)(Hero *))((void **)pHero->__vtable)[19])(pHero);
		GUI_SetHudPanelVisibility(slot, 1, false);
		if (g_gameType == 0 && g_gameRules == 1) {
			slot = ((s32 (*)(Hero *))((void **)pHero->__vtable)[19])(pHero);
			GUI_SetHudPanelVisibility(slot, 8, false);
		}
	}
	pVehicle->pDriver = pHero;
	pVehicle->pCutSceneDriver = 0;
	pVehicle->flags &= 0xfffffbd1;
	pVehicle->pMoby->pParent = pHero->pMoby;
	pHero->vehicleState = 5;
	pHero->pVehicle = pVehicle;
	pHero->pVehiclePending = 0;
	((s32 (*)(Hero *, s32, s32, s32, s32))((void **)pHero->__vtable)[15])(pHero, 0x31, 1, 0, 1);
	pVehicle->bDriverInValidState = 1;
	if (pVehicle->flags & 0x4800000) pHero->pMoby->modeBits |= 0x800;
	pHero->pMoby->collData = 0;
	if (!(pVehicle->flags & 0x800000)) {
		if (pHero->isLocal || !(pVehicle->flags & 0x4000000)) pHero->invisible = 1;
	}
	if (pHero->mpTeam == 0) {
		pVehicle->pMoby->triggers |= 0x10;
		pVehicle->pMoby->triggers &= ~8;
	}
	else if (pHero->mpTeam == 1) {
		pVehicle->pMoby->triggers |= 8;
		pVehicle->pMoby->triggers &= ~0x10;
	}
	if (g_gameType == 1 && pHero->isLocal) Help_QueueMessageOnce(0x2993, 0x30a, 2);
	u8 local = pHero->isLocal;
	u32 flags;
	if (!local) flags = pVehicle->flags | 0x20;
	else flags = pVehicle->flags | 4;
	pVehicle->flags = flags;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Vehicle", GB_VehicleExitDriver);

GAME_SECTION(ClearLocalPlayersWithThisFlag) void ClearLocalPlayersWithThisFlag(s32 flag, u32 uid)
{
	for (s32 i = 0; i < *gNumLocalHeroes; ++i) {
		LocalHero *pHero = GB_GetLocalHeroFromSlot(i);
		if (pHero && pHero->vehicleState == flag && pHero->pVehiclePending && pHero->pVehiclePending->UID == uid) pHero->vehicleState = 0;
	}
	for (s32 i = 0; i < *gNumLocalBots; ++i) {
		LocalHero *pHero = GB_GetLocalBotFromSlot(i);
		if (pHero && pHero->vehicleState == flag && pHero->pVehiclePending && pHero->pVehiclePending->UID == uid) pHero->vehicleState = 0;
	}
}

JUNK_ASM(func_0053D7E8, "\taddiu $29, $29, 0x50\n\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Vehicle", HandleEvent___dupe2);

JUNK_ASM(func_0053E0D0, "\taddiu $29, $29, 0x40\n\tnop\n");

GAME_SECTION(GB_GetVehicleFromUID) VehicleBase *GB_GetVehicleFromUID(u32 uid)
{
	for (s32 i = 0; i < gVehicleBaseCnt; ++i) {
		if (gVehicleBase[i].UID == uid) return &gVehicleBase[i];
	}
	return 0;
}

JUNK_ASM(func_0053E118, "\taddiu $29, $29, 0x30\n\tnop\n");

bool GB_VehicleCheckBadHotSpot(s32) __asm__("GB_VehicleCheckBadHotSpot");

GAME_SECTION(GB_VehicleCheckBadHotSpot) bool GB_VehicleCheckBadHotSpot(s32 iHotspot)
{
	switch (iHotspot) {
	case 1: case 3: case 4: case 5: case 6: case 8:
	case 11: case 12: case 13:
		return true;
	default:
		return false;
	}
}

JUNK_ASM(func_0053E158, "\taddiu $29, $29, 0x100\n\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Vehicle", GB_VehicleHandleDamage);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Vehicle", GB_VehicleCheckAllowDriver);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Vehicle", GB_VehicleCheckAllowPassenger);

JUNK_ASM(func_0053F538, "\taddiu $29, $29, 0x80\n\tnop\n\taddiu $29, $29, 0x30\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n");

GAME_SECTION(GB_VehicleIsHeroInDeadVehicle) bool GB_VehicleIsHeroInDeadVehicle(Hero *pHero)
{
	if (!pHero->pVehicle) return false;
	u8 state = pHero->pVehicle->pMoby->subState;
	if (state == 7 || state == 8 || state == 10) return true;
	return false;
}

GAME_SECTION(GB_VehicleCleanModReactions) void GB_VehicleCleanModReactions(VehicleBase *pVehicle)
{
	reactVars_t *react = MB_getReactVars(pVehicle->pMoby);
	if (react) react->effectStates = 0;
	MB_EndColorFlash(pVehicle->pMoby, 0);
}

JUNK_ASM(func_0053F5D0, "\taddiu $29, $29, 0x30\n\tnop\n\taddiu $29, $29, 0x50\n\tnop\n\taddiu $29, $29, 0x50\n\tnop\n\taddiu $29, $29, 0x130\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n\taddiu $29, $29, 0x20\n\tnop\n");

GAME_SECTION(GB_VehicleShouldBeTargetedByTeam) bool GB_VehicleShouldBeTargetedByTeam(MobyInstance *pMoby, s32 team)
{
	VehicleBase *pVehicle;
	u32 triggers;
	if (pMoby->collData) {} else return false;
	pVehicle = GB_GetVehicleForMoby(pMoby);
	if (!pVehicle) goto fail;
	if (pVehicle->hitPoints <= 0.0f) goto fail;
	if (g_gameType != 1) goto fail;
	triggers = pMoby->triggers;
	if (triggers & 0x18) {
		if ((triggers & 8) && team == 1) goto fail;
		if (!(triggers & 0x10)) return true;
		if (!team) goto fail;
	}
	return true;
fail:
	return false;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/guber/Vehicle", FUN_0053f6b0);

JUNK_ASM(func_0053F9D0, "\taddiu $29, $29, 0x50\n\tnop\n");

GAME_SECTION(GB_VehicleHasPlayerLockedIn) bool GB_VehicleHasPlayerLockedIn()
{
	if (g_gameType == 1) return false;
	LocalHero *pHero;
	for (s32 i = 0; pHero = &g_LocalHero[i], i < *gNumLocalHeroes; ++i) {
		VehicleBase *pVehicle = pHero->pVehicle;
		if (pVehicle) {
			if (pVehicle->pInterface->IsPlayerLockedIn) return pVehicle->pInterface->IsPlayerLockedIn(pVehicle->pMoby);
			return false;
		}
	}
	return false;
}

GAME_SECTION(FriendlyToTeam___dupe2) bool FriendlyToTeam(VehicleBase *pVehicle, s32 team)
{
	s32 ownTeam = pVehicle->teamNum;
	register bool result __asm__("$4") = false;
	if (ownTeam != 10) {
		register s16 equal __asm__("$2") = ownTeam == team;
		result = equal;
	}
	return result;
}

GAME_SECTION(GetTeam___dupe3) s32 GetTeam(VehicleBase *pVehicle)
{
	return pVehicle->teamNum;
}

GAME_SECTION(GetMoby___dupe2) MobyInstance *GetMoby(VehicleBase *pVehicle)
{
	return pVehicle->pMoby;
}

JUNK_ASM(func_0053FAA8, "\taddiu $29, $29, 0x10\n\tnop\n\taddiu $29, $29, 0x10\n\tnop\n\tsw $3, 0x18($4)\n\tnop\n\tor $2, $2, $6\n\tnop\n");
