#include "common.h"
#include "game_section.h"
#include "mobyfunc.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"
#include "mobyutil.h"
#include "globals.h"


int CS_RodType_Move(moby *pMoby) __asm__("CS_RodType_Move");
int CS_BallsType_Move(moby *pMoby) __asm__("CS_BallsType_Move");
s128 MB_GetWorldSpaceVector(moby *pMoby) __asm__("MB_GetWorldSpaceVector");
int GetMobyCornVerts(moby *pMoby, vec4 &bSphere, vec4 *pVerts, int bangle) __asm__("GetMobyCornVerts");
int CS_BlockType_Move(moby *pMoby) __asm__("CS_BlockType_Move");
int CS_SphereType_Move(moby *pMoby) __asm__("CS_SphereType_Move");
int CS_UpdateChunk(moby *pMoby) __asm__("CS_UpdateChunk");
int FastDecTimer(short &) __asm__("FastDecTimer___dupe2");
extern int Level __asm__("Level");

struct ChunkVars { // 0x70
	/* 0x00 */ s128 vel;
	/* 0x10 */ s128 rotQuat;
	/* 0x20 */ s128 CM;
	/* 0x30 */ s128 *vertList;
	/* 0x34 */ short timer;
	/* 0x36 */ short bangle_num;
	/* 0x38 */ float bounceDamp;
	/* 0x3c */ float bounceDrag;
	/* 0x40 */ float spinDamp;
	/* 0x44 */ float spinDrag;
	/* 0x48 */ float gravity;
	/* 0x4c */ float rotGravity;
	/* 0x50 */ int rgb;
	/* 0x54 */ moby *pIgnore;
	/* 0x58 */ char numVerts;
	/* 0x59 */ unsigned char pivots[3];
	/* 0x5c */ unsigned char numPivots;
	/* 0x5d */ unsigned char chunkType;
	/* 0x5e */ char sound;
	/* 0x5f */ char numJoints;
	/* 0x60 */ int flags;
	/* 0x64 */ int ipad[3];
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
int CS_UnPackCollData(moby *pMoby, vec4 *collVerts, int maxCollVerts) __asm__("CS_UnPackCollData");

int CS_ReflectVector(vec4 &vec, vec4 &normal, vec4 &grav, float damp, float drag) __asm__("CS_ReflectVector");

/* Spawn and initial state use the C vf0-vf2 profile in chunkSpawn.c and chunkInit.c. */

GAME_SECTION(CS_UpdateChunk) int CS_UpdateChunk(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	int ret = 0;
	vec4 vertData[32];
	vec4 crapSphere;
	MB_GetWorldSpaceVector(pMoby);
	switch (pVar->chunkType) {
	case 0:
	case 2:
		/* 32 x 4 nops; the asm reads i so the decrement stays at the top of the loop, as in retail */
		{
			int i = 0x1f;
			do {
				i--;
				__asm__ volatile("nop\n\tnop\n\tnop\n\tnop" : : "r"(i));
			} while (i != -1);
		}
		if (pVar->chunkType == 0)
			pVar->numVerts = CS_UnPackCollData(pMoby, vertData, 0x20);
		else
			GetMobyCornVerts(pMoby, crapSphere, vertData, pVar->bangle_num);
		pVar->vertList = (s128 *)vertData;
		ret = CS_BlockType_Move(pMoby);
		if ((unsigned int)(Level - 0x256b) > 1) {
			if (pVar->numPivots || FastDecTimer(pVar->timer)) ret = 1;
		}
		pVar->vertList = 0;
		break;
	case 4:
		ret = CS_RodType_Move(pMoby);
		break;
	case 5:
		ret = CS_BallsType_Move(pMoby);
		break;
	case 1:
	case 3:
		ret = CS_SphereType_Move(pMoby);
		if (FastDecTimer(pVar->timer)) ret = 1;
		break;
	}
	{
		s128 p = pMoby->pos.v;
		int out = 0;
		float x = vecXFloat(p);
		float y;
		float z;
		if (x < 2.0f || x > 1021.0f) out = 1;
		else {
			y = vecYFloat(p);
			if (y < 2.0f || y > 1021.0f) out = 1;
			else {
				z = vecZFloat(p);
				if (z < 2.0f || z > 1021.0f) out = 1;
			}
		}
		if (out) ret = 1;
	}
	return ret;
}

/* The two active movement modes are in chunkBlock.c and chunkSphere.c. */

GAME_SECTION(CS_RodType_Move) int CS_RodType_Move(moby *pMoby) { return 1; }

GAME_SECTION(CS_BallsType_Move) int CS_BallsType_Move(moby *pMoby) { return 1; }

GAME_SECTION(CS_MoveFree) void CS_MoveFree(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	mtx3 rotMat;
	s128 *m;
	s128 acc;
	s128 vel;
	s128 oldCM;
	register s128 r0 __asm__("vf27");
	register s128 r1 __asm__("vf28");
	register s128 r2 __asm__("vf29");
	s128 n1;
	register s128 n2 __asm__("vf4");
	vel = MB_AddGravity(pMoby->pos, *(vec4 *)&pVar->vel, pVar->gravity);
	pVar->vel = vel;
	m = (s128 *)&pMoby->rMtx;
	{
		s128 pos = pMoby->pos.v;
		s128 m0 = m[0];
		pos = vecAdd3Free(pos, vel);
		pMoby->pos.v = pos;
		{
			register s128 cm __asm__("vf2") = pVar->CM;
			s128 m1 = m[1];
			register s128 q __asm__("vf15");
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(cm) : "memory");
			{
				register s128 m2 __asm__("vf1") = m[2];
				VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(cm) : "memory");
				{
					register s128 rq __asm__("vf3") = pVar->rotQuat;
					VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(cm) : "memory");
					oldCM = accAddWFree(cm, acc);
					VU0_OP("vmove.xyzw %0, %1" : "=j"(q) : "j"(rq), "j"(oldCM));
				}
			}
			VU0_OP("vcallms %3
	vnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q));
		}
		{
			s128 n0;
			rotMat.m_v0.v = r0;
			acc = accMulXTokenFree(r0, m0);
			acc = accMaddYFree(acc, r1, m0);
			rotMat.m_v1.v = r1;
			rotMat.m_v2.v = r2;
			VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n0) : "j"(r2), "j"(m0), "j"(acc) : "memory");
			{
				s128 o1 = m[1];
				VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o1) : "memory");
				{
					register s128 o2 __asm__("vf2") = m[2];
					acc = accMaddYFree(acc, r1, o1);
					m[0] = n0;
					n1 = accMaddZEndFree(r2, o1, acc);
					VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o2) : "memory");
					m[1] = n1;
					acc = accMaddYFenceFree(acc, r1, o2);
					VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n2) : "j"(r2), "j"(o2), "j"(acc));
				}
			}
			m[2] = n2;
		}
	}
	{
		s128 cm = pVar->CM;
		s128 m0 = pMoby->rMtx.m_v0.v;
		s128 pos = pMoby->pos.v;
		register s128 newCM __asm__("vf1");
		acc = accMulXTokenFree(m0, cm);
		acc = accMaddYFree(acc, n1, cm);
		acc = accMaddZFree(acc, n2, cm);
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(newCM) : "j"(cm), "j"(acc));
		newCM = vecSub3Free(newCM, oldCM);
		pos = vecSub3Free(pos, newCM);
		pMoby->pos.v = pos;
	}
}

