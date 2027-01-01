// GAME_EXTRA_FLAGS: @stackargs -G16
// Keep the joint offset zero vector in the small constant pool for D_21E5B0.
#include "common.h"
#include "update/stickVars.h"
#include "game_section.h"
#include "../mobyutil.h"
#include "../mathfunc_inline.h"

#include "globals.h"
#include "guber/Hero.h"
#include "FXSpawn.h"
#include "../partfunc.h"
#include "move.h"
#include "mobyfunc.h"

struct Hero;

typedef struct update8244 {
	/* 0x00 */ stickVars_t stickVars;
	/* 0x40 */ vec4 vel;
	/* 0x50 */ vec4 lastPos;
	/* 0x60 */ u8 enemyGrenadeMode;
	/* 0x61 */ u8 empGrenadeMode;
	/* 0x62 */ short bounceTimer;
	/* 0x64 */ short spad[2];
	/* 0x68 */ int ipad[2];
	/* 0x70 */ moby *pParent;
	/* 0x74 */ int inWater;
	/* 0x78 */ int upgLvl;
	/* 0x7c */ short velOrientIndex;
	/* 0x7e */ short lifeTimer;
} update8244_t;

extern "C" {
bool Sticky_PointRelativeToShadowVolumeJoint(vec4 &, stickVars_t &);
void WPN_GetUp(vec4 &, vec4 &, Hero *);
void WPN_VelOrientExternal(int, vec4 &, vec4 *, Hero *);
void WPN_AddGravity(vec4 &, vec4 &, float);
int WPN_RC3InitWeaponsOnMovingTrain(Hero *);
void WPN_AddHeroExternal_Pos(vec4 &, vec4 &, Hero *);


GAME_SECTION(Sticky_GetStickPoint) bool Sticky_GetStickPoint(vec4 pos, stickVars_t &stickVars)
{
	return Sticky_PointRelativeToShadowVolumeJoint(pos, stickVars);
}

extern mtx3 APTJ_MTX;
extern u8 setAPTJmtx;
void *GetMobyShadowVolumesAndJoints(moby *);

typedef struct shadowJoint {
	/* 0x00 */ short kind;
	/* 0x02 */ u8 unknown02[14];
	/* 0x10 */ vec4 offset;
	/* 0x20 */ u8 unknown20[16];
} shadowJoint_t;

// Keep the three rows live while updating both the cached and local matrices.
static inline void turnJointRows(mtx3 &out, mtx3 &rows, mtx3 &axes)
{
	int acc;
	s128 a = rows.m_v0.v, b = rows.m_v1.v, c = rows.m_v2.v;
	s128 x = axes.m_v0.v, y = axes.m_v1.v, z = axes.m_v2.v;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(a));
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(y), "j"(a));
	s128 r0;
	VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(r0) : "l"(acc), "j"(z), "j"(a));
	rows.m_v0.v = out.m_v0.v = r0;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(b));
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(y), "j"(b));
	s128 r1;
	VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(r1) : "l"(acc), "j"(z), "j"(b));
	rows.m_v1.v = out.m_v1.v = r1;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(c));
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(y), "j"(c));
	s128 r2;
	VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(r2) : "l"(acc), "j"(z), "j"(c));
	rows.m_v2.v = out.m_v2.v = r2;
}

static inline s128 turnJointPoint(s128 v, mtx3 &m)
{
	s128 r;
	int acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m.m_v0.v), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(m.m_v1.v), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(m.m_v2.v), "j"(v));
	VU0_OP("vmaddw.xyzw %0, vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}

float Lerp___dupe2(float, float, float);
s128 Lerp___dupe3(s128, s128, float);

/* Spheres occupy 0x20 bytes. Capsules append a second center and radius. */
typedef struct stickyPrimitive {
	/* 0x00 */ short kind;
	/* 0x02 */ u8 unknown02[6];
	/* 0x08 */ int sphereJoint;
	/* 0x0c */ short capsuleJoint;
	/* 0x0e */ short unknown0e;
	/* 0x10 */ vec4f start;
	/* 0x20 */ vec4f end;
} stickyPrimitive_t;

static inline s128 stickyVec(stickyPrimitive_t *p)
{
	return wordsJoinXyZw(FLOATS_LOAD_PAIR(p->start.x, p->start.y), FLOATS_LOAD_PAIR(p->start.z, p->start.w));
}

static inline s128 stickyEnd(stickyPrimitive_t *p)
{
	return wordsJoinXyZw(FLOATS_LOAD_PAIR(p->end.x, p->end.y), FLOATS_LOAD_PAIR(p->end.z, p->end.w));
}

static inline s128 stickySum(s128 v)
{
	int acc;
	s128 sum;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(v));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(vecOneFree()), "j"(v), "l"(acc));
	return sum;
}

static inline float stickyDot(s128 a, s128 b)
{
	s128 saved[1];
	saved[0] = stickySum(vecProductFree(a, b));
	return vecXFloatVu(saved[0]);
}

