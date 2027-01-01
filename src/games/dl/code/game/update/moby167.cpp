#include "common.h"
#include "game_section.h"

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/update/moby167", _167_DrawMesh);

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00426A28,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "guber/Hero.h"
#include "guber/HeroInitBodyState.h"
#include "pad.h"
#include "partfunc.h"

typedef struct update167 {
	/* 0x00 */ int timer;
	/* 0x04 */ int thruster;
	/* 0x08 */ moby *pPack;
	/* 0x0c */ int lastRec;
	/* 0x10 */ vec4 lastPos;
	/* 0x20 */ float scale;
	/* 0x24 */ float edgeScale;
	/* 0x28 */ float edgeScaleSm;
	/* 0x2c */ float scaleSq;
	/* 0x30 */ float scaleSub;
	/* 0x34 */ float edgeScaleSub;
	/* 0x38 */ float edgeScaleSmSub;
	/* 0x3c */ float scaleSqSub;
	/* 0x40 */ float txScroll;
	/* 0x44 */ float txEdgeScroll;
	/* 0x48 */ int pad[2];
} update167_t;

typedef struct part074Fixed {
	/* 0x00 */ int beginColor;
	/* 0x04 */ int endColor;
	/* 0x08 */ short maxScale;
	/* 0x0a */ short startScale;
	/* 0x0c */ int lifeSpan;
} part074Fixed_t;

extern "C" {
extern Hero *MyHero;
extern PAD *pPad0;
extern void *pRegistered_PostDraws;
int Pad_MappedPad(int, int);
int FastDecTimer(int &);
void GetMobyJointWorld(moby *, int, vec4 &);
s128 MB_RandomizeVector(float);
float MB_randRange(float, float);
PartInstance *SpawnPart_074(moby *, vec4 &, vec4 &, part074Fixed_t *, int);
void _167_CreatePartFx(moby *);
void _167_DrawMesh(moby *);
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);

part074Fixed_t M167_P1 GAME_GP_DATA = { 0xcfff0000, 0xcf0000, -10, 40, 5 };
part074Fixed_t M167_P2 GAME_GP_DATA = { 0x6000ffff, 0x80, -10, 40, 6 };
part074Fixed_t M167_P3 GAME_GP_DATA = { 0xefff7f4f, 0xff0000, -20, 30, 4 };
}

static inline s128 thrusterW()
{
	int bits;
	u64 zw;
	s128 w;
	MMI_OP("li %0,%2\n\tdsll32 %1,%0,0" : "=r"(bits), "=r"(zw) : "i"(0));
	MMI_OP("pcpyld %0,%1,$0" : "=r"(w) : "r"(zw));
	return w;
}

static inline void scatterThruster(vec4 &jPos, vec4 &pos2, vec4 &pos3, vec4 &pos4, float range)
{
	// Retail sets W first. The random vectors replace all three positions before use.
	s128 blank;
	blank = vecCopyWFree(blank, thrusterW());
	pos2.v = blank;
	pos3.v = blank;
	pos4.v = blank;
	MB_RandomizeVector(range);
	pos2.v = MB_RandomizeVector(range);
	pos3.v = MB_RandomizeVector(range);
	pos4.v = MB_RandomizeVector(range);
	pos2.v = vecAdd3Free(jPos.v, pos2.v);
	pos3.v = vecAdd3Free(jPos.v, pos3.v);
	pos4.v = vecAdd3Free(jPos.v, pos4.v);
}

