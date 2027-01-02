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

extern "C" void UpdateMoby_3709(moby *) __asm__("FUN_0042bd60");
/* FUN_0042bd60 is built from moby6295Update3709.c. */