static inline void stickyNormalize(s128 *unit)
{
	s128 saved[2];
	int q;
	s128 sum = stickySum(vecProductFree(*unit, *unit));
	saved[0] = sum;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = *unit;
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline float stickyLength(s128 v)
{
	s128 saved[2];
	int q;
	saved[0] = stickySum(vecProductFree(v, v));
	VU0_OP("vsqrt Q,%1x" : "=h"(q) : "j"(saved[0]));
	VU0_ASM("vwaitq" : : "h"(q));
	s128 root;
	VU0_OP("vaddq.x %0,vf0,Q" : "=j"(root) : "h"(q));
	saved[1] = root;
	return vecXFloatVu(root);
}

static inline u8 stickySphere(vec4 &pos, stickyPrimitive_t *prim)
{
	s128 away = vecSub3Free(pos.v, stickyVec(prim));
	int outside = prim->start.w * prim->start.w < stickyDot(away, away);
	if ((u8)outside)
		return 0;
	return 1;
}

static inline u8 stickyCapsule(vec4 &pos, stickyPrimitive_t *prim, s128 *away)
{
	s128 start = stickyVec(prim);
	s128 end = stickyEnd(prim);
	s128 axis = vecSub3Free(end, start);
	s128 saved[1];
	int acc;
	s128 product = vecProductFree(vecSub3Free(pos.v, start), axis);
	s128 sum;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(product));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(vecOneFree()), "j"(product), "l"(acc));
	saved[0] = sum;
	float over = vecXFloatVu(saved[0]);
	s128 sum2;
	s128 product2 = vecProductFree(axis, axis);
	VU0_OP("vadday.x ACC,%1,%1y" : "+l"(acc) : "j"(product2));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum2) : "j"(vecOneFree()), "j"(product2), "l"(acc));
	saved[0] = sum2;
	float under = vecXFloatVu(saved[0]);
	/* Project onto the capsule axis and clamp with EE min.s and max.s. */
	float t = over / under;
	t = t <? 1.0f;
	float part = t >? 0.0f;
	*away = vecSub3Free(pos.v, Lerp___dupe3(start, end, part));
	float distance = stickyLength(*away);
	if (distance < 0.0f || part == -1.0f)
		return 0;
	if (distance - Lerp___dupe2(prim->start.w, prim->end.w, part) > 0.0f)
		return 0;
	return 1;
}

static inline void stickyTranspose(mtx3 &out, mtx3 &in)
{
	s128 a = in.m_v0.v, b = in.m_v1.v, c = in.m_v2.v;
	s128 cd = wordsMergeLowZ(0, c), cd2 = wordsMergeHighZ(0, c);
	s128 ab = wordsMergeLowZ(b, a), ab2 = wordsMergeHighZ(b, a);
	out.m_v0.v = wordsJoinLowLoHi(cd, ab);
	out.m_v1.v = wordsJoinHighFree(cd, ab);
	out.m_v2.v = wordsJoinLowLoHi(cd2, ab2);
}

static inline void stickyToJoint(vec4 &place, moby *target, int joint)
{
	mtx4 *pose = &target->jointCache[joint];
	if (pose) {
		mtx3 rows, turned;
		rows.m_v0 = pose->m_v0;
		rows.m_v1 = pose->m_v1;
		rows.m_v2 = pose->m_v2;
		turnJointRows(rows, rows, target->rMtx);
		stickyTranspose(turned, rows);
		place.v = turnJointPoint(place.v, turned);
	}
}

static inline int stickyCount(int **list)
{
	return **list;
}

GAME_SECTION(Sticky_PointRelativeToShadowVolumeJoint)
bool Sticky_PointRelativeToShadowVolumeJoint(vec4 &vWorldSpacePos, stickVars_t &stickVars)
{
	if (!stickVars.pTarget)
		return false;
	int *svJoints = (int *)GetMobyShadowVolumesAndJoints(stickVars.pTarget);
	if (!svJoints)
		return false;
	stickyPrimitive_t *list = (stickyPrimitive_t *)((u8 *)svJoints + 0x30);
	for (int ip = 0; ip < stickyCount(&svJoints); ++ip) {
		if (list->kind == 0) {
			if (stickySphere(vWorldSpacePos, list)) {
				s128 middle = stickyVec(list);
				stickVars.volumeIdx = ip;
				stickVars.jointIdx = list->sphereJoint;
				s128 normal = vecSub3Free(vWorldSpacePos.v, middle);
				stickyNormalize(&normal);
				stickVars.hitNormal.v = normal;
				stickVars.jointSpacePos.v = vecSub3Free(vWorldSpacePos.v, stickyVec(list));
				stickyToJoint(stickVars.jointSpacePos, stickVars.pTarget, list->sphereJoint);
				return true;
			}
			list = (stickyPrimitive_t *)((u8 *)list + 0x20);
		} else if (list->kind == 1) {
			s128 away;
			if (stickyCapsule(vWorldSpacePos, list, &away)) {
				stickVars.volumeIdx = ip;
				stickVars.jointIdx = list->capsuleJoint;
				s128 normal = away;
				stickyNormalize(&normal);
				stickVars.hitNormal.v = normal;
				stickVars.jointSpacePos.v = vecSub3Free(vWorldSpacePos.v, stickyVec(list));
				stickyToJoint(stickVars.jointSpacePos, stickVars.pTarget, list->capsuleJoint);
				return true;
			}
			list = (stickyPrimitive_t *)((u8 *)list + 0x30);
		}
	}
	return false;
}

