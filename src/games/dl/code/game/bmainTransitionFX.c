// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf8
#include "common.h"
#include "game_section.h"

/* Forward declarations for the C++ tags used by the shared game headers. */
typedef struct vec4 vec4;
typedef struct vec4f vec4f;
typedef struct mtx4 mtx4;
typedef struct mtx3 mtx3;
typedef struct BSphere BSphere;
typedef struct SceneMonitor SceneMonitor;
typedef struct SceneDef SceneDef;
typedef struct MobyInstance MobyInstance;
typedef struct MobyClass MobyClass;
typedef struct MobySeq MobySeq;
typedef struct MobyAnimLayer MobyAnimLayer;
typedef struct Manipulator Manipulator;
typedef struct FlashVars FlashVars;
typedef struct IssuedCommand IssuedCommand;
typedef struct Area Area;
typedef struct Sphere Sphere;
typedef struct Cylinder Cylinder;
typedef struct M639_paramInit M639_paramInit;
typedef struct PartInstance PartInstance;
#include "mobyutil.h"
#include "partfunc.h"

extern SceneDef Scene __asm__("Scene");
int transitionFXInitialized __asm__("D_00221080") GAME_GP_DATA = 0;
extern int g_BloomFlag __asm__("g_BloomFlag");
/* D23: the three FXReg fields have separate retail addresses. */
extern s128 *fxXYZ __asm__("FXReg");
extern void *fxUV __asm__("D_221278");
extern int *fxColors __asm__("D_221274");
/* D23: address the four-pair UV table through its first pair. */
extern struct vec2 exhaustUV __asm__("D_3D0090");
void SetTexture(void *, int) __asm__("SetTexture");
void SetBlendMode(void *, int, int, int) __asm__("SetBlendMode");
void DrawQuad___dupe3(void *, int) __asm__("DrawQuad___dupe3");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
float MB_randRange(float, float) __asm__("MB_randRange");
int MB_randRangeInt(int, int) __asm__("MB_randRangeInt");
PartInstance *SpawnPart_097(vec4 *, vec4 *, int, int, int, int, int, float, float, float, int) __asm__("SpawnPart_097");
PartInstance *SpawnPart_127(vec4 *, vec4 *, int, int, int, int, float, float, float, int) __asm__("SpawnPart_127");

static inline s128 exhaustAdd(s128 v, s128 offset)
{
	s128 sum;
	VU0_OP("vadd.xyzw %0, %1, %2" : "=j"(sum) : "j"(v), "j"(offset));
	return sum;
}

/* The three VU0 accumulator updates share a dependency through state. */
static inline s128 exhaustTransform(s128 point, const s128 *basis, int *state)
{
	s128 result;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(*state) : "j"(basis[0]), "j"(point));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(*state) : "0"(*state), "j"(basis[1]), "j"(point));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(*state) : "0"(*state), "j"(basis[2]), "j"(point));
	VU0_OP("vmaddw.xyzw %0, %2, %3w" : "=j"(result) : "l"(*state), "j"(basis[3]), "j"(point));
	return result;
}

static inline s128 exhaustXY(float x, float y)
{
	int xBits, yBits;
	s128 xy;
	MMI_OP("pextlw %2, %4, %3" : "=r"(xBits), "=r"(yBits), "=r"(xy) : "r#iFm"(x), "r#iFm"(y));
	return xy;
}

static inline s128 exhaustZ(float z)
{
	int zBits;
	s128 zw;
	MMI_OP("pextlw %1, $0, %2" : "=r"(zBits), "=r"(zw) : "r"(z));
	return zw;
}

static inline s128 exhaustFixedXY(int x, int y)
{
	s128 xy;
	int lo, hi;
	MMI_OP("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0" : "=r"(lo), "=r"(hi), "=r"(xy) : "i"(x), "i"(y));
	return xy;
}

static inline s128 exhaustFixedZ(int z)
{
	int bits;
	s128 zw;
	MMI_OP("li %1, %2\n\tpextlw %0, $0, %1" : "=r"(zw), "=r"(bits) : "i"(z));
	return zw;
}

static inline s128 exhaustPoint(s128 xy, s128 zw)
{
	s128 out;
	MMI_OP("pcpyld %0, %1, %2" : "=r"(out) : "r"(zw), "r"(xy));
	return out;
}

static inline void offsetExhaustQuad(s128 center)
{
	fxXYZ[0] = exhaustAdd(fxXYZ[0], center);
	fxXYZ[1] = exhaustAdd(fxXYZ[1], center);
	fxXYZ[2] = exhaustAdd(fxXYZ[2], center);
	fxXYZ[3] = exhaustAdd(fxXYZ[3], center);
}

