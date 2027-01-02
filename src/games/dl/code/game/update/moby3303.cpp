#include "common.h"
#include "game_section.h"
#include "mathfunc_inline.h"
#include "vector.h"

#include "mobyutil.h"
#include "guber/Hero.h"
#include "mathutil.h"

typedef struct update3303 {
	/* 0x00 */ int partReferences_0;
	/* 0x04 */ int timer;
	/* 0x08 */ moby *pShineA;
	/* 0x0c */ moby *pShineB;
	/* 0x10 */ int pointLight;
	/* 0x14 */ float surgeRadius;
	/* 0x18 */ int miniMode;
	/* 0x1c */ Hero *pHero;
} update3303_t;

typedef struct risingSparkleParticle {
	/* 0x00 */ vec4 pos;
	/* 0x10 */ vec4 vel;
	/* 0x20 */ float in_size;
	/* 0x24 */ float out_size;
	/* 0x28 */ float rotSpeed;
	/* 0x2c */ float rot;
	/* 0x30 */ int startAlpha;
	/* 0x34 */ int alpha;
	/* 0x38 */ int color;
	/* 0x3c */ int life;
	/* 0x40 */ int maxLife;
	/* 0x44 */ moby *pParent;
	/* 0x48 */ int pad[2];
} risingSparkleParticle_t;

extern MathUtilities MU __asm__("D_222010");
extern vec4 M3303_DustPos[25];
extern risingSparkleParticle_t M3303_Sparkles[64];
float MB_randRange(float, float) __asm__("MB_randRange");
float MB_randRange2(float, float) __asm__("MB_randRange2");
float MB_randRot() __asm__("MB_randRot");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");


extern "C" GAME_SECTION(M3303_InitDust) void M3303_InitDust(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	for (int i = 0; i < 25; ++i) {
		float rad = MB_randRange(0.01f, 7.0f);
		float ang = MB_randRot();
		float elv = MB_randRange(0.0f, 3.1415927f);
		M3303_DustPos[i].v = MU.GetVectorSphere(rad, ang, elv);
		M3303_DustPos[i].v = vecAdd3Free(M3303_DustPos[i].v, pVar->pHero->cg.v);
	}
}

#include "partfunc.h"

float M3303_DUSTSCALE_A GAME_GP_DATA = 0.1375f;
float M3303_DUSTSCALE_B GAME_GP_DATA = 0.0275f;

extern "C" void WPN_GetUp(vec4 &, vec4 &, Hero *);
extern "C" PartInstance *SpawnPart_053(vec4 &, int, float, float, int, int, int, vec4, float, int);

static inline s128 dustResize(s128 grav, float len)
{
	vec4 saved[2];
	register s128 one __asm__("vf5") = vecOneFree();
	s128 scale = vecFromBits(floatBits(len));
	s128 work = vecCopyFree(grav);
	register s128 sq __asm__("vf1");
	s32 acc;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(work));
	VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0, %1, %0z" : "+j"(sq) : "j"(one), "l"(acc));

	int q;
	VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sq));
	saved[0].v = sq;
	int bits;
	VU0_OP("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sq));
	if (bits) {
		qWait();
		work = vecCopy(grav);
		VU0_OP("vmulq.xyz %0, %0, Q" : "+j"(work), "=h"(q) : "1"(q));
	} else {
		work = vecZero3Free();
	}
	return work;
}

extern "C" GAME_SECTION(M3303_DrawDust) void M3303_DrawDust(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	register s128 zero __asm__("$0");
	vec4 vel, grav;
	vel.v = zero;
	int color1 = 0x7f2020;
	int color2 = 0xff4040;
	vec4 *pos = M3303_DustPos;
	for (int i = 0; i < 25; ++i, ++pos) {
		int alpha = MB_randRangeInt(0, 0x6f) << 24;
		PartInstance *pPart = SpawnPart_053(*pos, 12, M3303_DUSTSCALE_A * 0.5f, M3303_DUSTSCALE_A,
			color1 | alpha, 0, 1, vel, 0.0f, 0);
		if (pPart)
			pPart->draw_dist = 0x74;
		pPart = SpawnPart_053(*pos, 12, M3303_DUSTSCALE_B * 0.5f, M3303_DUSTSCALE_B,
			color2 | alpha, 1, 1, vel, 0.0f, 0);
		if (pPart)
			pPart->draw_dist = 0x74;
		WPN_GetUp(((moby *)pVar->pHero->pMoby)->pos, grav, 0);
		s128 velocity = dustResize(grav.v, -0.0027777778f);
		s128 start = pos->v;
		grav.v = velocity;
		pos->v = vecAdd3Free(start, velocity);
	}
}

JUNK_ASM(func_00428600, "\tsltiu $2, $2, 1\n\tnop\n");

typedef struct risingSparkleEmitter {
	/* 0x00 */ vec4 pos;
	/* 0x10 */ float theta;
	/* 0x14 */ float thetaSpeed;
	/* 0x18 */ int life;
	/* 0x1c */ moby *pParent;
	/* 0x20 */ float perpDist;
	/* 0x24 */ int pad[3];
} risingSparkleEmitter_t;

extern risingSparkleEmitter_t M3303_SparkleEmitters[12];

