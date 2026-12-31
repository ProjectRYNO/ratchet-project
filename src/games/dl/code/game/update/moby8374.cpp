#include "common.h"
#include "game_section.h"

#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "guber/Hero.h"
#include "mobyutil.h"

typedef struct update8374 {
	/* 0x00 */ vec4 up;
	/* 0x10 */ vec4 vel;
	/* 0x20 */ s16 sTimer01;
	/* 0x22 */ s16 spad[1];
	/* 0x24 */ int randSeed;
	/* 0x28 */ int weaponSource;
	/* 0x2c */ Hero *pUser;
	/* 0x30 */ float damage;
} update8374_t;

extern "C" {
u8 M8374_BlobInitialized GAME_GP_DATA = 0;
/* Retail clears 25 words at 0x222380 and 0x2223e8. Keep the linker base and both addends. */
extern int blobTable0[] __asm__("misc_text_buffer+0x240");
extern int blobTable1[] __asm__("misc_text_buffer+0x2a8");
moby *CreateMoby(int, int);
void MB_setState(moby *, int, int);
}

static inline s128 ricochetResize(s128 v, float len)
{
	s128 one = vecOneFree();
	s128 saved[2];
	s128 scale = vecFromBitsFree(floatBits(len));
	s128 result = v;
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(sq) : "j"(result));
	s128 sum;
	int acc;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(sq));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(sq), "l"(acc));
	int q;
	VU0_OP("vrsqrt Q,%1x,%2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	if (vecBitsFree(sum)) {
		VU0_ASM("vwaitq" : : "h"(q));
		result = qScale3Free(v);
	} else {
		result = vecClear3Free(result);
	}
	return result;
}

static inline s128 ricochetSum(s128 prod)
{
	s128 one = vecOneFree();
	s128 sum;
	int acc;
	VU0_OP("vadday.x ACC,%1,%1y" : "=l"(acc) : "j"(prod));
	VU0_OP("vmaddz.x %0,%1,%2z" : "=j"(sum) : "j"(one), "j"(prod), "l"(acc));
	return sum;
}

static inline void ricochetNormalize(s128 *unit)
{
	s128 saved[2], prod;
	VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(prod) : "j"(*unit), "j"(*unit));
	s128 sum = ricochetSum(prod);
	saved[0] = sum;
	int q;
	VU0_OP("vrsqrt Q,vf0w,%1x" : "=h"(q) : "j"(sum));
	if (vecBitsFree(sum)) {
		qWait();
		s128 r;
		VU0_OP("lqc2 %0,0(%1)" : "=j"(r) : "r"(unit), "m"(*unit));
		VU0_OP("vmulq.xyz %0,%0,Q" : "+j"(r), "=h"(q) : "1"(q));
		*unit = r;
	} else {
		*unit = saved[1] = vecZero3Free();
	}
}

static inline s128 ricochetUnit(s128 v)
{
	s128 r = v;
	ricochetNormalize(&r);
	return r;
}

static inline s128 reflectVelocity(const s128 *velocity, s128 normal, s128 along)
{
	return vecAdd3Free(vecScale3Free(vecScale3Free(normal, along), WORDS_CONST_X(0xc0000000)), *velocity);
}

static inline s128 ricochetDot(s128 a, s128 b)
{
	s128 saved[1], prod;
	VU0_OP("vmul.xyzw %0,%1,%2" : "=j"(prod) : "j"(a), "j"(b));
	saved[0] = ricochetSum(prod);
	return saved[0];
}

static inline float ricochetLength(s128 v)
{
	s128 saved[2];
	saved[0] = ricochetSum(vecSquareFree(v));
	int q;
	VU0_OP("vsqrt Q,%1x" : "=h"(q) : "j"(saved[0]));
	VU0_ASM("vwaitq" : : "h"(q));
	s128 root;
	VU0_OP("vaddq.x %0,vf0,Q" : "=j"(root) : "h"(q));
	saved[1] = root;

	return vecXFloatVu(root);
}

/* Not byte-exact yet: 1 instruction word differs. The normalized vector store uses 32(sp) instead of 0(v1), where v1 = sp + 32. */
extern "C" GAME_SECTION(SpawnMoby_8374)
moby *SpawnMoby_8374(vec4 vPos, vec4 vVel, vec4 vUp, Hero *pUser, int seed, float damage, int weaponSource)
{
	moby *pMoby = CreateMoby(8374, 0x40);
	if (!pMoby)
		return 0;
	pMoby->pParent = pUser->pMoby;
	pMoby->updateDist = 0xff;
	pMoby->drawDist = 0xff;
	pMoby->modeBits |= 1;
	pMoby->drawn = 0;
	update8374_t *pVar = (update8374_t *)pMoby->pVar;
	MB_setState(pMoby, 0, -1);
	pMoby->pos = vPos;
	pVar->randSeed = seed;
	pVar->weaponSource = weaponSource;
	pVar->up.v = ricochetUnit(vUp.v);
	s128 along = ricochetDot(vVel.v, pVar->up.v);
	pVar->damage = damage;
	pVar->pUser = pUser;
	pVar->vel.v = reflectVelocity(&vVel.v, pVar->up.v, along);
	if (ricochetLength(pVar->vel.v) > 1.0f / 6.0f)
		pVar->vel.v = ricochetResize(pVar->vel.v, 1.0f / 6.0f);
	if (!M8374_BlobInitialized) {
		M8374_BlobInitialized = 1;
		for (int i = 0; i < 25; ++i) {
			blobTable0[i] = 0;
			blobTable1[i] = 0;
		}
	}
	return pMoby;
}

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_0041FD60,
	"\taddiu $29, $29, 0x130\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tsltu $2, $0, $2\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");
