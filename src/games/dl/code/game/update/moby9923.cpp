// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
#include "common.h"
#include "game_section.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "network/nw.h"

extern int pendingRockets[][2] __asm__("D_3CEF90");

void M9923_ClearPendingRocket(int rocketIndex) __asm__("M9923_ClearPendingRocket");
GAME_SECTION(M9923_ClearPendingRocket)
void M9923_ClearPendingRocket(int rocketIndex)
{
	int (*entry)[2] = pendingRockets;
	for (int i = 0; i < 8; ++i, ++entry) {
		if ((*entry)[0] == rocketIndex && (s32)((u32)g_nwInfo.NetFrameTime - 2000) < (*entry)[1]) {
			(*entry)[0] = -1;
			return;
		}
	}
}

#include "guber/Hero.h"
#include "globals.h"
#include "FXUtil.h"

#include "update/rocket.h"

extern Hero *g_Hero[] __asm__("g_Hero");
extern COLLOUTPUT CollOutput __asm__("CollOutput");
extern int SphericalWorld[1] __asm__("SphericalWorld");
extern vec4 _M9923_ExhaustNodes[48][4] __asm__("_M9923_ExhaustNodes");
extern FXU_ContrailStyle_t M9923_ContrailStyle __asm__("M9923_ContrailStyle");
#include "FXSpawn.h"
typedef struct rocketCounter {
	/* 0x00 */ u32 value;
} rocketCounter_t;
rocketCounter_t _M9923_Rot_Index __asm__("_M9923_Rot_Index") GAME_GP_DATA = {0};

moby *CreateMoby(int, int) __asm__("CreateMoby");
float GetGadgetSpeed(int) __asm__("GetGadgetSpeed");
float MB_randRange(float, float) __asm__("MB_randRange");
float MB_randRange2(float, float) __asm__("MB_randRange2");
float MB_randRot() __asm__("MB_randRot");
s128 MB_FindGravity(s128, int) __asm__("MB_FindGravity");
void WPN_TurnOnHoloShields(int) __asm__("WPN_TurnOnHoloShields");
void WPN_TurnOffHoloShields() __asm__("WPN_TurnOffHoloShields");
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *) __asm__("CollLine_Fix");
void MB_setState(moby *, int, int) __asm__("MB_setState");
void _M9923_GetExhaustPos(MobyInstance *, vec4 &) __asm__("_M9923_GetExhaustPos");
void PostUpdateMoby(moby *) __asm__("PostUpdateMoby");
int WPN_AttachVelOrientExternal(moby *, vec4 *, Hero *, float, float, float) __asm__("WPN_AttachVelOrientExternal");

static inline s128 rocketCross(s128 a, s128 b)
{
	s32 acc;
	VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(b) : "l"(acc), "j"(b), "j"(a), "0"(b));
	return b;
}

static inline float rocketDot(s128 a, s128 b)
{
	s128 saved[1];
	s128 sq = vecProductFree(a, b);
	s128 len = rocketSum(sq);
	saved[0] = len;
	return vecXFloatVu(len);
}

static inline int isHoloShield(moby *p)
{
	int shield = 0;
	if (p && p->state != 0xfe && p->state != 0xfd && (p->oClass == 0x186d || p->oClass == 0x10a9))
		shield = 1;
	return (u8)shield;
}

static inline int rocketState(moby *p, int state)
{
	return p->state == state;
}

static inline int rocketLine(Hero *hero, vec4 *start, vec4 *end)
{
	moby *ignore = hero->pMoby;
	int team = hero->mpIndex;
	if (team >= 0)
		team = g_Hero[team] ? g_Hero[team]->mpTeam : -1;
	else
		team = -1;
	WPN_TurnOnHoloShields(team);
	int hit = CollLine_Fix(start, end, 0, ignore, 0);
	if (hit) {
		moby *p = (moby *)CollOutput.pMoby;
		if (isHoloShield(p) && rocketState((moby *)CollOutput.pMoby, 3))
			MB_setState((moby *)CollOutput.pMoby, 4, -1);
	}
	WPN_TurnOffHoloShields();
	return hit;
}

