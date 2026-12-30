#include "common.h"

#include "camera.h"
#include "game_section.h"
#include "guber/RemoteHero.h"
#include "mathfunc_inline.h"

void SetTexture(void *, int) __asm__("SetTexture");
void SetBlendMode(void *, int, int, int) __asm__("SetBlendMode");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
void DrawQuad___dupe3(void *self, int clipped) __asm__("DrawQuad___dupe3");
extern s128 *FXRegStripXYZ __asm__("FXReg");
extern int *D_221274 __asm__("D_221274");
extern void *fxStripPointers[2] __asm__("D_221274");
extern float D_3D0030[4][4][2] __asm__("D_3D0030");
extern s128 D_3CFFF0[4] __asm__("D_3CFFF0");
extern int FX_AlphaFlagsToBlendMode[] __asm__("FX_AlphaFlagsToBlendMode");
extern GAMECAMERA GameCamera[4] __asm__("GameCamera");
extern int gCurrentCameraIndex __asm__("gCurrentCameraIndex");

/* Model the VU accumulator data flow between individual operations. */
#define ACC_OPMULA(acc, a, b) VU0_OP("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(a), "j"(b))
#define ACC_OPMSUB(acc, r, a, b) VU0_OP("vopmsub.xyz %0, %2, %3" : "=j"(r), "+l"(acc) : "j"(a), "j"(b))
#define ACC_MADDAW(acc, v, q) VU0_OP("vmaddaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v), "j"(q))
#define ACC_MADDA1(acc, v) VU0_OP("vmaddaw.xyz ACC, %1, vf0w" : "+l"(acc) : "j"(v))
#define ACC_SUMXY(acc, sq) VU0_OP("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(sq))
#define ACC_ADDZ_INTO(acc, one, sq) VU0_OP("vmaddz.x %0, %0, %2z" : "+j"(one), "+l"(acc) : "j"(sq))
#define ACC_ADDZ_SELF(acc, sq, one) VU0_OP("vmaddz.x %0, %2, %0z" : "+j"(sq), "+l"(acc) : "j"(one))
#define ACC_MULX(acc, row, c) VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(row), "j"(c))
#define ACC_MADDY(acc, row, c) VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+l"(acc) : "j"(row), "j"(c))
#define ACC_MADDZ(acc, row, c) VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+l"(acc) : "j"(row), "j"(c))
#define ACC_MADDW_END(acc, r, row, c) VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(r), "+l"(acc) : "j"(row), "j"(c))

/* Sine in x and cosine in y of angle.x. */
static inline s128 fxSinCos(s128 angle)
{
	register s128 arg __asm__("vf15") = angle;
	s128 res;
	VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(res), "+j"(arg) : "i"(VU0_SIN_COS));
	return res;
}

void FX_DrawCamFacingPoly(vec4 &pos, int fxTex, int rgba, int alphaMode, float scale, float pushForward,
						  float rot) __asm__("FX_DrawCamFacingPoly");

