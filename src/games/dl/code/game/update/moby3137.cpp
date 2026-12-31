// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf4
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "partfunc.h"
#include "vectorRadius.h"
#include "guber/RemoteHero.h"
#include "common.h"
#include "game_section.h"
#include "mobyutil.h"

/* Retail table at 0x227920, 64 entries at stride 0x20. */
typedef struct deathEffectData {
	/* 0x00 */ moby *pMoby;
	/* 0x04 */ int baseLights;
	/* 0x08 */ int type;
	/* 0x0c */ float interp;
	/* 0x10 */ void *func;
	/* 0x14 */ int pad[3];
} deathEffectData_t;

typedef struct suckVars {
	/* 0x00 */ moby *linkedMoby[4];
} suckVars_t;

extern "C" {
extern deathEffectData_t M3137_DyingData[64];
suckVars_t *MB_GetSuckVars(moby *);
int FastTweenColor(int, int, float);
void SetMobyAmbientLights(moby *, int, int, int);

extern int M3137_NumDying;
float M3137_FadeSpeed GAME_GP_DATA = 1.0f;
int M3137_GreenColors[2] GAME_GP_DATA = {0x0d300d, 0x102510};
int M3137_BlueColors[2] GAME_GP_DATA = {0xff8040, 0x8f1010};
int M3137_OrangeColors[2] GAME_GP_DATA = {0x407fff, 0x0020ff};
int M3137_RedColors[2] GAME_GP_DATA = {0xa0a0ff, 0x1515ff};
int M3137_PurpleColors[2] GAME_GP_DATA = {0xde5ced, 0xe01fc8};

void DeleteMoby(moby *);
float Delt(float &, float, float);
int MB_FastBsphereCheck(vec4, float, float *);
void M3137_DeltMobyRGBA(int, int);
void M3137_SpawnDeathSmoke(moby *, int *, float, int, int);
void M3137_SpawnDeathSoot(moby *, int *, float);
void M3137_SpawnDeathAsh(moby *, int *, float);
void M3137_SpawnDeathIce(moby *, int *, float);

static inline void finishDeath(int i, moby *pDead)
{
	if (M3137_DyingData[i].func) {
		int rgb = M3137_DyingData[i].baseLights;
		SetMobyAmbientLights(pDead, rgb & 0xff, (rgb >> 8) & 0xff, (rgb >> 16) & 0xff);
		pDead->alpha = 0x80;
		pDead->modeBits &= ~2;
		((void (*)(moby *))M3137_DyingData[i].func)(pDead);
	} else {
		DeleteMoby(pDead);
	}
	int count = M3137_NumDying;
	M3137_NumDying = count - 1;
	M3137_DyingData[i] = M3137_DyingData[count - 1];
}

GAME_SECTION(UpdateMoby_3137) void UpdateMoby_3137(moby *pMoby)
{
	for (int i = 0; i < M3137_NumDying; ++i) {
		moby *pDead;
		suckVars_t *scVars;
		switch (M3137_DyingData[i].type) {
		case 0:
		case 1:
		case 2:
		case 6:
		case 7:
			pDead = M3137_DyingData[i].pMoby;
			if (M3137_DyingData[i].interp != 0.0f) {
				int *colors = 0;
				Delt(M3137_DyingData[i].interp, 0.0f, M3137_FadeSpeed * (1.0f / 60.0f));
				vec4 sphere;
				s128 radius = vectorRadius(0x40a0);
				s128 pos = pDead->pos.v;
				VU0_OP("vmove.w %0, %1" : "+j"(pos) : "j"(radius));
				sphere.v = pos;
				switch (M3137_DyingData[i].type) {
				case 0: colors = M3137_OrangeColors; break;
				case 1: colors = M3137_BlueColors; break;
				case 2: colors = M3137_RedColors; break;
				case 6: colors = M3137_PurpleColors; break;
				case 7: colors = M3137_GreenColors; break;
				}
				if (MB_FastBsphereCheck(sphere, 96.0f, 0) >= 0) {
					M3137_SpawnDeathSmoke(pDead, colors, M3137_DyingData[i].interp, 0, M3137_DyingData[i].type);
					scVars = MB_GetSuckVars(pDead);
					if (scVars && scVars->linkedMoby[0])
						M3137_SpawnDeathSmoke(scVars->linkedMoby[0], colors, M3137_DyingData[i].interp, 0, M3137_DyingData[i].type);
				}
				// Retail reads the next word beyond the color pair, including FadeSpeed after purple.
				M3137_DeltMobyRGBA(i, *(int *)((u32)colors + 8));
				break;
			}
			finishDeath(i, pDead);
			break;
		case 3: {
			pDead = M3137_DyingData[i].pMoby;
			float &fade = M3137_DyingData[i].interp;
			if (fade != 0.0f) {
				Delt(fade, 0.0f, M3137_FadeSpeed * (1.0f / 60.0f));
				M3137_SpawnDeathSoot(pDead, M3137_BlueColors, fade);
				M3137_DeltMobyRGBA(i, M3137_BlueColors[1]);
				break;
			}
			finishDeath(i, pDead);
			break;
		}
		case 4: {
			pDead = M3137_DyingData[i].pMoby;
			float &fade = M3137_DyingData[i].interp;
			if (fade != 0.0f) {
				Delt(fade, 0.0f, M3137_FadeSpeed * (1.0f / 60.0f));
				if (fade >= 0.9f) {
					M3137_SpawnDeathAsh(pDead, M3137_BlueColors, fade);
					scVars = MB_GetSuckVars(pDead);
					if (scVars && scVars->linkedMoby[0])
						M3137_SpawnDeathAsh(scVars->linkedMoby[0], M3137_BlueColors, fade);
				}
				M3137_DeltMobyRGBA(i, M3137_BlueColors[1]);
				break;
			}
			finishDeath(i, pDead);
			break;
		}
		case 5: {
			pDead = M3137_DyingData[i].pMoby;
			float &fade = M3137_DyingData[i].interp;
			if (fade != 0.0f) {
				Delt(fade, 0.0f, M3137_FadeSpeed * (1.0f / 60.0f));
				if (fade >= 0.9f) {
					M3137_SpawnDeathIce(pDead, M3137_BlueColors, fade);
					scVars = MB_GetSuckVars(pDead);
					if (scVars && scVars->linkedMoby[0])
						M3137_SpawnDeathIce(scVars->linkedMoby[0], M3137_BlueColors, fade);
				}
				M3137_DeltMobyRGBA(i, M3137_BlueColors[1]);
				break;
			}
			finishDeath(i, pDead);
			break;
		}
		}
	}
}


static inline void deathCopy(vec4 &v,s128 t)
{
	v.v = t;
}

static inline float deathW(s128 v)
{
	/* Same W extraction as mobyutil.cpp. */
	s128 hi, w;
	float result;
	MMI_OP("pcpyud %1, %3, %3\n\tprot3w %2, %1\n\tmtc1 %2, %0" : "=f"(result), "=&r"(hi), "=&r"(w) : "r"(v));
	return result;
}

static inline s128 deathScalar(float blend)
{
	// EE register zero widens the scalar transfer as in ScaleMotion.
	register long zero __asm__("$0");
	register s32 raw __asm__("$2") = floatBits(blend);
	register long bits __asm__("$2") = raw + zero;
	register s128 t __asm__("vf1");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "e"(bits));
	return t;
}