GAME_SECTION(CS_MoveFree_Sphere) void CS_MoveFree_Sphere(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	mtx3 rotMat;
	s128 *m;
	s128 acc;
	s128 vel;
	s128 oldCM;
	register s128 r0 __asm__("vf27");
	register s128 r1 __asm__("vf28");
	register s128 r2 __asm__("vf29");
	s128 n1;
	register s128 n2 __asm__("vf4");
	vel = MB_AddGravity(pMoby->pos, *(vec4 *)&pVar->vel, pVar->gravity);
	pVar->vel = vel;
	m = (s128 *)&pMoby->rMtx;
	{
		s128 pos = pMoby->pos.v;
		s128 m0 = m[0];
		pos = vecAdd3Free(pos, vel);
		pMoby->pos.v = pos;
		{
			register s128 cm __asm__("vf2") = pVar->CM;
			s128 m1 = m[1];
			register s128 q __asm__("vf15");
			VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(cm) : "memory");
			{
				register s128 m2 __asm__("vf1") = m[2];
				VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(m1), "j"(cm) : "memory");
				{
					register s128 rq __asm__("vf3") = pVar->rotQuat;
					VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(m2), "j"(cm) : "memory");
					oldCM = accAddWFree(cm, acc);
					VU0_OP("vmove.xyzw %0, %1" : "=j"(q) : "j"(rq), "j"(oldCM));
				}
			}
			VU0_OP("vcallms %3
	vnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q));
		}
		{
			s128 n0;
			rotMat.m_v0.v = r0;
			acc = accMulXTokenFree(r0, m0);
			acc = accMaddYFree(acc, r1, m0);
			rotMat.m_v1.v = r1;
			rotMat.m_v2.v = r2;
			VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n0) : "j"(r2), "j"(m0), "j"(acc) : "memory");
			{
				s128 o1 = m[1];
				VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o1) : "memory");
				{
					register s128 o2 __asm__("vf2") = m[2];
					acc = accMaddYFree(acc, r1, o1);
					m[0] = n0;
					n1 = accMaddZEndFree(r2, o1, acc);
					VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(r0), "j"(o2) : "memory");
					m[1] = n1;
					acc = accMaddYFenceFree(acc, r1, o2);
					VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n2) : "j"(r2), "j"(o2), "j"(acc));
				}
			}
			m[2] = n2;
		}
	}
	{
		s128 cm = pVar->CM;
		s128 m0 = pMoby->rMtx.m_v0.v;
		s128 pos = pMoby->pos.v;
		register s128 newCM __asm__("vf1");
		acc = accMulXTokenFree(m0, cm);
		acc = accMaddYFree(acc, n1, cm);
		acc = accMaddZFree(acc, n2, cm);
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(newCM) : "j"(cm), "j"(acc));
		newCM = vecSub3Free(newCM, oldCM);
		pos = vecSub3Free(pos, newCM);
		pMoby->pos.v = pos;
	}
}