/* Build a camera-facing basis, optionally roll it about the view axis, then transform the four corners. */
/* Not byte-exact yet: 5 instruction words differ from retail. */
GAME_SECTION(FX_DrawCamFacingPoly)
void FX_DrawCamFacingPoly(vec4 &pos, int fxTex, int rgba, int alphaMode, float scale, float pushForward, float rot)
{
	s128 mat[4];
	s128 tmp[1];
	s128 tmp2[1];
	vec4 v0;
	s32 acc;

	SetTexture(&FXRegStripXYZ, fxTex);
	SetBlendMode(&FXRegStripXYZ, FX_AlphaFlagsToBlendMode[alphaMode], 1, 1);
	{
		register int *colors __asm__("$2") = D_221274;
		colors[0] = rgba;
	}
	D_221274[1] = rgba;
	D_221274[2] = rgba;
	D_221274[3] = rgba;
	{
		register float (*coords)[4][2] __asm__("$5") = D_3D0030;
		void *dst = fxStripPointers[1];
		FastMemCopy(dst, coords[3], 32);
	}
	if (rot != 0.0f) {
		s128 one = vecOneFree();
		s128 one2;
		register s128 zero __asm__("vf2");
		register s128 v __asm__("vf3");
		s128 up;
		s128 c;
		register s128 right __asm__("vf8");
		register s128 newUp __asm__("vf5");
		s128 q;
		register s128 sc __asm__("vf5");
		register s128 r __asm__("vf3");
		s128 m1;
		s128 m2;

		vec4 *p = &v0;
		{
			s128 p0 = vecLoadFree(pos.v);
			register s128 d __asm__("vf1") = Camera.pos.v;
			VU0_OP("vsub.xyz %0,%0,%1" : "+j"(d) : "j"(p0));
			register s128 sq __asm__("vf3");
			int b;
			one2 = vecCopy(one);
			sq = vecSquareNewFree(d);
			v0.v = d;
			ACC_SUMXY(acc, sq);
			ACC_ADDZ_INTO(acc, one, sq);
			b = vecBitsFree(one);
			tmp[0] = one;
			qInvSqrt(one);
			if (b) {
				qWait();
				p->v = qScale3(p->v);
			} else {
				s128 z = vecClear3Free(d);
				vecStore(v0.v, z);
				tmp2[0] = z;
			}
		}
		VU0_OP("vsub.xyzw %0, vf0, vf0" : "=j"(zero));
		u32 off = gCurrentCameraIndex * sizeof(GameCamera[0]);
		register u32 table __asm__("$3") = (u32)&GameCamera[0].camHeroData.groundGravity;
		v = vecLoadFree(v0.v);
		right = vecCopyFree(v);
		int raw = floatBits(rot * 0.5f);
		s128 arg = vecFromBitsFree(raw);
		s128 rs = fxSinCos(arg);
		register vec4 *gravity __asm__("$4") = (vec4 *)(off + table);
		up = vecLoad(gravity->v);
		/* Scale the rotation quaternion by sqrt(2) before the two cross products. */
		register s128 hb __asm__("$5") = WORDS_CONST_X(0x3fb50000);
		sc = vecFromBits(rs);
		VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(up), "j"(v));
		VU0_ASM("vmulx.xyz %0,%1,%2x" : "=j"(q) : "j"(v), "j"(sc));
		VU0_ASM("vopmsub.xyz %0,%0,%2" : "+j"(right), "+l"(acc) : "j"(up));
		VU0_ASM("vsuby.w %0, %1, %2y" : "+j"(q) : "j"(zero), "j"(sc));
		s64 bits0 = (s64)hb + 0x4f3;
		VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(v), "j"(right));
		newUp = vecCopy(right);
		{
			s128 n0;
			n0 = vecFromBits(bits0);
			VU0_ASM("vopmsub.xyz %0,%0,%2" : "+j"(newUp), "+l"(acc) : "j"(v));
			s128 q_;
			VU0_OP("vmulx.xyzw %0,%1,%2x" : "=j"(q_) : "j"(q), "j"(n0));
			s128 t_;
			ACC_OPMULA(acc, q_, v);
			ACC_MADDAW(acc, v, q_);
			ACC_OPMSUB(acc, t_, v, q_);
			ACC_OPMULA(acc, q_, t_);
			ACC_MADDA1(acc, v);
			ACC_OPMSUB(acc, r, t_, q_);
		}
		s128 lv;
		int secondBits;
		s128 res;
		register s128 sq __asm__("vf1");
		register s128 qc __asm__("vf4");
		register s128 nc __asm__("vf1");
		{
			s128 n;
			{
				register int sqrtWord __asm__("$2") = 0x3fb504f3;
				VU0_OP("qmtc2.ni %1,%0" : "=j"(n) : "r"(sqrtWord));
			}
			s128 q_;
			VU0_OP("vmulx.xyzw %0,%1,%2x" : "=j"(q_) : "j"(q), "j"(n));
			register s128 t_ __asm__("vf6");
			ACC_OPMULA(acc, q_, right);
			ACC_MADDAW(acc, right, q_);
			nc = vecFromBitsFree(0x3fb504f3);
			VU0_OP("vmulx.xyzw %0,%1,%2x" : "=j"(qc) : "j"(q), "j"(nc));
			register int firstBits __asm__("$2");
			FLOAT_BITS_REG(firstBits, scale);
			ACC_OPMSUB(acc, t_, right, q_);
			ACC_OPMULA(acc, q_, t_);
			lv = vecFromBits(firstBits);
			VU0_ASM("vmaddaw.xyz ACC,%1,vf0w" : "+l"(acc) : "j"(right));
			vecStore(v0.v, r);
			VU0_ASM("vopmsub.xyz %0,%2,%3" : "=j"(right), "+l"(acc) : "j"(t_), "j"(q_));
			secondBits = firstBits;
		}
		{
			s128 q_ = qc;
			s128 t_;
			VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(q_), "j"(newUp));
			sq = vecSquareNew(right);
			ACC_MADDAW(acc, newUp, q_);
			res = vecCopyFree(right);
			ACC_OPMSUB(acc, t_, newUp, q_);
			ACC_OPMULA(acc, q_, t_);
			ACC_MADDA1(acc, newUp);
			ACC_OPMSUB(acc, newUp, t_, q_);
		}
		register s128 vert __asm__("vf2") = vecCopyFree(newUp);
		register s128 up2 __asm__("vf6");
		s128 nextLv0;
		int pushBits;
		{

			ACC_SUMXY(acc, sq);
			ACC_ADDZ_SELF(acc, sq, one2);
			qRsqrt(lv, sq);
			int nz = vecBits(sq);
			tmp[0] = sq;
			if (nz) {
				qWait();
				res = qScale3(res);
				up2 = vert;
			} else {
				res = vecClear3Free(res);
				up2 = vecCopy(vert);
			}
			nextLv0 = vecFromBits(secondBits);
			m1 = vecToGpr(res);
		}
		{
			s128 lv = nextLv0;
			register s128 res __asm__("vf4") = vecCopyFree(up2);
			register s128 sq __asm__("vf2") = vecSquareNewFree(res);
			ACC_SUMXY(acc, sq);
			ACC_ADDZ_SELF(acc, sq, one2);
			qRsqrt(lv, sq);
			int nz = vecBits(sq);
			tmp[0] = sq;
			if (nz)
				res = qWaitScale3(up2);
			else
				res = vecClear3Free(res);
			pushBits = floatBits(pushForward);
			m2 = vecToGprFree(res);
		}
		register s128 view __asm__("vf6") = v0.v;
		{
			s128 lv = vecFromBits(pushBits);
			register s128 res __asm__("vf4") = vecCopyFree(view);
			s128 sq = vecSquareNewFree(res);
			ACC_SUMXY(acc, sq);
			ACC_ADDZ_SELF(acc, sq, one2);
			qRsqrt(lv, sq);
			int nz = vecBits(sq);
			tmp[0] = sq;
			if (nz)
				res = qWaitScale3(view);
			else
				res = vecClear3Free(res);
			c = res;
		}
		mat[3] = vecSetW1Free(vecAdd3Free(c, pos.v));
		mat[1] = m1;
		mat[2] = m2;
		mat[0] = v0.v;
		s128 *corners = D_3CFFF0;
		int i_;
		for (i_ = 0; i_ < 4; i_++) {
			s128 c_ = *corners++;
			s128 out_;
			int offset = i_ << 4;
			s128 *dest = FXRegStripXYZ;
			ACC_MULX(acc, mat[0], c_);
			ACC_MADDY(acc, mat[1], c_);
			ACC_MADDZ(acc, mat[2], c_);
			ACC_MADDW_END(acc, out_, mat[3], c_);
			tmp[0] = out_;
			*(s128 *)(offset + (int)dest) = out_;
		}
	} else {
		s128 *base = &GameCamera[0].camHeroData.groundGravity.v;
		register s128 one __asm__("vf3") = vecOneFree();
		register s128 one2 __asm__("vf9");
		register s128 dir __asm__("vf6") = vecSub3Free(vecLoadFree(Camera.pos.v), pos.v);
		register s128 v0eff __asm__("vf7") = vecCopyFree(dir);
		register s128 up __asm__("vf2");
		int idx = gCurrentCameraIndex;
		int size = sizeof(GAMECAMERA);
		register s128 *pG __asm__("$4") = (s128 *)((u32)base + idx * size);
		VU0_OP("lqc2 %0,0(%1)" : "=j"(up) : "r"(pG), "m"(*pG));
		s128 right;
		s128 newUp;

		register int sb __asm__("$2");
		FLOAT_BITS_REG(sb, scale);
		register s128 lv __asm__("vf4");
		lv = vecFromBits(sb);
		VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(up), "j"(v0eff));
		right = vecCopy(v0eff);
		VU0_ASM("vopmsub.xyz %0,%0,%2" : "+j"(right), "+l"(acc) : "j"(up));
		one2 = vecCopy(one);
		s128 r1 = vecCopy(right);
		int sb2 = sb;
		newUp = vecCopy(right);
		s128 *m = mat;
		VU0_ASM("vopmula.xyz ACC,%1,%2" : "=l"(acc) : "j"(v0eff), "j"(newUp));
		s128 r2;
		s128 point3;
		register s128 c1 __asm__("vf5"), c2 __asm__("vf3"), c3 __asm__("vf4");
		{
			s128 sq;

			c1 = vecCopy(r1);
			VU0_OP("vopmsub.xyz %0,%0,%1" : "+j"(newUp) : "j"(v0eff), "l"(acc));
			sq = vecSquareNewFree(c1);
			ACC_SUMXY(acc, sq);
			ACC_ADDZ_INTO(acc, one, sq);
			qRsqrt(lv, one);
			int nz = vecBits(one);
			tmp[0] = one;
			if (nz) {
				qWait();
				c1 = vecCopy(r1);
				c1 = qScale3(c1);
				r2 = newUp;
			} else {
				c1 = vecClear3Free(c1);
				r2 = vecCopy(newUp);
			}
		}
		{
			register s128 sq __asm__("vf2");
			s128 lv = vecFromBits(sb2);
			c2 = vecCopyFree(r2);
			sq = vecSquareNewFree(c2);
			ACC_SUMXY(acc, sq);
			ACC_ADDZ_SELF(acc, sq, one2);
			qRsqrt(lv, sq);
			int nz = vecBits(sq);
			tmp[0] = sq;
			if (nz) {
				qWait();
				c2 = vecCopy(r2);
				c2 = qScale3(c2);
				c3 = dir;
			} else {
				c2 = vecClear3Free(c2);
				c3 = vecCopy(dir);
			}
		}
		{
			s128 sq;
			s128 lv;
			int pb;
			FLOAT_BITS_ORDERED(pb, pushForward);
			lv = vecFromBitsFree(pb);

			sq = vecSquareNewFree(c3);
			ACC_SUMXY(acc, sq);
			ACC_ADDZ_SELF(acc, sq, one2);
			qRsqrt(lv, sq);
			int nz = vecBits(sq);
			tmp[0] = sq;
			if (nz) {
				c3 = qWaitScale3(dir);
				point3 = pos.v;
			} else {
				c3 = vecClear3Free(c3);
				point3 = vecLoad(pos.v);
			}
		}
		register s128 bits __asm__("$3") = WORDS_CONST_X(0x3f800000);
		register long high __asm__("$2") = (long)bits << 32;
		s128 wb;
		MMI_OP("pcpyld %0,%1,$0" : "=r"(wb) : "r"(high));
		VU0_ASM("vadd.xyz %0,%0,%1" : "+j"(c3) : "j"(point3));
		s128 w1 = vecFromBitsFree(wb);
		VU0_ASM("vmove.w %0,%1" : "+j"(c3) : "j"(w1));
		vecStore(m[0], v0eff);
		m[1] = c1;
		m[2] = c2;
		m[3] = c3;
		s128 *corners = D_3CFFF0;
		int i_;
		for (i_ = 0; i_ < 4; i_++) {
			s128 c_ = *corners++;
			s128 out_;
			int offset = i_ << 4;
			s128 *dest = FXRegStripXYZ;
			ACC_MULX(acc, mat[0], c_);
			ACC_MADDY(acc, mat[1], c_);
			ACC_MADDZ(acc, mat[2], c_);
			ACC_MADDW_END(acc, out_, mat[3], c_);
			tmp[0] = out_;
			*(s128 *)(offset + (int)dest) = out_;
		}
	}
	DrawQuad___dupe3(&FXRegStripXYZ, 1);
}

JUNK_ASM(func_00453410,
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x110\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x2d0\n"
	"\tnop\n"
	"\tswc1 $f0, 0x68($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x100\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x90\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n");