extern "C" GAME_SECTION(UpdateMoby_167) void UpdateMoby_167(moby *pMoby)
{
	update167_t *pVar = (update167_t *)pMoby->pVar;
	int rocketsOn = 0;
	vec4 jPos, pos2, pos3, pos4, vel;
	moby *pkMoby;
	s128 zw, zy;
	float kick, speedmul, spread;
	if (pMoby->state == 1 || pMoby->state == 3) {
		Hero *hero = MyHero;
		if ((u32)(hero->state - HERO_STATE_FLIP_JUMP) < 4 ||
			(hero->state == HERO_STATE_LEDGE_JUMP && hero->anim.mayaFrm >= 6.0f && hero->anim.mayaFrm <= 16.0f)) {
			if (!MyHero->jump.descend)
				rocketsOn = 1;
		}
		if (MyHero->state == HERO_STATE_JET && (pPad0->bits & Pad_MappedPad(0x40, 0)))
			rocketsOn = 1;
		if (MyHero->state == HERO_STATE_CHARGE_JUMP) {
			if (MyHero->timers.state < 44)
				rocketsOn = 1;
		}
		if (MyHero->state == HERO_STATE_ROCKET_STOMP) {
			if (MyHero->timers.state < 15 || (MyHero->timers.state >= 34 && MyHero->ground.offGood))
				rocketsOn = 1;
		}
		if (MyHero->state == HERO_STATE_GLIDE)
			rocketsOn = 1;
		if (MyHero->state == HERO_STATE_JET)
			rocketsOn = 1;
	}
	switch (pMoby->state) {
	case 0:
		pMoby->state = 1;
		pMoby->updateDist = 0xff;
		pMoby->pos.v = vecAddZFree(pMoby->pos.v, WORDS_CONST_X(0x3f000000));
		pMoby->modeBits |= 1;
		break;
	case 1:
		if (rocketsOn) {
			pMoby->state = 2;
			pVar->timer = 2;
			pVar->scaleSub = 0.00625f;
			pVar->edgeScaleSub = 0.1f;
			pVar->edgeScaleSmSub = 0.025f;
			pVar->scaleSqSub = 0.0125f;
			pVar->scale = 0.0f;
			pVar->edgeScale = 0.0f;
			pVar->edgeScaleSm = 0.0f;
			pVar->scaleSq = 0.0f;
		}
		break;
	case 2:
		pVar->scale += pVar->scaleSub;
		pVar->edgeScale += pVar->edgeScaleSub;
		pVar->edgeScaleSm += pVar->edgeScaleSmSub;
		pVar->scaleSq += pVar->scaleSqSub;
		pVar->pPack = (*(Hero *volatile *)&MyHero)->gadgets[3].pMoby;
		if (FastDecTimer(pVar->timer)) {
			pMoby->state = 3;
			pVar->scale = 0.0125f;
			pVar->edgeScale = 0.2f;
			pVar->edgeScaleSm = 0.05f;
			pVar->lastRec = 0;
			pVar->scaleSq = 0.025f;
		}
		break;
	case 3:
		pVar->pPack = pkMoby = MyHero->gadgets[3].pMoby;
		speedmul = 0.1f;
		zy = WORDS_CONST_X(0);
		zw = thrusterW();
		// The four component writes replace every lane before velocity is used.
		vel.v = vecSetXFree(vel.v, WORDS_CONST_X(0));
		vel.v = vecSetYFree(vel.v, zy);
		vel.v = vecCopyWFree(vel.v, zw);
		vel.v = vecSetZFree(vel.v, WORDS_CONST_X(0));
		if (pVar->thruster)
			GetMobyJointWorld(pkMoby, 1, jPos);
		else
			GetMobyJointWorld(pkMoby, 3, jPos);
		spread = 0.025f;
		scatterThruster(jPos, pos2, pos3, pos4, spread);
		kick = -(MB_randRange(30.0f, 40.0f) * (1.0f / 60.0f)) * speedmul;
		vel.v = vecSetZFree(vel.v, wordsFromFloat(kick));
		SpawnPart_074(pMoby, pos2, vel, &M167_P1, 1);
		kick = -(MB_randRange(30.0f, 40.0f) * (1.0f / 60.0f)) * speedmul;
		vel.v = vecSetZFree(vel.v, wordsFromFloat(kick));
		SpawnPart_074(pMoby, pos3, vel, &M167_P2, 1);
		kick = -(MB_randRange(30.0f, 40.0f) * (1.0f / 60.0f)) * speedmul;
		vel.v = vecSetZFree(vel.v, wordsFromFloat(kick));
		SpawnPart_074(pMoby, pos4, vel, &M167_P3, 1);
		if (!rocketsOn) {
			pMoby->state = 4;
			pVar->timer = 8;
			pVar->scaleSub = 0.0015625f;
			pVar->edgeScaleSub = spread;
			pVar->edgeScaleSmSub = 0.00625f;
			pVar->scaleSqSub = 0.003125f;
		} else {
			pVar->scale = 0.0125f;
			_167_CreatePartFx(pMoby);
		}
		break;
	case 4:
		if (FastDecTimer(pVar->timer)) {
			pMoby->state = 1;
		} else {
			pVar->scale -= pVar->scaleSub;
			pVar->edgeScale -= pVar->edgeScaleSub;
			pVar->edgeScaleSm -= pVar->edgeScaleSmSub;
			pVar->scaleSq -= pVar->scaleSqSub;
			pVar->pPack = (*(Hero *volatile *)&MyHero)->gadgets[3].pMoby;
			RegisterDrawFunction(pRegistered_PostDraws, _167_DrawMesh, pMoby);
		}
		break;
	}
}

