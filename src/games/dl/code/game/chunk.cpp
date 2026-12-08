#include "common.h"
#include "game_section.h"
#include "mobyfunc.h"
#include "game_vu0.h"
#include "mobyutil.h"
#include "globals.h"


int CS_RodType_Move(moby *pMoby) __asm__("CS_RodType_Move");
int CS_BallsType_Move(moby *pMoby) __asm__("CS_BallsType_Move");

struct ChunkVars {
	/* 0x00 */ s128 vel;
	/* 0x10 */ s128 rotVel;
	/* 0x20 */ s128 cg;
	/* 0x30 */ s128 *verts;
	/* 0x34 */ char unk34[0x48 - 0x34];
	/* 0x48 */ float gravity;
	/* 0x4c */ char unk4c[0x54 - 0x4c];
	/* 0x54 */ int collFlags;
	/* 0x58 */ char unk58;
	/* 0x59 */ unsigned char pivots[3];
	/* 0x5c */ unsigned char numPivots;
};
extern COLLOUTPUT CollOutput __asm__("CollOutput");
/* CollOutput.push, addressed directly (lui/addiu of CollOutput + 0x30). */
extern s128 CollOutputPush __asm__("CollOutputPush");
int CollSphere_Fix(s128 *pos, int type, int flags, float radius) __asm__("CollSphere_Fix");
int CS_DoCollision_Sphere(moby *pMoby) __asm__("CS_DoCollision_Sphere");
void CS_RemoveUnusedPivots(moby *pMoby, int pivot, s128 &grav) __asm__("CS_RemoveUnusedPivots");
void CS_RemoveRotationAroundAxis(moby *pMoby, s128 *rotVel, s128 *axis) __asm__("CS_RemoveRotationAroundAxis");
int CS_AttachPivot(moby *pMoby, int pivot, s128 &grav) __asm__("CS_AttachPivot");

s128 MB_AddGravity(vec4 referencePos, vec4 input, float magnitude) __asm__("MB_AddGravity");
void CS_MoveFree(moby *pMoby) __asm__("CS_MoveFree");
void CS_MoveFree_Sphere(moby *pMoby) __asm__("CS_MoveFree_Sphere");
static inline s128 vec4Set(float x, float y, float z, int w)
{
	s128 _xy;
	s128 _zw;
	s128 tmp;
	int _tmp1 = *(int *)&x;
	int _tmp2 = *(int *)&y;
	int _tmp3 = *(int *)&z;
	int _tmp4 = w;
	MMI_OP("pextlw %0, %1, %2" : "=r"(_xy) : "r"(_tmp2), "r"(_tmp1));
	MMI_OP("pextlw %0, %1, %2" : "=r"(_zw) : "r"(_tmp4), "r"(_tmp3));
	MMI_OP("pcpyld %0, %1, %2" : "=r"(tmp) : "r"(_zw), "r"(_xy));
	return tmp;
}
int CS_UnPackCollData(moby *pMoby, vec4 *collVerts, int maxCollVerts) __asm__("CS_UnPackCollData");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_SpawnChunk);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_InitChunk);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_UpdateChunk);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_BlockType_Move);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_SphereType_Move);

GAME_SECTION(CS_RodType_Move) int CS_RodType_Move(moby *pMoby) { return 1; }

GAME_SECTION(CS_BallsType_Move) int CS_BallsType_Move(moby *pMoby) { return 1; }