extern "C" GAME_SECTION(M3303_AddSparkleEmitter) void M3303_AddSparkleEmitter(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	risingSparkleEmitter_t *slots = M3303_SparkleEmitters;
	int i = 0;
	do {
		register int stride __asm__("$2") = sizeof(risingSparkleEmitter_t);
		risingSparkleEmitter_t *p = (risingSparkleEmitter_t *)((u8 *)slots + i * stride);
		register moby *owner __asm__("$3") = p->pParent;
		if (!owner) {
			p->pParent = pMoby;
			p->theta = MB_randRot();
			float speed = MB_randRange2(1200.0f, 1400.0f);
			register float radians __asm__("$f1") = 0.017453292f;
			register float dt __asm__("$f2") = 0.016666668f;
			p->thetaSpeed = speed * radians * dt;
			register int life __asm__("$2") = 37;
			p->life = life;
			p->perpDist = MB_randRange(0.3f, 0.4f);
			vec4 grav;
			WPN_GetUp(pVar->pHero->pMoby->pos, grav, 0);
			s128 pos = pVar->pHero->pMoby->pos.v;
			s128 end = vecAdd3Free(pos, grav.v);
			s128 cross = pos;
			int acc;
			VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(end), "j"(pos));
			VU0_OP("vopmsub.xyz %0,%1,%2" : "+j"(cross) : "j"(pos), "j"(end), "l"(acc));
			s128 one = vecOneFree();
			s128 saved[2];
			s128 length = vecFromBitsFree(floatBits(p->perpDist));
			s128 r = vecCopyFree(cross);
			s128 sq = vecSum3SelfFree(vecSquareFree(r), one);
			int q;
			VU0_OP("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(length), "j"(sq));
			saved[0] = sq;
			if (vecBitsFree(sq)) {
				VU0_ASM("vwaitq" : : "h"(q));
				VU0_OP("vmulq.xyz %0, %0, Q" : "=j"(r) : "0"(cross));
			} else {
				VU0_OP("vsub.xyz %0, vf0, vf0" : "+j"(r));
			}
			p->pos.v = r;
			break;
		}
	} while (++i < 12);
}

extern "C" float FastAddRots(float, float);
extern "C" int FastDecTimer(int &);
extern "C" void M3303_AddSparkle(moby *, vec4 &, int);

static inline s128 sparkleSum(s128 v, s128 one)
{
	int acc;
	s128 sum;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(v));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(v), "l"(acc));
	return sum;
}

static inline void sparkleNormalize(s128 *unit, s128 weight, s128 flat)
{
	s128 saved[2];
	s128 sum = sparkleSum(vecSquareFree(*unit), weight);
	saved[0] = sum;
	int q;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(saved[0])) {
		VU0_ASM("vwaitq" : : "h"(q));
		s128 r = *unit;
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = flat;
	}
}

static inline s128 sparkleRise(s128 v, float length, s128 one)
{
	s128 saved[2];
	int bits;
	FLOAT_BITS_REG(bits, length);
	s128 scale = vecFromBitsFree(bits);
	s128 r = v;
	register s128 sum __asm__("vf1") = sparkleSum(vecSquareFree(r), one);
	int q;
	VU0_OP("vrsqrt Q,%1x,%2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(saved[0])) {
		VU0_OP("vwaitq" : : "h"(q));
		VU0_OP("vmulq.xyz %0,%0,Q" : "=j"(r), "=h"(q) : "0"(v), "1"(q));
	} else {
		VU0_OP("vsub.xyz %0,vf0,vf0" : "+j"(r));
	}
	return r;
}

static inline void sparkleQuat(s128 *out, const s128 *unit, float angle, s128 zero)
{
	s128 bits;
	FLOAT_BITS_REG(bits, angle * 0.5f);
	register s128 arg __asm__("vf15");
	s128 sc;
	VU0_OP("qmtc2.ni %1,%0" : "=j"(arg) : "r"(bits));
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sc), "+j"(arg) : "i"(VU0_SIN_COS));
	s128 r = vecScale3Free(*unit, sc);
	VU0_OP("vsuby.w %0,%1,%2y" : "+j"(r) : "j"(zero), "j"(sc));
	*out = r;
}

static inline void sparkleAxisQuat(s128 *out, const s128 *axis, float angle, s128 zero, s128 weight, s128 flat)
{
	s128 unit = *axis;
	sparkleNormalize(&unit, weight, flat);
	sparkleQuat(out, &unit, angle, zero);
}

static inline s128 sparkleSpin(s128 v, s128 quat, long root2Bits)
{
	s128 scale;
	VU0_OP("qmtc2 %1,%0" : "=j"(scale) : "r"(root2Bits));
	VU0_OP("vmulx.xyzw %0,%0,%1x" : "+j"(quat) : "j"(scale));
	s128 cross;
	int acc;
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(quat), "j"(v));
	VU0_OP("vmsubaw.xyz ACC,%1,%2w" : "+l"(acc) : "j"(v), "j"(quat));
	VU0_OP("vopmsub.xyz %0,%2,%3" : "=j"(cross), "+l"(acc) : "j"(v), "j"(quat));
	VU0_OP("vopmula.xyz ACC,%1,%2" : "+l"(acc) : "j"(quat), "j"(cross));
	VU0_OP("vmaddaw.xyz ACC,%1,vf0w" : "+l"(acc) : "j"(v));
	VU0_OP("vopmsub.xyz %0,%1,%2" : "+j"(v) : "j"(cross), "j"(quat), "l"(acc));
	return v;
}

static inline void sparkleTurn(s128 *out, s128 v, s128 axis, float angle, long root2Bits, s128 zero, s128 weight, s128 flat)
{
	s128 quat;
	sparkleAxisQuat(&quat, &axis, angle, zero, weight, flat);
	*out = sparkleSpin(v, quat, root2Bits);
}