/* CS_MovePivot is compiled separately in chunkPivot.c. */

/* Corner tests are in chunkCollision.c. */

GAME_SECTION(CS_DoCollision_Sphere) int CS_DoCollision_Sphere(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	s128 mobyCG;
	s128 acc;
	s128 *m = (s128 *)&pMoby->rMtx;
	register s128 a0 __asm__("vf3") = m[0];
	register s128 c __asm__("vf2") = pVar->CM;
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
		r = vecAdd3Free(r, p);
	}
	mobyCG = r;
	/* Read through byte offsets: retail loads these after the mobyCG stores, which field reads do not give. */
	if (CollSphere_Fix(&mobyCG, 2, *(int *)((char *)pVar + 0x54), *(float *)((char *)pVar + 0x2c))) {
		s128 push = CollOutputPush;
		s128 pos = pMoby->pos.v;
		push = vecSub3Free(push, mobyCG);
		pos = vecAdd3Free(pos, push);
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
		s128 b = pVar->vertList[pVar->pivots[1]];
		register s128 d __asm__("vf1") = pVar->vertList[pVar->pivots[0]];
		s128 acc;
		register s128 r __asm__("vf2");
		d = vecSub3Free(d, b);
		pivotAxis = d;
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(m0), "j"(d) : "memory");
		{
			register s128 m1 __asm__("vf2") = m[1];
			register s128 m2 __asm__("vf3") = m[2];
			VU0_OP("vmadday.xyzw ACC, %1, %2y
	vmaddaz.xyzw ACC, %3, %2z" : "+j"(acc) : "j"(m1), "j"(d), "j"(m2));
		}
		r = accAddWFree(d, acc);
		pivotAxis = r;
		CS_RemoveRotationAroundAxis(pMoby, &pVar->rotQuat, &pivotAxis);
	}
	return pVar->numPivots;
}