GAME_SECTION(CS_MoveFree) void CS_MoveFree(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	mtx3 rotMat;
	s128 *m;
	s128 acc;
	register s128 vel __asm__("vf2");
	register s128 oldCM __asm__("vf6");
	register s128 r0 __asm__("vf27");
	register s128 r1 __asm__("vf28");
	register s128 r2 __asm__("vf29");
	register s128 n1 __asm__("vf5");
	register s128 n2 __asm__("vf4");
	vel = MB_AddGravity(pMoby->pos, *(vec4 *)&pVar->vel, pVar->gravity);
	pVar->vel = vel;
	m = (s128 *)&pMoby->rMtx;
	{
		register s128 pos __asm__("vf1") = pMoby->pos.v;
		register s128 m0 __asm__("vf4") = m[0];
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(vel));
		pMoby->pos.v = pos;
		{
			register s128 cm __asm__("vf2") = pVar->cg;
			register s128 m1 __asm__("vf3") = m[1];
			register s128 q __asm__("vf15");
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(cm) : "memory");
			{
				register s128 m2 __asm__("vf1") = m[2];
				VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(cm) : "memory");
				{
					register s128 rq __asm__("vf3") = pVar->rotVel;
					VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(cm) : "memory");
					VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(oldCM) : "j"(cm), "j"(acc));
					VU0_OP("vmove.xyzw %0, %1" : "=j"(q) : "j"(rq), "j"(oldCM));
				}
			}
			VU0_OP("vcallms %3
	vnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q));
		}
		{
			register s128 n0 __asm__("vf3");
			rotMat.m_v0.v = r0;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(m0) : "memory");
			rotMat.m_v1.v = r1;
			VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(r1), "j"(m0) : "memory");
			rotMat.m_v2.v = r2;
			VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n0) : "j"(r2), "j"(m0), "j"(acc) : "memory");
			{
				register s128 o1 __asm__("vf1") = m[1];
				VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o1) : "memory");
				{
					register s128 o2 __asm__("vf2") = m[2];
					VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(r1), "j"(o1) : "memory");
					m[0] = n0;
					VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n1) : "j"(r2), "j"(o1), "j"(acc) : "memory");
					VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o2) : "memory");
					m[1] = n1;
					VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(r1), "j"(o2) : "memory");
					VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n2) : "j"(r2), "j"(o2), "j"(acc));
				}
			}
			m[2] = n2;
		}
	}
	{
		register s128 cm __asm__("vf2") = pVar->cg;
		register s128 m0 __asm__("vf1") = pMoby->rMtx.m_v0.v;
		register s128 pos __asm__("vf3") = pMoby->pos.v;
		register s128 newCM __asm__("vf1");
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(cm));
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(n1), "j"(cm));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(n2), "j"(cm));
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(newCM) : "j"(cm), "j"(acc));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(newCM) : "j"(oldCM));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(pos) : "j"(newCM));
		pMoby->pos.v = pos;
	}
}

GAME_SECTION(CS_MoveFree_Sphere) void CS_MoveFree_Sphere(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	mtx3 rotMat;
	s128 *m;
	s128 acc;
	register s128 vel __asm__("vf2");
	register s128 oldCM __asm__("vf6");
	register s128 r0 __asm__("vf27");
	register s128 r1 __asm__("vf28");
	register s128 r2 __asm__("vf29");
	register s128 n1 __asm__("vf5");
	register s128 n2 __asm__("vf4");
	vel = MB_AddGravity(pMoby->pos, *(vec4 *)&pVar->vel, pVar->gravity);
	pVar->vel = vel;
	m = (s128 *)&pMoby->rMtx;
	{
		register s128 pos __asm__("vf1") = pMoby->pos.v;
		register s128 m0 __asm__("vf4") = m[0];
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(vel));
		pMoby->pos.v = pos;
		{
			register s128 cm __asm__("vf2") = pVar->cg;
			register s128 m1 __asm__("vf3") = m[1];
			register s128 q __asm__("vf15");
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(cm) : "memory");
			{
				register s128 m2 __asm__("vf1") = m[2];
				VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(cm) : "memory");
				{
					register s128 rq __asm__("vf3") = pVar->rotVel;
					VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(cm) : "memory");
					VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(oldCM) : "j"(cm), "j"(acc));
					VU0_OP("vmove.xyzw %0, %1" : "=j"(q) : "j"(rq), "j"(oldCM));
				}
			}
			VU0_OP("vcallms %3
	vnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q));
		}
		{
			register s128 n0 __asm__("vf3");
			rotMat.m_v0.v = r0;
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(m0) : "memory");
			rotMat.m_v1.v = r1;
			VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(r1), "j"(m0) : "memory");
			rotMat.m_v2.v = r2;
			VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n0) : "j"(r2), "j"(m0), "j"(acc) : "memory");
			{
				register s128 o1 __asm__("vf1") = m[1];
				VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o1) : "memory");
				{
					register s128 o2 __asm__("vf2") = m[2];
					VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(r1), "j"(o1) : "memory");
					m[0] = n0;
					VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n1) : "j"(r2), "j"(o1), "j"(acc) : "memory");
					VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o2) : "memory");
					m[1] = n1;
					VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(r1), "j"(o2) : "memory");
					VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n2) : "j"(r2), "j"(o2), "j"(acc));
				}
			}
			m[2] = n2;
		}
	}
	{
		register s128 cm __asm__("vf2") = pVar->cg;
		register s128 m0 __asm__("vf1") = pMoby->rMtx.m_v0.v;
		register s128 pos __asm__("vf3") = pMoby->pos.v;
		register s128 newCM __asm__("vf1");
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(cm));
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(n1), "j"(cm));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(n2), "j"(cm));
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(newCM) : "j"(cm), "j"(acc));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(newCM) : "j"(oldCM));
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(pos) : "j"(newCM));
		pMoby->pos.v = pos;
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_MovePivot);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_DoCollision);

