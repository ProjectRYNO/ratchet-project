// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mobyfunc.h"

typedef struct update6295 {
	/* 0x00 */ float damage;
	/* 0x04 */ moby *pTarget;
	/* 0x08 */ short timeLeft;
	/* 0x0a */ short weaponSource;
	/* 0x0c */ int soundTimer;
	/* 0x10 */ vec4 vel;
} update6295_t;

extern int worldUpdateTime __asm__("worldUpdateTime");
int M6295_TotalActiveCount __asm__("M6295_TotalActiveCount") GAME_GP_DATA = 0;
int M6295_LastSpawnFrame __asm__("M6295_LastSpawnFrame") GAME_GP_DATA = 0;

extern "C" moby *CreateMoby(int, int);

template<int depth> static inline moby *volleyOwner(moby *m)
{
	return m->pParent ? volleyOwner<depth - 1>(m->pParent) : m;
}

template<> inline moby *volleyOwner<0>(moby *m)
{
	return m;
}

extern "C" GAME_SECTION(SpawnMoby_6295) moby *SpawnMoby_6295(moby *pParent, vec4 vel, float damage, int damageFlags, int lifetime, moby *pTarget, int weaponSource)
{
	int previous = M6295_LastSpawnFrame;
	if (worldUpdateTime < previous)
		M6295_TotalActiveCount = 0;
	moby *pMoby = CreateMoby(6295, sizeof(update6295_t));
	if (pMoby) {
		float scale = pMoby->pClass->gScale * 0.5f;
		pMoby->collData = 0;
		pMoby->updateDist = pMoby->drawDist = 0xff;
		update6295_t *pVar = (update6295_t *)pMoby->pVar;
		pMoby->scale = scale;
		// Addressed stores keep SN GCC from hoisting the global counter reads.
		*&(pMoby->pParent) = volleyOwner<8>(pParent);
		pMoby->state = 0;
		pMoby->pos = pParent->pos;
		*&(pVar->pTarget) = pTarget;
		*&(pVar->vel.v) = vel.v;
		*&(pVar->damage) = damage;
		*&(pVar->timeLeft) = lifetime;
		*&(pVar->weaponSource) = weaponSource;
		pVar->soundTimer = 0;
		int count = M6295_TotalActiveCount;
		int time = worldUpdateTime;
		int next = count + 1;
		M6295_LastSpawnFrame = time;
		M6295_TotalActiveCount = next;
	}
	return pMoby;
}

#include "mathutil.h"
#include "mathfunc_inline.h"

extern MathUtilities MU __asm__("D_222010");
extern moby *CollMobyList[] __asm__("CollMobyList");
extern "C" {
void *memset(void *, int, unsigned int);
int CollMobysSphere_Fix(vec4 &, float, int, moby *, void *);
TargetVars *MB_getTargetVars(moby *);
float MB_randRange(float, float);
float MB_randRot();
float FastArcTan(float, float);
int MB_randRangeInt(int, int);
}

extern "C" GAME_SECTION(SpawnMoby_6295s) void SpawnMoby_6295s(moby *pParent, int count, vec4 rootVel, float randSpeed, float damage, int damageFlags, int lifeTimeMin, int lifeTimeMax, int weaponSource)
{
	moby *pTargets[8];
	int shotArgs[2];
	shotArgs[0] = damageFlags;
	shotArgs[1] = lifeTimeMin;
	if (M6295_TotalActiveCount > 20)
		count = 0;
	else if (M6295_TotalActiveCount > 10) {
		if (count > 4)
			count = 4;
	} else if (M6295_TotalActiveCount > 4) {
		if (count > 5)
			count = 5;
	}
	register float speed __asm__("$f23") = 0.116666675f;
	memset(pTargets, 0, sizeof(pTargets));
	int targetIndex = 0;
	int numHit = CollMobysSphere_Fix(pParent->pos, 20.0f, 1, pParent, 0);
	for (int i = 0; i < numHit && targetIndex < 8; i++) {
		if (CollMobyList[i]) {
			TargetVars *tVars = MB_getTargetVars(CollMobyList[i]);
			if (tVars && (tVars->bogeyType & 0x38))
				pTargets[targetIndex++] = CollMobyList[i];
		}
	}

	targetIndex = 0;
	if (count > 0) do {
		moby *pTarget = 0;
		if (targetIndex < 8)
			pTarget = pTargets[targetIndex];
		targetIndex++;

		s128 vel;
		if (!pTarget) {
			float magnitude = MB_randRange(speed * 0.5f, 0.116666675f);
			vel = MU.GetVectorCircle(magnitude, MB_randRot());
		} else {
			s128 to = pTarget->pos.v;
			s128 from = pParent->pos.v;
			float dx = vecXFloat(to) - vecXFloat(from);
			float dy = vecYFloat(to) - vecYFloat(from);
			vel = MU.GetVectorCircle(0.116666675f, FastArcTan(dx, dy));
		}
		count--;
		float z = MB_randRange(0.13333334f, 0.20000002f);
		VU0_OP("vaddx.z %0, vf0, %1x" : "+j"(vel) : "j"(wordsFromFloat(z)));
		int lifetime = MB_randRangeInt(shotArgs[1], lifeTimeMax);
		vel = vecAdd3Free(vel, rootVel.v);
		vec4 velocity;
		velocity.v = vecToGprFree(vel);
		SpawnMoby_6295(pParent, velocity, damage, shotArgs[0], lifetime, pTarget, weaponSource);
	} while (count);
}