static inline void drawExhaustQuad(const void *uv)
{
	SetBlendMode(&fxXYZ, 1, 1, 1);
	FastMemCopy(fxUV, uv, 0x20);
	SetTexture(&fxXYZ, 12);
	DrawQuad___dupe3(&fxXYZ, 1);
}

static inline int exhaustTipColor(int color, float intensity)
{
	int alpha = (int)((color >> 24) * intensity);
	return ((u32)alpha << 24) | (color & 0xffffff);
}

#define EXHAUST_VERTEX(i, xy, zw) { vertex[0] = exhaustTransform(exhaustPoint(xy, zw), basis, &acc); fxXYZ[i] = vertex[0]; }

#define EXHAUST_COLORS() { fxColors[0] = exhaustTipColor(color, MB_randRange(0.0f, 0.3f)); fxColors[1] = exhaustTipColor(color, MB_randRange(0.0f, 0.3f)); fxColors[2] = color; fxColors[3] = color; }

GAME_SECTION(Level_PostTransitionFX) void Level_PostTransitionFX(moby *unused)
{
	MobyInstance *ship;
	mtx4 *joint;
	s128 basis[4];
	s128 vertex[1], center;
	int acc;

	if (!transitionFXInitialized) {
		int n;
		for (n = 44; n != -1; --n) {
		}
		transitionFXInitialized = 1;
	}

	ship = Scene.actors[0];
	if (ship) {
		float side, scale;
		int engine, i;
		const void *uv = &exhaustUV;
		side = 1.5f;
		scale = 1.0f;
		for (engine = 0; engine < 2; ++engine) {
			int color;
			float length, cap;

			side -= (float)(engine * 2) * 1.5f;
			joint = ship->jointCache;
			basis[0] = joint->m_v0.v;
			basis[1] = joint->m_v1.v;
			basis[2] = joint->m_v2.v;
			basis[3] = joint->m_v3.v;
			vertex[0] = exhaustTransform(exhaustPoint(exhaustXY(side, -20.01f), exhaustFixedZ(0x3f800000)), basis, &acc);
			center = exhaustAdd(vertex[0], ship->pos.v);

			for (i = 0; i < 15; ++i) {
				vec4 pos, vel;
				PartInstance *part;
				float x = MB_randRange(-0.5f, 0.5f);
				float z = MB_randRange(-1.6f, 1.6f);
				vertex[0] = exhaustTransform(exhaustPoint(exhaustXY(x, 0.0f), exhaustZ(z)), basis, &acc);
				pos.v = exhaustAdd(center, vertex[0]);
				vel.v = exhaustPoint(exhaustFixedXY(0, 0x3f2aaaab), exhaustFixedZ(0));
				vertex[0] = exhaustTransform(vel.v, basis, &acc);
				vel.v = vertex[0];
				g_BloomFlag |= 1;
				SetBlendMode(&fxXYZ, 1, 1, 1);
				part = SpawnPart_127(&pos, &vel, 20, 1, 0x80203080, 0x404040, 210000.0f, 42000.0f, 0.0f, 6);
				if (part) {
					part->gs_alpha = 0x48;
					part->draw_dist = 0xf4;
				}
			}

			for (i = 0; i < 10; ++i) {
				vec4 pos, vel;
				PartInstance *part;
				float x = MB_randRange(-1.0f, 1.0f);
				float z = MB_randRange(-1.6f, 1.6f);
				vertex[0] = exhaustTransform(exhaustPoint(exhaustXY(x, 0.0f), exhaustZ(z)), basis, &acc);
				pos.v = exhaustAdd(center, vertex[0]);
				vel.v = exhaustPoint(exhaustFixedXY(0, 0x3c888889), exhaustFixedZ(0));
				g_BloomFlag |= 1;
				vertex[0] = exhaustTransform(vel.v, basis, &acc);
				vel.v = vertex[0];
				SetBlendMode(&fxXYZ, 1, 1, 1);
				part = SpawnPart_097(&pos, &vel, MB_randRangeInt(15, 40), 0xff404050, 30, 255, 255, 63000.004f, 0.0f, 0.0f, 2);
				if (part) {
					part->draw_dist = 0xf2;
				}
			}

			for (i = 0; i < 4; ++i) {
				vec4 pos, vel;
				PartInstance *part;
				float x = MB_randRange(-1.0f, 1.0f);
				float z = MB_randRange(-1.6f, 1.6f);
				vertex[0] = exhaustTransform(exhaustPoint(exhaustXY(x, 0.0f), exhaustZ(z)), basis, &acc);
				pos.v = exhaustAdd(center, vertex[0]);
				vel.v = exhaustPoint(exhaustFixedXY(0, 0), exhaustFixedZ(0));
				vertex[0] = exhaustTransform(vel.v, basis, &acc);
				vel.v = vertex[0];
				part = SpawnPart_127(&pos, &vel, MB_randRangeInt(70, 100), 1, 0xff305070, 0x303030, 210000.0f, 420000.0f, 0.0f, 1);
				if (part) {
					if (Scene.iframe & 1) part->gs_alpha = 0x48;
					else part->gs_alpha = 0x44;
					part->tex = PartClassTexs[0x61][14];
					part->draw_dist = 0xf2;
				}
			}

			color = 0xff4080ff;
			if (ship->stateType)
				color = ((u32)(0x80 - ship->stateType) << 25) | 0x4080ff;
			length = -8.0f * scale;

			// bottom
			EXHAUST_VERTEX(0, exhaustXY(-0.75f, length), exhaustFixedZ(0x3f800000));
			EXHAUST_VERTEX(1, exhaustXY(0.75f, length), exhaustFixedZ(0x3f800000));
			EXHAUST_VERTEX(2, exhaustFixedXY(0xbf400000, 0), exhaustFixedZ(0x40000000));
			EXHAUST_VERTEX(3, exhaustFixedXY(0x3f400000, 0), exhaustFixedZ(0x40000000));
			offsetExhaustQuad(center);
			EXHAUST_COLORS();
			drawExhaustQuad(uv);

			// left
			EXHAUST_VERTEX(0, exhaustXY(-0.5f, length), exhaustFixedZ(0x40000000));
			EXHAUST_VERTEX(1, exhaustXY(-0.5f, length), exhaustFixedZ(0xc0000000));
			EXHAUST_VERTEX(2, exhaustFixedXY(0xbf400000, 0), exhaustFixedZ(0x40000000));
			EXHAUST_VERTEX(3, exhaustFixedXY(0xbf400000, 0), exhaustFixedZ(0xc0000000));
			offsetExhaustQuad(center);
			EXHAUST_COLORS();
			drawExhaustQuad(uv);

			// right
			EXHAUST_VERTEX(0, exhaustXY(0.5f, length), exhaustFixedZ(0x40000000));
			EXHAUST_VERTEX(1, exhaustXY(0.5f, length), exhaustFixedZ(0xc0000000));
			EXHAUST_VERTEX(2, exhaustFixedXY(0x3f400000, 0), exhaustFixedZ(0x40000000));
			EXHAUST_VERTEX(3, exhaustFixedXY(0x3f400000, 0), exhaustFixedZ(0xc0000000));
			offsetExhaustQuad(center);
			EXHAUST_COLORS();
			drawExhaustQuad(uv);

			// top
			EXHAUST_VERTEX(0, exhaustXY(-0.75f, length), exhaustFixedZ(0xbf800000));
			EXHAUST_VERTEX(1, exhaustXY(0.75f, length), exhaustFixedZ(0xbf800000));
			EXHAUST_VERTEX(2, exhaustFixedXY(0xbf400000, 0), exhaustFixedZ(0xc0000000));
			EXHAUST_VERTEX(3, exhaustFixedXY(0x3f400000, 0), exhaustFixedZ(0xc0000000));
			offsetExhaustQuad(center);
			EXHAUST_COLORS();
			drawExhaustQuad(uv);

			// end
			cap = -2.0f * scale;
			EXHAUST_VERTEX(0, exhaustXY(-0.75f, cap), exhaustFixedZ(0x40000000));
			EXHAUST_VERTEX(1, exhaustXY(0.75f, cap), exhaustFixedZ(0x40000000));
			EXHAUST_VERTEX(2, exhaustXY(-0.75f, cap), exhaustFixedZ(0xc0000000));
			EXHAUST_VERTEX(3, exhaustXY(0.75f, cap), exhaustFixedZ(0xc0000000));
			offsetExhaustQuad(center);
			fxColors[0] = color;
			fxColors[1] = color;
			fxColors[2] = color;
			fxColors[3] = color;
			drawExhaustQuad(uv);
		}
	}
}

#undef EXHAUST_VERTEX
#undef EXHAUST_COLORS
