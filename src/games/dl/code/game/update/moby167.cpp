#include "common.h"
#include "game_section.h"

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

static inline s128 meshOnes()
{
	s128 v;
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(v));
	return v;
}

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

/* D25a: Load the height bits into a GPR for the VU transfer. */
#define MESH_LOAD_HEIGHT(src) __extension__({ s128 value; __asm__("lw %0, %1" : "=r"(value) : "m"(src)); value; })

static inline s128 meshRead(const s128 &value)
{
	s128 bits;
	__builtin_memcpy(&bits, &value, sizeof(bits));
	return bits;
}

static inline s128 meshZeros()
{
	return THRUSTER_PAIR(0, 0);
}

static inline s128 meshResize(s128 *at, s128 weight, float length)
{
	s128 saved[1];
	s128 scale = vecFromBitsFree(floatBits(length));
	s128 v = *at;
	s128 r = v;
	s128 wt = weight; s128 sq = vecSquareFree(r), sum;
	s32 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(wt), "j"(sq), "l"(acc));
	s32 state;
	s128 axis; VU0_OP("vmove.xyzw %0,%1" : "=j"(axis) : "j"(v)); VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(state));
		r = qScale3Free(axis);
	} else {
		r = vecClear3Free(r);
	}
	return r;
}

#include "quad.h"
#include "camera.h"

extern "C" {
	int IsFPSModeActive(Hero *);
	float FastAddRots(float, float);
	void GetMobyJointLocs(moby *, int, int *, vec4 *);
	u64 GetEffectTex(int, int);
	void DrawQuad___dupe4(void *, QuadDef *, mtx4 *, int);
	void ZAddGSRegister(void *, int, u64, int);
	void FastDrawStripInit();
	void FastDrawStrip(int, vec3 *, u32 *, float (*)[2], int);
	extern int FXReg[2];
	extern vec3 _M167_Xform_StripXYZ0[];
	extern u32 _M167_StripRGBA0[];
	extern float _M167_StripST0[][2], _167_STs_Sq[][2];
	extern s128 D_003CD7C0[], D_003CED30[], D_003CED70[];
	s128 *_M167_StripXYZ0 GAME_GP_DATA = D_003CD7C0;
	s128 *_167_Verts_Sq GAME_GP_DATA = D_003CED30;
	s128 *_167_Verts_Sq2 GAME_GP_DATA = D_003CED70;
	float thursterFpsBack GAME_GP_DATA = 0.25f;
	float thursterFpsUp GAME_GP_DATA = 0.25f;
	float thursterFpsLr GAME_GP_DATA = 0.25f;
	float thursterFpsTVert GAME_GP_DATA = 0.11f;
	typedef struct meshIds {
		/* 0x00 */ int id[2];
	} meshIds_t;
	extern meshIds_t M167_joints0[] __asm__("D_21E6F0");
	extern meshIds_t M167_joints1[] __asm__("D_21E6F8");
}

static inline void meshNormal(s128 *unit)
{
	s128 saved[2], prod, sum;
	int q, acc;
	prod = meshRead(vecProductFree(*unit, *unit));
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(meshOnes()), "j"(prod), "l"(acc));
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

static inline s128 meshCross(s128 a, s128 b)
{
	int acc;
	s128 r;
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(a), "j"(b));
	VU0_OP("vopmsub.xyz %0,%2,%3" : "=j"(r) : "l"(acc), "j"(b), "j"(a), "0"(b));
	return r;
}

static inline s128 meshRot(s128 v)
{
	s128 r;
	VU0_OP("vmr32.xyzw %0,%1" : "=j"(r) : "j"(v));
	return r;
}

#define MESH_ROW(val, x, y, z, w, acc, result) __extension__({ result; VU0_OP("vmulax.xyzw ACC,%1,%2x" : "=l"(acc) : "j"(x), "j"(val)); VU0_OP("vmadday.xyzw ACC,%2,%3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(val)); VU0_OP("vmaddaz.xyzw ACC,%2,%3z" : "=l"(acc) : "0"(acc), "j"(z), "j"(val)); VU0_OP("vmaddw.xyzw %0,%2,%3w" : "=j"(r_) : "l"(acc), "j"(w), "j"(val)); r_; })

static inline s128 meshPoint(s128 v, const mtx4 &m)
{
	int acc;
	return MESH_ROW(v, m.m_v0.v, m.m_v1.v, m.m_v2.v, m.m_v3, acc, s128 r_);
}