GAME_SECTION(M8244_AttachPointToJoint)
bool M8244_AttachPointToJoint(moby *pTargetMoby, vec4 &result, vec4 &point, u8 volumeIdx, short jointIdx, bool isDebug)
{
	setAPTJmtx = 0;
	if (volumeIdx == 0xff || jointIdx < 0 || !pTargetMoby)
		return false;
	void *svJoints = GetMobyShadowVolumesAndJoints(pTargetMoby);
	if (!svJoints)
		return false;
	shadowJoint_t *joint = (shadowJoint_t *)((u8 *)svJoints + 0x30) + volumeIdx;
	mtx4 *pose = 0;
	s128 offset = 0;
	// The two recognized volume types share the same joint transform.
	switch (joint->kind) {
	case 0:
		pose = &pTargetMoby->jointCache[jointIdx];
		offset = joint->offset.v;
		break;
	case 1:
		pose = &pTargetMoby->jointCache[jointIdx];
		offset = joint->offset.v;
		break;
	}
	if (pose) {
		mtx3 rows;
		rows.m_v0 = pose->m_v0;
		rows.m_v1 = pose->m_v1;
		rows.m_v2 = pose->m_v2;
		turnJointRows(APTJ_MTX, rows, pTargetMoby->rMtx);
		setAPTJmtx = 1;
		result.v = turnJointPoint(point.v, rows);
		result.v = vecAdd3Free(result.v, offset);
	}
	return true;
}

void MB_randSphere(vec4 &, float, float);
int MB_rand(int);
int MB_randRangeInt(int, int);
float MB_randRange(float, float);
PartInstance *SpawnPart_127(vec4 &, vec4 &, int, int, int, int, float, float, float, int);

GAME_SECTION(Sticky_FX) void Sticky_FX(moby *pMoby, float step, float scale)
{
	vec4 center = pMoby->pos;
	vec4 upVec;
	WPN_GetUp(center, upVec, 0);
	float radius = scale * (step * 0.20000002f + 0.1f);
	vec4 spawnPos, spawnVel;
	int maxParts = (int)(scale * 4.0f);
	for (int i = 0; i < maxParts; i++) {
		MB_randSphere(spawnPos, 0.0f, radius);
		spawnPos.v = vecAdd3Free(spawnPos.v, center.v);
		float speed = MB_randRange(0.1f, step * 3.5f + 1.5f) * (1.0f / 60.0f);
		register int bits __asm__("$3");
		FLOAT_BITS_REG(bits, speed);
		register int scalar __asm__("$2") = bits;
		s128 up = upVec.v;
		register s128 s __asm__("vf2");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(s) : "r"(scalar));
		spawnVel.v = vecScale3Free(up, s);
		bool isBlack = !MB_rand(5);
		int spawnTimer, colorA;
		float scaleA, scaleB;
		if (isBlack) {
			spawnTimer = MB_randRangeInt(10, 15);
			colorA = 0x7f000000;
			scaleA = scale * step * 0.20000002f + 0.4f;
			scaleB = scale * 0.5f;
		} else {
			spawnTimer = MB_randRangeInt(10, 15);
			colorA = 0x7f804020;
			scaleA = scale * step * 0.4f + 0.4f;
			scaleB = scale * 0.3f;
		}
		int rotSp = MB_randRangeInt(-1, 2);
		scaleA *= 210000.0f;
		scaleB *= 210000.0f;
		vec4 *vel = &spawnVel;
		float gravity = MB_randRange(-1.5f, -1.0f);
		PartInstance *part = SpawnPart_127(spawnPos, *vel, spawnTimer, rotSp, colorA,
			0x804020, scaleA, scaleB, gravity, 0);
		if (part) {
			part->draw_dist = 0x22;
			part->tex = PartClassTexs[104][MB_rand(4)];
			if (isBlack)
				part->gs_alpha = 0x44;
			else
				part->gs_alpha = MB_rand(3) ? 0x48 : 0x44;
		}
	}
}

GAME_SECTION(Stuck_FX) void Stuck_FX(moby *pMoby, stickVars_t &stickVars, float step, float scale)
{
	Sticky_FX(pMoby, step, scale);
}

GAME_SECTION(Sticky_Init) void Sticky_Init(stickVars_t &stickVars)
{
	register s128 zero __asm__("$0");
	stickVars.jointSpacePos.v = zero;
	stickVars.hitNormal.v = zero;
	stickVars.pTarget = 0;
	stickVars.pTarget2 = 0;
	stickVars.jointIdx = -1;
	stickVars.sTimer01 = -1;
	stickVars.volumeIdx = -1;
}