#include "move.h"
#include "sound.h"
#include "guber/Hero.h"
#include "gameglobals.h"
#include "pad.h"
#include "guber/GuberEvent.h"

#include "moby3709.h"

extern "C" {
extern Hero *g_Hero[10];
extern float HeroDeathHeight;
extern COLL_DAM_OUT CollDamage[];
extern int g_gameType GAME_GP_DATA;
float M4269_IDEAL_THRUST_SPEED __asm__("D_21E858") GAME_GP_DATA = 3.0f;
float M4269_WALK_ACCEL_MULTIPLIER __asm__("D_21E85C") GAME_GP_DATA = 0.25f;
void M3709_SpawnPoofEffect(moby *, bool);
void M3709_LayEgg(moby *);
void M3709_SheepDeath(moby *);
void M3709_DuckDeath(moby *);
void M3709_PigDeath(moby *);
void M3709_PigFlames(moby *);
s32 FastDecTimer(s32 &);
s32 FastDecTimer___dupe3(u16 *);
SoundData *sound_GetChannelFromHandle(s16);
void FPSCam_Reset(FpsCamVars &, vec4 &, float, float);
void DeleteMoby(moby *);
s32 MB_rand(s32);
s32 MB_randRangeInt(s32, s32);
float MB_randRot(void);
void MB_setState(moby *, s32, s32);
void MB_RegisterLameShadow(moby *, float, float);
COLL_DAM_OUT *_MB_damage(moby *, s32, s32);
float Lerp___dupe2(float, float, float);
MoveVars_V2 *MB_GetMoveVars_2(moby *);
TargetVars *MB_getTargetVars(moby *);
void MB_StartColorFlash(moby *, s32, s32, FlashVars *);
void MB_UpdateColorFlash(moby *, s32);
moby *MB_getTarget(vec4, float, float, float, float, s32);
s32 MB_Move_2___dupe2(moby *, s128, float);
s32 MB_Stand_2(moby *);
s32 MB_Action_2(moby *, s32, void (*)(moby *, int), s32, s32, float, s32);
s32 MB_StopAction_2(moby *, s32, s32);
void MB_ProcessDamage_2(moby *, float &, COLL_DAM_OUT *);
s32 MB_GetMoveAction(moby *);
void MB_HandleDeath(moby *, s32, s32);
s32 MB_MoveSystemUpdate(moby *);
s32 MB_GetMoveElevation(moby *);
void GUI_SetHudPanelVisibility(s32, s32, s32);
void sound_Kill(s32);
s16 sound_MobyPlay(u32, u32, moby *);
bool GB_IsMobyAHero(moby *);
void GetIdealThrustFromPad(Hero *, float, s32);
void Turn(Hero *, float, float, float, s32);
void ThrustModeAccel(Hero *, float, float);
void ThrustToMotion(Hero *, float);
void GetGroundInfo(Hero *, s32);
}

/* True the first time a state runs. */
static inline s32 morphEntered(moby *pMoby)
{
	if ((pMoby->triggers ^ 1) & 1) {
		pMoby->triggers |= 1;
		return 1;
	}
	return 0;
}

/* Retail preloads the next word in the loop branch delay slot. The final
 * read is the first word of ObjectList at 0x003367e0 and is discarded. */
static inline Hero *morphReadSlot(s32 index)
{
	return (Hero *)*(u32 *)((u32)g_Hero + index * sizeof(Hero *));
}

static inline s32 morphPlaying(moby *pMoby, s16 handle)
{
	s32 on = 0;
	SoundData *sound = sound_GetChannelFromHandle(handle);

	if (sound != 0) {
		if (pMoby == sound->pMoby) {
			on = sound->status != 0;
		}
	}
	return on;
}

static inline COLL_DAM_OUT *morphFindHit(moby *pMoby)
{
	if (pMoby->collDamage == 0xff || CollDamage[pMoby->collDamage].pMoby != pMoby) {
		return 0;
	}
	return _MB_damage(pMoby, 0x400c00, 0);
}