/* Not byte-exact yet: 2 instruction words differ (sqrt(2) completion and counter clear trade places, daddiu instead of ori). */
extern "C" GAME_SECTION(M3303_UpdateSparkleEmitters)
void M3303_UpdateSparkleEmitters(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	risingSparkleEmitter_t *slots = M3303_SparkleEmitters;
	/* The quaternion rotation uses sqrt(2), 0x3fb504f3 in IEEE single precision. */
	register s128 high __asm__("$19") = WORDS_CONST_X(0x3fb50000);
	long root2Bits = (long)high + 0x4f3;
	s128 weight, flat, zero;
	weight = vecOneFree();
	VU0_OP("vsub.xyzw %0,vf0,vf0" : "=j"(zero));
	flat = vecZero3Free();
	for (int i = 0; i < 12; i++) {
		risingSparkleEmitter_t *p = &slots[i];
		if (p->pParent == pMoby) {
			vec4 grav, rotPos;
			s128 riseWeight;
			VU0_OP("vmaxw.xyzw %0,vf0,vf0w" : "=j"(riseWeight));
			WPN_GetUp(pVar->pHero->pMoby->pos, grav, 0);
			float a = p->life / 37.0f;
			sparkleTurn(&rotPos.v, p->pos.v, grav.v, p->theta, root2Bits, zero, weight, flat);
			M3303_AddSparkle(pMoby, rotPos, a * 128.0f);
			p->theta = FastAddRots(p->theta, p->thetaSpeed);
			grav.v = sparkleRise(grav.v, 0.04f, riseWeight);
			p->pos.v = vecAdd3Free(p->pos.v, grav.v);
			if (FastDecTimer(p->life))
				p->pParent = 0;
		}
	}
}

extern "C" GAME_SECTION(M3303_AddSparkle) void M3303_AddSparkle(moby *pMoby, vec4 &pos, int startAlpha)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	risingSparkleParticle_t *p = M3303_Sparkles;
	do {
		if (!p->pParent) {
			register s128 zero __asm__("$0");
			p->startAlpha = startAlpha;
			p->pParent = pMoby;
			p->pos = pos;
			p->color = 0x800000;
			p->vel.v = zero;
			p->in_size = MB_randRange(0.1f, 0.3f);
			p->out_size = MB_randRange(0.4f, 0.5f);
			p->maxLife = p->life = MB_randRangeInt(25, 40);
			p->rot = MB_randRot();
			p->rotSpeed = MB_randRange2(180.0f, 360.0f) * 0.017453292f * 0.016666668f;
			++pVar->partReferences_0;
			break;
		}
	} while ((int)++p < (int)(M3303_Sparkles + 64));
}

extern "C" float FastAddRots(float, float);
extern "C" int FastDecTimer(int &);

extern "C" GAME_SECTION(M3303_UpdateSparkles) void M3303_UpdateSparkles(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	vec4 up;
	for (int i = 0; i < 64; ++i) {
		register int stride __asm__("$2") = sizeof(risingSparkleParticle_t);
		int offset = i * stride;
		risingSparkleParticle_t *p = (risingSparkleParticle_t *)((char *)M3303_Sparkles + offset);
		register moby *parent __asm__("$3") = p->pParent;
		if (parent == pMoby) {
			float t = (float)p->life / (float)p->maxLife;
			p->alpha = p->startAlpha * t;
			p->rot = FastAddRots(p->rot, p->rotSpeed);
			p->pos.v = vecAdd3Free(p->pos.v, p->vel.v);
			WPN_GetUp(((moby *)pVar->pHero->pMoby)->pos, up, 0);
			register float gravity __asm__("$2") = -0.0009f;
			register s128 force __asm__("vf1");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(force) : "r"(gravity));
			s128 axis = vecLoadFree(up.v);
			axis = vecScale3Free(axis, force);
			up.v = axis;
			register s128 speed __asm__("vf1") = p->vel.v;
			VU0_OP("vadd.xyz %0, %0, %1" : "+j"(speed) : "j"(axis));
			p->vel.v = speed;
			if (FastDecTimer(p->life)) {
				if (p->alpha > 0) {
					--p->alpha;
				} else {
					p->pParent = 0;
					--pVar->partReferences_0;
				}
			}
		}
	}
}

extern "C" void QuadDrawBillboard(vec4, float, int, int, float, int, int, float);

extern "C" GAME_SECTION(M3303_DrawSparkles) void M3303_DrawSparkles(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	vec4 pos;
	for (int i = 0; i < 64; ++i) {
		risingSparkleParticle_t *p = &M3303_Sparkles[i];
		if (p->pParent == pMoby) {
			pos.v = vecAdd3Free(p->pos.v, pVar->pHero->pMoby->pos.v);
			QuadDrawBillboard(pos, p->in_size, 0x7f7f7f, p->alpha, p->rot, 0x31, 2, 0.001f);
			QuadDrawBillboard(pos, p->out_size, p->color, p->alpha >> 1, p->rot, 0x31, 2, 0.001f);
		}
	}
}

#include "gameglobals.h"

extern "C" {
extern fsAABuff aaBuff;
float Bias0(float);
float Bias1(float);
void DrawRectOverlay(int, int, int, int, unsigned long);
void M3303_DrawMyBoltExp(moby *);
void M3303_DrawSparkles(moby *);

GAME_SECTION(M3303_DrawFX)
void M3303_DrawFX(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	// The EE zero register widens the packed color for DrawRectOverlay.
	register long zero __asm__("$0");
	if (!pVar->miniMode) {
		if (pMoby->state == 2) {
			int alpha = ((u32)(int)(Bias0(1.0f - pVar->timer / 60.0f) * 128.0f) << 24);
			register int white __asm__("$3") = 0xffffff;
			int color = alpha | white;
			DrawRectOverlay(0, aaBuff.drawH, 0, aaBuff.drawW, color + zero);
			M3303_DrawMyBoltExp(pMoby);
		} else if (pVar->timer > 105) {
			float rmd = (pVar->timer - 105) / 15.0f;
			int alpha = ((u32)(int)(Bias1(rmd) * 128.0f) << 24);
			register int white __asm__("$3") = 0xffffff;
			int color = alpha | white;
			DrawRectOverlay(0, aaBuff.drawH, 0, aaBuff.drawW, color + zero);
		}
	}
	M3303_DrawSparkles(pMoby);
}
}

