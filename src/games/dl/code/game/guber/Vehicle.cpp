#include "common.h"
#include "game_section.h"
#include "Vehicle.h"
#include "game_vu0.h"
#include "HeroInitBodyState.h"
#include "../network/nw.h"
#include "GuberEvent.h"
#include "../react.h"
#include "../FXSpawn.h"
#include "../globals.h"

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

GAME_SECTION(GB_GetNumVehicles) s32 GB_GetNumVehicles()
{
	return gVehicleBaseCnt;
}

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

extern s32 worldUpdateTime;
extern vec4 z_unit_vector __asm__("D_21FD20") GAME_GP_DATA;
extern tTriMode tri_mode[];
void GB_VehicleExitPassenger(VehicleBase *, Hero *, bool, bool) __asm__("GB_VehicleExitPassenger");
void GB_VehicleExitDriver(VehicleBase *, Hero *, bool, bool) __asm__("GB_VehicleExitDriver");

static inline void clearVehicleState(VehicleBase *pVehicle, Hero *pHero, bool makeVisible, bool enteringCutscene,
	Hero *&cutSceneHero, u8 wasInvisible)
{
	pHero->lastVehicleMoby = pVehicle->pMoby;
	pHero->iLastVehicleOffTime = (volatile s32 &)worldUpdateTime;
	pHero->timers.lastVehicleTimer = 60;
	pHero->pVehicle = 0;
	pHero->vehicleState = 0;
	pHero->rot.x = 0.0f;
	pHero->rot.y = 0.0f;
	if (enteringCutscene) {
		cutSceneHero = pHero;
		pHero->invisible = 1;
	} else {
		register u8 critterMode __asm__("$3") = 0;
		if (pHero->camera && pHero->camera->camHeroData.critterMode) {
			register s32 inVehicle __asm__("$2") = pHero->state == HERO_STATE_VEHICLE;
			critterMode = inVehicle;
		}
		register s64 skipStateChange __asm__("$2") = (u8)critterMode;
		if (!skipStateChange) {
			((s32 (*)(Hero *, s32, s32, s32, s32))((void **)pHero->__vtable)[15])(pHero, 0, 1, 0, 1);
			if (makeVisible) pHero->invisible = 0;
			else pHero->invisible = wasInvisible;
		}
	}
}

static inline void restoreVehicleExitCamera(VehicleBase *pVehicle, Hero *pHero)
{
	if (++pVehicle->exitToggle > 3) pVehicle->exitToggle = 0;
	tri_mode[pHero->mpIndex].mode = 5;
	tri_mode[pHero->mpIndex].activeTimer = 15;
	if (pHero->isLocal) {
		s32 slot = ((s32 (*)(Hero *))((void **)pHero->__vtable)[19])(pHero);
		GUI_SetHudPanelVisibility(slot, 1, true);
		if (g_gameType == 0 && g_gameRules == 1) {
			slot = ((s32 (*)(Hero *))((void **)pHero->__vtable)[19])(pHero);
			GUI_SetHudPanelVisibility(slot, 8, true);
		}
		if (pHero->state != HERO_STATE_CUT_SCENE) {
			s128 lengthSquared[2];
			register s128 axis __asm__("vf5") = z_unit_vector.v;
			register s32 scale __asm__("$3");
			FLOAT_BITS_ORDERED(scale, pHero->fps.camHeroOfs);
			register s128 one __asm__("vf1");
			VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
			register s128 len __asm__("vf3");
			VU0_ASM("qmtc2.ni %1, %0" : "=j"(len) : "r"(scale));
			register s128 offset __asm__("vf4");
			VU0_ASM("vmove.xyzw %0, %1" : "=j"(offset) : "j"(axis));
			register s128 square __asm__("vf2");
			VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(square) : "j"(offset));
			s128 acc;
			VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(square));
			VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(square), "j"(acc));
			VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(len), "j"(one));
			s32 bits;
			VU0_ASM("qmfc2.ni %0, %1" : "=r"(bits) : "j"(one));
			lengthSquared[0] = one;
			if (bits) {
				VU0_ASM("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q" : "=j"(offset) : "j"(axis));
			} else {
				VU0_ASM("vsub.xyz %0, vf0, vf0" : "=j"(offset));
			}
			register s128 pos __asm__("vf1") = pHero->pos.v;
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(offset));
			pHero->fps.camPos.v = pos;
		}
	}
}

