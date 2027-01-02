// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct rotationVector {
	/* 0x00 */ s128 v;
} rotationVector_t;

extern float FastSin(float);
void FastMulQuatsPtr(s128 *ret, const rotationVector_t *a, const rotationVector_t *b) __asm__("FastMulQuats");

/* VU0 steps written one asm per instruction so the scheduler can interleave them as retail does
   (matching the retail inline VU0 idiom). */
static inline s128 rotSum4Acc(s128 v, s128 weight)
{
	s128 sum;
	int acc;
	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddaz.x ACC, %1, %2z" : "+l"(acc) : "j"(weight), "j"(v));
	__asm__("vmaddw.x %0, %1, %2w" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}

/* rotSum4Acc with an empty step before the last one: it ties scale, word and high to that point,
   which keeps the qmtc2 of the length and the dsll32 of w where retail has them. */
#define rotSum4After(sum, v, weight, word, scale, high) { s128 v_ = (v), weight_ = (weight); int acc_; __asm__("vadday.x ACC, %1, %1y" : "=l"(acc_) : "j"(v_)); __asm__("vmaddaz.x ACC, %1, %2z" : "+l"(acc_) : "j"(weight_), "j"(v_)); __asm__("" : "+l"(acc_), "+r"(high) : "j"(scale), "r"(word)); __asm__("vmaddw.x %0, %1, %2w" : "=j"(sum) : "j"(weight_), "j"(v_), "l"(acc_)); }

/* high = the float's word in the upper half of 64 bits. */
#define rotWHigh(high, w) { int a_; __asm__("dsll32 %1, %2, 0" : "=&r"(a_), "=r"(high) : "r"(w)); }

static inline s128 rotSquare(s128 v)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %1" : "=j"(product) : "j"(v));
	return product;
}

static inline s128 rotMul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 rotOnes()
{
	s128 v;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
	return v;
}

static inline float rotReadX(s128 v)
{
	float x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

static inline float rotSqrt(float x)
{
	float r;
	__asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
	return r;
}

static inline int rotWord(float value)
{
	int bits;
	__asm__("mfc1 %0, %1" : "=r"(bits) : "f"(value));
	return bits;
}

static inline s128 rotWordX(int word)
{
	s128 v;
	__asm__("qmtc2 %1, %0" : "=j"(v) : "r"(word));
	return v;
}

static inline s128 rotUpper(u64 zw)
{
	s128 v;
	__asm__("pcpyld %0, %1, $0" : "=r"(v) : "r"(zw));
	return v;
}

static inline s128 rotWFloat(float w)
{
	u64 zw;
	int a;
	__asm__("dsll32 %1, %2, 0" : "=&r"(a), "=r"(zw) : "r"(w));
	return rotUpper(zw);
}

/* w through general registers: pcpyud, prot3w, then a move. */
static inline float rotReadW(s128 v)
{
	s128 upper;
	s128 bits;
	float w;
	__asm__("pcpyud %1, %3, %3\n\tprot3w %0, %1\n\tmove %2, %0" : "=&r"(bits), "=r"(upper), "=r"(w) : "r"(v));
	return w;
}

static inline s128 rotSetW(s128 v, s128 other)
{
	__asm__("vmove.w %0, %1" : "+j"(v) : "j"(other));
	return v;
}

static inline s128 rotZeroR()
{
	register s128 zero __asm__("$0");
	return zero;
}

/* v * scale / sqrt(sum), or zero when sum is zero. */
static inline s128 rotResize4By(s128 v, s128 scale, s128 sum)
{
	s128 r;
	s128 saved[2];
	int q;
	int bits;

	__asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : "h"(q));
		__asm__("vmulq.xyzw %0, %1, Q" : "=j"(r) : "j"(v));
	} else {
		r = rotZeroR();
	}
	return r;
}

/* The length of a vector over all four lanes. */
static inline float rotLength4(rotationVector_t v)
{
	s128 ones;
	s128 *at = &v.v;

	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
	return rotSqrt(rotReadX(rotSum4Acc(rotSquare(*at), ones)));
}

/* The quaternion of a turn about axis, given the sine of half the angle: the axis at that length,
   the cosine in w. */
static inline s128 rotQuatOfSine(rotationVector_t axis, float sine)
{
	int word = rotWord(sine);
	s128 scale = rotWordX(word);
	s128 sum;
	s128 cosine;
	u64 high;

	rotWHigh(high, rotSqrt(1.0f - sine * sine));
	rotSum4After(sum, rotMul(axis.v, axis.v), rotOnes(), word, scale, high);
	cosine = rotUpper(high);
	return rotSetW(rotResize4By(axis.v, scale, sum), rotWFloat(rotReadW(cosine)));
}

static inline s128 rotProduct(const rotationVector_t *a, const rotationVector_t *b)
{
	s128 out;

	FastMulQuatsPtr(&out, a, b);
	return out;
}

/* Adds the spin rotVel to the chunk's turn rotQuat, at most 0.75 degrees a step and 1.5 degrees in
   all (half-angle sines). */
GAME_SECTION(CS_AddRotationVel) void CS_AddRotationVel(void *pMoby, s128 *rotQuat, rotationVector_t *rotVel)
{
	rotationVector_t *turn = (rotationVector_t *)rotQuat;
	rotationVector_t v = *rotVel;
	rotationVector_t now;
	float half = rotLength4(v) * 0.5f;
	float step = FastSin(0.013089971f);
	float most = FastSin(0.026179941f);

	if (step < half)
		half = step;
	{
		rotationVector_t part;
		rotationVector_t old;

		part.v = rotQuatOfSine(v, half);
		old = *turn;
		now.v = rotProduct(&old, &part);
	}
	*turn = now;
	{
		float len = rotLength4(now);
		if (most < len)
			turn->v = rotQuatOfSine(*turn, most);
	}
}
