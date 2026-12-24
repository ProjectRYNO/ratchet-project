#include "common.h"
#include "game_section.h"
#include "Vehicle.h"
#include "game_vu0.h"
#include "../mathfunc_inline.h"
#include "HeroInitBodyState.h"
#include "../network/nw.h"
#include "../network/nwObjects.h"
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

extern tNW_Info g_nwInfo;
extern float HeroDeathHeight;
s32 kVehicleFallDeathSmokeTime __asm__("D_220DB4") GAME_GP_DATA = 0;
s32 kVehicleSmokeTime __asm__("D_220DB0") GAME_GP_DATA = 0;
Hero *GB_GetHeroFromUID(u32) __asm__("GB_GetHeroFromUID");
void MB_StartColorFlash(MobyInstance *, s32, s32, FlashVars *) __asm__("MB_StartColorFlash");
s32 MB_GetRandomShadowPoints(MobyInstance *, vec4 *, s32, s32) __asm__("MB_GetRandomShadowPoints");
s32 MB_rand(s32) __asm__("MB_rand");
float MB_randRange(float, float) __asm__("MB_randRange");
void SpawnPart_002(vec4 &, vec4 &, vec4 &, s32, s32, s32, s32, s32, s32) __asm__("SpawnPart_002");
void ClearLocalPlayersWithThisFlag(s32, u32) __asm__("ClearLocalPlayersWithThisFlag");
bool GB_VehicleCheckAllowDriver(VehicleBase *, Hero *) __asm__("GB_VehicleCheckAllowDriver");
bool GB_VehicleCheckAllowPassenger(VehicleBase *, Hero *) __asm__("GB_VehicleCheckAllowPassenger");
void GB_VehicleExitPassenger(VehicleBase *, Hero *, bool, bool) __asm__("GB_VehicleExitPassenger");
void GB_VehicleExitDriver(VehicleBase *, Hero *, bool, bool) __asm__("GB_VehicleExitDriver");
void Help_QueueMessageOnce(s16, s16, s32) __asm__("Help_QueueMessageOnce");
void Camera_SetFov(s32, float, s32, s32, float, float, float) __asm__("Camera_SetFov");
void HandleEvent___dupe2(VehicleBase *, guberEvent_t *) __asm__("HandleEvent___dupe2");
GAME_SECTION(HandleEvent___dupe2) void HandleEvent___dupe2(VehicleBase *self, guberEvent_t *event)
{

	struct eventWork {
		/* 0x00 */ s128 lengths[2];
		/* 0x20 */ u32 playerUID;
		/* 0x30 */ vec4 vel0;
		/* 0x40 */ vec4 vel1;
		/* 0x50 */ s128 fall;
		/* 0x60 */ s128 quarter;
		/* 0x70 */ s128 ones;
		/* 0x80 */ s128 delta;
	} work;
	u32 vehicleUID = event->netEvent.objUID;
	read(event, (char *)&work.playerUID, 4);
	Hero *hero = GB_GetHeroFromUID(work.playerUID);
	VehicleBase *v;
	switch (event->netEvent.eventID) {
	case 8:
		for (s32 i = 0; i < gVehicleBaseCnt; i++) {
			VehicleBase *linked = &gVehicleBase[i];
			if (linked->vehicleMobyUID == work.playerUID) {
				linked->UID = vehicleUID;
				return;
			}
		}
		break;
	case 14: {
		v = GB_GetVehicleFromUID(vehicleUID);
		vehicleInterface_t *iface = v->pInterface;
		if (v && v->pMoby) {
			float hp = (float)work.playerUID;
			if (hp < v->hitPoints) {
				MB_StartColorFlash(v->pMoby, 1, 0, 0);
				if (iface->DamageReact)
					((void (*)(MobyInstance *))iface->DamageReact)(v->pMoby);
				v->hitPoints = hp;
				s32 stamp = event->netEvent.createTime;
				if (v->iLastDamageTime < stamp)
					v->iLastDamageTime = stamp;
			}
		}
		break;
	}
	case 15:
		v = GB_GetVehicleFromUID(vehicleUID);
		if (v && v->pMoby) {
			float hp = (work.playerUID * 0.01f) <? v->maxHP;
			if (v->hitPoints < hp) {
				MB_StartColorFlash(v->pMoby, 1, -1, 0);
				if (MB_GetRandomShadowPoints(v->pMoby, (vec4 *)0x70000000, 200, -1)) {
					s32 random = MB_rand(10);
					s32 i = 0;
					vec4 *point = (vec4 *)0x70000000;
					s128 one;
					one = vecOne();
					s32 time = random;
					s32 quarterBits = 0x3e800000;
					register s32 fallBits __asm__("$4");
					__asm__ __volatile__("lui %0,0xbd08" : "=r"(fallBits));
					fallBits |= 0x8889;
					vecStore(work.ones, one);
					vec4 *p0 = &work.vel0;
					vecStoreGpr(work.quarter, quarterBits);
					vecStoreGprFree(work.fall, fallBits);
					vec4 *src = (vec4 *)0x70000000;
					for (; i < 200; i++, point++, src++) {
						register s128 dir __asm__("vf1") = src->v;
						s128 pos = v->pMoby->pos.v;
						dir = vecSub3Free(dir, pos);
						work.delta = dir;
						float scale = MB_randRange(2.0f, 4.0f);
						register s128 tmp __asm__("vf1");
						tmp = *(volatile s128 *)&work.delta;
						register float rate __asm__("$f1") = 1.0f / 60.0f;
						s128 vec;
						vec = tmp;
						register s128 unit __asm__("vf1") = work.ones;
						s128 bits;
						scale *= rate;
						FLOAT_BITS_ORDERED(bits, scale);
						register s128 norm __asm__("vf3") = vec;
						register s128 len __asm__("vf2");

						s128 acc;
						VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(len) : "j"(norm));
						acc = accSum2Free(len);
						len = accAddZSelfFree(len, unit, acc);
						unit = bits;
						work.lengths[0] = len;
						VU0_ASM("vrsqrt Q, %0x, %1x" : : "j"(unit), "j"(len));
						s32 nz;
						nz = vecBits(len);
						register s128 end __asm__("vf1");
						if (nz) {
							qWait();
							norm = vec;
							norm = qScale3(norm);
							end = norm;
						} else {
							norm = vecZero3();
							end = norm;
						}

						register float rmin __asm__("$f12") = 0.05f;
						s128 amount;
						amount = work.quarter;
						end = vecScale3(end, amount);
						register float rmax __asm__("$f13") = 0.15f;
						work.vel1.v = end;
						amount = vecLoad(work.fall);
						end = vecAddZFree(end, amount);
						work.vel0.v = norm;
						work.vel1.v = end;
						float size = MB_randRange(rmin, rmax);
						register s32 raw __asm__("$4");
						FLOAT_BITS_REG(raw, size);
						s32 mask = i & 7;
						register s64 high __asm__("$2") = (s64)raw << 32;
						s128 wide;
						MMI_OP("pcpyld %0, %1, $0" : "=r"(wide) : "r"(high));
						register s128 start __asm__("vf1") = work.vel0.v;
						s128 stop;
						stop = vecLoad(work.vel1.v);
						s128 w;
						w = wide;
						VU0_OP("vmove.w %0, %1" : "+j"(start) : "j"(w));
						register s128 packet __asm__("$4");
						VU0_ASM("qmfc2.ni %0,%1" : "=r"(packet) : "j"(start));
						register s128 upper __asm__("$3");
						upper = wordsJoinHigh(packet, packet);
						MMI_OP("prot3w %0, %1" : "=r"(wide) : "r"(upper));
						float x = vecLowFloatOrdered(wide);
						work.vel0.v = start;
						register s32 match __asm__("$4") = 7;
						register s32 twice __asm__("$6");
						FLOAT_BITS_ORDERED(twice, x + x);
						high = (s64)twice << 32;
						MMI_OP("pcpyld %0, %1, $0" : "=r"(wide) : "r"(high));
						start = wide;
						stop = vecCopyWFree(stop, start);
						work.vel1.v = stop;
						if (mask == match)
							time = MB_rand(10);
						register s32 flags __asm__("$2") = 0x10019;
						SpawnPart_002(*point, *p0, work.vel1, -1, 0xffffff, time + 5, time + 20, time + 10, flags);
					}
				}
				v->hitPoints = hp;
			}
		}
		break;
	case 13:
		v = GB_GetVehicleFromUID(vehicleUID);
		if (v && v->pMoby && !v->pMoby->subState) {
			v->pMoby->subState = 11;
			v->explodeTime = 180;
		}
		break;
	case 6: {
		tNW_Info *net = &g_nwInfo;
		if (net->SessionMaster) {
			v = GB_GetVehicleFromUID(vehicleUID);
			if (!v->pMoby->subState) {
				float surface = *(volatile float *)&HeroDeathHeight;
				register float bodyZ __asm__("$f1") = ((volatile vec4f *)&v->pMoby->pos)->z;
				s32 fell;
				register float bits __asm__("$2") = bodyZ < surface ? (
				                                                          {
					                                                          union {
						                                                          float f;
						                                                          s32 i;
					                                                          } u;
					                                                          u.i = 1;
					                                                          u.f;
				                                                          })
				                                                    : 0.f;
				fell = ({
					union {
						float f;
						s32 i;
					} u;
					u.f = bits;
					u.i;
				});
				s32 stamp;
				if ((u8)fell)
					stamp = net->NetFrameTime + kVehicleFallDeathSmokeTime;
				else
					stamp = net->NetFrameTime + kVehicleSmokeTime;
				GB_VehicleSendMessage(v, stamp, 7, -1);
			}
		}
		break;
	}
	case 7:
		v = GB_GetVehicleFromUID(vehicleUID);
		if (v && v->pMoby && !v->pMoby->subState) {
			v->pMoby->subState = 9;
			v->explodeTime = work.playerUID;
		}
		break;
	case 12:
		if (g_nwInfo.SessionMaster) {
			ClearLocalPlayersWithThisFlag(2, vehicleUID);
			v = GB_GetVehicleFromUID(vehicleUID);
			v->waitPassengerTime = 0;
		}
		break;
	case 11:
		if (g_nwInfo.SessionMaster) {
			ClearLocalPlayersWithThisFlag(1, vehicleUID);
			v = GB_GetVehicleFromUID(vehicleUID);
			v->waitDriverTime = 0;
		}
		break;
	case 0:
		if (hero && g_nwInfo.SessionMaster) {
			v = GB_GetVehicleFromUID(vehicleUID);
			if (v->waitDriverTime <= 0 && !v->pDriver) {
				v->waitDriverTime = 300;
				GB_VehicleSendMessage(v, work.playerUID, 9, hero->pNetPlayer->netClientIndex);
			}
		}
		break;
	case 9:
		if (hero->isLocal) {
			v = GB_GetVehicleFromUID(vehicleUID);
			if ((hero->vehicleState == 1 || hero->vehicleState == 4) && GB_VehicleCheckAllowDriver(v, hero))
				GB_VehicleSendMessage(v, work.playerUID, 2, -1);
			else
				GB_VehicleSendMessage(v, work.playerUID, 11, g_nwInfo.SessionMasterClientIndex);
		}
		break;
	case 1:
		if (hero && g_nwInfo.SessionMaster) {
			v = GB_GetVehicleFromUID(vehicleUID);
			if (v->waitPassengerTime <= 0 && !v->pPassenger) {
				v->waitPassengerTime = 300;
				GB_VehicleSendMessage(v, work.playerUID, 10, hero->pNetPlayer->netClientIndex);
			}
		}
		break;
	case 10:
		if (hero && hero->isLocal) {
			v = GB_GetVehicleFromUID(vehicleUID);
			if ((hero->vehicleState == 2 || hero->vehicleState == 3) && GB_VehicleCheckAllowPassenger(v, hero))
				GB_VehicleSendMessage(v, work.playerUID, 3, -1);
			else
				GB_VehicleSendMessage(v, work.playerUID, 12, g_nwInfo.SessionMasterClientIndex);
		}
		break;
	case 2:
		if (hero) {
			ClearLocalPlayersWithThisFlag(1, vehicleUID);
			v = GB_GetVehicleFromUID(vehicleUID);
			if (g_gameType == 1 && hero->isLocal && v && v->pInterface && v->pInterface->iSeatSwitchButton)
				Help_QueueMessageOnce(0x333e, 0x789, 2);
			v->waitDriverTime = 0;
			if (v && !v->pDriver) {
				if (hero == v->pPassenger) {
					GB_VehicleExitPassenger(v, hero, false, false);
					v->pCutSceneDriver = hero;
				}
				GB_VehicleAssignDriver(v, hero);
			}
		}
		break;
	case 3:
		if (hero) {
			ClearLocalPlayersWithThisFlag(2, vehicleUID);
			v = GB_GetVehicleFromUID(vehicleUID);
			if (v) {
				v->waitPassengerTime = 0;
				if (!v->pPassenger) {
					if (v->pDriver == hero) {
						if (hero->isLocal) {
							s32 slot = ((s32 (*)(Hero *))((void **)hero->__vtable)[19])(hero);
							Camera_SetFov(slot, 1.1100293f, 30, 3, 0.005f, 0.2f, 0.0f);
							v->comeToRestTime = 30;
							v->comeToRestStart.v = v->pMoby->pos.v;
							s128 diff = v->netUpdatedPos.v;
							s128 here = v->pMoby->pos.v;
							diff = vecSub3Free(diff, here);
							v->comeToRestTotal.v = diff;
							v->flags |= 2;
						}
						GB_VehicleExitDriver(v, hero, false, false);
						v->pCutScenePassenger = hero;
					}
					GB_VehicleAssignPassenger(v, hero);
				}
			}
		}
		break;
	case 4:
		v = GB_GetVehicleFromUID(vehicleUID);
		if (v)
			GB_VehicleExitDriver(v, hero, false, false);
		break;
	case 5:
		v = GB_GetVehicleFromUID(vehicleUID);
		if (v)
			GB_VehicleExitPassenger(v, hero, false, false);
		break;
	}
}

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