static inline s128 deathPoint(s128 v)
{
	VU0_OP("vmove.w %0, vf0" : "+j"(v));
	return v;
}

static inline s128 deathLerp(s128 from, s128 to, s128 t)
{
	s32 acc;
	VU0_OP("vaddax.xyz ACC, %1, vf0x" : "=l"(acc) : "j"(from));
	VU0_OP("vmsubax.xyz ACC, %1, %2x" : "+l"(acc) : "j"(from), "j"(t));
	VU0_OP("vmaddx.xyz %0, %2, %3x" : "+j"(from) : "l"(acc), "j"(to), "j"(t));
	return from;
}

float GetGroundZ(s128, int, float, moby *, float);
int GetMobyShadowVolumes(moby *, vec4 *);
void MB_randSphere(vec4 &, float, float);
float MB_randRange(float, float);
int MB_rand(int);
s128 MB_RandomizeVector(float);
extern s32 ZeroVec[2];
PartInstance *SpawnPart_126(vec4 &, void *, int, float, float, u8);
PartInstance *SpawnPart_128(vec4 &, void *, int, float, float, u8);

float M3137_PartDensity GAME_GP_DATA = 2.0f;
int M3137_GlowColor GAME_GP_DATA = 0x204080;
int M3137_SootTex GAME_GP_DATA = 98;