/* Contact pruning is compiled separately in chunkPrune.c. */

/* CS_AddRotationVel is compiled in chunkRot.c with the retail vf0-vf4 profile. */

GAME_SECTION(CS_RemoveRotationAroundAxis) void CS_RemoveRotationAroundAxis(moby *pMoby, s128 *rotVel, s128 *axis)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tmtc1 $0, $f0\n"
		"\tvsub.xyzw $vf5, $vf0, $vf0\n"
		"\tmfc1 $2, $f0\n"
		"\tlqc2 $vf1, 0x0($6)\n"
		"\tqmtc2.ni $2, $vf15\n"
		"\tvmaxw.xyzw $vf3, $vf0, $vf0w\n"
		"\tvcallms 0xc60\n"
		"\tqmfc2.i $2, $vf15\n"
		"\tdaddu $7, $5, $0\n"
		"\tqmtc2.ni $2, $vf2\n"
		"\tvmaxw.xyzw $vf4, $vf0, $vf0w\n"
		"\tvmulx.xyz $vf1, $vf1, $vf2x\n"
		"\tlqc2 $vf6, 0x0($7)\n"
		"\tvsuby.w $vf1, $vf5, $vf2y\n"
		"\tlui $1, (0x3f800000 >> 16)\n"
		"\tmtc1 $1, $f1\n"
		"\tvmul.xyzw $vf2, $vf1, $vf1\n"
		"\tvmaxw.xyzw $vf5, $vf0, $vf0w\n"
		"\tvadday.x ACC, $vf2, $vf2y\n"
		"\taddiu $29, $29, -0x20\n"
		"\tvmaddaz.x ACC, $vf3, $vf2z\n"
		"\tvmaddw.x $vf3, $vf3, $vf2w\n"
		"\tnop\n"
		"\tnop\n"
		"\tvrsqrt Q, $vf0w, $vf3x\n"
		"\tvwaitq\n"
		"\tvmulq.xyzw $vf1, $vf1, Q\n"
		"\tvmove.xyzw $vf3, $vf1\n"
		"\tvmul.xyzw $vf1, $vf1, $vf6\n"
		"\tvmul.xyzw $vf2, $vf3, $vf3\n"
		"\tvadday.x ACC, $vf1, $vf1y\n"
		"\tvmaddaz.x ACC, $vf4, $vf1z\n"
		"\tvmaddw.x $vf4, $vf4, $vf1w\n"
		"\tqmfc2.ni $2, $vf4\n"
		"\tvadday.x ACC, $vf2, $vf2y\n"
		"\tmtc1 $2, $f0\n"
		"\tvmaddaz.x ACC, $vf5, $vf2z\n"
		"\tmul.s $f2, $f0, $f0\n"
		"\tmfc1 $2, $f0\n"
		"\tqmtc2.ni $2, $vf1\n"
		"\tvmaddw.x $vf5, $vf5, $vf2w\n"
		"\tnop\n"
		"\tnop\n"
		"\tvrsqrt Q, $vf1x, $vf5x\n"
		"\tqmfc2.ni $3, $vf5\n"
		"\tsub.s $f1, $f1, $f2\n"
		"\tsqc2 $vf5, 0x0($29)\n"
		"\tnop\n"
		"\tnop\n"
		"\t.word 0x46010044\n"
		"\tmfc1 $5, $f1\n"
		"\tdsll32 $2, $5, 0\n"
		"\tpcpyld $2, $2, $0\n"
		"\tbeqz $3, .L0043f99c\n"
		"\tqmtc2.ni $0, $vf1\n"
		"\tvwaitq\n"
		"\tvmulq.xyzw $vf1, $vf3, Q\n"
		".L0043f99c:\n"
		"\tpcpyud $4, $2, $2\n"
		"\tprot3w $5, $4\n"
		"\tdaddu $3, $5, $0\n"
		"\tdsll32 $2, $3, 0\n"
		"\tpcpyld $2, $2, $0\n"
		"\tqmtc2.ni $2, $vf2\n"
		"\tvmove.w $vf1, $vf2\n"
		"\tsqc2 $vf1, 0x0($7)\n"
		"\tjr $31\n"
		"\taddiu $29, $29, 0x20\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(CS_RemoveRotationAroundAxis) : : : "memory");
}