#include "../gameglobals.h"
#include "../mobyutil.h"
#include "../fastfunc.h"
struct initStruct8076 { // 0x80
	/* 0x00 */ vec4 pos;
	/* 0x10 */ vec4 pillarDir;
	/* 0x20 */ vec4 normal;
	/* 0x30 */ float gravity;
	/* 0x34 */ float pillarSpeed;
	/* 0x38 */ float scale;
	/* 0x3c */ short int sphereFireMax;
	/* 0x3e */ short int sphereFireMin;
	/* 0x40 */ short int partTimerMax;
	/* 0x42 */ short int partTimerMin;
	/* 0x44 */ short int sphereChunkMax;
	/* 0x46 */ short int sphereChunkMin;
	/* 0x48 */ short int sphereChunkTimerMax;
	/* 0x4a */ short int sphereChunkTimerMin;
	/* 0x4c */ float sphereChunkScalar;
	/* 0x50 */ float sphereRadius;
	/* 0x54 */ float damageHp;
	/* 0x58 */ float damageRadius;
	/* 0x5c */ int damageFlags;
	/* 0x60 */ int sphereFireColor;
	/* 0x64 */ int sphereChunkColor;
	/* 0x68 */ int pillarFireColor;
	/* 0x6c */ short int alphaBlendedSphereFreq;
	/* 0x6e */ short int alphaBlendedPillarFreq;
	/* 0x70 */ short int pillarSpawnWait;
	/* 0x74 */ float pillarFireDensity;
};
struct COLL_DAM_IN {
	/* 0x00 */ vec4 momentum;
	/* 0x10 */ MobyInstance *pMoby;
	/* 0x14 */ int damageFlags;
	/* 0x18 */ unsigned char damageClass;
	/* 0x19 */ unsigned char damageStrength;
	/* 0x1a */ unsigned short damageIndex;
	/* 0x1c */ float damageHp;
	/* 0x20 */ int flags;
	/* 0x24 */ float damageHeroHp;
	/* 0x28 */ int shotUID;
	/* 0x2c */ int pad[1];
};