typedef struct boltExp3303 { // 0xb0
	/* 0x00 */ vec4 c1;
	/* 0x10 */ vec4 c2;
	/* 0x20 */ vec4 p1;
	/* 0x30 */ vec4 p2;
	/* 0x40 */ vec4 targPos;
	/* 0x50 */ float cycle_x;
	/* 0x54 */ float cycle_y;
	/* 0x58 */ float cycle_z;
	/* 0x5c */ float rate_x;
	/* 0x60 */ float rate_y;
	/* 0x64 */ float rate_z;
	/* 0x68 */ float wl_x;
	/* 0x6c */ float wl_y;
	/* 0x70 */ float wl_z;
	/* 0x74 */ float cycle_x2;
	/* 0x78 */ float cycle_y2;
	/* 0x7c */ float cycle_z2;
	/* 0x80 */ float rate_x2;
	/* 0x84 */ float rate_y2;
	/* 0x88 */ float rate_z2;
	/* 0x8c */ float wl_x2;
	/* 0x90 */ float wl_y2;
	/* 0x94 */ float wl_z2;
	/* 0x98 */ int timer;
	/* 0x9c */ moby *pParent;
	/* 0xa0 */ int interpTimer;
	/* 0xa4 */ int maxInterpTimer;
	/* 0xa8 */ int struck;
	/* 0xac */ int pad[1];
} boltExp3303_t;

extern "C" {
extern boltExp3303_t M3303_BoltExp[12];

GAME_SECTION(M3303_AddMyBoltExp) void M3303_AddMyBoltExp(moby *pMoby, vec4 &pos, int interpTimer)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	boltExp3303_t *b = M3303_BoltExp;
	do {
		if (b->pParent)
			continue;
		b->pParent = pMoby;
		b->p1 = pVar->pHero->cg;
		b->targPos = pos;
		b->cycle_x = MB_randRange(-3.1415927f, 3.1415927f);
		b->cycle_y = MB_randRange(-3.1415927f, 3.1415927f);
		b->cycle_z = MB_randRange(-3.1415927f, 3.1415927f);
		b->cycle_x2 = MB_randRange(-3.1415927f, 3.1415927f);
		b->cycle_y2 = MB_randRange(-3.1415927f, 3.1415927f);
		b->cycle_z2 = MB_randRange(-3.1415927f, 3.1415927f);
		b->rate_z2 = b->rate_y2 = b->rate_x2 = b->rate_z = b->rate_y = b->rate_x = 0.0001f;
		b->wl_z2 = b->wl_y2 = b->wl_x2 = b->wl_z = b->wl_y = b->wl_x = 0.25f;
		b->timer = 20;
		vecStoreZero(b->c1.v);
		vecStoreZero(b->c2.v);
		b->maxInterpTimer = b->interpTimer = interpTimer;
		b->struck = 0;
		break;
	} while ((int)++b < (int)(M3303_BoltExp + 12));
}
}

extern "C" float FastCos(float);
extern "C" float FastSin(float);

static inline s128 boltControlPoint(s128 point, float x, float y, float z)
{
	s128 v = wordsJoinXyZw(floatsJoinXy(x, y), floatsJoinZ0(z));
	VU0_OP("vmove.xyz %0,%1" : "+j"(point) : "j"(v));
	return point;
}

static inline s128 boltInterpolate(s128 start, s128 end, s128 t)
{
	int acc;
	VU0_OP("vaddax.xyz ACC,%1,vf0x" : "=l"(acc) : "j"(start));
	VU0_OP("vmsubax.xyz ACC,%2,%3x" : "=l"(acc) : "0"(acc), "j"(start), "j"(t));
	VU0_OP("vmaddx.xyz %0,%2,%3x" : "+j"(start) : "l"(acc), "j"(end), "j"(t));
	return start;
}

extern "C" GAME_SECTION(M3303_UpdateMyBoltExp) void M3303_UpdateMyBoltExp(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	boltExp3303_t *arcs = M3303_BoltExp;
	for (int i = 0; i < 12; ++i) {
		boltExp3303_t *b = &arcs[i];
		if (b->pParent != pMoby)
			continue;
		s128 prev = b->p1.v;
		b->p1 = pVar->pHero->cg;
		s128 span = vecSub3Free(b->targPos.v, prev);
		b->targPos.v = vecAdd3Free(b->p1.v, span);
		if (b->interpTimer) {
			b->cycle_x = FastAddRots(b->cycle_x, b->rate_x * 100.0f);
			b->cycle_y = FastAddRots(b->cycle_y, b->rate_y * 100.0f);
			b->cycle_z = FastAddRots(b->cycle_z, b->rate_z * 100.0f);
			b->cycle_x2 = FastAddRots(b->cycle_x2, b->rate_x2 * 100.0f);
			b->cycle_y2 = FastAddRots(b->cycle_y2, b->rate_y2 * 100.0f);
			b->cycle_z2 = FastAddRots(b->cycle_z2, b->rate_z2 * 100.0f);
		} else {
			b->cycle_x = FastAddRots(b->cycle_x, b->rate_x * 50.0f);
			b->cycle_y = FastAddRots(b->cycle_y, b->rate_y * 50.0f);
			b->cycle_z = FastAddRots(b->cycle_z, b->rate_z * 50.0f);
			b->cycle_x2 = FastAddRots(b->cycle_x2, b->rate_x2 * 50.0f);
			b->cycle_y2 = FastAddRots(b->cycle_y2, b->rate_y2 * 50.0f);
			b->cycle_z2 = FastAddRots(b->cycle_z2, b->rate_z2 * 50.0f);
		}
		float x = FastCos(b->cycle_x) * b->wl_x;
		float y = FastSin(b->cycle_y) * b->wl_y;
		float z = -FastSin(b->cycle_z) * b->wl_z;
		b->c1.v = boltControlPoint(b->c1.v, x, y, z);
		x = FastCos(b->cycle_x2) * b->wl_x2;
		y = FastSin(b->cycle_y2) * b->wl_y2;
		z = -FastSin(b->cycle_z2) * b->wl_z2;
		b->c2.v = boltControlPoint(b->c2.v, x, y, z);
		float a = 1.0f - (float)b->interpTimer / (float)b->maxInterpTimer;
		b->p2.v = boltInterpolate(b->p1.v, b->targPos.v, wordsFromFloat(a));
		if (FastDecTimer(b->interpTimer)) {
			if (!b->struck)
				b->struck = 1;
			if (FastDecTimer(b->timer))
				b->pParent = 0;
		}
	}
}