extern int gCurrentCameraIndex;
extern GAMECAMERA GameCamera[4];
void *MB_getReactVars(moby *);
int MB_randPrimPoints(moby *, float, int, vec4 *, int);
float FastArcTan(float, float);
float FastAddRots(float, float);
int MB_randRangeInt(int, int);
float MB_randRange2(float, float);
PartInstance *SpawnPart_097(vec4 &, void *, int, int, int, int, int, float, float, float, int);

static inline s128 smokeScalar(float blend)
{
	// EE register zero widens the scalar transfer as in ScaleMotion.
	register long zero __asm__("$0");
	register s32 raw __asm__("$2") = floatBits(blend);
	register long bits __asm__("$2") = raw + zero;
	register s128 t __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "e"(bits));
	return t;
}

/* Not byte-exact yet: 4 instruction words differ in scheduling. */
GAME_SECTION(M3137_SpawnDeathSmoke)
void M3137_SpawnDeathSmoke(moby *pMoby, int *RGBAs, float interp, int primMask, int type)
{
	int count = GetMobyShadowVolumes(pMoby, 0);
	PartInstance *part;
	if (count) {
		vec4 *vol = (vec4 *)0x70000000;
		int spin;
		for (int i = 0; i < count; ++i, vol += 2) {
			s128 start = vol[0].v;
			s128 rawEnd = vol[1].v; s128 end = rawEnd;
			float radius = deathW(start);
			if (deathW(rawEnd) == 0.0f) {
				vec4 pos, offset;
				deathCopy(pos, start);
				pos.v = deathPoint(pos.v);
				MB_randSphere(offset, 0.0f, radius);
				pos.v = vecAdd3Free(pos.v, offset.v);
				spin = MB_randRange2(2.0f, 5.0f);
				float size = MB_randRange(0.7f, 1.0f) * radius;
				SpawnPart_097(pos, ZeroVec, MB_randRangeInt(10, 15), RGBAs[0], spin, 0x7f, 0x7f,
					size * 210000.0f, 2100.0f, -0.00083333335f, 1);
				spin *= -2;
				part = SpawnPart_097(pos, ZeroVec, MB_randRangeInt(10, 15), RGBAs[1], spin, 0x30, 0x30,
					size * 6.0f * 210000.0f, 4200.0f, -0.00083333335f, 0);
				if (part) {
					part->tex = PartClassTexs[53][0];
					if (type == 7)
						part->gs_alpha = MB_rand(5) ? 0x44 : 0x48;
				}
			} else {
				vec4 pos, offset;
				s128 from = deathPoint(start);
				s128 to = deathPoint(end);
				float blend = MB_randRange(0.0f, 1.0f);
				pos.v = deathLerp(from, to, smokeScalar(blend));
				offset.v = MB_RandomizeVector(radius * 0.4f);
				pos.v = vecAdd3Free(pos.v, offset.v);
				spin = MB_randRange2(2.0f, 5.0f);
				float size = MB_randRange(0.7f, 1.0f) * radius;
				SpawnPart_097(pos, ZeroVec, MB_randRangeInt(10, 15), RGBAs[0], spin, 0x7f, 0x7f,
					size * 210000.0f, 2100.0f, -0.00083333335f, 1);
				spin *= -2;
				part = SpawnPart_097(pos, ZeroVec, MB_randRangeInt(10, 15), RGBAs[1], spin, 0x30, 0x30,
					size * 6.0f * 210000.0f, 4200.0f, -0.00083333335f, 0);
				if (part) {
					part->tex = PartClassTexs[53][0];
					if (type == 7)
						part->gs_alpha = MB_rand(5) ? 0x44 : 0x48;
				}
			}
		}
	} else {
		vec4 points[16];
		float pair[2];
		/* The retail constructor loop for the sixteen vectors has an empty body. */
		for (int i = 15; i != -1; --i) {
		}
		ReactVars *react = (ReactVars *)MB_getReactVars(pMoby);
		int mask = primMask;
		if (react && !mask)
			mask = react->effectPrimMask;
		int n = MB_randPrimPoints(pMoby, M3137_PartDensity, 16, points, mask);
		s128 here = pMoby->pos.v;
		s128 eye = GameCamera[gCurrentCameraIndex].pos.v;
		float yaw = FastArcTan(vecXFloat(eye) - vecXFloat(here), vecYFloat(eye) - vecYFloat(here));
		for (int j = 0; j < n; ++j) {
			int spin = MB_randRange2(2.0f, 5.0f);
			float size = MB_randRange(0.6f, 1.0f) * 0.1f;

			MB_randRange(9.0f, 12.0f);
			float angle = FastAddRots(yaw, MB_randRange2(0.0f, 1.3962634f));
			register s32 raw __asm__("$3");
			FLOAT_BITS_REG(raw, angle);
			register s128 arg __asm__("vf15") = vecFromBitsFree(raw);
			register s128 sc __asm__("$3");
			VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sc), "+j"(arg) : "i"(VU0_SIN_COS));
			s128 rotated = wordsYzxFree(sc);
			pair[0] = vecLowFloat(sc);
			pair[1] = vecLowFloat(rotated);
			MB_randRange(0.0f, 12.0f);

			SpawnPart_097(points[j], ZeroVec, MB_randRangeInt(30, 50), RGBAs[0], spin, 0x7f, 0x7f,
				size * 210000.0f, 2100.0f, 0.00083333335f, 1);
			spin *= -2;
			PartInstance *spark = SpawnPart_097(points[j], ZeroVec, MB_randRangeInt(30, 50), RGBAs[1], spin, 0x30, 0x30,
				size * 6.0f * 210000.0f, 4200.0f, 0.00083333335f, 0);
			if (spark)
				spark->tex = PartClassTexs[53][0];
		}
	}
}