#include "fxuEuler.h"
extern "C" {
extern int worldUpdateTime;
float MB_randRot();
int MB_rand(int);
PartInstance *SpawnPart_021(vec4 &, vec4 &, int, int, float, int, int);
PartInstance *SpawnPart_023(vec4 &, float, float, float, int, vec4 &, float, int, int);
}

#define THRUSTER_PAIR(low, high) __extension__({ \
	int h_, l_; s128 pair_; \
	MMI_OP("li %0,%3\n\tli %1,%4\n\tpextlw %2,%0,%1" : "=r"(h_), "=r"(l_), "=r"(pair_) : "i"(high), "i"(low)); \
	pair_; })

#define THRUSTER_TURN(val, m, acc) __extension__({ \
	s128 v_ = (val), r_; const mtx3 *m_ = &(m); \
	VU0_OP("vmulax.xyzw ACC,%1,%2x" : "=l"(acc) : "j"(m_->m_v0.v), "j"(v_)); \
	VU0_OP("vmadday.xyzw ACC,%2,%3y" : "=l"(acc) : "0"(acc), "j"(m_->m_v1.v), "j"(v_)); \
	VU0_OP("vmaddaz.xyzw ACC,%2,%3z" : "=l"(acc) : "0"(acc), "j"(m_->m_v2.v), "j"(v_)); \
	VU0_OP("vmaddw.xyzw %0,vf0,%2w" : "=&j"(r_) : "l"(acc), "j"(v_)); \
	r_; })

static inline float thrusterDist(vec4 &a, vec4 &b)
{
	s128 saved[2];
	s128 d = vecSub3Free(a.v, b.v);
	s128 product = vecProductFree(d, d), sum, root;
	int acc, q;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(product));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(vecOneFree()), "j"(product), "l"(acc));
	saved[0] = sum;
	VU0_OP("vsqrt Q,%1x" : "=h"(q) : "j"(sum));
	VU0_ASM("vwaitq" : : "h"(q));
	VU0_OP("vaddq.x %0,vf0,Q" : "=j"(root) : "h"(q));
	saved[1] = root;
	return vecXFloatVu(root);
}

static inline void thrusterDirection(s128 *v, float angle, float length)
{
	float heading[2];
	s128 lanes = fxuSinCos(angle);
	heading[0] = vecLowFloat(lanes);
	heading[1] = vecLowFloat(__builtin_prot3w(lanes));
	s128 xy = floatsJoinXy(heading[1] * length, heading[0] * length);
	s128 xyz = WORDS_JOIN_XY_ZW(xy, THRUSTER_PAIR(0, 0));
	s128 r = *v;
	VU0_OP("vmove.xyz %0,%1" : "+j"(r) : "j"(xyz));
	*v = r;
}

static inline s128 thrusterClear(s128 v)
{
	VU0_OP("vsub.xyz %0,vf0,vf0" : "+j"(v));
	return v;
}

static inline s128 thrusterResize(s128 *at, s128 weight, float length)
{
	s128 v = *at, sum, out;
	s128 saved[2];
	s128 product = vecProductFree(v, v);
	int q;
	/* Track ACC through the second scratch slot, as in camera5.cpp. */
	VU0_OP("vadday.x ACC,%1,%1y" : "=m"(saved[1]) : "j"(product));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(weight), "j"(product), "m"(saved[1]));
	s128 r = v;
	saved[0] = sum;
	int bitsLength = floatBits(length);
	s128 scale;
	/* Keep both operations on one line so the assembler pads vrsqrt once. */
	VU0_OP("qmtc2.ni %1,%0" : "=j"(scale) : "r"(bitsLength)); VU0_OP("vrsqrt Q,%1x,%2x" : "=h"(q) : "j"(scale), "j"(sum));
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0,%0,Q" : "=j"(out), "=h"(q) : "0"(r), "1"(q));
	} else {
		s128 zero = thrusterClear(v);
		out = zero;
	}
	return out;
}

static inline void thrusterCopy(s128 *v, const s128 *other)
{
	*v = *other;
}

static inline void thrusterLower(s128 *v, s128 by)
{
	*v = vecSubZFree(*v, by);
}

static inline s128 thrusterGap(s128 *a, s128 *b)
{
	s128 s = *a;
	return vecSub3Free(*b, s);
}