void Sticky_SetClosestPrim(vec4, stickVars_t &);
int MB_IsDead(moby *);

GAME_SECTION(Sticky_UpdatePos_NearestPrim)
void Sticky_UpdatePos_NearestPrim(moby *pMoby, stickVars_t &stickVars)
{
	moby *pTarget = stickVars.pTarget;
	if (!pTarget || MB_IsDead(pTarget))
		return;
	if ((u8)stickVars.volumeIdx >> 7)
		Sticky_SetClosestPrim(pMoby->pos, stickVars);
	int *svJoints = (int *)GetMobyShadowVolumesAndJoints(pTarget);
	if (!svJoints)
		return;
	register s128 zero __asm__("$0");
	s128 target = zero;
	/* A point occupies 0x20 bytes. A line adds the second endpoint. */
	u8 *list = (u8 *)svJoints + 0x30;
	for (int i = 0; i < *svJoints; ++i) {
		vec4f *v = (vec4f *)list;
		if (*(short *)list == 0) {
			if (i == stickVars.volumeIdx)
				target = wordsJoinXyZw(FLOATS_LOAD_PAIR(v[1].x, v[1].y), FLOATS_LOAD_PAIR(v[1].z, v[1].w));
			list += 0x20;
		} else if (*(short *)list == 1) {
			if (i == stickVars.volumeIdx) {
				s128 from = wordsJoinXyZw(FLOATS_LOAD_PAIR(v[1].x, v[1].y), FLOATS_LOAD_PAIR(v[1].z, 0.0f));
				s128 to = wordsJoinXyZw(FLOATS_LOAD_PAIR(v[2].x, v[2].y), FLOATS_LOAD_PAIR(v[2].z, 0.0f));
				target = vecSub3Free(to, from);
				target = vecScale3Free(target, WORDS_CONST_FLOAT_X(0.5f));
				target = vecAdd3Free(target, from);
			}
			list += 0x30;
		}
	}
	s128 old;
	__builtin_memcpy(&old, &pMoby->pos, sizeof(old));
	s128 pos;
	__builtin_memcpy(&pos, &pMoby->pos, sizeof(pos));
	pMoby->pos.v = vecAdd3Free(pos, vecScale3Free(vecSub3Free(target, pos), WORDS_CONST_FLOAT_X(0.25f)));
	s128 saved[1];
	s128 delta = vecSub3Free(old, pMoby->pos.v);
	saved[0] = vecSum3SelfFree(vecSquareFree(delta), vecOneFree());
	if (vecXFloatVu(saved[0]) > 100.0f)
		pMoby->pos.v = old;
}

void MB_setState(moby *, int, int);
short sound_MobyPlay___dupe3(int, u32, moby *, float *, int);
int FastDecTimer___dupe2(short *);

static inline bool stickyFirstUpdate(moby *pMoby)
{
	if (!(pMoby->triggers & 1)) {
		pMoby->triggers |= 1;
		return true;
	}
	return false;
}

GAME_SECTION(Sticky_StickingState)
void Sticky_StickingState(moby *pMoby, stickVars_t &stickVars, short sTimerLimit,
						  int S_AIRBORNE, int S_STUCK, int S_EXPLODE, bool bShowFX)
{
	if (MB_IsDead(stickVars.pTarget)) {
		stickVars.pTarget = 0;
		MB_setState(pMoby, S_EXPLODE, -1);
		return;
	}
	if (stickyFirstUpdate(pMoby)) {
		stickVars.sTimer01 = sTimerLimit;
		stickVars.sTimer02 = 0;
	}
	Sticky_UpdatePos_NearestPrim(pMoby, stickVars);
	if (bShowFX)
		Sticky_FX(pMoby, 0.0f, 1.0f);
	if (Sticky_GetStickPoint(pMoby->pos, stickVars)) {
		MB_setState(pMoby, S_STUCK, -1);
		sound_MobyPlay___dupe3(0, 0, pMoby, 0, 0x24f0);
	}
	if (FastDecTimer___dupe2(&stickVars.sTimer01))
		MB_setState(pMoby, S_EXPLODE, -1);
}

extern int worldUpdateTime;
extern COLLOUTPUT CollOutput;
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *);
int CollSphere_Fix(vec4 *, int, moby *, float);
void *MB_GetMoveVars_2(moby *);

#include "stack_args.h"
#include "stack_args_front.h"
void Sticky_StickingState___dupe2(moby *, stickVars_t &, void (*)(moby *), short, vec4, int, int, int, bool) STACK_ARGS;