extern "C" {
void M3303_DrawBoltExp(moby *, boltExp3303_t *);
void FX_DrawCamFacingPoly(vec4 &, int, int, int, float, float, float);

GAME_SECTION(M3303_DrawMyBoltExp) void M3303_DrawMyBoltExp(moby *pMoby)
{
	for (int i = 0; i < 12; ++i) {
		boltExp3303_t *b = &M3303_BoltExp[i];
		if (b->pParent != pMoby)
			continue;
		M3303_DrawBoltExp(pMoby, b);
		if (b->interpTimer)
			continue;
		FX_DrawCamFacingPoly(b->p2, 0x31, 0x3f7f0000, 1, MB_randRange(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
		FX_DrawCamFacingPoly(b->p2, 0x31, 0x5f7f7f7f, 1, MB_randRange(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
		FX_DrawCamFacingPoly(b->p2, 0x0b, 0x103f0000, 1, MB_randRange(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
	}
}
}

/* A single SN debug line keeps these three VU operations adjacent. */
#define BOLT_TWIZ_SCALE(scale, bitsF, copy, twiz, sq) \
	VU0_ASM("qmtc2.ni %1,%0" : "=j"(scale) : "r"(bitsF)); \
	VU0_ASM("vmove.xyzw %0,%1" : "=j"(copy) : "j"(twiz)); \
	VU0_ASM("vrsqrt Q,%0x,%1x" : : "j"(scale), "j"(sq))

extern "C" {
s128 MB_CubicInterpVec(s128, s128, s128, s128, float);
s128 MB_RandomizeVector(float);
void M3303_DrawBolt(moby *, int, vec4 *, int);

GAME_SECTION(M3303_DrawBoltExp) void M3303_DrawBoltExp(moby *pMoby, boltExp3303_t *pBolt)
{
	vec4 boltline[13];
	// SN emits this loop for the original empty default constructors.
	for (int j = 12; j != -1; --j) {}
	vec4 saved[2]; // Two-slot normalization scratch, as in dustResize.
	register float unit __asm__("$f21") = 1.0f;
	s128 one = vecOneFree();

	for (int k = 0; k < 12; ++k) {
		float numerator = k;
		float alpha = 11.0f;
		s128 p1 = pBolt->p1.v;
		register s128 p2 __asm__("$5") = pBolt->p2.v;
		alpha = numerator / alpha;
		s128 start = vecFromBits(p1);
		register s128 end __asm__("vf5");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(end) : "r"(p2));
		s128 c1 = vecLoad(pBolt->c1.v);
		s128 c2 = vecLoad(pBolt->c2.v);
		c1 = vecAdd3(c1, start);
		c2 = vecAdd3(c2, end);
		boltline[k].v = MB_CubicInterpVec(p1, p2, c1, c2, alpha);

		s128 twiz = vecFromBitsFree(MB_RandomizeVector(unit));
		s128 sq;
		VU0_ASM("vmul.xyzw %0,%1,%1" : "=j"(sq) : "j"(twiz));
		int bitsF;
		FLOAT_BITS_ORDERED(bitsF, 0.075f);
		int acc;
		VU0_ASM("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
		register s128 coef __asm__("vf5") = one;
		VU0_ASM("vmaddz.x %0,%1,%0z" : "+j"(sq) : "j"(coef), "l"(acc));
		s128 copy;
		s128 scale;
		BOLT_TWIZ_SCALE(scale, bitsF, copy, twiz, sq);
		int bits = vecBits(sq);
		saved[0].v = sq;
		if (bits) {
			qWait();
			scale = qScale3(vecCopy(copy));
		} else {
			scale = vecClear3Free(vecCopy(twiz));
		}
		boltline[k].v = vecAdd3Free(boltline[k].v, scale);
	}
	if (pBolt->timer >= 10)
		M3303_DrawBolt(pMoby, MB_randRangeInt(64, 128), boltline, 13);
	else
		M3303_DrawBolt(pMoby, MB_randRangeInt(0, 64), boltline, 13);
}
}
#undef BOLT_TWIZ_SCALE

extern "C" GAME_SECTION(M3303_CapBolt) void M3303_CapBolt(vec4 *linedata, int linelength)
{
	register vec4 *end __asm__("$5") = (vec4 *)(linelength * sizeof(vec4) + (u32)linedata);
	register s128 last __asm__("vf2") = vecLoad(end[-2].v);
	register s128 prev __asm__("vf3") = vecLoad(end[-3].v);
	register s128 delta __asm__("vf1") = vecCopy(last);
	delta = vecSub3(delta, prev);
	end[-1].v = vecAdd3(last, delta);
}

#include "quad.h"
#include "camera.h"

extern int FXReg __asm__("FXReg");
u64 GetEffectTex(int, int) __asm__("GetEffectTex");
void QuadResetQuad(QuadDef *) __asm__("QuadResetQuad");
void DrawQuad___dupe4(void *, QuadDef *, mtx4 *, int) __asm__("DrawQuad___dupe4");

#define BOLT_PAIR(low, high) __extension__({ \
	int h_, l_; s128 p_; \
	MMI_OP("li %0,%3\n\tli %1,%4\n\tpextlw %2,%0,%1" : "=r"(h_), "=r"(l_), "=r"(p_) : "i"(high), "i"(low)); \
	p_; })

static inline void boltNormalize(s128 *unit)
{
	s128 saved[2], prod;
	int q;
	VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(prod) : "j"(*unit), "j"(*unit));
	s128 sum = sparkleSum(prod, vecOneFree());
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

static inline s128 boltUnit(s128 v)
{
	s128 r = v;
	boltNormalize(&r);
	return r;
}

#define BOLT_CROSS(a, b, acc) __extension__({ \
	s128 v_ = (b); \
	VU0_OP("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(a), "j"(b)); \
	VU0_OP("vopmsub.xyz %0,%2,%3" : "+j"(v_) : "l"(acc), "j"(b), "j"(a)); \
	v_; })
#define boltFrame(m, along, side, at, a) __extension__({ \
	m[0] = along; \
	m[1] = BOLT_CROSS(side, along, (a)); \
	m[2] = side; \
	m[3] = at; \
})

#define boltTurn(v, m, a) __extension__({ \
	s128 r; \
	VU0_OP("vmulax.xyzw ACC,%1,%2x" : "=l"((a)) : "j"(m[0]), "j"(v)); \
	VU0_OP("vmadday.xyzw ACC,%2,%3y" : "=l"((a)) : "0"((a)), "j"(m[1]), "j"(v)); \
	VU0_OP("vmaddaz.xyzw ACC,%2,%3z" : "=l"((a)) : "0"((a)), "j"(m[2]), "j"(v)); \
	VU0_OP("vmaddw.xyzw %0,%2,%3w" : "=j"(r) : "l"((a)), "j"(m[3]), "j"(v)); \
	r; \
})

#define boltPlace(corner, m, a) __extension__({ \
	s128 saved[1]; \
	saved[0] = boltTurn(*corner, m, (a)); \
	*corner = saved[0]; \
})