GAME_SECTION(CS_ReflectVector) int CS_ReflectVector(vec4 &vec, vec4 &normal, vec4 &grav, float damp, float drag)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddiu $29, $29, -0x70\n"
		"\tsd $16, 0x40($29)\n"
		"\tsd $17, 0x48($29)\n"
		"\tdaddu $16, $5, $0\n"
		"\tsd $18, 0x50($29)\n"
		"\tdaddu $17, $6, $0\n"
		"\tswc1 $f21, 0x68($29)\n"
		"\tdaddu $18, $4, $0\n"
		"\tswc1 $f20, 0x60($29)\n"
		"\tmov.s $f21, $f12\n"
		"\tsd $31, 0x58($29)\n"
		"\tmov.s $f20, $f13\n"
		"\tlq $4, 0x0($18)\n"
		"\tjal VecReflect3\n"
		"\tlq $5, 0x0($16)\n"
		"\tqmtc2.ni $2, $vf1\n"
		"\tvmaxw.xyzw $vf2, $vf0, $vf0w\n"
		"\tvmul.xyzw $vf3, $vf1, $vf1\n"
		"\tsqc2 $vf1, 0x0($18)\n"
		"\tvadday.x ACC, $vf3, $vf3y\n"
		"\tvmaddz.x $vf2, $vf2, $vf3z\n"
		"\tnop\n"
		"\tnop\n"
		"\tvsqrt Q, $vf2x\n"
		"\tsqc2 $vf2, 0x0($29)\n"
		"\tvwaitq\n"
		"\tvmaxw.xyzw $vf1, $vf0, $vf0w\n"
		"\tvaddq.x $vf2, $vf0, Q\n"
		"\tsqc2 $vf1, 0x30($29)\n"
		"\tqmfc2.ni $2, $vf2\n"
		"\tmtc1 $2, $f13\n"
		"\tlqc2 $vf1, 0x0($17)\n"
		"\tlui $1, (0x3f333333 >> 16)\n"
		"\tori $1, $1, (0x3f333333 & 0xffff)\n"
		"\tmtc1 $1, $f1\n"
		"\tlqc2 $vf3, 0x0($16)\n"
		"\tvmul.xyzw $vf1, $vf1, $vf3\n"
		"\tsqc2 $vf2, 0x10($29)\n"
		"\tvadday.x ACC, $vf1, $vf1y\n"
		"\tlqc2 $vf3, 0x30($29)\n"
		"\tvmaddz.x $vf1, $vf3, $vf1z\n"
		"\tswc1 $f13, 0x20($29)\n"
		"\tqmfc2.ni $2, $vf1\n"
		"\tmtc1 $2, $f0\n"
		"\tnop\n"
		"\tc.lt.s $f1, $f0\n"
		"\tnop\n"
		"\tbc1f .L0043faf8\n"
		"\tsqc2 $vf1, 0x0($29)\n"
		"\tmul.s $f13, $f13, $f21\n"
		"\taddiu $4, $29, 0x20\n"
		"\tmtc1 $0, $f12\n"
		"\tjal Delt\n"
		"\tmax.s $f13, $f13, $f20\n"
		"\tlqc2 $vf4, 0x0($18)\n"
		"\tlwc1 $f0, 0x20($29)\n"
		"\tmfc1 $2, $f0\n"
		"\tlqc2 $vf5, 0x30($29)\n"
		"\tvmove.xyzw $vf3, $vf4\n"
		"\tqmtc2.ni $2, $vf2\n"
		"\tvmul.xyzw $vf1, $vf3, $vf3\n"
		"\tvadday.x ACC, $vf1, $vf1y\n"
		"\tvmaddz.x $vf1, $vf5, $vf1z\n"
		"\tnop\n"
		"\tnop\n"
		"\tvrsqrt Q, $vf2x, $vf1x\n"
		"\tqmfc2.ni $2, $vf1\n"
		"\tbeqz $2, .L0043faf0\n"
		"\tsqc2 $vf1, 0x0($29)\n"
		"\tvwaitq\n"
		"\tvmove.xyzw $vf3, $vf4\n"
		"\tvmulq.xyz $vf3, $vf3, Q\n"
		"\tb .L0043faf8\n"
		"\tsqc2 $vf3, 0x0($18)\n"
		".L0043faf0:\n"
		"\tvsub.xyz $vf3, $vf0, $vf0\n"
		"\tsqc2 $vf3, 0x0($18)\n"
		".L0043faf8:\n"
		"\tlwc1 $f1, 0x20($29)\n"
		"\tmtc1 $0, $f0\n"
		"\tnop\n"
		"\tc.eq.s $f1, $f0\n"
		"\tnop\n"
		"\tbc1f .L0043fb18\n"
		"\taddiu $2, $0, 0x1\n"
		"\tdaddu $2, $0, $0\n"
		".L0043fb18:\n"
		"\tld $16, 0x40($29)\n"
		"\tld $17, 0x48($29)\n"
		"\tld $18, 0x50($29)\n"
		"\tld $31, 0x58($29)\n"
		"\tlwc1 $f21, 0x68($29)\n"
		"\tlwc1 $f20, 0x60($29)\n"
		"\tjr $31\n"
		"\taddiu $29, $29, 0x70\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(CS_ReflectVector) : : : "memory");
}