GAME_SECTION(Sticky_StickingState___dupe2)
void Sticky_StickingState___dupe2(moby *pMoby, stickVars_t &stickVars, void (*Sticky_UpdatePos)(moby *),
	short sTimerLimit, vec4 vLastPos, int S_AIRBORNE, int S_STUCK, int S_EXPLODE, bool show)
{
	register int bShowFX __asm__("$17") = *(const u8 *)&show;
	register int explode __asm__("$20") = S_EXPLODE;
	if (stickyFirstUpdate(pMoby)) {
		stickVars.sTimer01 = sTimerLimit;
		stickVars.sTimer02 = 0;
	}
	if (MB_IsDead(stickVars.pTarget)) {
		stickVars.pTarget = 0;
		MB_setState(pMoby, explode, -1);
		return;
	}
	Sticky_UpdatePos(pMoby);
	if (bShowFX)
		Sticky_FX(pMoby, 0.0f, 1.0f);
	if (Sticky_GetStickPoint(pMoby->pos, stickVars)) {
		pMoby->pos = vLastPos;
		MB_setState(pMoby, S_STUCK, -1);
		sound_MobyPlay___dupe3(0, 0, pMoby, 0, 0x24f0);
	} else if (worldUpdateTime % 10 == 0) {
		/* Normalize the last movement, preserving the zero-length path. */
		s128 dot[1], zero[1];
		vec4 dir, vCollStart, vCollEnd;
		vec4 *unit = &dir;
		register s128 axis __asm__("vf1") = vecSub3Free(pMoby->pos.v, vLastPos.v);
		s128 one = vecOneFree();
		s128 savedOne = one;
		dir.v = axis;
		s128 sq = vecSquareFree(axis);
		s128 acc = accSum2Free(sq);
		one = accAddZFree(one, sq, acc);
		int bits = vecBitsFree(one);
		dot[0] = one;
		qInvSqrt(one);
		if (bits) {
			qWait();
			unit->v = qScale3(vecLoad(unit->v));
		} else {
			axis = vecClear3Free(axis);
			zero[0] = axis;
			dir.v = axis;
		}
		/* Sweep from 0.2 units behind the previous position to one unit ahead. */
		register s128 u __asm__("vf3") = vecLoad(dir.v);
		s128 units = WORDS_CONST_X(0x3e4ccccd);
		s128 position = vecLoadFree(pMoby->pos.v);
		register vec4 *pos __asm__("$17") = &pMoby->pos;
		position = vecAdd3(position, u);
		vec4 *start = &vCollStart;
		register s128 back __asm__("vf1");
		VU0_ASM("vmove.xyzw %0, %1" : "=j"(back) : "j"(u));
		vec4 *end = &vCollEnd;
		s128 step = vecFromBits(units);
		register int flags __asm__("$6") = 1;
		vecStore(vCollEnd.v, position);
		back = vecScale3(back, step);
		s128 prev = vecLoadFree(vLastPos.v);
		moby *skip = pMoby;
		prev = vecSub3Free(prev, back);
		vCollStart.v = vecToGprFree(prev);
		if (CollLine_Fix(start, end, flags, skip, 0)) {
			vec4 *hit = &CollOutput.ip;
			s128 delta = vecSub3Free(vecLoadFree(hit->v), pos->v);
			s128 dist = vecSum3SelfFree(vecSquareSelfFree(delta), savedOne);
			dot[0] = dist;
			bool near = vecXFloatVu(dist) < 0.5f;
			if (CollOutput.pMoby) {
				MoveVars_V2 *mVars2 = (MoveVars_V2 *)MB_GetMoveVars_2(CollOutput.pMoby);
				if (near && stickVars.pTarget != CollOutput.pMoby && mVars2 &&
					mVars2->pAttach && stickVars.pTarget != mVars2->pAttach)
					MB_setState(pMoby, explode, -1);
			} else if (near)
				MB_setState(pMoby, explode, -1);
		} else if (!CollSphere_Fix(pos, 1, pMoby, pMoby->scale / pMoby->pClass->gScale * 15.0f))
			MB_setState(pMoby, S_AIRBORNE, -1);
	}
	if (FastDecTimer___dupe2(&stickVars.sTimer01))
		MB_setState(pMoby, explode, -1);
}

int AttachPointToJoint(void *, void *, vec4 &, vec4 &, u8, short, int);
void DecomposeMtx4ToAng(mtx3 &, vec4f &);

GAME_SECTION(Sticky_StuckState)
void Sticky_StuckState(moby *pMoby, stickVars_t &stickVars, short sTimerLimit, int S_EXPLODE, bool bShowFX)
{
	if (MB_IsDead(stickVars.pTarget)) {
		stickVars.pTarget = 0;
		if (pMoby->state != S_EXPLODE)
			MB_setState(pMoby, S_EXPLODE, -1);
		return;
	}
	if (sTimerLimit < 0) {
		if (!AttachPointToJoint((char *)&FXSpawn + 8, stickVars.pTarget, pMoby->pos,
								stickVars.jointSpacePos, (u8)stickVars.volumeIdx, stickVars.jointIdx, 1))
			MB_setState(pMoby, S_EXPLODE, -1);
		if (setAPTJmtx)
			DecomposeMtx4ToAng(APTJ_MTX, pMoby->rot);
		return;
	}
	if (stickyFirstUpdate(pMoby) && stickVars.sTimer01 <= 0) {
		stickVars.sTimer01 = sTimerLimit;
		stickVars.sTimer02 = 0;
	}
	if (!AttachPointToJoint((char *)&FXSpawn + 8, stickVars.pTarget, pMoby->pos,
							stickVars.jointSpacePos, (u8)stickVars.volumeIdx, stickVars.jointIdx, 1)) {
		MB_setState(pMoby, S_EXPLODE, -1);
		return;
	}
	if (setAPTJmtx)
		DecomposeMtx4ToAng(APTJ_MTX, pMoby->rot);
	float step = 1.0f - (float)stickVars.sTimer01 / (float)sTimerLimit;
	float targetScale = stickVars.pTarget->bSphere.rad * (1.0f / 2048.0f);
	if (bShowFX)
		Stuck_FX(pMoby, stickVars, step, targetScale);
	if (FastDecTimer___dupe2(&stickVars.sTimer01))
		MB_setState(pMoby, S_EXPLODE, -1);
}