static inline void boltCorners(s128 *pair, const s128 *edge)
{
	s128 v = *edge, w = v;
	pair[0] = v;
	VU0_OP("vmulx.xyz %0,%0,%1x" : "+j"(w) : "j"(WORDS_CONST_X(0xbf800000)));
	pair[1] = w;
}

/* Draw each segment as a camera-facing core and a wider, scrolling glow. */
extern "C" GAME_SECTION(M3303_DrawBolt) void M3303_DrawBolt(moby *pMoby, int alpha, vec4 *linedata, int linelength)
{
	QuadDef core, glow;
	s128 m[4], low, high, zero, toEye;
	int red = 0x80ff0000;
	int i, n, acc;

	/* The two quads each default-construct four corners. */
	for (n = 3; n != -1; --n) {}
	for (n = 3; n != -1; --n) {}
	core.tex0 = GetEffectTex(0x2b, 1);
	core.tex1 = 0xff9000000260L;
	core.clamp = 0;
	core.alpha = ((u64)alpha << 32) | 0x68;
	core.rgba[1] = 0x7fffffff;
	core.rgba[0] = 0x7fffffff;
	glow.tex0 = GetEffectTex(0x2b, 1);
	glow.clamp = 0;
	glow.tex1 = 0xff9000000260L;
	glow.alpha = ((u64)(alpha / 3) << 32) | 0x68;
	zero = BOLT_PAIR(0, 0);
	low = WORDS_JOIN_XY_ZW(zero, BOLT_PAIR(0x3d23d70a, 0x3f800000));
	high = WORDS_JOIN_XY_ZW(zero, BOLT_PAIR(0x3e23d70a, 0x3f800000));
	core.rgba[1] = red;
	glow.rgba[0] = red;
	M3303_CapBolt(linedata, linelength);
	QuadResetQuad(&core);
	QuadResetQuad(&glow);
	core.st[0][0] = 0.0f;
	core.st[0][1] = 0.0f;
	core.st[1][0] = 0.0f;
	core.st[1][1] = 1.0f;
	core.st[2][0] = 1.0f;
	core.st[2][1] = 0.0f;
	core.st[3][0] = 1.0f;
	core.st[3][1] = 1.0f;
	glow.st[0][0] = 0.0f;
	glow.st[0][1] = 0.0f;
	glow.st[1][0] = 0.0f;
	glow.st[1][1] = 1.0f;
	glow.st[2][0] = 0.33f;
	glow.st[2][1] = 0.0f;
	glow.st[3][0] = 0.33f;
	glow.st[3][1] = 1.0f;

	{
		s128 eye = Camera.pos.v, from = linedata[0].v, to = linedata[1].v, at = from;
		s128 along = boltUnit(vecSub3Free(to, at));
		from = vecSub3Free(eye, from);
		toEye = from;
		int crossAcc;
		s128 side = boltUnit(BOLT_CROSS(along, toEye, crossAcc));
		boltFrame(m, along, side, at, acc);
	}
	boltCorners(&core.xyzw[0].v, &low);
	boltPlace(&core.xyzw[0].v, m, acc);
	boltPlace(&core.xyzw[1].v, m, acc);
	boltCorners(&glow.xyzw[0].v, &high);
	boltPlace(&glow.xyzw[0].v, m, acc);
	boltPlace(&glow.xyzw[1].v, m, acc);

	for (i = 1; i < linelength - 1; ++i) {
		float step, u, end;
		boltCorners(&core.xyzw[2].v, &low);
		boltCorners(&glow.xyzw[2].v, &high);

		{
			s128 eye = Camera.pos.v, from = linedata[i].v, to = linedata[i + 1].v, at = from;
			s128 along = boltUnit(vecSub3Free(to, at));
			from = vecSub3Free(eye, from);
			toEye = from;
			int crossAcc;
			s128 side = boltUnit(BOLT_CROSS(along, toEye, crossAcc));
			boltFrame(m, along, side, at, acc);
		}
		boltPlace(&core.xyzw[2].v, m, acc);
		boltPlace(&core.xyzw[3].v, m, acc);
		boltPlace(&glow.xyzw[2].v, m, acc);
		step = 0.33f;
		boltPlace(&glow.xyzw[3].v, m, acc);
		register int color __asm__("$2") = 0x7f7f7f7f;
		core.rgba[3] = color;
		core.rgba[2] = color;
		glow.rgba[3] = red;
		glow.rgba[2] = red;
		DrawQuad___dupe4(&FXReg, &core, 0, 0);
		DrawQuad___dupe4(&FXReg, &glow, 0, 0);
		u = i * step;
		end = u + step;
		if (u >= 1.0f) {
			u -= 1.0f;
			end -= 1.0f;
		}
		glow.st[0][0] = u;
		glow.st[2][0] = end;
		glow.st[1][0] = u;
		glow.st[3][0] = end;
		core.xyzw[0].v = core.xyzw[2].v;
		core.xyzw[1].v = core.xyzw[3].v;
		glow.xyzw[0].v = glow.xyzw[2].v;
		glow.xyzw[1].v = glow.xyzw[3].v;
	}
}