static inline void deathAdd(vec4 &v, s128 step)
{
	v.v = vecAdd3Free(v.v, step);
}

static inline s128 sootScalar(float blend)
{
	// EE register zero widens the scalar transfer as in ScaleMotion.
	register long zero __asm__("$0");
	register s32 raw __asm__("$2") = floatBits(blend);
	register long bits __asm__("$2") = raw + zero;
	register s128 t __asm__("vf3");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(t) : "e"(bits));
	return t;
}

/* Not byte-exact yet: 2 instruction words differ in scheduling. */
GAME_SECTION(M3137_SpawnDeathSoot)
void M3137_SpawnDeathSoot(moby *pMoby, int *RGBAs, float interp)
{
	vec4 points[16];
	float pair[2];
	vec4 pos, offset;
	int spin;
	ReactVars *react = (ReactVars *)MB_getReactVars(pMoby);
	if (!react)
		return;
	int count = GetMobyShadowVolumes(pMoby, 0);
	if (count) {
		vec4 *volume = (vec4 *)0x70000000;
		for (int k = 0; k < count; ++k, volume += 2) {
			s128 start = volume[0].v;
			float radius = deathW(start);
			u8 **textures = PartClassTexs;
			if (radius == 0.0f) {
				deathCopy(pos, start);
				pos.v = deathPoint(pos.v);
				MB_randSphere(offset, 0.0f, radius);
				pos.v = vecAdd3Free(pos.v, offset.v);
				spin = MB_randRange2(2.0f, 5.0f);
				float size = MB_randRange(0.7f, 1.0f) * radius;
				SpawnPart_097(pos, ZeroVec, MB_randRangeInt(10, 15), 0x407fff, spin, 0x7f, 0x7f,
					size * 210000.0f, 2100.0f, -0.00083333335f, 1);
				spin *= -2;
				PartInstance *part = SpawnPart_097(pos, ZeroVec, MB_randRangeInt(10, 15), 0x20ff, spin, 0x30, 0x30,
					size * 6.0f * 210000.0f, 4200.0f, -0.00083333335f, 0);
				if (part)
					part->tex = textures[102][0];
			} else {
				vec4 pt;
				s128 from = deathPoint(start);
				s128 to = volume[1].v;
				float blend = MB_randRange(0.0f, 1.0f);
				pt.v = deathLerp(from, deathPoint(to), sootScalar(blend));
				deathAdd(pt, MB_RandomizeVector(radius * 0.4f));
				spin = MB_randRange2(2.0f, 5.0f);
				float size = MB_randRange(0.7f, 1.0f) * radius;
				PartInstance *part = SpawnPart_097(pt, ZeroVec, MB_randRangeInt(10, 15), 0, spin, 0x4f, 0x4f,
					size * 210000.0f, 2100.0f, -0.00083333335f, 1);
				spin *= -2;
				if (part) {
					part->tex = textures[M3137_SootTex][0];
					part->gs_alpha = 0x44;
				}
				part = SpawnPart_097(pt, ZeroVec, MB_randRangeInt(10, 15), M3137_GlowColor, spin, 0x20, 0x10,
					size * 4.0f * 210000.0f, 4200.0f, -0.00083333335f, 0);
				if (part)
					part->tex = textures[53][0];
			}
		}
		return;
	}
	for (int i = 15; i != -1; --i) {
	}
	int mask = react->effectPrimMask;
	int n = MB_randPrimPoints(pMoby, M3137_PartDensity, 16, points, mask);
	s128 here = pMoby->pos.v;
	s128 eye = GameCamera[gCurrentCameraIndex].pos.v;
	float yaw = FastArcTan(vecXFloat(eye) - vecXFloat(here), vecYFloat(eye) - vecYFloat(here));
	for (int j = 0; j < n; ++j) {
		spin = MB_randRange2(2.0f, 5.0f);
		float size = MB_randRange(0.6f, 1.0f) * 0.1f;

		MB_randRange(9.0f, 12.0f);
		float angle = FastAddRots(yaw, MB_randRange2(0.0f, 1.3962634f));
		register s32 raw __asm__("$3");
		FLOAT_BITS_REG(raw, angle);
		register s128 arg __asm__("vf15") = vecFromBitsFree(raw);
		register s128 sc __asm__("$3");
		VU0_OP("vcallms %2\n\tqmfc2.i %0, %1" : "=r"(sc), "+j"(arg) : "i"(VU0_SIN_COS));
		s128 rotated = wordsYzxFree(sc);
		pair[0] = vecLowFloat(sc);
		pair[1] = vecLowFloat(rotated);
		MB_randRange(0.0f, 12.0f);

		SpawnPart_097(points[j], ZeroVec, MB_randRangeInt(30, 50), 0x407fff, spin, 0x7f, 0x7f,
			size * 210000.0f, 2100.0f, 0.00083333335f, 1);
		spin *= -2;
		PartInstance *spark = SpawnPart_097(points[j], ZeroVec, MB_randRangeInt(30, 50), 0x20ff, spin, 0x30, 0x30,
			size * 6.0f * 210000.0f, 4200.0f, 0.00083333335f, 0);
		if (spark)
			spark->tex = PartClassTexs[53][0];
	}
}