extern Hero *MyHero;
int activeCharge __asm__("D_221E90") GAME_GP_DATA = 0;
void MB_RegisterLameShadow(moby *, float, float);
float FastAddRots(float, float);
int MB_isCrate(moby *);
s128 VecReflect3(s128, s128);
moby *SpawnMoby_8263(moby *, Hero *, vec4 &, vec4 &);
int sound_MobyPlay(int, int, moby *);
void DeleteMoby(moby *);
void M8244_UpdatePosition(moby *);

static inline s128 stickyRow(s128 v, s128 x, s128 y, s128 z)
{
	s128 acc = accMulXToken(x, v);
	acc = accMaddY(acc, y, v);
	return accMaddZEndFree(z, v, acc);
}

GAME_SECTION(UpdateMoby_8244) void UpdateMoby_8244(moby *pMoby)
{
	update8244_t *pVar = (update8244_t *)pMoby->pVar;
	MB_RegisterLameShadow(pMoby, 0.75f, 0.0f);
	mtx3 newMtx;
	union {
		/* 0x00 */ s128 dot;
		/* 0x00 */ float trig[4];
	} work;
	s128 zero[1];
	struct {
		/* 0x00 */ vec4 grav;
		/* 0x10 */ vec4 axis;
		/* 0x20 */ vec4 start;
		/* 0x30 */ vec4 end;
		/* 0x40 */ vec4 down;
		/* 0x50 */ vec4 up;
		/* 0x60 */ s128 one;
	} collision;
	switch (pMoby->state) {
	case 0:
	{
		register vec4 *position __asm__("$16") = &pMoby->pos;
		register vec4 *pos __asm__("$17") = position;
		pMoby->rot.x = FastAddRots(pMoby->rot.x, 0.069813177f);
		pMoby->rot.y = FastAddRots(pMoby->rot.y, 0.18907733f);

		WPN_GetUp(*position, collision.grav, 0);
		register mtx3 *ori __asm__("$2") = &pMoby->rMtx;
		register s128 one __asm__("vf1") = vecOneFree();
		register s128 normal __asm__("vf2");
		VU0_OP("lqc2 %0,32(%1)" : "=j"(normal) : "r"(ori), "m"(pMoby->rMtx.m_v2.v));
		register mtx3 *rot __asm__("$8") = ori;
		register s128 sq __asm__("vf3") = vecSquareFree(normal);
		vecStore(collision.one, one);
		vec4 *unit = &collision.axis;
		s128 acc = accSum2Free(sq);
		one = accAddZFree(one, sq, acc);
		collision.axis.v = normal;
		int bits = vecBitsFree(one);
		work.dot = one;
		qInvSqrt(one);
		if (bits) {
			qWait();
			unit->v = qScale3(vecLoad(unit->v));
		} else {
			one = vecClear3Free(one);
			zero[0] = one;
			collision.axis.v = zero[0];
		}

		register s128 dir __asm__("vf2") = vecLoad(collision.axis.v);
		register mtx3 *temp __asm__("$4") = &newMtx;
		register s128 gravity __asm__("vf3") = vecLoad(collision.grav.v);
		register vec4 *orientTarget __asm__("$6") = 0;
		register s128 product __asm__("vf1") = vecProductFree(dir, gravity);
		// The X-only dot product reuses ACC between the two outer-product operations.
		int cross;
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=l"(cross) : "j"(gravity), "j"(dir));
		register s128 oneAgain __asm__("vf4") = vecLoad(collision.one);
		VU0_ASM("vadday.x ACC, %1, %1y" : "+l"(cross) : "j"(product));
		register s128 sum __asm__("vf1");
		VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(oneAgain), "j"(product), "l"(cross));
		float newRot = vecXFloatVu(sum) * 0.5f;
		register s128 row0 __asm__("vf4") = vecLoadFree(pMoby->rMtx.m_v0.v);
		vecStore(work.dot, sum);
		register Hero *orientHero __asm__("$7") = 0;
		register int angle __asm__("$3");
		FLOAT_BITS_REG(angle, newRot);
		register s128 pair __asm__("$3") = vecSinCos(vecFromBitsFree(angle));
		register s128 row1 __asm__("vf5");
		VU0_ASM("lqc2 %0,%1" : "=j"(row1) : "m"(rot->m_v1.v));
		register float sn __asm__("$f1") = vecXFloat(pair);
		register float cs __asm__("$f0") = vecXFloat(wordsYzxFree(pair));
		VU0_ASM("vopmsub.xyz %0,%0,%1" : "+j"(dir) : "j"(gravity), "l"(cross));
		register int sBits __asm__("$2");
		FLOAT_BITS_ORDERED(sBits, sn);
		register s64 sinArg __asm__("$3") = sBits;
		register s128 sinVec __asm__("vf1");
		VU0_OP("qmtc2.ni %1,%0" : "=j"(sinVec) : "r"(sinArg));
		register int cBits __asm__("$9");
		FLOAT_BITS_REG(cBits, cs);
		register u64 high __asm__("$2") = (u64)cBits << 32;
		register s128 hi __asm__("$2");
		MMI_OP("pcpyld %0,%1,$0" : "=r"(hi) : "r"(high));
		dir = vecScale3(dir, sinVec);
		dir = vecCopyWFree(dir, vecFromBitsFree(hi));
		register s128 row2 __asm__("vf6");
		VU0_ASM("lqc2 %0,%1" : "=j"(row2) : "m"(rot->m_v2.v));

		register s128 input __asm__("vf15") = vecCopyFree(dir);
		register s128 r0 __asm__("vf27");
		register s128 r1 __asm__("vf28");
		register s128 r2 __asm__("vf29");
		VU0_OP("vcallms %4\n\tvnop" : "=j"(r0), "=j"(r1), "=j"(r2), "+j"(input) : "i"(VU0_QUAT_TO_MATRIX) : "vf17", "vf22", "vf23", "vf24", "vf25", "vf26");
		work.trig[0] = sn;
		work.trig[1] = cs;
		newMtx.m_v0.v = r0;
		temp->m_v1.v = r1;
		temp->m_v2.v = r2;
		register s128 x __asm__("vf1");
		VU0_ASM("lqc2 %0,%1" : "=j"(x) : "m"(newMtx.m_v0.v));
		register s128 output __asm__("vf2") = stickyRow(row0, x, r1, r2);
		acc = accMulXToken(x, row1);
		pMoby->rMtx.m_v0.v = output;
		acc = accMaddY(acc, r1, row1);
		output = accMaddZEndFree(r2, row1, acc);
		acc = accMulXToken(x, row2);
		rot->m_v1.v = output;
		acc = accMaddY(acc, r1, row2);
		x = accMaddZEndFree(r2, row2, acc);
		rot->m_v2.v = x;

		update8244_t *pv = (update8244_t *)pMoby->pVar;
		pv->lastPos = pMoby->pos;
		pMoby->pos.v = vecAdd3Free(pMoby->pos.v, pv->vel.v);
		WPN_VelOrientExternal(pv->velOrientIndex, pv->vel, orientTarget, orientHero);
		WPN_AddGravity(*pos, pv->vel, 0.0033333334f);
		if (WPN_RC3InitWeaponsOnMovingTrain(0))
			WPN_AddHeroExternal_Pos(*pos, *pos, 0);
		Sticky_FX(pMoby, 0.0f, 1.0f);

		s128 scale = vecFromBitsFree(WORDS_CONST_X(0x3dcccccd));
		s128 vel = vecLoadFree(pVar->vel.v);
		Hero *player = MyHero;
		register s128 prev __asm__("vf2");
		VU0_ASM("lqc2 %0,%1" : "=j"(prev) : "m"(pVar->lastPos.v));
		s128 offset = vecScale3(vel, scale);
		s128 cur = vecLoadFree(pMoby->pos.v);
		collision.start.v = vecSub3Free(prev, offset);
		collision.end.v = vecAdd3Free(cur, vecScale3Free(pVar->vel.v, scale));
		player->pMoby->collData = 0;
		if (CollLine_Fix(&collision.start, &collision.end, 0, pMoby, 0)) {
			moby *target = CollOutput.pMoby;
			int ignore = target && (target->oClass == 0x1865 || target->oClass == 0 || target->oClass == 0x1885 || target->oClass == 0xc5d);
			if ((u8)ignore != 0)
				MB_setState(pMoby, 0, -1);
			else {
				COLLOUTPUT *result = &CollOutput;
				moby *other = result->pMoby;
				int valid = false;
				if (other) {
					int crate = MB_isCrate(other);
					valid = (crate == 0);
				}
				if ((u8)valid) {
					pVar->stickVars.pTarget = result->pMoby;
					MB_setState(pMoby, 2, -1);
				} else {
					MB_setState(pMoby, 1, -1);
					pVar->bounceTimer = 10;
					pVar->stickVars.hitNormal = result->normal;
					pVar->vel.v = VecReflect3(pVar->vel.v, pVar->stickVars.hitNormal.v);
				}
			}
		}

		moby *hero = MyHero->pMoby;
		hero->collData = (int *)hero->pClass->collision;
		if (CollSphere_Fix(pos, 0, (*(Hero *volatile *)&MyHero)->pMoby, 1.5f) && CollOutput.pMoby && !MB_isCrate(CollOutput.pMoby)) {
			moby *hit = CollOutput.pMoby;
			if (hit && hit->pClass && hit->pClass->type == 5 && hit->oClass != 0x1ae6 && hit->oClass != 0xc5d) {
				pVar->stickVars.pTarget = hit;
				MB_setState(pMoby, 2, -1);
			}
		}

		register vec4 *downPtr __asm__("$5") = &collision.down;
		register vec4 *ground __asm__("$16") = downPtr;
		WPN_GetUp(*pos, *downPtr, 0);
		register s128 vec __asm__("vf4") = vecLoad(collision.down.v);
		register int b __asm__("$2");
		FLOAT_BITS_ORDERED(b, -1.0f);
		register s128 coef __asm__("vf5") = vecLoad(collision.one);
		register s128 factor __asm__("vf2") = vecFromBitsFree(b);
		register s128 a __asm__("vf3") = vecCopyFree(vec);
		register s128 lengthSq __asm__("vf1") = vecSum3SelfFree(vecSquareFree(a), coef);
		qRsqrt(factor, lengthSq);
		int test = vecBits(lengthSq);
		newMtx.m_v0.v = lengthSq;
		if (test) {
			qWait();
			a = qScale3(vecCopy(vec));
		} else {
			a = vecClear3Free(a);
		}
		collision.down.v = a;
		collision.down.v = vecAdd3Free(pMoby->pos.v, collision.down.v);
		FastDecTimer___dupe2(&pVar->lifeTimer);
		if (pVar->lifeTimer < 10 && CollLine_Fix(pos, ground, 0, pMoby, 0))
			MB_setState(pMoby, 4, -1);
		break;
	}
	case 2:
		Sticky_StickingState___dupe2(pMoby, pVar->stickVars, M8244_UpdatePosition, 60, pVar->lastPos, 0, 3, 4, true);
		break;
	case 3:
		Sticky_StuckState(pMoby, pVar->stickVars, 180, 4, true);
		break;
	case 1:
		if (!FastDecTimer___dupe2(&pVar->bounceTimer)) {
			pMoby->pos.v = vecAdd3Free(pMoby->pos.v, pVar->vel.v);
			WPN_VelOrientExternal(pVar->velOrientIndex, pVar->vel, 0, 0);
			WPN_AddGravity(pMoby->pos, pVar->vel, 0.0033333334f);
			WPN_AddHeroExternal_Pos(pMoby->pos, pMoby->pos, 0);
		} else
			MB_setState(pMoby, 4, -1);
		break;
	case 4:
	{
		register vec4 *end __asm__("$5") = &collision.up;
		vec4 *floor = end;
		register vec4 *orig __asm__("$16") = &pMoby->pos;
		WPN_GetUp(*orig, *end, 0);
		register vec4 *position __asm__("$17") = orig;
		register s128 vec __asm__("vf5") = vecLoad(collision.up.v);
		register s128 coef __asm__("vf1") = vecOne();
		register int b __asm__("$2");
		FLOAT_BITS_ORDERED(b, -20.0f);
		register s128 factor __asm__("vf3") = vecFromBitsFree(b);
		register s128 a __asm__("vf4") = vecCopyFree(vec);
		register s128 sq __asm__("vf2");
		VU0_OP("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(a));
		register s128 lengthSq __asm__("vf1") = accAddZFree(coef, sq, accSum2Free(sq));
		qRsqrt(factor, lengthSq);
		int test = vecBits(lengthSq);
		newMtx.m_v0.v = lengthSq;
		if (test) {
			qWait();
			a = qScale3(vecCopy(vec));
		} else {
			a = vecClear3Free(a);
		}
		collision.up.v = a;
		a = vecAdd3Free(a, pMoby->pos.v);
		collision.up.v = a;
		if (CollLine_Fix(position, floor, 2, pMoby, 0))
			collision.up = CollOutput.ip;
		SpawnMoby_8263(pVar->pParent, MyHero, *position, *floor);
		sound_MobyPlay(0, 0, pMoby);
		activeCharge = 0;
		DeleteMoby(pMoby);
		break;
	}
	}
}

JUNK_ASM(func_00422A00,
	"\tsw $3, 0($6)\n"
	"\tnop\n");

GAME_SECTION(M8244_UpdatePosition) void M8244_UpdatePosition(moby *pMoby)
{
	update8244_t *pVar = (update8244_t *)pMoby->pVar;
	pVar->lastPos = pMoby->pos;
	pMoby->pos.v = vecAdd3Free(pMoby->pos.v, pVar->vel.v);
	WPN_VelOrientExternal(pVar->velOrientIndex, pVar->vel, 0, 0);
	WPN_AddGravity(pMoby->pos, pVar->vel, 0.0033333334f);
	if (WPN_RC3InitWeaponsOnMovingTrain(0))
		WPN_AddHeroExternal_Pos(pMoby->pos, pMoby->pos, 0);
}
}