#undef boltPlace
#undef boltTurn
#undef boltFrame
#undef BOLT_CROSS
#undef BOLT_PAIR

#include "fxuEuler.h"
#include "lights.h"
#include "sphereDamage.h"

extern "C" {
extern int StreamSys;
extern vec4 CollOutputIP;
extern moby *CollMobyList[];
extern PointLight PointLights[];
extern moby *M3303_currentInstance[2];
extern void *pRegistered_PostDraws;
int Play___dupe2(void *, int, int, int, int);
int CollLine_Fix(vec4 *, vec4 *, int, moby *, void *);
void *MobyGetInterface___dupe2(int, int, int);
void SetCollDamIn(collDamIn_t *, moby *, int, vec4, float);
void CollDamageMobyDirect(moby *, collDamIn_t *);
void DeleteMoby(moby *);
void DeletePointLight(int);
float FastSubRots(float, float);
int GetMobyShadowVolumes(moby *, int);
void MB_randSphere(vec4 &, float, float);
PartInstance *SpawnPart_097(vec4 &, vec4 &, int, int, int, int, int, float, float, float, int);
void RegisterDrawFunction(void *&, void (*)(moby *), moby *);
}

template <int value> static inline s128 burstRadius()
{
	u32 bits;
	u64 zw;
	s128 v;
	MMI_OP("li %0, %2\n\tdsll32 %1, %0, 0" : "=r"(bits), "=r"(zw) : "i"(value));
	MMI_OP("pcpyld %0,%1,$0" : "=r"(v) : "r"(zw));
	return v;
}

static inline void burstCopy(s128 *to, s128 value)
{
	*to = value;
}

static inline void burstAdd(s128 *to, s128 value)
{
	*to = vecAdd3Free(*to, value);
}

static inline float burstW(s128 v)
{
	s128 hi, w;
	float result;
	MMI_OP("pcpyud %1, %3, %3\n\tprot3w %2, %1\n\tmtc1 %2, %0" : "=f"(result), "=&r"(hi), "=&r"(w) : "r"(v));
	return result;
}

static inline s128 burstLerp(s128 a, s128 b, s128 t)
{
	int acc;
	VU0_OP("vaddax.xyz ACC,%1,vf0x" : "=l"(acc) : "j"(a));
	VU0_OP("vmsubax.xyz ACC,%2,%3x" : "=l"(acc) : "0"(acc), "j"(a), "j"(t));
	VU0_OP("vmaddx.xyz %0,%2,%3x" : "+j"(a) : "l"(acc), "j"(b), "j"(t));
	return a;
}

typedef struct burstVolume {
	/* 0x00 */ vec4 start;
	/* 0x10 */ vec4 end;
} burstVolume_t;