extern s32 kGidObjectTypeMask,kGidObjectTypeShift,s_juggernautIndex;
extern _HeroSave HeroSave;
extern Hero *g_Hero[10];
extern COLL_DAM_OUT CollDamage[];
extern MobyInstance *CollMobyList[];
extern vec4 ZeroVec;
float D_220DA4 GAME_GP_DATA = 0,D_220DA8 GAME_GP_DATA = 0,D_220DB8 GAME_GP_DATA = 0,D_220DBC GAME_GP_DATA = 0,D_220DC0 GAME_GP_DATA = 0,D_220DC4 GAME_GP_DATA = 0,D_220DC8 GAME_GP_DATA = 0,D_220DCC GAME_GP_DATA = 0;
void GB_VehicleHandleDamage(VehicleBase*) __asm__("GB_VehicleHandleDamage");
void MB_UpdateReactionEffects(MobyInstance*) __asm__("MB_UpdateReactionEffects");
void MB_UpdateColorFlash(MobyInstance *, FlashVars *) __asm__("MB_UpdateColorFlash");
COLL_DAM_OUT *_MB_damage(MobyInstance*,s32,s32) __asm__("_MB_damage");
s32 WhoHitMe(Hero*,MobyInstance*,bool) __asm__("WhoHitMe");
void MB_ProcessDamage_2___dupe2(MobyInstance*,float*,float*,vec4*,char*,COLL_DAM_OUT*) __asm__("MB_ProcessDamage_2___dupe2");
bool GB_IsMobyAHero(MobyInstance*) __asm__("GB_IsMobyAHero");
Guber *GB_GetDamager(MobyInstance*) __asm__("GB_GetDamager");
bool IsGameInChallengeMode() __asm__("IsGameInChallengeMode");
void GUI_SetBoltMultiplier(s32,s32) __asm__("GUI_SetBoltMultiplier");
TargetVars *MB_getTargetVars(MobyInstance*) __asm__("MB_getTargetVars");
u32 fptoui(float) __asm__("fptoui");
LocalHero *GB_GetLocalHeroFromHero(Hero*) __asm__("GB_GetLocalHeroFromHero");
void actuator_dbgplaywave(s32,PAD*) __asm__("actuator_dbgplaywave");
void Death(Hero*,s32) __asm__("Death");
s128 VecLimitLen3(s128,float) __asm__("VecLimitLen3");
void MB_BlowCorn(moby*,s32,s128,float,float,float,float,u8,float,float,s32,bool,s32,s32,float,s32,s32,float,moby*,s32) __asm__("MB_BlowCorn");
void MB_BlowFlamingCorn(moby*,s32,s128,s32,s32,float,float,float,float,float,u8,float,float,s32,bool,moby*) __asm__("MB_BlowFlamingCorn");
moby* SpawnMoby_5025(s128,float,s32,s32,s32,s32,s32,s16,s16,s32,s32,s32,s32,s32,s32,float,float,float,s32,moby*,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,moby*,moby*,s128) __asm__("SpawnMoby_5025");
moby* SpawnMoby_8076(initStruct8076*,s32) __asm__("SpawnMoby_8076");
s128 MB_FindGravity(s128,s32) __asm__("MB_FindGravity");
float MB_randRange(float,float) __asm__("MB_randRange");
s32 CollMobysSphere_Fix(vec4*,float,s32,moby*,COLL_DAM_IN*) __asm__("CollMobysSphere_Fix");
void CollDamageMobyDirect(moby*, COLL_DAM_IN&) __asm__("CollDamageMobyDirect");
extern initStruct8076 defaultInit8076;
typedef float (*specialDamage)(moby*,COLL_DAM_OUT*,float);
typedef bool (*friendlyTeam)(Guber*,s32);
typedef s32 (*getSlot)(Hero*);
typedef bool (*allowDeath)(Hero*,s32);
typedef void (*changeState)(Hero*,s32,s32,s32,s32);
#define ALLOW(h,state) ((allowDeath)((void**)(h)->__vtable)[22])(h,state)
#define CHANGE(h,state,b) ((changeState)((void**)(h)->__vtable)[15])(h,state,b,0,b)
GAME_SECTION(GB_VehicleHandleDamage) void GB_VehicleHandleDamage(VehicleBase *v)
{
	vehicleInterface_t *iface = v->pInterface;
	register COLL_DAM_OUT *cdo __asm__("$19");
	struct damagePrefix {
		/* 0x00 */ char knockback;
		/* 0x10 */ volatile s128 len2;
		/* 0x20 */ volatile s128 len;
	};
	typedef char checkDamagePrefixSize[sizeof(damagePrefix) == 0x30 ? 1 : -1];
	struct damageWork {
		/* 0x00 */ damagePrefix prefix;
		/* 0x30 */ COLL_DAM_IN dam;
		/* 0x60 */ initStruct8076 usest;
		/* 0xe0 */ float hpDamage;
		/* 0xe4 */ float friendDamage;
		/* 0xf0 */ vec4 momentum;
		/* 0x100 */ volatile s128 unit;
	} work;
	MB_UpdateReactionEffects(v->pMoby);
	if (v->pSpawningEffect) {
		v->pMoby->collDamage = 0xff;
		MB_UpdateColorFlash(v->pMoby,0);
		return;
	}
	if (g_gameType == 1) {
		moby *p=v->pMoby;
		cdo=p->collDamage!=0xff && CollDamage[p->collDamage].pMoby==p ? _MB_damage(p,0xfffffff,0) : 0;
	} else {
		moby *p=v->pMoby;
		if(p->collDamage==0xff || CollDamage[p->collDamage].pMoby!=p) cdo=0; else cdo=_MB_damage(p,1,0);
	}
	if (cdo && cdo->pDamager && ((v->pDriver && !WhoHitMe(v->pDriver,cdo->pDamager,false)) ||
		(v->pPassenger && !WhoHitMe(v->pPassenger,cdo->pDamager,false)))) {
		v->pMoby->collDamage=0xff;
		return;
	}
	MB_ProcessDamage_2___dupe2(v->pMoby,&work.hpDamage,&work.friendDamage,&work.momentum,&work.prefix.knockback,cdo);
	if (work.hpDamage!=0.0f && ((!v->pDriver && !v->pPassenger && g_nwInfo.SessionMaster) ||
			(v->pDriver && v->pDriver->isLocal) || (v->pPassenger && v->pPassenger->isLocal))) {
		if (cdo->damageStrength>=3 && (!cdo->pDamager || cdo->pDamager->oClass!=0x15a5)) work.hpDamage*=2.5f;
		if (iface->HandleSpecialDamageRules)
			work.hpDamage=((specialDamage)iface->HandleSpecialDamageRules)(v->pMoby,cdo,work.hpDamage);
		else if (g_gameType!=1) {
			if(cdo->pDamager) {
				for (moby *shooter=cdo->pDamager;shooter;shooter=shooter->pParent)
					if (GB_IsMobyAHero(shooter) || shooter->oClass==0x268b) {
						work.hpDamage=0.0f;
						break;
					}
			}
		} else if (cdo->pDamager) {
			Guber *obj=GB_GetDamager(cdo->pDamager);
			if(obj && ((friendlyTeam)((void**)obj->__vtable)[7])(obj,v->teamNum)) {
				if(g_gameType!=1 || ((obj->UID & kGidObjectTypeMask)>>kGidObjectTypeShift)!=0 || ((Hero*)obj)->mpIndex!=s_juggernautIndex) work.hpDamage=0.0f;
			}
		}
		if (work.hpDamage>0.0f) {
			float newHP=v->hitPoints-work.hpDamage;
			if (v->pDriver) WhoHitMe(v->pDriver,cdo->pDamager,false);
			if (v->pPassenger) WhoHitMe(v->pPassenger,cdo->pDamager,false);
			if ((v->pDriver || v->pPassenger) && g_gameType==0 && IsGameInChallengeMode()) {
				HeroSave.boltMultLevel=0;
				HeroSave.boltMultSubLevel=0;
				u32 cursor = (u32)g_Hero;
				s32 count = 9;
				Hero *h = g_Hero[0];
				do {
					cursor += sizeof(Hero *);
					if (h) GUI_SetBoltMultiplier(((getSlot)((void **)h->__vtable)[19])(h), HeroSave.boltMultLevel + 1);
					// The retail delay slot also reads the first word of ObjectList
					// after the last hero. That word is discarded on loop exit.
					__builtin_memcpy(&h, (const u32 *)cursor, sizeof(h));
				} while (--count >= 0);
			}
			MB_getTargetVars(v->pMoby)->invincTimer=47;
			v->iLastDamageTime=g_nwInfo.NetFrameTime;
			GB_VehicleSendMessage(v,fptoui(newHP),14,-1);
			if(cdo->pDamager && v->pMoby->oClass==0x2054 && v->pDriver) {
				register s128 one __asm__("vf2");
				one = vecOneFree();
				float loss = work.hpDamage * D_220DC4;
				float factor = 1.0f - loss;
				float slow = (factor <? D_220DC8) >? D_220DCC;
				s128 vel = v->vel.v;
				float dt = 1.0f / 60.0f;
				s128 scale;
				register s32 bits __asm__("$3");
				FLOAT_BITS_REG(bits,slow);register s32 slowCopy __asm__("$2")=bits;
				VU0_ASM("qmtc2.ni %1,%0":"=j"(scale):"r"(slowCopy));
				vel = vecScale3(vel, scale);
				VU0_ASM("sqc2 %1,%0":"=m"(v->vel.v):"j"(vel));
				float rawPush = work.hpDamage * D_220DB8;
				float maxPush = D_220DC0;
				register float minPush __asm__("$f0") = D_220DBC;
				float change = rawPush * dt;
				s128 dir = v->pMoby->pos.v;
				vel=cdo->pDamager->pos.v;
				dir=vecSub3Free(dir,vel);
				VU0_OP("vmove.xyzw %0,%1":"=j"(scale):"j"(dir));
				vel = vecSquare(scale);
				float capped = change <? maxPush;
				VU0_ASM("vadday.x ACC,%0,%0y": :"j"(vel));
				float push = capped >? minPush;
				VU0_ASM("vmaddz.x %0,%0,%1z":"+j"(one):"j"(vel));
				s32 value;
				FLOAT_BITS_REG(value, push);
				s64 len;
				VU0_ASM("qmfc2.ni %0,%1":"=r"(len):"j"(one));
				vel = vecFromBits(value);
				work.prefix.len2=one;
				qRsqrt(vel, one);
				if ((s64)len) {
					scale = qWaitScale3(dir);
				} else {
					scale = vecZero3();
				}
				register float lower __asm__("$2") = -10.0f / 60.0f;
				register float upper __asm__("$3") = 1.0f / 60.0f;
				VU0_ASM("qmtc2.ni %1,%0":"=j"(vel):"r"(lower));
				VU0_ASM("vmaxx.z %0,%0,%1x":"+j"(scale):"j"(vel));
				VU0_ASM("qmtc2.ni %1,%0":"=j"(one):"r"(upper));
				vel=v->vel.v;
				VU0_ASM("vminix.z %0,%0,%1x":"+j"(scale):"j"(one));
				vel = vecAdd3(vel, scale);
				v->vel.v=vel;
			}
		}
	}
	if(v->hitPoints<0.0f) v->hitPoints=0.0f;
	if(v->hitPoints<=0.0f && v->pMoby->subState!=9 && v->pMoby->subState!=11 && v->pMoby->subState!=10)
		GB_VehicleSendMessage(v,0xffffffff,6,g_nwInfo.SessionMasterClientIndex);
	else {
		register u8 fallen __asm__("$4")=0;if (v->hitPoints>0.0f) {
register moby *p __asm__("$3")=v->pMoby;
register float death __asm__("$f0")=HeroDeathHeight;
			float height = ((vec4f *)&p->pos)->z;
if(height<death) {
s32 state=p->subState;
if(state!=7) if(state!=8) if(state!=9) if(state!=10) {register s32 valid __asm__("$2")=state!=11;fallen=valid;}}}
register s32 test __asm__("$2")=(u8)fallen; if(test) {
			v->hitPoints=0.0f;
			GB_VehicleSendMessage(v,0xffffffff,6,g_nwInfo.SessionMasterClientIndex);
		}
	}
	v->pMoby->collDamage=0xff;
	if((v->pMoby->subState==9 && g_nwInfo.NetFrameTime>=v->explodeTime) ||
		(v->pMoby->subState==11 && v->explodeTime<=0)) {
		v->pMoby->collData=0;
		v->pMoby->modeBits|=0x41;
		v->flags&=~0x300;
		Hero *driver=v->pDriver;
		if(driver) {
			LocalHero *local=GB_GetLocalHeroFromHero(driver);
			if(local) {
				v->justExited=local->slot+1;
				actuator_dbgplaywave(28,driver->pPad);
			}
			if(v->flags&0x4800000) {
				if(v->pMoby->subState==11) {
					if(ALLOW(driver,148)) CHANGE(driver,148,0);
					else CHANGE(driver,118,0);
					driver->invisible=2;
					GB_VehicleExitDriver(v,driver,false,false);
					if(ALLOW(driver,148)) Death(driver,0);
					else CHANGE(driver,118,0);
					driver->invisible=2;
				} else {
					GB_VehicleExitDriver(v,driver,false,false);
					if(ALLOW(driver,57)) CHANGE(driver,57,1);
				}
			} else {
				driver->pMoby->collData=0;
				driver->invisible=1;
			}
			driver->lastVehicleMoby=v->pMoby;
			driver->iLastVehicleOffTime=(volatile int&)worldUpdateTime;
			driver->timers.lastVehicleTimer=60;
		}
		if(v->pPassenger) {
			LocalHero *local=GB_GetLocalHeroFromHero(v->pPassenger);
			if(local) {
				v->justExited=local->slot+1;
				actuator_dbgplaywave(28,v->pPassenger->pPad);
			}
			if(v->flags&0x4000000) {
				if(ALLOW(v->pPassenger,57)) CHANGE(v->pPassenger,57,1);
				else CHANGE(v->pPassenger,118,0);
			} else {
				v->pPassenger->pMoby->collData=0;
				v->pPassenger->invisible=1;
			}
			v->pPassenger->lastVehicleMoby=v->pMoby;
			v->pPassenger->iLastVehicleOffTime=(volatile int&)worldUpdateTime;
			v->pPassenger->timers.lastVehicleTimer=60;
		}
		MB_EndColorFlash(v->pMoby,0);
		s128 external = VecLimitLen3(v->vel.v, 5.0f / 60.0f);
		if(v->pMoby->subState==11)
			MB_BlowCorn(v->pMoby,0x3ff,external,1,1.5f,0.5f,0.75f,-1,1,-1,180,false,0,35,1,0,3,1,0,0);
		else {
			float scale;
			switch(v->vehicleType) {
			case 1: scale=1.25f; break;
			case 5: scale=1.5f; break;
			case 2: case 6: scale=0.75f; break;
			case 0: case 3: case 4: default: scale=1.0f;
			}
			s32 colorCenterCore2 = 0x63f7;
			s32 colorMoonRockGlow = 0x20ff;
			register vec4 *zeroVector __asm__("$5") = &ZeroVec;
			MobyInstance *vehicleMoby = v->pMoby;
			s128 position = vehicleMoby->pos.v;
			s32 colorMoonRock = 0x407fff;
			s32 colorCenterCore1 = 0x388ef7;
			float lightRadius = 10.0f;
			s32 colorMoltenRock = 0x3064ff;
			s128 externalVel = zeroVector->v;
			register s32 colorCloud __asm__("$2") = 0x7f60a0ff;
			register s32 numMoltenRock __asm__("$8") = 20;
			SpawnMoby_5025(position, scale, 1, 25, 20, numMoltenRock, 20, 45, 2, 0, 0, 0, 0, 1, 0, lightRadius, 0, 0, 0, 0,
				colorCenterCore1, colorCenterCore2, colorMoonRock, colorMoonRockGlow, 0x8fff, colorMoltenRock, colorCloud,
				0x280000ff, colorMoltenRock, 0, 0, 0, externalVel);
			register initStruct8076 *usest __asm__("$19")=&work.usest;
			if(g_gameType==1) {
				register float scaled __asm__("$f0") = scale * 4.0f;
				float exitRadius = iface->fPlayerExitRadius;
				float extra = D_220DA8;
				float minRadius = exitRadius + extra;
				float damageRadius = scaled + extra;
				register float radius __asm__("$f20") = damageRadius >? minRadius;
				work.dam.flags=1;
				work.dam.damageClass=2;
				work.dam.damageStrength=3;
				s32 flags = 0x81801;
				work.dam.damageFlags = flags;
				work.dam.pMoby=v->pMoby;
				work.dam.damageIndex=v->pMoby->oClass;
				register int hits __asm__("$5") = CollMobysSphere_Fix(&v->pMoby->pos, radius, 9, v->pMoby, 0);
				if (hits > 0) {
					register s128 unit __asm__("vf3");
					unit = vecOneFree();
					work.unit=unit;
					MobyInstance **hit = CollMobyList;
					int remaining = hits;
					do {
						s128 one = v->pMoby->pos.v;
						s128 diff = (*hit)->pos.v;
						s128 sq;
						VU0_ASM("vsub.xyz %0,%0,%1":"+j"(diff):"j"(one));
						sq = vecSquare(diff);
						one=work.unit;
						VU0_ASM("vadday.x ACC,%0,%0y": :"j"(sq));
						VU0_ASM("vmaddz.x %0,%1,%0z":"+j"(sq):"j"(one));
						qSqrt(sq);
						work.prefix.len2=sq;
						sq = qWaitRead();
						work.prefix.len=sq;
						s128 raw;
						raw=vecToGpr(sq);
						float dist=vecLowFloatOrdered(raw);
						float start=iface->fPlayerExitRadius;
						if(dist<=start) work.dam.damageHp=D_220DA4;
						else work.dam.damageHp=((((dist-start)/(radius-start))*D_220DA4) <? D_220DA4) >? 1.0f;
						float factor=1.5f/dist;
						register s128 w __asm__("$3");
						MMI_ASM("lui $4,0x45af\n\tori $4,$4,0xdf66\n\tdsll32 %0,$4,0":"=r"(w): :"$4");
						sq = diff;
						MMI_ASM("pcpyld %0,%1,$0" : "=r"(w) : "r"(w));
						diff = vecFromBits(w);
						// Keep the damage address in the call argument register inside the loop.
						register damagePrefix *prefix __asm__("$5") = &work.prefix;
						++prefix;
						--remaining;
						register s32 f __asm__("$4");
						FLOAT_BITS_ORDERED(f, factor);
						register s32 factorBits __asm__("$2") = f;
						VU0_OP("qmtc2.ni %1,%0" : "=j"(one) : "r"(factorBits));
						MobyInstance *target = *hit;
						sq = vecScale3Free(sq, one);
						(volatile s128 &)work.dam.momentum.v = sq;
						VU0_OP("vmove.w %0,%1" : "+j"(sq) : "j"(diff));
						work.dam.momentum.v = sq;
						CollDamageMobyDirect(target, *(COLL_DAM_IN *)prefix);
						++hit;
					} while (remaining);
				}
			}
			s128 up=MB_FindGravity(v->pMoby->pos.v,1);
			*usest=defaultInit8076;
			work.usest.scale=scale*MB_randRange(1.2f,2.0f);
			register s32 t6 __asm__("$6")=2;work.usest.pillarSpawnWait=t6;
			register s32 t7 __asm__("$7")=40;work.usest.sphereChunkTimerMax=t7;
			register s32 t8 __asm__("$8")=10;work.usest.sphereFireMin=t8;
			register s32 t9 __asm__("$9")=15;work.usest.sphereChunkTimerMin=t9;
			work.usest.sphereFireMax=t9;
			work.usest.pillarSpeed=4.0f;
			work.usest.normal.v=up;
			work.usest.gravity=10.0f;
			work.usest.partTimerMin=35;
			work.usest.sphereChunkScalar=0.45f;
			work.usest.sphereRadius=2.0f;
			work.usest.pillarFireDensity=3.0f;
			work.usest.partTimerMax=45;
			work.usest.pos=v->pMoby->pos;
			SpawnMoby_8076(usest,5);
			MB_BlowFlamingCorn(v->pMoby,0x3ff,external,1,35,-1,3,6,5,15,-1,-1,-1,180,false,0);
		}
		v->bDoPostSinkingCameraRaise=v->pMoby->subState==11;
		v->pMoby->subState=10;
		v->pMoby->stateTimer=0;
		v->iLastExplodedTime=(volatile int&)worldUpdateTime;
	}
}
#undef ALLOW
#undef CHANGE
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
		u32 flags = v->flags;
		if (flags & 0x400) {
			if ((flags & 0x100) && hero->mpTeam != 0) return false;
			u32 bit = flags & 0x200;
			if (bit && hero->mpTeam != 1) return false;
		}
	}

	vehicleInterface_t *api = v->pInterface;
	float ground = api->GetExitGroundHeight ?
		((float (*)(MobyInstance *))api->GetExitGroundHeight)(v->pMoby) : ((vec4f *)&v->pMoby->pos)->z;
	s128 pos = hero->pos.v;
	s128 hi;
	hi = wordsZFirstFree(pos);
	float z = vecLowFloat(hi);
	register s128 delta __asm__("vf2") = pos;
	register u8 invalid __asm__("$4") = 0;
	if (z < ground - 2.5f || z > ground + 3.0f) invalid = 1;
	register s32 outside __asm__("$2") = (u8)invalid;
	if (outside) return false;

	register MobyInstance *vehicle __asm__("$4") = v->pMoby;
	s128 d = vehicle->pos.v;
	delta = vecSub3Free(delta, d);
	d = vecSquareFree(delta);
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
			u32 bit = flags & 0x200;
			if (bit && hero->mpTeam != 1) return false;
		}
	}

	vehicleInterface_t *api = v->pInterface;
	float ground = api->GetExitGroundHeight ?
		((float (*)(MobyInstance *))api->GetExitGroundHeight)(v->pMoby) : ((vec4f *)&v->pMoby->pos)->z;
	s128 pos = hero->pos.v;
	s128 hi;
	hi = wordsZFirstFree(pos);
	float z = vecLowFloat(hi);
	register s128 delta __asm__("vf1") = pos;
	register u8 invalid __asm__("$4") = 0;
	if (z < ground - 2.5f || z > ground + 3.0f) invalid = 1;
	register s32 outside __asm__("$2") = (u8)invalid;
	if (outside) return false;

	register MobyInstance *vehicle __asm__("$4") = v->pMoby;
	s128 d = vehicle->pos.v;
	delta = vecSub3Free(delta, d);
	delta = vecSquareFree(delta);
	delta = vecSum2Free(delta);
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

			s128 vec = v->pMoby->pos.v;
			s128 pos = mate->pos.v;
			vec = vecSub3(vec, pos);
			vec = vecSquareSelf(vec);
			s128 one;
			one = vecOneFree();
			vec = vecSum3SelfFree(vec, one);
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
	bool result = false;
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
