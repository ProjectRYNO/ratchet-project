#ifndef GAME_UPDATE_FXU_EULER_H
#define GAME_UPDATE_FXU_EULER_H

#include "../mobyutil.h"
#include "../mathfunc_inline.h"

/* Keep the vf15 dependency shared across consecutive sine/cosine calls. */
#define FXU_SIN_COS(lanes, angle, vf15) __extension__ ({ \
	FLOAT_BITS_REG(lanes, angle); \
	VU0_OP("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes) : "vf15"); \
	VU0_OP("vcallms %3\n\tqmfc2.i %0, $vf15" : "=r"(lanes), "=h"(vf15) : "h"(vf15), "i"(VU0_SIN_COS) : "vf15", "lo"); \
})

static inline s128 fxuSinCos(float angle)
{
	int vf15;
	s128 lanes;
	FXU_SIN_COS(lanes, angle, vf15);
	return lanes;
}

/* Compose the rotation rows in local space. */
template <class T> static inline void fxuEulerRows(T *obj, const vec4f &r)
{
	float sc[2];
	float sx, cx, sy, cy, sz, cz, sxsy, cxsy;
	s128 lanes;

	lanes = fxuSinCos(r.x);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sx = sc[0];
	cx = sc[1];
	lanes = fxuSinCos(r.y);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sy = sc[0];
	cy = sc[1];
	lanes = fxuSinCos(r.z);
	sc[0] = vecLowFloat(lanes);
	sc[1] = vecLowFloat(__builtin_prot3w(lanes));
	sz = sc[0];
	cz = sc[1];
	sxsy = sx * sy;
	cxsy = cx * sy;
	obj->rMtx.m_v0.v = wordsJoinXyZw(floatsJoinXy(cy * cz, cy * sz), floatsJoinZ0(-sy));
	obj->rMtx.m_v1.v = wordsJoinXyZw(floatsJoinXy(cz * sxsy - cx * sz, cx * cz + sxsy * sz), floatsJoinZ0(cy * sx));
	obj->rMtx.m_v2.v = wordsJoinXyZw(floatsJoinXy(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), floatsJoinZ0(cx * cy));
}

#endif