extern "C" GAME_SECTION(UpdateMoby_3303) void UpdateMoby_3303(moby *pMoby)
{
	update3303_t *pVar = (update3303_t *)pMoby->pVar;
	float ta;
	pMoby->pos.v = pVar->pHero->pMoby->pos.v;
	switch (pMoby->state) {
	case 0:
		pMoby->state = 1;
		pVar->timer = 60;
		pVar->surgeRadius = 0.0f;
		Play___dupe2(&StreamSys, 6, 6, 0, 0);
	case 1:
		pMoby->state = 2;
	case 2:
		pVar->surgeRadius = Bias0(1.0f - (float)pVar->timer / 60.0f) * 15.0f;
		if (!pVar->miniMode) {
			vec4 newPos;
			float ang = MB_randRot();
			float elv = MB_randRot();
			newPos.v = MU.GetVectorSphere(pVar->surgeRadius, ang, elv);
			newPos.v = vecAdd3Free(newPos.v, pVar->pHero->cg.v);
			if (CollLine_Fix(&pVar->pHero->cg, &newPos, 0, pVar->pHero->pMoby, 0))
				newPos.v = CollOutputIP.v;
			M3303_AddMyBoltExp(pMoby, newPos, 2);
		}
		if (pVar->timer < 10 && !(pVar->timer & 7))
			M3303_AddSparkleEmitter(pMoby);
		if (FastDecTimer(pVar->timer)) {
			pVar->timer = 120;
			pMoby->state = 3;
			if (!pVar->miniMode) {
				int numHit = CollMobysSphere_Fix(pVar->pHero->cg, 12.5f, 0, pMoby, 0);
				for (int x = 0; x < numHit; ++x) {
					if (!MobyGetInterface___dupe2(CollMobyList[x]->oClass, 6, 0xd0)) {
						moby *target = CollMobyList[x];
						if ((*(u64 *)&target->updateDist & 0x500000000000UL) && target != pVar->pHero->pMoby &&
							target->oClass != 0xce7 && target->oClass != 0xbb8 && target->oClass != 0x268b) {
							collDamIn_t damIn;
							s128 origin = pVar->pHero->cg.v;
							s128 away = vecSub3Free(target->pos.v, origin);
							boltNormalize(&away);
							vec4 dirvec;
							dirvec.v = away;
							/* Retail normalizes the incoming stack value before SetCollDamIn overwrites it. */
							s128 dir = damIn.momentum.v;
							boltNormalize(&dir);
							damIn.momentum.v = dir;
							SetCollDamIn(&damIn, pMoby, 0x81800, dirvec, 30.0f);
							damIn.momentum.v = dirvec.v;
							damIn.momentum.v = sphereMomentum(damIn.momentum.v);
							damIn.flags = 1;
							damIn.damageClass = 5;
							damIn.damageStrength = 3;
							damIn.damageIndex = CollMobyList[x]->oClass;
							CollDamageMobyDirect(CollMobyList[x], &damIn);
						}
					}
				}
			}
			M3303_InitDust(pMoby);
		}
		break;
	case 3:
		if (!(pVar->timer & 7))
			M3303_AddSparkleEmitter(pMoby);
		FastDecTimer(pVar->timer);
		M3303_DrawDust(pMoby);
		if (pVar->timer == 40)
			pMoby->state = 4;
		break;
	case 4:
		if (FastDecTimer(pVar->timer) && !pVar->partReferences_0) {
			if (pVar->pShineA)
				DeleteMoby(pVar->pShineA);
			if (pVar->pShineB)
				DeleteMoby(pVar->pShineB);
			if (pVar->pointLight != -1)
				DeletePointLight(pVar->pointLight);
			Hero *hero = pVar->pHero;
			M3303_currentInstance[hero->mpIndex] = 0;
			DeleteMoby(pMoby);
			return;
		}
		break;
	}
	ta = (FastCos((1.0f - (float)pVar->timer / 120.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f;
	if (pVar->pShineA) {
		*(int *)pVar->pShineA->pVar = (int)(ta * 32.0f);
		pVar->pShineA->rot.z = FastAddRots(pVar->pShineA->rot.z, 0.052359882f);
		fxuEulerRows(pVar->pShineA, pVar->pShineA->rot);
		((float *)&pVar->pShineA->rMtx)[0] *= 0.5f;
		((float *)&pVar->pShineA->rMtx)[5] *= 0.5f;
		((float *)&pVar->pShineA->rMtx)[10] = ta * 1.5f;
		pVar->pShineA->pos.v = pVar->pHero->pMoby->pos.v;
	}
	if (pVar->pShineB) {
		*(int *)pVar->pShineB->pVar = (int)(ta * 32.0f);
		pVar->pShineB->rot.z = FastSubRots(pVar->pShineB->rot.z, 0.052359882f);
		fxuEulerRows(pVar->pShineB, pVar->pShineB->rot);
		((float *)&pVar->pShineB->rMtx)[10] = ta;
		pVar->pShineB->pos.v = pVar->pHero->pMoby->pos.v;
	}
	register int idx __asm__("$4") = pVar->pointLight;
	if (idx != -1) {
		PointLight *light = &PointLights[idx];
		register s128 normal __asm__("vf6") = pVar->pHero->ground.normal.v;
		s128 ahead = sparkleRise(normal, 0.5f, vecOneFree());
		light->pos.v = vecAdd3Free(pVar->pHero->pMoby->pos.v, ahead);
		ahead = vecSub3Free(Camera.pos.v, light->pos.v);
		ahead = sparkleRise(ahead, 0.15f, vecOneFree());
		light->pos.v = vecAdd3Free(light->pos.v, ahead);
		light->pos.v = vecCopyWFree(light->pos.v, burstRadius<0x40a00000>());
		light->color.v = vecSetZFree(light->color.v, wordsFromFloat(ta));
		light->color.v = vecCopyWFree(light->color.v, burstRadius<0>());
	}
	M3303_UpdateSparkleEmitters(pMoby);
	M3303_UpdateSparkles(pMoby);
	M3303_UpdateMyBoltExp(pMoby);
	if (pVar->miniMode && (pMoby->state == 1 || pMoby->state == 2)) {
		int count = GetMobyShadowVolumes(pVar->pHero->pMoby, 0);
		if (count) {
			burstVolume_t *shape = (burstVolume_t *)0x70000000;
			int n;
			PartInstance *pPart;
			for (int i = 0; i < count; ++i, ++shape) {
				s128 start = shape->start.v;
				s128 raw = shape->end.v;
				s128 end = raw;
				float radius = burstW(start);
				if (burstW(raw) == 0.0f) {
					vec4 pos, offset;
					float size;
					burstCopy(&pos.v, start);
					pos.v = vecSetW1Free(pos.v);
					MB_randSphere(offset, 0.0f, radius);
					pos.v = vecAdd3Free(pos.v, offset.v);
					n = (int)MB_randRange2(2.0f, 5.0f);
					size = MB_randRange(0.8f, 1.3f) * radius;
					MB_randSphere(offset, 0.0f, radius * 0.4f);
					SpawnPart_097(pos, offset, MB_randRangeInt(10, 15), 0x804020, n, 0x7f, 0x7f,
						size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
					n *= -2;
					pPart = SpawnPart_097(pos, offset, MB_randRangeInt(10, 15), 0x804020, n, 0x30, 0x30,
						size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
					if (pPart)
						pPart->tex = PartClassTexs[53][0];
				} else {
					vec4 pos, offset;
					float size;
					s128 from = vecSetW1Free(start);
					s128 to = vecSetW1Free(end);
					float t = MB_randRange(0.0f, 1.0f);
					burstCopy(&pos.v, burstLerp(from, to, wordsFromFloat(t)));
					burstAdd(&pos.v, MB_RandomizeVector(radius * 0.4f));
					n = (int)MB_randRange2(2.0f, 5.0f);
					size = MB_randRange(0.8f, 1.3f) * radius;
					MB_randSphere(offset, 0.0f, radius * 0.4f);
					SpawnPart_097(pos, offset, MB_randRangeInt(10, 15), 0x804020, n, 0x7f, 0x7f,
						size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
					n *= -2;
					pPart = SpawnPart_097(pos, offset, MB_randRangeInt(10, 15), 0x804020, n, 0x30, 0x30,
						size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
					if (pPart)
						pPart->tex = PartClassTexs[53][0];
				}
			}
		}
	}
	RegisterDrawFunction(pRegistered_PostDraws, M3303_DrawFX, pMoby);
}