GAME_SECTION(GB_VehicleExitPassenger) void GB_VehicleExitPassenger(VehicleBase *pVehicle, Hero *pHero, bool makeVisible, bool enteringCutscene)
{
	u8 wasInvisible = pHero->invisible;
	pVehicle->pPassenger = 0;
	pVehicle->pCutScenePassenger = 0;
	if (pHero) {
		clearVehicleState(pVehicle, pHero, makeVisible, enteringCutscene, pVehicle->pCutScenePassenger, wasInvisible);

		pVehicle->bPassengerInValidState = 0;
		restoreVehicleExitCamera(pVehicle, pHero);
	}
	if (pVehicle->pDriver) pVehicle->pMoby->pParent = pVehicle->pDriver->pMoby;
	else {
		pVehicle->pMoby->triggers &= ~8;
		pVehicle->pMoby->triggers &= ~16;
		pVehicle->pMoby->pParent = 0;
	}
}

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

GAME_SECTION(GB_VehicleExitDriver) void GB_VehicleExitDriver(VehicleBase *pVehicle, Hero *pHero, bool makeVisible, bool enteringCutscene)
{
	u8 wasInvisible = pHero->invisible;
	pVehicle->pDriver = 0;
	pVehicle->pCutSceneDriver = 0;
	if (pHero) {
		if (pVehicle->flags & 0x4800000) pHero->pMoby->modeBits &= ~0x800;
		clearVehicleState(pVehicle, pHero, makeVisible, enteringCutscene, pVehicle->pCutSceneDriver, wasInvisible);

		pVehicle->bDriverInValidState = 0;
		restoreVehicleExitCamera(pVehicle, pHero);
	}
	if (pVehicle->pPassenger) pVehicle->pMoby->pParent = pVehicle->pPassenger->pMoby;
	else {
		pVehicle->pMoby->triggers &= ~8;
		pVehicle->pMoby->triggers &= ~16;
		pVehicle->pMoby->pParent = 0;
	}
}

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

extern nwGameOptions_t *g_NW_GameOptions;
extern tNW_Info g_nwInfo;
bool GB_VehicleCheckAllowDriver(VehicleBase *, Hero *) __asm__("GB_VehicleCheckAllowDriver");

GAME_SECTION(GB_VehicleCheckAllowDriver) bool GB_VehicleCheckAllowDriver(VehicleBase *v, Hero *hero)
{
	if (g_gameType == 1 && ((u8 *)g_NW_GameOptions->gameFlags)[0x32] && hero->mpTeam == 1)
		return false;
	if (v->pDriver) return false;
	if (g_nwInfo.m_bSessionMasterLagging) return false;
	switch (hero->stateType) {
	case HERO_TYPE_DEATH:
	case HERO_TYPE_NPC:
	case HERO_TYPE_QUICKSAND:
		return false;
	}
	switch (hero->state) {
	case HERO_STATE_BOLT_CRANK:
	case HERO_STATE_QUICKSAND_SINK:
	case HERO_STATE_DROWN:
	case HERO_STATE_CUT_SCENE:
	case HERO_STATE_DEATH_FALL:
	case HERO_STATE_DEATHSAND_SINK:
	case HERO_STATE_LAVA_DEATH:
	case HERO_STATE_ICEWATER_FREEZE:
	case HERO_STATE_ELECTRIC_DEATH:
	case HERO_STATE_ELECTRIC_DEATH_UNDER:
	case HERO_STATE_GET_FLATTENED:
		return false;
	}
	if (hero->state == HERO_STATE_VEHICLE) {
		if (hero->pVehicle != v) return false;
		if (v->pPassenger != hero) return false;
	}
	if (hero->hitPoints <= 0.0f || v->hitPoints <= 0.0f || hero->flagMoby)
		return false;
	if (hero->ground.pMoby && hero->ground.pMoby->oClass == 0x10c3)
		return false;
	if (g_gameType == 1) {
		if (v->pPassenger && v->pPassenger->mpTeam != hero->mpTeam)
			return false;
		register u32 flags __asm__("$3") = v->flags;
		if (flags & 0x400) {
			if ((flags & 0x100) && hero->mpTeam != 0) return false;
			register u32 bit __asm__("$2") = flags & 0x200;
			if (bit && hero->mpTeam != 1) return false;
		}
	}

	vehicleInterface_t *api = v->pInterface;
	float ground = api->GetExitGroundHeight ?
		((float (*)(MobyInstance *))api->GetExitGroundHeight)(v->pMoby) : ((vec4f *)&v->pMoby->pos)->z;
	s128 pos = hero->pos.v;
	register s128 hi __asm__("$3");
	MMI_OP("pextuw %0, $0, %1" : "=r"(hi) : "r"(pos));
	float z = vecLowFloat(hi);
	register s128 delta __asm__("vf2") = pos;
	register u8 invalid __asm__("$4") = 0;
	if (z < ground - 2.5f || z > ground + 3.0f) invalid = 1;
	register s32 outside __asm__("$2") = (u8)invalid;
	if (outside) return false;

	register MobyInstance *vehicle __asm__("$4") = v->pMoby;
	register s128 d __asm__("vf1") = vehicle->pos.v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(d));
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(d) : "j"(delta));
	VU0_OP("vaddy.x %0, %0, %0y" : "+j"(d));
	float dist = vecLowFloat(d);
	s128 stored[1];
	stored[0] = d;
	float radius = 9.0f;
	if (!(v->flags & 0x1000000)) {
		radius = api->fPlayerExitRadius + 1.0f;
		radius *= radius;
	}
	if (radius < dist) return false;
	if (api->CheckSpecialEnterRules && !((s32 (*)())api->CheckSpecialEnterRules)())
		return false;
	return true;
}