static inline void meshJoints(moby *pack, meshIds_t *ids, vec4 *points)
{
	meshIds_t joints = *ids;
	GetMobyJointLocs(pack, 2, (int *)&joints, points);
}

static inline void meshTurn(s128 *out, s128 v, const mtx4 &m)
{
	s128 r[1];
	r[0] = meshPoint(v, m);
	*out = r[0];
}

static inline void meshVertex(vec3 *out, s128 v, const mtx4 &m)
{
	s128 r[1], temp, zt;
	float y, z;
	r[0] = meshPoint(v, m);
	float x = vecLowFloat(r[0]);
	MMI_OP("prot3w %1,%2\n\tmtc1 %1,%0" : "=f"(y), "=&r"(temp) : "r"(r[0]));
	MMI_OP("pextuw %1,$0,%2\n\tmtc1 %1,%0" : "=f"(z), "=&r"(zt) : "r"(r[0]));
	out->x = x;
	out->y = y;
	out->z = z;
}

static inline void meshDirection(vec4 *v, s128 lanes, float length)
{
	float heading[2];

	heading[0] = vecLowFloat(lanes);
	heading[1] = vecLowFloat(__builtin_prot3w(lanes));
	s128 xy = floatsJoinXy(heading[1] * length, heading[0] * length);
	s128 xyz = WORDS_JOIN_XY_ZW(xy, meshZeros());

	VU0_OP("vmove.xyz %0,%1" : "+j"(*v) : "j"(xyz));
}

static inline s128 meshUnit()
{
	register s128 unit __asm__("vf6");
	VU0_OP("vmove.xyzw %0,vf0" : "=j"(unit));
	return unit;
}

static inline void meshIdentity(mtx4 &m)
{
	s128 w = meshUnit(), z = meshRot(w), y = meshRot(z), x = meshRot(y);
	m.m_v3.v = w;
	m.m_v2.v = z;
	m.m_v1.v = y;
	m.m_v0.v = x;
}

static inline void meshCopy(mtx3 &m, const mtx4 &mat)
{
	m.m_v0 = mat.m_v0;
	m.m_v1 = mat.m_v1;
	m.m_v2 = mat.m_v2;
}