GAME_SECTION(CS_DoCollision_Sphere) int CS_DoCollision_Sphere(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	s128 mobyCG;
	s128 acc;
	s128 *m = (s128 *)&pMoby->rMtx;
	register s128 a0 __asm__("vf3") = m[0];
	register s128 c __asm__("vf2") = pVar->cg;
	register s128 a1 __asm__("vf1") = m[1];
	register s128 r __asm__("vf1");
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a0), "j"(c));
	{
		register s128 a2 __asm__("vf3") = m[2];
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(a1), "j"(c));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(a2), "j"(c));
	}
	{
		register s128 p __asm__("vf4") = pMoby->pos.v;
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(c), "j"(acc));
		mobyCG = r;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(p));
	}
	mobyCG = r;
	/* Read through byte offsets: retail loads these after the mobyCG stores, which field reads do not give. */
	if (CollSphere_Fix(&mobyCG, 2, *(int *)((char *)pVar + 0x54), *(float *)((char *)pVar + 0x2c))) {
		s128 push = CollOutputPush;
		s128 pos = pMoby->pos.v;
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(push) : "j"(mobyCG));
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(push));
		pMoby->pos.v = pos;
		return 1;
	}
	return 0;
}

GAME_SECTION(CS_AttachPivot) int CS_AttachPivot(moby *pMoby, int pivot, s128 &grav)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	pVar->pivots[pVar->numPivots] = pivot;
	pVar->numPivots++;
	CS_RemoveUnusedPivots(pMoby, pVar->numPivots - 1, grav);
	if (pVar->numPivots != 1) {
		s128 pivotAxis;
		s128 *m = (s128 *)&pMoby->rMtx;
		register s128 m0 __asm__("vf3") = m[0];
		register s128 b __asm__("vf2") = pVar->verts[pVar->pivots[1]];
		register s128 d __asm__("vf1") = pVar->verts[pVar->pivots[0]];
		s128 acc;
		register s128 r __asm__("vf2");
		VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(b));
		pivotAxis = d;
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(d) : "memory");
		{
			register s128 m1 __asm__("vf2") = m[1];
			register s128 m2 __asm__("vf3") = m[2];
			VU0_OP("vmadday.xyzw ACC, %1, %2y
	vmaddaz.xyzw ACC, %3, %2z" : "+j"(acc) : "j"(m1), "j"(d), "j"(m2));
		}
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(d), "j"(acc));
		pivotAxis = r;
		CS_RemoveRotationAroundAxis(pMoby, &pVar->rotVel, &pivotAxis);
	}
	return pVar->numPivots;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_RemoveUnusedPivots);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_AddRotationVel);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_RemoveRotationAroundAxis);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_ReflectVector);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_UnPackCollData);