static inline s32 morphStranded(Hero *pHero, float z, float height)
{
	s32 out = 0;

	if (z < height && pHero->ground.dist > 2.0f) {
		out = !pHero->inBaseHack;
	}
	return out;
}

static inline void morphSendTime(guberEvent_t *message, update3709_t *pVar)
{
	u8 value;

	value = 0xff;
	write(message, (char *)&value, 1);
	value = pVar->lifetime;
	write(message, (char *)&value, 1);
}

static inline s32 morphNearFloor(float z, float floor, float margin)
{
	s32 out = z - margin <= floor;

	return out;
}

static inline float morphLength(s128 v)
{
	s128 saved[2];
	s128 sq = vecSquareFree(v);
	s128 sum = vecSum3Free(vecOneFree(), sq);
	return vecXFloatVu(vecSqrtXSaved(sum, saved));
}

static inline float morphGroundSquared(s128 v)
{
	s128 saved[1];
	saved[0] = vecSumXyNew(vecSquareFree(v));
	return vecXFloatVu(saved[0]);
}

static inline float morphLengthSquared(s128 v)
{
	s128 saved[1];
	saved[0] = vecSum3Free(vecOneFree(), vecSquareFree(v));
	return vecXFloatVu(saved[0]);
}

static inline s128 morphResize(s128 v, float length)
{
	s128 saved[1];
	s128 scale = vecFromBitsFree(floatBits(length));
	s128 r = v;
	s128 sq = vecSquareFree(r), sum;
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(vecOneFree()), "j"(sq), "l"(acc));
	s32 state;
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : :  "h"(state));
		r = qScale3Free(v);
	} else {
		r = vecClear3Free(r);
	}
	return r;
}

static inline void morphAim(s128 *out, float angle, float length)
{
	register s32 f __asm__("$4") = floatBits(angle);
	register s128 arg __asm__("vf15");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(arg) : "r"(f));
	register s128 zw __asm__("$3");
	s32 hi;
	register s32 lo __asm__("$2");
	WORDS_CONST_PAIR(zw, lo, hi, 0, 0);
	register s128 pair __asm__("$4");
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(pair), "+j"(arg) : "i"(VU0_SIN_COS));

	float sc[2];
	sc[0] = vecLowFloat(pair);
	sc[1] = vecLowFloat(wordsYzxFree(pair));
	float a = sc[0] * length;
	float b = sc[1] * length;
	s128 xy = floatsJoinXy(b, a);
	*out = vecCopyXyzFree(*out, WORDS_JOIN_XY_ZW(xy, zw));
}