/* Not byte-exact yet: 2 instruction words differ in scheduling. */
GAME_SECTION(M3137_SpawnDeathAsh)
void M3137_SpawnDeathAsh(moby *pMoby, int *RGBAs, float interp)
{
	float ground = GetGroundZ(pMoby->pos.v, 0, 0.5f, 0, 32.0f);
	int count = GetMobyShadowVolumes(pMoby, 0);
	for (int pass = 0; pass < 5; ++pass) {
		if (count) {
			vec4 *volume = (vec4 *)0x70000000;
			for (int i = 0; i < count; ++i, volume += 2) {
				s128 start = volume[0].v;
				s128 end = volume[1].v;
				float radius = deathW(start);
				if (deathW(end) == 0.0f) {
					vec4 pos, offset;
					deathCopy(pos,start);
					pos.v = deathPoint(pos.v);
					MB_randSphere(offset, 0.0f, radius);
					pos.v = vecAdd3Free(pos.v, offset.v);
					float size = MB_randRange(0.7f, 1.0f) * radius;
					SpawnPart_126(pos, ZeroVec, 150, size, ground, MB_rand(2));
				} else {
					vec4 pos, offset;
					s128 from = deathPoint(start);
					s128 to = deathPoint(end);
					s128 t = deathScalar(MB_randRange(0.0f, 1.0f));
					pos.v = deathLerp(from, to, t);
					offset.v = MB_RandomizeVector(radius * 0.4f);
					pos.v = vecAdd3Free(pos.v, offset.v);
					float size = MB_randRange(0.7f, 1.0f) * radius;
					SpawnPart_126(pos, ZeroVec, 150, size, ground, MB_rand(2));
				}
			}
		}
	}
}