moby *SpawnMoby_9923(MobyInstance *, vec4 &, s128, s128, s128, Hero *, float, int) __asm__("SpawnMoby_9923");
GAME_SECTION(SpawnMoby_9923)
moby *SpawnMoby_9923(MobyInstance *pParent, vec4 &pos, s128 rocketDir, s128 targetPos, s128 targetMoveDir, Hero *pHero, float tracking_strength, int rocketIndex)
{
	moby *rocket;
	if (!pHero || !(rocket = CreateMoby(9923, sizeof(update9923_t))))
		return 0;
	rocket->updateDist = 0xff;
	rocket->drawDist = 0xff;
	rocket->drawn = 1;
	rocket->modeBits |= 0x100;
	rocket->state = 0;
	rocket->pParent = pParent;
	update9923_t *u = (update9923_t *)rocket->pVar;
	if (_M9923_Rot_Index.value > 48)
		_M9923_Rot_Index.value = 0;
	u->globalsIdx = _M9923_Rot_Index.value;
	_M9923_Rot_Index.value = (int)(_M9923_Rot_Index.value + 1) % 48;
	u->pUser = pHero;
	rocket->netObject = (void *)pHero->UID;
	float speed = GetGadgetSpeed(10);
	u->firingPlayerClientIndex = -1;
	u->rocketIndex = -1;
	vecStoreZero(u->lastCollNorm.v);
	if (pHero->isLocal)
		M9923_ClearPendingRocket(rocketIndex);
	u->vTarget.v = targetPos;
	u->vTargetDir.v = targetMoveDir;
	rocket->pos = pos;
	{
		mtx3 &m = rocket->rMtx;
		s128 side = rocketNormalize(rocketCross(pHero->fireDir.m.m_v2.v, rocketDir));
		m.m_v0.v = rocketDir;
		m.m_v1.v = side;
		m.m_v2.v = rocketCross(rocketDir, side);
		((float *)&rocket->rMtx.m_v0)[3] = 0.0f;
		((float *)&rocket->rMtx.m_v1)[3] = 0.0f;
		((float *)&rocket->rMtx.m_v2)[3] = 0.0f;
	}
	u->target_strength = tracking_strength * tracking_strength;
	u->yRot = MB_randRange(2.0f, 5.0f);
	u->rotSp = MB_randRange2(6.0f, 10.0f);
	u->curSpeed = speed;
	u->curRot = MB_randRot();
	u->exhaustNodeCnt = 1;
	u->useAutoTracking = 1;
	u->scale = 3.0f;
	if (pHero->isLocal)
		u->scale = 1.0f;
	u->fwd = rocket->rMtx.m_v0;
	u->ofs.v = 0;
	if (SphericalWorld[0]) {
		s128 g = MB_FindGravity(rocket->pos.v, 1);
		/* The dot product reaches VU0 through two scalar registers. */
		register s32 coeff __asm__("$3");
		FLOAT_BITS_REG(coeff, rocketDot(g, u->fwd.v));
		register s32 scalar __asm__("$2") = coeff;
		register s128 factor __asm__("vf1");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(factor) : "r"(scalar));
		g = vecScale3Free(g, factor);
		register s128 dir __asm__("vf1") = u->fwd.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(dir) : "j"(g));
		u->fwd.v = dir;
	}
	u->sLifeTimer = 36;
	vec4 start = pParent->pos;
	start.v = vecCopyZFree(start.v, pos.v);
	if (rocketLine(pHero, &start, &pos)) {
		MB_setState(rocket, 2, -1);
		rocket->pos = CollOutput.ip;
	}
	_M9923_GetExhaustPos(rocket, _M9923_ExhaustNodes[u->globalsIdx][0]);
	PostUpdateMoby(rocket);
	rocket->scale *= 2.5f;
	u->externVelOrientIndex = WPN_AttachVelOrientExternal(rocket, 0, 0, 1.0f, 1.0f, 1.0f);
	Contrail_Init((char *)&FXSpawn + 8, rocket->pos, &u->trail, &M9923_ContrailStyle, u->trailPoints, 32, u->cTrailFadeFrames);
	return rocket;
}

JUNK_ASM(func_00432650,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n");

void _M9923_GetExhaustPos(MobyInstance *pMoby, vec4 &res) __asm__("_M9923_GetExhaustPos");
GAME_SECTION(_M9923_GetExhaustPos)
void _M9923_GetExhaustPos(MobyInstance *pMoby, vec4 &res)
{
	s128 xy, zw;
	int x, y, z, w;
	WORDS_CONST_PAIR(xy, x, y, 0xbecccccd, 0);
	WORDS_CONST_PAIR(zw, z, w, 0, 0x3f800000);
	s128 offset = wordsJoinLowFree(zw, xy);
	mtx3 &mtx = pMoby->rMtx;
	s32 acc;
	s128 rotated;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(mtx.m_v0.v), "j"(offset));
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(mtx.m_v1.v), "j"(offset));
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(mtx.m_v2.v), "j"(offset));
	VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(rotated) : "l"(acc), "j"(offset));
	res.v = vecAdd3Free(rotated, pMoby->pos.v);
}

JUNK_ASM(func_004326C0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $2, $0, 3\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x150\n");

/* M8076_DamageSphere shares this boot range and is compiled in moby8076Damage.cpp. */