extern "C" GAME_SECTION(_167_DrawMesh) void _167_DrawMesh(moby *pMoby)
{
	QuadDef quad;
	mtx4 matrix;
	update167_t *pVar;
	union {
		vec4 points[2];
		float firstPointX;
	};
	vec4 vtmp2, vtmp1, vtmp0;
	vec4 back, offset;
	s128 up, right, w;
	register int i __asm__("$21");
	int acc, two;
	int ix;
	/* Retail emits empty vec4 construction loops for the quad and both joints. */
	int left;
	for (left = 3; left != -1; --left) {}
	pVar = (update167_t *)pMoby->pVar;
	for (left = 1; left != -1; --left) {}
	two = 2;
	moby *pack = MyHero->gadgets[3].pMoby;
	if (!pack || (pack->oClass != 0x260 && pack->oClass != 0x96c))
		return;
	quad.tex1 = 0xff9000000260ULL;
	quad.alpha = 0x8000000048ULL;
	quad.clamp = 0;
	if (IsFPSModeActive(MyHero) == 2) {
		s128 lanes0 = fxuSinCos(FastAddRots(MyHero->fps.fVars.z_rot, pVar->thruster ? 1.5707964f : -1.5707964f)); meshDirection(&offset, meshRead(lanes0), thursterFpsLr);
		float angle = FastAddRots(MyHero->fps.fVars.z_rot, 3.1415927f);
		register s128 x __asm__("$3"); register s128 bits __asm__("$3");
		int vf15;
		FLOAT_BITS_REG(x, angle);
		VU0_OP("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(x) : "vf15");
		VU0_OP("vcallms %3\n\tqmfc2.i %0, $vf15" : "=r"(bits), "=h"(vf15) : "h"(vf15), "i"(VU0_SIN_COS) : "vf15", "lo");

		float heading[2];

		heading[0] = vecLowFloat(bits);
		register s128 y __asm__("$2"); MMI_OP("prot3w %0,%1" : "=r"(y) : "r"(bits)); heading[1] = vecLowFloat(y);
		s128 xy = floatsJoinXy(heading[1] * thursterFpsBack, heading[0] * thursterFpsBack);
		s128 xyz = WORDS_JOIN_XY_ZW(xy, meshZeros());
		vec4 r; VU0_OP("vmove.xyz %0,%1" : "=j"(r) : "j"(xyz), "0"(back));
		r.v = vecAdd3Free(r.v, MyHero->pos.v);
		r.v = vecAdd3Free(r.v, offset.v);
		r.v = vecAddZFree(r.v, MESH_LOAD_HEIGHT(thursterFpsUp));
		points[0].v = points[1].v = r.v;
		points[1].v = vecAddZFree(points[1].v, MESH_LOAD_HEIGHT(thursterFpsTVert));
	} else if (pVar->thruster)
		meshJoints(pack, M167_joints0, points);
	else
		meshJoints(pack, M167_joints1, points);
	{
		s128 y = THRUSTER_PAIR(0, 0x3f800000);
		up = WORDS_JOIN_XY_ZW(y, meshZeros());
	}
	vtmp2.v = vecSub3Free(points[0].v, points[1].v);
	meshNormal(&vtmp2.v);
	vtmp2.v = vecCopyWFree(vtmp2.v, thrusterW());
	vtmp1.v = meshCross(vtmp2.v, up);
	meshNormal(&vtmp1.v);
	w = thrusterW();
	/* D25a: SN GCC uses the first two repeated assignments for scheduling and emits one store. */
	matrix.m_v2 = vtmp2;
	vtmp1.v = vecCopyWFree(vtmp1.v, w);
	matrix.m_v2 = vtmp2;
	matrix.m_v0 = vtmp1;
	matrix.m_v1.v = vecCopyWFree(meshCross(vtmp1.v, vtmp2.v), w);
	matrix.m_v2 = vtmp2;
	firstPointX = 1.0f;
	/* Retail reads the fourth row before initializing it. */
	meshCopy(pMoby->rMtx, matrix);
	__builtin_memcpy(&pMoby->pos, &matrix.m_v3, sizeof(vec4));
	{
		mtx4 view;
		mtx4 local;
		mtx4 glow;
		s128 place;
		meshIdentity(local);
		s128 lanes;
		int hi;
		int lo;
		WORDS_CONST_PAIR(lanes, lo, hi, 0, 0);
		s128 zbits;
		int zlo;
		int whi;
		WORDS_CONST_PAIR(zbits, zlo, whi, 0xbd99999a, 0x3f800000);
		local.m_v3.v = WORDS_JOIN_XY_ZW(lanes, zbits);
		s128 b0 = matrix.m_v0.v;
		s128 b1 = matrix.m_v1.v;
		view.m_v0.v = MESH_ROW(local.m_v0.v, b0, b1, matrix.m_v2.v, matrix.m_v3, acc, s128 r_);
		view.m_v1.v = MESH_ROW(local.m_v1.v, b0, b1, matrix.m_v2.v, matrix.m_v3, acc, s128 r_);
		view.m_v2.v = MESH_ROW(local.m_v2.v, b0, b1, matrix.m_v2.v, matrix.m_v3, acc, s128 r_);
		view.m_v3.v = MESH_ROW(local.m_v3.v, b0, b1, matrix.m_v2.v, matrix.m_v3, acc, s128 r_);
		quad.tex0 = GetEffectTex(12, 1);
		for (ix = 0, i = 0; i < 4; ++ix, ++i) {
			quad.rgba[ix] = 0x80808080;
			if (!i || i == two)
				quad.xyzw[ix].v = __extension__({
					s128 *ptr = _167_Verts_Sq;
					register float bits __asm__("$3") = pVar->scaleSq;
					s128 sc;
					VU0_ASM("qmtc2.ni %1,%0" : "=j"(sc) : "r"(bits));
					s128 pt = ptr[ix];
					vecScale3Free(pt, sc);
				});
			else {
				s128 *base = _167_Verts_Sq;
				register float bits __asm__("$3") = pVar->scaleSq;
				register s128 sc __asm__("vf3");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(sc) : "r"(bits));
				register s128 zero __asm__("$0");
				float low;
				VEC_LOW_ORDERED(low, zero);
				s128 pt = base[ix];
				quad.xyzw[ix].v = vecScale3Free(pt, sc);
				thrusterLower(&quad.xyzw[ix].v, wordsFromFloat(MB_randRange(low, 0.1f)));
			}
			quad.st[ix][0] = _167_STs_Sq[ix][0];
			quad.st[ix][1] = _167_STs_Sq[ix][1];
		}
		DrawQuad___dupe4(FXReg, &quad, &view, 0);
		for (ix = 0, i = 0; i < 4; ++ix, ++i) {
			s128 *ptr = _167_Verts_Sq2;
			if (!i || i == 2)
				quad.xyzw[ix].v = __extension__({
					register float bits __asm__("$3") = pVar->scaleSq;
					register s128 sc __asm__("vf3");
					VU0_ASM("qmtc2.ni %1,%0" : "=j"(sc) : "r"(bits));
					s128 pt = ptr[ix];
					vecScale3Free(pt, sc);
				});
			else {
				register float bits __asm__("$3") = *(volatile float *)&pVar->scaleSq;
				register s128 sc __asm__("vf5");
				VU0_ASM("qmtc2.ni %1,%0" : "=j"(sc) : "r"(bits));
				register s128 zero __asm__("$0");
				float low;
				VEC_LOW_ORDERED(low, zero);
				s128 pt = ptr[ix];
				quad.xyzw[ix].v = vecScale3Free(pt, sc);
				thrusterLower(&quad.xyzw[ix].v, wordsFromFloat(MB_randRange(low, 0.1f)));
			}
		}
		DrawQuad___dupe4(FXReg, &quad, &view, 0);
		quad.tex0 = GetEffectTex(11, 1);
		place = vecScale3Free(matrix.m_v2.v, WORDS_CONST_X(0xbe051eb8));
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(place) : "j"(matrix.m_v3));
		/* The billboard also uses the previous contents of glow.m_v3.v. */
		vtmp0.v = vecSub3Free(Camera.pos.v, vecLoadFree(glow.m_v3.v));
		meshNormal(&vtmp0.v);
		right = meshCross(MyHero->ground.gravity.v, vtmp0.v);
		right = meshResize(&right, meshOnes(), -1.0f);
		up = meshCross(vtmp0.v, right);
		glow.m_v0.v = vtmp0.v;
		glow.m_v1.v = right;
		glow.m_v2.v = up;
		glow.m_v3.v = place;
		register s128 scale __asm__("vf5") = wordsConstX(0x3dcccccd);
		quad.rgba[0] = quad.rgba[1] = quad.rgba[2] = quad.rgba[3] = 0x7f2020ff;
		for (int j = 0; j < 4; ++j) {
			s128 point = _167_Verts_Sq[j];
			VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(point) : "j"(scale));
			quad.xyzw[j].v = point;
			meshTurn(&quad.xyzw[j].v, quad.xyzw[j].v, glow);
		}
		DrawQuad___dupe4(FXReg, &quad, 0, 0);
		ZAddGSRegister(FXReg, 6, GetEffectTex(13, 1), 0);
		ZAddGSRegister(FXReg, 0x42, quad.alpha, 0);
		ZAddGSRegister(FXReg, 8, 0, 0);
		ZAddGSRegister(FXReg, 0x14, 0xff9000000260ULL, 0);
		ZAddGSRegister(FXReg, 0x4a, 0, 0);
		FastDrawStripInit();
		for (ix = 0, i = 0; i < 196; ++ix, ++i) {
			int bits;
			__builtin_memcpy(&bits, &pVar->scale, 4);
			register s128 scale __asm__("vf6");
			s128 vertex = vecLoad(_M167_StripXYZ0[ix]);
			VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(bits));

			vec3 *pos = &_M167_Xform_StripXYZ0[ix];
			float uv = _M167_StripST0[ix][1];
			vertex = vecScale3(vertex, scale);
			meshVertex(pos, vertex, matrix);
			_M167_StripST0[ix][1] = uv - 0.025f;
			if (_M167_StripST0[ix][1] < -7.0f)
				_M167_StripST0[ix][1] += 7.0f;
		}
		FastDrawStrip(0x94, _M167_Xform_StripXYZ0, _M167_StripRGBA0, _M167_StripST0, 1);
		FastDrawStrip(0x32, _M167_Xform_StripXYZ0+0x92, _M167_StripRGBA0+0x92, _M167_StripST0+0x92, 1);
	}
}
#undef MESH_ROW
#undef MESH_LOAD_HEIGHT


#undef THRUSTER_PAIR
#undef THRUSTER_TURN