extern "C" void UpdateMoby_3709(moby *) __asm__("FUN_0042bd60");
/* Not byte-exact yet: 21 instruction words differ (argument scheduling and register allocation). */
extern "C" GAME_SECTION(FUN_0042bd60)
void UpdateMoby_3709(moby *pMoby)
{
	update3709_t *pVar;
	Hero *pHero;
	SoundData *sound;

	float height;
	float z;
	float line;
	s32 i;

	pVar = (update3709_t *)pMoby->pVar;
	pHero = 0;
	if (pVar->formerPlayerIdx >= 0) {
		pHero = g_Hero[pVar->formerPlayerIdx];
	}
	if (pVar->death > 0) {
		FUN_0042eb18(pMoby, pVar->death == 2, pVar->death == 3);
		return;
	}
	if (pHero != 0 && pMoby->state != 0x11) {
		MoveVars_V2 *pMoveVars;

		if (pHero->isLocal) {
			GUI_SetHudPanelVisibility(((int (**)(Hero *))pHero->__vtable)[19](pHero), 1, 0);
			if ((worldUpdateTime & 0xf) == (((s32)pMoby >> 8) & 0xf) && pVar->lifetime > 180) {
				s32 kind = 5;

				switch (pMoby->oClass) {
				case 0x2692:
					kind = 8;
					break;
				case 0x1bc3:
					kind = 7;
					break;
				case 0x10e:
					kind = 9;
					break;
				case 0xe7d:
					kind = 5;
					break;
				}
				if (!FindEvent((Guber *)pHero, 5, 0) && !FindEvent((Guber *)pHero, 7, 0) && !FindEvent((Guber *)pHero, 8, 0)
					&& !FindEvent((Guber *)pHero, 9, 0)) {
					guberEvent_t *message = CreateEvent((Guber *)pHero, kind, 0, 0);

					morphSendTime(message, pVar);
				}
			}
		}
		GetIdealThrustFromPad(pHero, M4269_IDEAL_THRUST_SPEED * 0.016666668f, 0);
		Turn(pHero, 0.05f, 0.25f, 0.116355293f, 0);
		ThrustModeAccel(pHero, M4269_WALK_ACCEL_MULTIPLIER * 0.010277778f, M4269_WALK_ACCEL_MULTIPLIER * 0.008333334f);
		ThrustToMotion(pHero, 99999.0f);
		pMoveVars = MB_GetMoveVars_2(pMoby);
		if (pMoveVars != 0) {
			pMoveVars->flags = 0;
			pMoveVars->bodyFacing = pHero->rot.z;
		}
		pHero->pos.v = pMoby->pos.v;
		GetGroundInfo(pHero, 1);
		if (pHero->hitPoints <= 0.0f || (line = HeroDeathHeight, z = ((vec4f *)&pHero->pos)->z, (u8)morphStranded(pHero, z, line))) {
			MB_setState(pMoby, 4, -1);
		} else {
			MB_setState(pMoby, 0x10, -1);
		}
	}
	if ((((u8)pMoby->modeBits ^ 1) & 1) && pMoby->state != 4 && pMoby->state != 0x11) {
		COLL_DAM_OUT *hit;
		float damage;

		if (pMoby->oClass == 0x2692 && pHero == 0) {
			moby *target = pVar->pTargetMoby = MB_getTarget(pMoby->pos, 1.5707964f, 7.5f, -1.0f, -1.0f, 0);
			if (target != 0 && target->pClass != 0 && target->pClass->type == 5 && (target->modeBits & 0x1000)) {
				MB_setState(pMoby, 10, -1);
			}
		}
		if (pMoby->oClass == 0xe7d && pHero == 0) {
			moby *target = pVar->pTargetMoby = MB_getTarget(pMoby->pos, 1.5707964f, 7.5f, -1.0f, -1.0f, 0);
			if (target != 0 && target->pClass != 0 && target->pClass->type == 5 && (target->modeBits & 0x1000)) {
				MB_setState(pMoby, 15, -1);
			}
		}
		if (pVar->mVars.groundHotspot >= 0 && ((pVar->mVars.avoidHotspots >> pVar->mVars.groundHotspot) & 1)) {
			u8 low;

			height = 0.1f;
			z = pVar->mVars.groundZ;
			low = morphNearFloor(((vec4f *)&pMoby->pos)->z, z, height);

			if (low) {
				MB_setState(pMoby, 4, -1);
			}
		}
		if (FastDecTimer(pVar->lifetime)) {
			if (pHero != 0) {
				MB_setState(pMoby, 5, -1);
			} else {
				MB_setState(pMoby, 4, -1);
			}
		} else if (pVar->lifetime <= 180) {
			if (!morphPlaying(pMoby, pVar->iSoundLoopHandle)) {
				switch (pMoby->oClass) {
				case 0xe7d:
					pVar->iSoundLoopHandle = sound_MobyPlay(3, 4, pMoby);
					break;
				case 0x1bc3:
					pVar->iSoundLoopHandle = sound_MobyPlay(2, 4, pMoby);
					break;
				case 0x10e:
					pVar->iSoundLoopHandle = sound_MobyPlay(7, 4, pMoby);
					break;
				case 0x2692:
					pVar->iSoundLoopHandle = sound_MobyPlay(6, 4, pMoby);
					break;
				}
			}
			MB_StartColorFlash(pMoby, 3, 0x80008080, 0);
		}
		hit = morphFindHit(pMoby);
		damage = 0.0f;
		if (pHero != 0) {
			MB_ProcessDamage_2(pHero->pMoby, damage, hit);
		} else {
			MB_ProcessDamage_2(pMoby, damage, hit);
			if (pVar->tVars.invincTimer > 0) {
				damage = 0.0f;
			}
		}
		if (hit != 0 && damage > 0.0f) {
			if (pHero != 0) {
				if (pHero->timers.postHitInvinc != 0) {
					damage = 0.0f;
				} else if (hit->damageFlags & 0x400) {
					damage = 0.0f;
				} else {
					pHero->hitPoints = 0.0f;
					pVar->tVars.hitPoints = 0.0f;
				}
			} else {
				TargetVars *target;

				pVar->tVars.hitPoints -= damage;
				MB_StartColorFlash(pMoby, 1, 0, 0);
				target = MB_getTargetVars(pVar->pMorphed);
				if (target != 0) {
					target->hitPoints = pVar->tVars.hitPoints;
					target->damageCounter = 1;
					target->mobyThatHurtMeLast = hit->pDamager;
					target->weaponThatHurtMeLast = pVar->tVars.weaponThatHurtMeLast;
				}
			}
			if (pVar->tVars.hitPoints <= 0.0f) {
				MB_setState(pMoby, 4, -1);
			}
		}
		pMoby->collDamage = 0xff;
		MB_UpdateColorFlash(pMoby, 0);
		if (pMoby->oClass == 0x2692 && pVar->flameOn != 0) {
			M3709_PigFlames(pMoby);
		}
	}
	switch (pMoby->state) {
	case 16: {
			float speed;
			s32 turning;
			s32 mode;
			s128 step;

			if (pHero == 0) {
				MB_setState(pMoby, 4, -1);
				break;
			}
			speed = morphLength(pHero->move.behavior.v);
			step = vecScale3Free(pHero->move.behavior.v, WORDS_CONST_X(0x42f00000));
			turning = 0;
			mode = MB_GetMoveAction(pMoby);
			switch (pMoby->oClass) {
			case 0xe7d:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(pMoby, vecAdd3Free(pMoby->pos.v, step), speed);
					if (mode == 2 || mode == 3) {
						MB_StopAction_2(pMoby, mode, 0);
					}
				} else {
					MB_Stand_2(pMoby);
				}
				if (mode != 2 && mode != 3 && mode != 5) {
					if (pHero->pPad->bitsOn & 0x40) {
						MB_Action_2(pMoby, 5, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x80) && !turning) {
						MB_Action_2(pMoby, 2, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x20) && !turning) {
						MB_Action_2(pMoby, 3, 0, 0, 0, 0.0f, 0);
					}
				}
				break;
			case 0x2692:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(pMoby, vecAdd3Free(pMoby->pos.v, step), speed);
					if (mode == 2 || mode == 3) {
						MB_StopAction_2(pMoby, mode, 0);
					}
				} else {
					MB_Stand_2(pMoby);
				}
				if (mode != 2 && mode != 3 && mode != 4) {
					if (pHero->pPad->bitsOn & 0x40) {
						MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x80) && !turning) {
						MB_Action_2(pMoby, 2, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x20) && !turning) {
						MB_Action_2(pMoby, 3, 0, 0, 0, 0.0f, 0);
					}
				}
				break;
			case 0x1bc3:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(pMoby, vecAdd3Free(pMoby->pos.v, step), speed);
					if (mode == 2 || mode == 3) {
						MB_StopAction_2(pMoby, mode, 0);
					}
				} else {
					MB_Stand_2(pMoby);
				}
				if (mode != 2 && mode != 3 && mode != 4) {
					if (pHero->pPad->bitsOn & 0x40) {
						MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x80) && !turning) {
						MB_Action_2(pMoby, 2, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x20) && !turning) {
						MB_Action_2(pMoby, 3, 0, 0, 0, 0.0f, 0);
					}
				}
				break;
			case 0x10e:
				if (speed > 0.01f) {
					turning = 1;
					MB_Move_2___dupe2(pMoby, vecAdd3Free(pMoby->pos.v, step), speed);
					if (mode == 5 || mode == 3) {
						MB_StopAction_2(pMoby, mode, 0);
					}
				} else {
					MB_Stand_2(pMoby);
				}
				if (mode != 5 && mode != 3 && mode != 4) {
					if (pHero->pPad->bitsOn & 0x40) {
						MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x80) && !turning) {
						MB_Action_2(pMoby, 5, 0, 0, 0, 0.0f, 0);
					} else if ((pHero->pPad->bitsOn & 0x20) && !turning) {
						MB_Action_2(pMoby, 3, 0, 0, 0, 0.0f, 0);
					}
				}
				break;
			}
			break;
		}
	case 0:
		if (morphEntered(pMoby)) {
			pMoby->stateTimer = MB_randRangeInt(0x14, 0x3c);
		}
		if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
			if (pMoby->oClass == 0x1bc3) {
				switch (MB_rand(3)) {
				case 0:
					MB_setState(pMoby, 1, -1);
					break;
				case 1:
				case 2:
					pMoby->stateTimer = MB_randRangeInt(0xb4, 0x1a4);
					MB_Action_2(pMoby, 1, 0, 0, 0, 0.0f, 0);
					break;
				}
			} else {
				switch (MB_rand(5)) {
				case 0:
					MB_setState(pMoby, 1, -1);
					break;
				case 1:
				case 2:
					pMoby->stateTimer = MB_randRangeInt(0xb4, 0x1a4);
					MB_Action_2(pMoby, 1, 0, 0, 0, 0.0f, 0);
					break;
				case 3:
				case 4:
					pMoby->stateTimer = MB_randRangeInt(0xb4, 0x1a4);
					MB_Action_2(pMoby, 3, 0, 0, 0, 0.0f, 0);
					break;
				}
			}
		}
		MB_Stand_2(pMoby);
		if (MB_GetMoveAction(pMoby) == 0) {
			Hero *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = morphReadSlot(++i)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 2, -1);
						break;
					}
				}
			}
		}
		break;
	case 1:
		if (morphEntered(pMoby)) {
			morphAim(&pVar->target.v, MB_randRot(), 5.0f);
			pVar->target.v = vecAdd3Free(pVar->target.v, pMoby->pos.v);
			MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
		}
		MB_Move_2___dupe2(pMoby, pVar->target.v, 0.016666668f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 4, 0);
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) {
			MB_setState(pMoby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 4) {
			MB_StopAction_2(pMoby, 4, 0);
			MB_setState(pMoby, 3, -1);
		}
		break;
	case 2:
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
		}
		MB_Move_2___dupe2(pMoby, pVar->target.v, 0.020833334f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 4, 0);
		}
		if ((MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) && g_gameType != 1) {
			MB_setState(pMoby, 4, -1);
		} else if (MB_GetMoveVars_2(pMoby)->internalFlags & 4) {
			if (pMoby->oClass == 0x1bc3) {
				M3709_LayEgg(pMoby);
			}
			MB_StopAction_2(pMoby, 4, 0);
			MB_setState(pMoby, 0, -1);
		}
		break;
	case 3:
		if (!MB_GetMoveElevation(pMoby)) {
			break;
		}
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 2, 0, 0, 0, 0.0f, 0);
			pMoby->stateTimer = MB_randRangeInt(0x28, 0x78);
			if (pMoby->oClass == 0x1bc3) {
				M3709_LayEgg(pMoby);
			}
		}
		MB_Stand_2(pMoby);
		if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
			MB_StopAction_2(pMoby, 2, 0);
			if (pMoby->oClass == 0x1bc3) {
				M3709_LayEgg(pMoby);
			}
			MB_setState(pMoby, 0, -1);
		}
		{
			s32 j;
			Hero *other;

			for (j = 0, other = g_Hero[0]; j < 10; other = morphReadSlot(++j)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						MB_StopAction_2(pMoby, 2, 0);
						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 2, -1);
						break;
					}
				}
			}
		}
		break;
	case 15:
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 5, 0, 0, 0, 0.0f, 0);
		}
		if (pVar->pTargetMoby == 0) {
			MB_setState(pMoby, 4, -1);
			return;
		}
		MB_Move_2___dupe2(pMoby, pVar->pTargetMoby->pos.v, 0.0625f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 5, 0);
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) {
			MB_setState(pMoby, 4, -1);
			return;
		}

		if (pHero == 0 && morphLengthSquared(vecSub3Free(pVar->pTargetMoby->pos.v, pMoby->pos.v)) < 9.0f) {
			MB_setState(pMoby, 4, -1);
		}
		break;
	case 11:
		if (!MB_GetMoveElevation(pMoby)) {
			break;
		}
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 3, 0, 0, 0, 0.0f, 0);
			pMoby->stateTimer = MB_randRangeInt(0x28, 0x78);
		}
		if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
			MB_StopAction_2(pMoby, 3, 0);
			MB_setState(pMoby, 12, -1);
		}
		MB_Stand_2(pMoby);
		{
			Hero *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = morphReadSlot(++i)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						MB_StopAction_2(pMoby, 3, 0);
						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 13, -1);
						break;
					}
				}
			}
		}
		break;
	case 12:
		if (morphEntered(pMoby)) {
			pMoby->stateTimer = MB_randRangeInt(0x1e, 0x50);
		}
		MB_Stand_2(pMoby);
		if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
			switch (MB_rand(6)) {
			case 2:
			case 3:
				MB_Action_2(pMoby, 1, 0, 0, 0, 0.0f, 0);
			case 0:
			case 1:
				MB_setState(pMoby, 14, -1);
				break;
			case 4:
			case 5:
				MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
				MB_setState(pMoby, 14, -1);
				break;
			}
		}
		{
			Hero *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = morphReadSlot(++i)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 13, -1);
						break;
					}
				}
			}
		}
		break;
	case 13:
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 5, 0, 0, 0, 0.0f, 0);
			pVar->flameOn = 1;
		}
		MB_Move_2___dupe2(pMoby, pVar->target.v, 0.050000004f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 5, 0);
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) {
			MB_setState(pMoby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 4) {
			MB_StopAction_2(pMoby, 5, 0);
			MB_setState(pMoby, 12, -1);
		}
		break;
	case 14:
		if (morphEntered(pMoby)) {
			morphAim(&pVar->target.v, MB_randRot(), 5.0f);
			pVar->target.v = vecAdd3Free(pVar->target.v, pMoby->pos.v);
			MB_Action_2(pMoby, 5, 0, 0, 0, 0.0f, 0);
		}
		MB_Move_2___dupe2(pMoby, pVar->target.v, 0.016666668f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 5, 0);
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) {
			MB_setState(pMoby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 4) {
			MB_StopAction_2(pMoby, 5, 0);
			MB_setState(pMoby, 11, -1);
		}

		{
			Hero *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = morphReadSlot(++i)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 13, -1);
						break;
					}
				}
			}
		}
		break;
	case 10:
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
			pVar->flameOn = 1;
		}
		if (pVar->pTargetMoby == 0) {
			MB_setState(pMoby, 4, -1);
			return;
		}
		MB_Move_2___dupe2(pMoby, pVar->pTargetMoby->pos.v, 0.0625f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 4, 0);
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) {
			MB_setState(pMoby, 4, -1);
			return;
		}

		if (pHero == 0 && morphLengthSquared(vecSub3Free(pVar->pTargetMoby->pos.v, pMoby->pos.v)) < 9.0f) {
			MB_setState(pMoby, 4, -1);
		}
		break;
	case 6:
		if (!MB_GetMoveElevation(pMoby)) {
			break;
		}
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 2, 0, 0, 0, 0.0f, 0);
			pMoby->stateTimer = MB_randRangeInt(0x28, 0x78);
		}
		if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
			MB_StopAction_2(pMoby, 2, 0);
			MB_setState(pMoby, 7, -1);
		}
		MB_Stand_2(pMoby);
		{
			Hero *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = morphReadSlot(++i)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						MB_StopAction_2(pMoby, 2, 0);
						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 8, -1);
						break;
					}
				}
			}
		}
		break;
	case 7:
		if (morphEntered(pMoby)) {
			pMoby->stateTimer = MB_randRangeInt(0x1e, 0x50);
		}
		MB_Stand_2(pMoby);
		if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
			switch (MB_rand(6)) {
			case 2:
			case 3:
				MB_Action_2(pMoby, 1, 0, 0, 0, 0.0f, 0);
			case 0:
			case 1:
				MB_setState(pMoby, 9, -1);
				break;
			case 4:
			case 5:
				MB_Action_2(pMoby, 3, 0, 0, 0, 0.0f, 0);
				MB_setState(pMoby, 9, -1);
				break;
			}
		}
		{
			Hero *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = morphReadSlot(++i)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 8, -1);
						break;
					}
				}
			}
		}
		break;
	case 8:
		if (morphEntered(pMoby)) {
			MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
			pVar->flameOn = 1;
		}
		MB_Move_2___dupe2(pMoby, pVar->target.v, 0.050000004f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 4, 0);
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) {
			MB_setState(pMoby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 4) {
			MB_StopAction_2(pMoby, 4, 0);
			MB_setState(pMoby, 7, -1);
		}
		break;
	case 9:
		if (morphEntered(pMoby)) {
			morphAim(&pVar->target.v, MB_randRot(), 5.0f);
			pVar->target.v = vecAdd3Free(pVar->target.v, pMoby->pos.v);
			MB_Action_2(pMoby, 4, 0, 0, 0, 0.0f, 0);
		}
		MB_Move_2___dupe2(pMoby, pVar->target.v, 0.016666668f);
		if (MB_GetMoveVars_2(pMoby)->bodyAngularSpeed == 0.0f && MB_GetMoveVars_2(pMoby)->legAngularSpeed == 0.0f) {
			MB_StopAction_2(pMoby, 4, 0);
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 0x200) {
			MB_setState(pMoby, 4, -1);
			return;
		}
		if (MB_GetMoveVars_2(pMoby)->internalFlags & 4) {
			MB_StopAction_2(pMoby, 4, 0);
			MB_setState(pMoby, 6, -1);
		}

		{
			Hero *other;

			for (i = 0, other = g_Hero[0]; i < 10; other = morphReadSlot(++i)) {
				if (other != 0) {
					float range = 5.0f;
					float distance = morphGroundSquared(vecSub3Free(other->pos.v, pMoby->pos.v));

					range *= range;
					if (distance < range) {
						s128 away;

						away = morphResize(vecSub3Free(pMoby->pos.v, other->pos.v), 15.0f);
						pVar->target.v = vecAdd3Free(pMoby->pos.v, away);
						MB_setState(pMoby, 8, -1);
						break;
					}
				}
			}
		}
		break;
	case 5: {
			s32 fading = 0;

			sound = sound_GetChannelFromHandle(pVar->iSoundLoopHandle);
			if (sound != 0 && pMoby == sound->pMoby && sound->status != 0) {
				sound_Kill(pVar->iSoundLoopHandle);
				pVar->iSoundLoopHandle = -1;
			}
			if (morphEntered(pMoby)) {
				MoveVars_V2 *pMoveVars;

				pMoby->collData = (int *)0;
				pMoby->modeBits |= 0x41;
				if (!GB_IsMobyAHero(pVar->pMorphed)) {
					pVar->pMorphed->modeBits &= ~0x41;
					pVar->pMorphed->modeBits |= pVar->pMorphed->pClass->mode_bits & 0x1000;
					pVar->pMorphed->collData = (int *)pVar->pMorphed->pClass->collision;
					pVar->pMorphed->modeBits &= ~2;
				}
				pVar->pMorphed->pos.v = pMoby->pos.v;
				*(s128 *)&pVar->pMorphed->rot = *(s128 *)&pMoby->rot;
				pMoveVars = MB_GetMoveVars_2(pVar->pMorphed);
				if (pMoveVars != 0) {
					pMoveVars->bodyFacing = pVar->mVars.bodyFacing;
					pMoveVars->legFacing = pVar->mVars.legFacing;
					pMoveVars->vel.v = pVar->mVars.vel.v;
					if (pMoveVars->pAttach != 0) {
						pMoveVars->pAttach->modeBits &= ~0x41;
						pMoveVars->pAttach->modeBits |= pMoveVars->pAttach->pClass->mode_bits & 0x1000;
						pMoveVars->pAttach->collData = (int *)pMoveVars->pAttach->pClass->collision;
					}
				}
				MB_StartColorFlash(pVar->pMorphed, 6, 0x80ffffff, 0);
				M3709_SpawnPoofEffect(pMoby, false);
				if (pHero != 0) {
					if (pHero->isLocal) {
						GUI_SetHudPanelVisibility(((int (**)(Hero *))pHero->__vtable)[19](pHero), 1, 1);
					}
					pHero->pSheepMoby = 0;
					((int (**)(Hero *, int, int, bool, bool))pHero->__vtable)[15](pHero, 0, 1, false, true);
					pHero->hitPoints = pHero->maxHP;
					if (bootSettings.FirstPersonModeOn[pHero->mpIndex] == 1) {
						vec4 target;

						target.v = morphResize(pHero->mtx.m_v2.v, pHero->fps.camHeroOfs);
						target.v = vecAdd3Free(target.v, pHero->pos.v);
						FPSCam_Reset(pHero->fps.fVars, target, pHero->rot.z, 0.0f);
					}
					DeleteMoby(pMoby);
					return;
				}
				fading = 1;
				pMoby->stateTimer = 20;
				pVar->morphScale = pMoby->bSphere.rad / pVar->pMorphed->bSphere.rad;
				height = pVar->origScale;
				pVar->morphScale *= height;
			}
			if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
				DeleteMoby(pMoby);
				return;
			}
			{
				float t = pMoby->stateTimer / 20.0f;
				pVar->pMorphed->scale = pVar->pMorphed->pClass->gScale * Lerp___dupe2(pVar->morphScale, pVar->origScale, 1.0f - t);
			}
			if (fading) {
				MB_MoveSystemUpdate(pVar->pMorphed);
			}
			break;
		}
	case 17:
		sound = sound_GetChannelFromHandle(pVar->iSoundLoopHandle);
		if (sound != 0 && pMoby == sound->pMoby && sound->status != 0) {
			sound_Kill(pVar->iSoundLoopHandle);
			pVar->iSoundLoopHandle = -1;
		}
		if (morphEntered(pMoby)) {
			pMoby->stateTimer = 600;
		}
		if (FastDecTimer___dupe3(&pMoby->stateTimer)) {
			DeleteMoby(pMoby);
		}
		return;
	case 4:
		sound = sound_GetChannelFromHandle(pVar->iSoundLoopHandle);
		if (sound != 0 && pMoby == sound->pMoby && sound->status != 0) {
			sound_Kill(pVar->iSoundLoopHandle);
			pVar->iSoundLoopHandle = -1;
		}
		if (!GB_IsMobyAHero(pVar->pMorphed)) {
			TargetVars *target;
			MoveVars_V2 *pMoveVars;

			pVar->pMorphed->modeBits &= ~2;
			target = MB_getTargetVars(pVar->pMorphed);
			if (target != 0) {
				*(s32 *)&target->hitPoints = 0;
			}
			pMoveVars = MB_GetMoveVars_2(pVar->pMorphed);
			if (pMoveVars != 0) {
				pMoveVars->bodyFacing = pVar->mVars.bodyFacing;
				pMoveVars->legFacing = pVar->mVars.legFacing;
				pMoveVars->vel.v = pVar->mVars.vel.v;
			}
			MB_HandleDeath(pVar->pMorphed, 0, 1);
		}
		pVar->pMorphed->pos.v = pMoby->pos.v;
		*(s128 *)&pVar->pMorphed->rot = *(s128 *)&pMoby->rot;
		if (pMoby->oClass == 0xe7d) {
			M3709_SheepDeath(pMoby);
		} else if (pMoby->oClass == 0x1bc3 || pMoby->oClass == 0x10e) {
			M3709_DuckDeath(pMoby);
		} else {
			M3709_PigDeath(pMoby);
		}
		return;
	}
	line = 50.0f;
	z = ((vec4f *)&pMoby->pos)->z;
	if (z < line) {
		MB_setState(pMoby, 4, -1);
	}
	if ((((u8)pMoby->modeBits ^ 1) & 1)) {
		MB_MoveSystemUpdate(pMoby);
		MB_RegisterLameShadow(pMoby, 0.75f, pVar->mVars.groundZ);
	}
}