static inline s128 thrusterTurn(s128 v, const mtx3 &m)
{
	int acc;
	return THRUSTER_TURN(v, m, acc);
}

extern "C" GAME_SECTION(_167_CreatePartFx) void _167_CreatePartFx(moby *pMoby)
{
	vec4 vec, pos;
	s128 delta, flat, ones;
	update167_t *pVar = (update167_t *)pMoby->pVar;
	float mul, dist, maxScale;
	int acc, i, count, smokeColor;
	PartInstance *pPart;

	/* Retail initializes only XYZ. The direction retains the previous stack W. */
	thrusterDirection(&vec.v, MB_randRot(), 0.05f);
	thrusterLower(&vec.v, wordsFromFloat(-MB_randRange(0.01f, 0.03f)));
	vec.v = thrusterTurn(vec.v, pMoby->rMtx);
	vec.v = vecAdd3Free(vec.v, MyHero->move.actualFromExternal.v);
	thrusterCopy(&pos.v, &pMoby->pos.v);
	if (MyHero->state == 125) {
		if (worldUpdateTime % 3 == 0)
			SpawnPart_021(pos, vec, 0x4f007fff, 0x1fffffff, 10000.0f, 10, 1);
	} else {
		SpawnPart_021(pos, vec, 0x4f007fff, 0x1fffffff, 10000.0f, 10, 1);
	}
	if (pVar->lastRec) {
		dist = thrusterDist(pVar->lastPos, pos);
		mul = dist * 0.5f;
		delta = vecSub3Free(pVar->lastPos.v, pos.v);
		for (i = 1; i < 2; ++i) {
			vec4 step;
			ones = vecOneFree();
			step.v = thrusterResize(&delta, ones, mul * (float)i);
			step.v = vecAdd3Free(pos.v, step.v);
			SpawnPart_021(step, vec, 0x4f007fff, 0x1fffffff, 10000.0f, 10, 1);
		}
	}
	pVar->timer = MB_rand(10);
	flat = THRUSTER_PAIR(0, 0);
	vec.v = WORDS_JOIN_XY_ZW(flat, THRUSTER_PAIR(0xbe99999a, 0x3f800000));
	vec.v = THRUSTER_TURN(vec.v, pMoby->rMtx, acc);
	pos.v = vecAdd3Free(pMoby->pos.v, vec.v);
	vec.v = WORDS_JOIN_XY_ZW(flat, THRUSTER_PAIR(0xbd99999a, 0x3f800000));
	vec.v = THRUSTER_TURN(vec.v, pMoby->rMtx, acc);
	vec.v = vecSetZFree(vec.v, WORDS_CONST_X(0x3ccccccd));
	vec.v = vecAdd3Free(vec.v, MyHero->move.actualFromExternal.v);
	maxScale = 1.075f;
	smokeColor = 0x808080;
	if (MyHero->state == 8) {
		vec.v = vecSubZFree(vec.v, WORDS_CONST_X(0x3daaaaab));
		smokeColor = 0xa0a0a0;
		maxScale = 1.0165f;
	}
	if (MyHero->state == 125) {
		vec.v = vecSubZFree(vec.v, WORDS_CONST_X(0x3d4cccce));
		smokeColor = 0xa0a0a0;
		maxScale = 1.037f;
	}
	pPart = SpawnPart_023(pos, 0.05f, 1.01f, maxScale, 6, vec, 30000.0f, smokeColor, 0);
	if (pPart)
		pPart->gs_alpha = 0x44;
	if (pVar->lastRec) {
		dist = thrusterDist(pVar->lastPos, pos);
		mul = dist * 0.16667f;
		count = 4;
		if (MyHero->state == 8)
			count = 2;
		if (MyHero->state == 125)
			count = 1;
		delta = thrusterGap(&pos.v, &pVar->lastPos.v);
		ones = vecOneFree();
		for (i = 1; i < count; ++i) {
			vec4 step;
			step.v = thrusterResize(&delta, ones, mul * (float)i);
			step.v = vecAdd3Free(pos.v, step.v);
			pPart = SpawnPart_023(step, 0.05f, 1.01f, maxScale, 6, vec, 30000.0f, smokeColor, 0);
			if (pPart)
				pPart->gs_alpha = 0x44;
		}
	}
	pVar->lastPos.v = pos.v;
	pVar->lastRec = 1;
}

#undef THRUSTER_PAIR
#undef THRUSTER_TURN
