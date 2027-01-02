// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf5
#include "common.h"
#include "types.h"
#include "game_section.h"
#include "game_vu0.h"

extern int playerCounts[4] __asm__("D_172174");
extern int gFrameHz;

/* Expand each transfer separately so SN GCC keeps both copies of a scalar. */
#define FLOAT_WORD(x) __extension__({ s128 t_; __asm__("move %0, %1" : "=r"(t_) : "r"(x)); t_; })

static inline float axisAbs(float a)
{
	float v;
	__asm__("abs.s %0, %1" : "=f"(v) : "f"(a));
	return v;
}

static inline s128 springScale(s128 v, float scale)
{
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(FLOAT_WORD(scale)));
	return v;
}

static inline void clampx(s128 *v, float lo, float hi)
{
	VU0_OP("vmaxx.x %0, %0, %1x" : "+j"(*v) : "j"(FLOAT_WORD(lo)));
	VU0_OP("vminix.x %0, %0, %1x" : "+j"(*v) : "j"(FLOAT_WORD(hi)));
}

static inline void clampy(s128 *v, float lo, float hi)
{
	VU0_OP("vmaxx.y %0, %0, %1x" : "+j"(*v) : "j"(FLOAT_WORD(lo)));
	VU0_OP("vminix.y %0, %0, %1x" : "+j"(*v) : "j"(FLOAT_WORD(hi)));
}

static inline void clampz(s128 *v, float lo, float hi)
{
	VU0_OP("vmaxx.z %0, %0, %1x" : "+j"(*v) : "j"(FLOAT_WORD(lo)));
	VU0_OP("vminix.z %0, %0, %1x" : "+j"(*v) : "j"(FLOAT_WORD(hi)));
}

static inline void clamp3(s128 *v, float x, float y, float z)
{
	clampx(v, -x, x);
	clampy(v, -y, y);
	clampz(v, -z, z);
}

GAME_SECTION(Cam_InterpVecs) s128 Cam_InterpVecs(s128 current, s128 target, s128 *speed, float gain, float damp, float limit)
{
	s128 delta, acc, drag;
	float x, y, z;
	s128 tmp;
	/* Retail uses $2 for the rotated Y lane and $3 for Z. */
	register s128 tmpY __asm__("$2");
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(target) : "j"(current));
	delta = target;
	if (playerCounts[0] > 1 && gFrameHz == 1) {
		gain = (gain * 60.0f) / 30.0f;
		if (limit != 0.0f)
			limit = (limit * 60.0f) / 30.0f;
	}
	acc = springScale(delta, gain);
	VU0_OP("lqc2 %0, %1" : "=j"(drag) : "m"(*speed));
	drag = springScale(drag, damp);
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(acc) : "j"(drag));
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(*speed) : "j"(acc));
	if (limit != 0.0f)
		clamp3(speed, limit, limit, limit);
	x = vecLowFloat(delta);
	MMI_OP("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(y), "=&r"(tmpY) : "r"(delta));
	MMI_OP("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(z), "=&r"(tmp) : "r"(delta));
	clamp3(speed, axisAbs(x), axisAbs(y), axisAbs(z));
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(current) : "j"(*speed));
	return current;
}