bool GB_VehicleCheckAllowPassenger(VehicleBase *, Hero *) __asm__("GB_VehicleCheckAllowPassenger");

GAME_SECTION(GB_VehicleCheckAllowPassenger) bool GB_VehicleCheckAllowPassenger(VehicleBase *v, Hero *hero)
{
	if (g_gameType == 1 && ((u8 *)g_NW_GameOptions->gameFlags)[0x32] && hero->mpTeam == 1)
		return false;
	if (v->flags & 0x100000) return false;
	if (v->pPassenger) return false;
	if (g_nwInfo.m_bSessionMasterLagging) return false;
	if (!v->pDriver && !hero->flagMoby) return false;
	if (g_gameType == 1 && !((u8 *)g_NW_GameOptions->gameFlags)[0x3a] && hero->flagMoby)
		return false;
	if (hero->ground.pMoby && hero->ground.pMoby->oClass == 0x10c3)
		return false;
	switch (hero->stateType) {
	case HERO_TYPE_DEATH:
	case HERO_TYPE_NPC:
	case HERO_TYPE_QUICKSAND:
		return false;
	}
	switch (hero->state) {
	case HERO_STATE_BOLT_CRANK:
	case HERO_STATE_QUICKSAND_SINK:
	case HERO_STATE_DROWN:
	case HERO_STATE_CUT_SCENE:
	case HERO_STATE_DEATH_FALL:
	case HERO_STATE_DEATHSAND_SINK:
	case HERO_STATE_LAVA_DEATH:
	case HERO_STATE_ICEWATER_FREEZE:
	case HERO_STATE_ELECTRIC_DEATH:
	case HERO_STATE_ELECTRIC_DEATH_UNDER:
	case HERO_STATE_GET_FLATTENED:
		return false;
	}
	if (hero->state == HERO_STATE_VEHICLE) {
		if (hero->pVehicle != v) return false;
		if (v->pDriver != hero) return false;
	}
	if (hero->hitPoints <= 0.0f || v->hitPoints <= 0.0f)
		return false;
	if (g_gameType == 1) {
		if (v->pDriver && v->pDriver->mpTeam != hero->mpTeam)
			return false;
		u32 flags = v->flags;
		if (flags & 0x400) {
			if ((flags & 0x100) && hero->mpTeam != 0) return false;
			register u32 bit __asm__("$2") = flags & 0x200;
			if (bit && hero->mpTeam != 1) return false;
		}
	}

	vehicleInterface_t *api = v->pInterface;
	float ground = api->GetExitGroundHeight ?
		((float (*)(MobyInstance *))api->GetExitGroundHeight)(v->pMoby) : ((vec4f *)&v->pMoby->pos)->z;
	s128 pos = hero->pos.v;
	register s128 hi __asm__("$3");
	MMI_OP("pextuw %0, $0, %1" : "=r"(hi) : "r"(pos));
	float z = vecLowFloat(hi);
	register s128 delta __asm__("vf1") = pos;
	register u8 invalid __asm__("$4") = 0;
	if (z < ground - 2.5f || z > ground + 3.0f) invalid = 1;
	register s32 outside __asm__("$2") = (u8)invalid;
	if (outside) return false;

	register MobyInstance *vehicle __asm__("$4") = v->pMoby;
	register s128 d __asm__("vf2") = vehicle->pos.v;
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(delta) : "j"(d));
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(delta) : "j"(delta));
	VU0_OP("vaddy.x %0, %0, %0y" : "+j"(delta));
	float dist = vecLowFloat(delta);
	s128 stored[1];
	stored[0] = delta;
	if (20.0f < dist) return false;
	if (api->CheckSpecialEnterRules && !((s32 (*)())api->CheckSpecialEnterRules)())
		return false;
	return true;
}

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