static inline s128 vecCopyW1(s128 v)
{
	VU0_OP("vmove.w %0, vf0" : "+j"(v));
	return v;
}
GAME_SECTION(CS_UnPackCollData) int CS_UnPackCollData(moby *pMoby, vec4 *collVerts, int maxCollVerts)
{
	int *collData = (int *)pMoby->pClass->collision;
	int vert_cnt;
	short *verts;
	float vertScale;
	int i;
	if (!collData)
		return 0;
	vert_cnt = collData[3] / 8;
	verts = (short *)((char *)collData + collData[1] + 0x10);
	vertScale = pMoby->scale * 0.0009765625f;
	if (vert_cnt > maxCollVerts)
		vert_cnt = maxCollVerts;
	for (i = 0; i < vert_cnt; i++) {
		s128 xy = floatsJoinXy(verts[0], verts[1]);
		s128 zw = floatsJoinZ0(verts[2]);
		register s128 tmp __asm__("vf1") = vecFromBitsFree(WORDS_JOIN_XY_ZW(xy, zw));
		register s128 v __asm__("vf2") = collVerts[i].v;
		VU0_OP("vmove.xyz %0, %1" : "+j"(v) : "j"(tmp));
		register s128 r __asm__("vf1");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(r) : "j"(v));
		r = vecScale3Free(r, wordsFromFloat(vertScale));
		collVerts[i].v = r;
		collVerts[i].v = vecCopyW1(r);
		verts += 4;
	}
	return vert_cnt;
}
