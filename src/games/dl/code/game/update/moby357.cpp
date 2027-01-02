// GAME_EXTRA_FLAGS: -fno-gcse
#include "common.h"
#include "game_section.h"

#include "mobyutil.h"
#include "fxuEuler.h"

extern "C" {
extern moby *WPN_TrackMoby;
extern int Level;
extern float cpu_usage;
void *MB_getTrackVars(moby *);
void M357_UpdateTracking(moby *, moby *);
int CS_UpdateChunk(moby *);
int MB_rand(int);
void MB_setState(moby *, int, int);
void DeleteMoby(moby *);

GAME_SECTION(UpdateMoby_357) void UpdateMoby_357(moby *pMoby)
{
	if (WPN_TrackMoby)
		M357_UpdateTracking(pMoby, WPN_TrackMoby);

	moby *parent = (moby *)pMoby->pParent;
	if (parent) {
		if (parent->state == 0xfe)
			pMoby->pParent = 0;
		else if (parent->state == 0xfd)
			pMoby->pParent = 0;
		else if (parent->updateDist < pMoby->updateDist)
			pMoby->pParent = 0;
	}

	switch (pMoby->state) {
	case 0:
		// Retail advances twice outside these two levels.
		CS_UpdateChunk(pMoby);
		if (Level != 0x256b && Level != 0x256c &&
			(CS_UpdateChunk(pMoby) || (cpu_usage > 0.95f && !MB_rand(10)))) {
			MB_setState(pMoby, 1, -1);
			pMoby->modeBits |= 0x2800;
		}
		break;
	case 1:
		CS_UpdateChunk(pMoby);
		if (pMoby->alpha < 2)
			DeleteMoby(pMoby);
		else
			pMoby->alpha -= 2;
		break;
	}
}
}

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_00414620,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

/* TrackVars from dltypes.txt, also used in mobyutil.cpp. */
struct TrackVars { // 0x40
	/* 0x00 */ vec4f rot;
	/* 0x10 */ vec4 disp;
	/* 0x20 */ vec4f oldTrackRot;
	/* 0x30 */ mtx3 *oldMtx;
	/* 0x34 */ int pad2[2];
	/* 0x3c */ int flags;
};

static inline s128 trkTurnSelf(s128 v, const s128 *m)
{
	int acc;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	VU0_OP("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	VU0_OP("vmaddw.xyzw %0, $vf0, %0w" : "+j"(v) : "l"(acc));
	return v;
}

static inline void trkTranspose(s128 *out, const s128 *in)
{
	s128 a = in[0], b = in[1], c = in[2], d = in[3];
	s128 ab, cd, ab2, cd2;

	cd = wordsMergeLowZ(d, c);
	ab = wordsMergeLowZ(b, a);
	cd2 = wordsMergeHighZ(d, c);
	ab2 = wordsMergeHighZ(b, a);
	out[0] = wordsJoinLowLoHi(cd, ab);
	out[1] = wordsJoinHighFree(cd, ab);
	out[2] = wordsJoinLowLoHi(cd2, ab2);
	out[3] = wordsJoinHighFree(cd2, ab2);
}

/* vf0 is (0, 0, 0, 1), the last row of a matrix */
register s128 trkVf0 __asm__("vf0");

static inline void trkCopyRows(s128 *out, const s128 *in)
{
	s128 w = vecUnitWGpr();

	out[0] = in[0];
	out[1] = in[1];
	out[2] = in[2];
	out[3] = w;
}

/* Keep the same accumulator across all three rows. */
#define TRACK_ROW(v, x, y, z, acc) __extension__ ({ \
	s128 res; \
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(x), "j"(v)); \
	VU0_OP("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(y), "j"(v)); \
	VU0_OP("vmaddz.xyzw %0, %2, %3z" : "=j"(res) : "l"(acc), "j"(z), "j"(v)); \
	res; \
})

static inline void trkMultiply3(s128 *out, const s128 *a, const s128 *b)
{
	int acc;
	s128 x = b[0], y = b[1], z = b[2];
	s128 p = a[0], q = a[1], r = a[2];
	out[0] = TRACK_ROW(p, x, y, z, acc);
	out[1] = TRACK_ROW(q, x, y, z, acc);
	out[2] = TRACK_ROW(r, x, y, z, acc);
}

#undef TRACK_ROW

typedef struct trackingMatrix { // 0x40
	/* 0x00 */ mtx3 rMtx;
	/* 0x30 */ vec4 translation;
} trackingMatrix_t;

GAME_SECTION(M357_UpdateTracking)
void M357_UpdateTracking(moby *pMoby, moby *pTrack)
{
	TrackVars *trVars = (TrackVars *)MB_getTrackVars(pTrack);
	if (trVars) {
		trackingMatrix_t rotMat;
		s128 step;

		fxuEulerRows(&rotMat, trVars->rot);
		rotMat.translation.v = trkVf0;
		pMoby->pos.v = vecAdd3Free(pMoby->pos.v, trVars->disp.v);
		step = vecSub3Free(pMoby->pos.v, pTrack->pos.v);
		pMoby->pos.v = step;
		if (trVars->flags & 2) {
			s128 inverse[4];
			trackingMatrix_t local;

			fxuEulerRows(&local, trVars->oldTrackRot);
			local.translation.v = trkVf0;
			trkCopyRows(inverse, (s128 *)&local);
			trkTranspose(inverse, inverse);
			pMoby->pos.v = vecRotate3Rows(pMoby->pos.v, inverse);
			pMoby->pos.v = vecRotate3Rows(pMoby->pos.v, (const s128 *)&pTrack->rMtx);
		} else {
			pMoby->pos.v = trkTurnSelf(step, (s128 *)&rotMat);
		}
		pMoby->pos.v = vecAdd3Free(pMoby->pos.v, pTrack->pos.v);
		trkMultiply3((s128 *)&pMoby->rMtx, (s128 *)&pMoby->rMtx, (s128 *)&rotMat);
	}
}