s32 worldUpdateTime GAME_GP_DATA = 0;
s32 GBV_iHoverBikeRecentlyOnTime GAME_GP_DATA = 0;
s32 GBV_iHoverBikeTeammateRecentlyOnTime GAME_GP_DATA = 0;
void DR_InitVars(tDR_Vars *, vec4 *, s32) __asm__("DR_InitVars");
bool GB_GetCOOPRespawnHoverBike(Hero *) __asm__("GB_GetCOOPRespawnHoverBike");

GAME_SECTION(GB_GetCOOPRespawnHoverBike) bool GB_GetCOOPRespawnHoverBike(Hero *pHero)
{
	if (g_gameType != 0) goto fail;
	{
		if (g_gameRules != 1 || !pHero->lastVehicleMoby || pHero->lastVehicleMoby->oClass != 0x2054) return false;
		LocalHero *mate = g_LocalHero;
		s32 j = 0;
		for (; j < *gNumLocalHeroes; ++j, mate = &g_LocalHero[j]) {
			if (mate != pHero) break;
		}

		s32 respawn = 0;
		if (worldUpdateTime < pHero->iLastVehicleOffTime + GBV_iHoverBikeRecentlyOnTime ||
			(mate->pVehicle && mate->pVehicle->pMoby->oClass == 0x2054) ||
			(mate->lastVehicleMoby && mate->lastVehicleMoby->oClass == 0x2054 &&
				worldUpdateTime < mate->iLastVehicleOffTime + GBV_iHoverBikeTeammateRecentlyOnTime))
			respawn = 1;
		if (!respawn) return false;

		float bestDist = 0.0f;
		VehicleBase *best = 0;
		VehicleBase *v = GB_GetVehicle(0);
		for (s32 i = 0; i < GB_GetNumVehicles(); v = GB_GetVehicle(++i)) {
			if (!v || !v->pMoby || v->pMoby->oClass != 0x2054 || v->pDriver || v->pPassenger) continue;
			if ((u32)(v->pMoby->subState - 7) < 2 || v->pMoby->modeBits & 1) {
				best = v;
				break;
			}

			register s128 vec __asm__("vf1") = v->pMoby->pos.v;
			register s128 pos __asm__("vf2") = mate->pos.v;
			VU0_OP("vsub.xyz %0, %0, %1" : "+j"(vec) : "j"(pos));
			VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(vec));
			s128 one;
			VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
			VU0_OP("vadday.x ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(vec) : "j"(one));
			volatile vec4 stored;
			stored.v = vec;
			register float value __asm__("$f1") = vecLowFloat(vec);
			float dist = value;
			if (!v->pMoby->drawn) dist += 25.0f;
			if (dist > bestDist) {
				bestDist = dist;
				best = v;
			}
		}
		if (!best) goto fail;

		vehicleInterface_t *api = best->pInterface;
		best->pMoby->pos = pHero->pos;
		*(s128 *)&best->pMoby->rot = *(s128 *)&pHero->rot;
		best->pMoby->collData = *(s32 **)((u8 *)best->pMoby->pClass + 0x10);
		best->pMoby->modeBits &= ~0x41;
		best->pMoby->subState = 0;
		best->explodeRequestSent = 0;
		best->pMoby->collDamage = 255;
		DR_InitVars(&best->drVars, &best->pMoby->pos, g_nwInfo.NetFrameTime);
		best->flags |= 8;
		GB_VehicleCleanModReactions(best);
		if (api->ReinitPhysics) ((void (*)(MobyInstance *))api->ReinitPhysics)(best->pMoby);
		GB_VehicleAssignDriver(best, pHero);
		(*(void (**)(MobyInstance *))MobyGetInterface(best->pMoby->oClass, 0, 4))(best->pMoby);
		return true;
	}
fail:
	return false;
}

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
