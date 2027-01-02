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
/* FX_DrawCamFacingPoly is built from bootPartFXDrawCamFacingPoly.c. */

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