/* Not byte-exact yet: 2 instruction words differ in scheduling. */
GAME_SECTION(M3137_SpawnDeathIce)
void M3137_SpawnDeathIce(moby *pMoby, int *RGBAs, float interp)
{
	float ground = GetGroundZ(pMoby->pos.v, 0, 0.5f, 0, 32.0f);
	int count = GetMobyShadowVolumes(pMoby, 0);
	for (int pass = 0; pass < 5; ++pass) {
		if (count) {
			vec4 *volume = (vec4 *)0x70000000;
			for (int i = 0; i < count; ++i, volume += 2) {
				s128 start = volume[0].v;

				float radius = deathW(start);
				if (radius == 0.0f) {
					vec4 pos, offset;
					deathCopy(pos,start);
					pos.v = deathPoint(pos.v);
					MB_randSphere(offset, 0.0f, radius);
					pos.v = vecAdd3Free(pos.v, offset.v);
					float size = MB_randRange(0.7f, 1.0f) * radius;
					SpawnPart_128(pos, ZeroVec, 150, size, ground, MB_rand(2));
				} else {
					vec4 pos, offset;
					s128 from = deathPoint(start);
					s128 end = volume[1].v;
					float blend = MB_randRange(0.0f, 1.0f);
					s128 to = deathPoint(end);
					register s128 t __asm__("vf1") = deathScalar(blend);
					pos.v = deathLerp(from, to, t);
					offset.v = MB_RandomizeVector(radius * 0.4f);
					pos.v = vecAdd3Free(pos.v, offset.v);
					float size = MB_randRange(0.7f, 1.0f) * radius;
					SpawnPart_128(pos, ZeroVec, 150, size, ground, MB_rand(2));
				}
			}
		}
	}
}


GAME_SECTION(M3137_DeltMobyRGBA) void M3137_DeltMobyRGBA(int i, int idealRGBA)
{
	int alpha = (int)(M3137_DyingData[i].interp * 96.0f);
	M3137_DyingData[i].pMoby->alpha = alpha;
	suckVars_t *scVars = MB_GetSuckVars(M3137_DyingData[i].pMoby);
	if (scVars && scVars->linkedMoby[0])
		scVars->linkedMoby[0]->alpha = alpha;
	int newRGBA = FastTweenColor(idealRGBA, M3137_DyingData[i].baseLights, M3137_DyingData[i].interp);
	int blue = (newRGBA >> 16) & 0xff;
	int green = (newRGBA >> 8) & 0xff;
	SetMobyAmbientLights(M3137_DyingData[i].pMoby, newRGBA & 0xff, green, blue);
}
}

JUNK_ASM(func_0042B7D0, "\taddiu $29, $29, 0x10\n\tnop\n");

extern "C" {
extern moby *M3137_DeathWrangler;
moby *CreateMoby(int, int);
void GetMobyAmbientLights(moby *, int *, int *, int *);

GAME_SECTION(MB_RegisterOrganicDeathEffect)
void MB_RegisterOrganicDeathEffect(moby *pMoby, int type, void *FuncHook, float interp)
{
	int r, g, b;
	if (!M3137_DeathWrangler || M3137_DeathWrangler->oClass != 3137 ||
		M3137_DeathWrangler->state == 0xfe || M3137_DeathWrangler->state == 0xfd) {
		M3137_DeathWrangler = CreateMoby(3137, 0x80);
		M3137_NumDying = 0;
		if (M3137_DeathWrangler)
			M3137_DeathWrangler->updateDist = 0xff;
		else if (FuncHook)
			((void (*)(moby *))FuncHook)(pMoby);
		else
			DeleteMoby(pMoby);
	}
	pMoby->modeBits |= 2;
	pMoby->collData = 0;
	/* Retail stops animation before reading the number of occupied slots. */
	(volatile float &)pMoby->animSpeed = 0.0f;
	if ((volatile int &)M3137_NumDying < 64) {
		GetMobyAmbientLights(pMoby, &r, &g, &b);
		M3137_DyingData[M3137_NumDying].pMoby = pMoby;
		M3137_DyingData[M3137_NumDying].baseLights = (b << 16) | (g << 8) | r;
		M3137_DyingData[M3137_NumDying].type = type;
		M3137_DyingData[M3137_NumDying].interp = interp;
		M3137_DyingData[M3137_NumDying].func = FuncHook;
		++M3137_NumDying;
	} else if (FuncHook)
		((void (*)(moby *))FuncHook)(pMoby);
	else
		DeleteMoby(pMoby);
}
}
