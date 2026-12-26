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
void GetMobyBangleVolume(moby *pMoby, int bangle_index, vec4 &bsphere) __asm__("GetMobyBangleVolume");
s128 MB_GetLocalSpaceVector(moby *pMoby, s128 vector, mtx4 *pInvMtx) __asm__("MB_GetLocalSpaceVector");
void CS_InitChunk(moby *pMoby, int type, int bangle_num, vec4 &vel, vec4 &rotQuat, float gravity_mps, char sound, int chunkTimer, int flags) __asm__("CS_InitChunk");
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
static inline s128 vec4Set(float x, float y, float z, int w)
{
	s128 _xy;
	s128 _zw;
	s128 tmp;
	int _tmp1 = *(int *)&x;
	int _tmp2 = *(int *)&y;
	int _tmp3 = *(int *)&z;
	int _tmp4 = w;
	_xy = wordsMergeLowNew(_tmp2, _tmp1);
	_zw = wordsMergeLowNew(_tmp4, _tmp3);
	tmp = wordsJoinLow(_zw, _xy);
	return tmp;
}
int CS_UnPackCollData(moby *pMoby, vec4 *collVerts, int maxCollVerts) __asm__("CS_UnPackCollData");

int CS_ReflectVector(vec4 &vec, vec4 &normal, vec4 &grav, float damp, float drag) __asm__("CS_ReflectVector");

extern MobyClass *MobyClasses[] __asm__("MobyClassPtrs");
extern unsigned char MobyClassLookup[] __asm__("MobyClassLookup");
extern int MobyJointCacheNumAvailableJoints __asm__("MobyJointCacheNumAvailableJoints");
MobyInstance *CreateMoby(int mClass, int var_size) __asm__("CreateMoby");
void MB_SpawnInit(moby *pMoby, moby *pParent) __asm__("MB_SpawnInit");
void GetMobyBangleStats(MobyInstance *pMoby, int &bangle_bits, int &bangle_cnt) __asm__("GetMobyBangleStats");
int MobyCornExists(MobyInstance *, int) __asm__("MobyCornExists");
void PostUpdateMobyBsphere(moby *) __asm__("PostUpdateMobyBsphere");
void MB_randVector(vec4 &, float, float) __asm__("MB_randVector");
float FastSin(float) __asm__("FastSin");
void UpdateMoby_357(moby *) __asm__("UpdateMoby_357");
moby *CS_SpawnChunk(moby *pParent, int type, int oClass, int bangle_num, vec4 pos, vec4f rot, vec4 vel, float rotSpeed_dps, float gravity_mps, char sound, int chunkTimer, bool ignoreCPU, int pvarSize, int flags) __asm__("CS_SpawnChunk") GAME_SAVE_GPR128;

/* (x, y, z, 0) built in GPRs. */
static inline s128 csscRow(float x, float y, float z)
{
	s128 xy = wordsMergeLowNew(floatBits(y), floatBits(x));
	s128 zw = wordsMergeLowNew(0, floatBits(z));
	return wordsJoinLow(zw, xy);
}

/* Spawns a chunk moby of class oClass broken off pParent (one of its bangles or corns for types 1
   and 2), oriented by the Euler angles rot and tumbling at rotSpeed_dps. */
/* Not byte-exact yet: 250 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CS_SpawnChunk) moby *CS_SpawnChunk(moby *pParent, int type, int oClass, int bangle_num, vec4 pos, vec4f rot, vec4 vel, float rotSpeed_dps, float gravity_mps, char sound, int chunkTimer, bool ignoreCPU, int pvarSize, int flags)
{
	moby *pMoby;
	int bangle_bits;
	int bangle_cnt;
	vec4 rotQuat;
	unsigned char snd = sound;

	if (oClass != 0xcdb && (unsigned int)(type - 1) < 2) {
		GetMobyBangleStats(pParent, bangle_bits, bangle_cnt);
		if (!((bangle_bits >> bangle_num) & 1))
			return 0;
		if (type == 2 && !MobyCornExists(pParent, bangle_num))
			return 0;
	}
	pMoby = 0;
	if (MobyClasses[MobyClassLookup[oClass]]->joint_cnt < MobyJointCacheNumAvailableJoints)
		pMoby = CreateMoby(oClass, pvarSize);
	if (pMoby) {
		s128 sc;
		float sx, cx, sy, cy, sz, cz;
		float s;
		unsigned short m;
		MB_SpawnInit(pMoby, pParent);
		pMoby->pos.v = pos.v;
		pMoby->updateDist = 0xff;
		pMoby->rot = rot;
		sc = vecSinCos(vecFromBits(floatBits(pMoby->rot.x)));
		sx = vecXFloat(sc);
		cx = vecYFloat(sc);
		sc = vecSinCos(vecFromBits(floatBits(pMoby->rot.y)));
		sy = vecXFloat(sc);
		cy = vecYFloat(sc);
		sc = vecSinCos(vecFromBits(floatBits(pMoby->rot.z)));
		sz = vecXFloat(sc);
		cz = vecYFloat(sc);
		pMoby->rMtx.m_v1.v = csscRow(cz * (sx * sy) - cx * sz, cx * cz + sx * sy * sz, cy * sx);
		pMoby->rMtx.m_v2.v = csscRow(cx * sy * cz + sx * sz, -cz * sx + cx * sy * sz, cx * cy);
		pMoby->rMtx.m_v0.v = csscRow(cy * cz, cy * sz, -sy);
		if (pParent)
			pMoby->scale = pMoby->pClass->gScale * (pParent->scale / pParent->pClass->gScale);
		PostUpdateMobyBsphere(pMoby);
		m = pMoby->modeBits & 0xabdb;
		pMoby->modeBits = m | 0x140;
		if (pParent) {
			if (pParent->modeBits & 0x800)
				pMoby->modeBits = m | 0x940;
			if (pParent->modeBits2 & 0x8000) {
				pMoby->modeBits2 = (pMoby->modeBits2 | 0x8000) & 0x87ff;
				pMoby->modeBits2 |= pParent->modeBits2 & 0x7800;
			}
		}
		pMoby->collData = 0;
		((ChunkVars *)pMoby->pVar)->pIgnore = pParent;
		s = FastSin(rotSpeed_dps * 0.017453292f * 0.016666668f * 0.5f);
		MB_randVector(rotQuat, s, s);
		((vec4f *)&rotQuat)->w = fastSqrt(1.0f - s * s);
		if (type == 1) {
			if (pParent) {
				pMoby->animSeqId = pParent->animSeqId;
				pMoby->animSeq = pMoby->pClass->seqs[pMoby->animSeqId];
			}
			pMoby->animSeqT = 0.0f;
			pMoby->animSpeed = 0.0f;
			pMoby->animIScale = 0;
		}
		CS_InitChunk(pMoby, type, bangle_num, vel, rotQuat, gravity_mps, snd, chunkTimer, flags);
		pMoby->pUpdate = (void *)UpdateMoby_357;
		pMoby->modeBits &= ~2;
	}
	return pMoby;
}

static inline s128 chunkCMFromBSphere(moby *pMoby, ChunkVars *pVar)
{
	s128 scale = vecFromBits(0x3a800000);
	s128 cm = vecLoad(*(s128 *)&pMoby->bSphere);
	s128 w;
	long wHigh;
	cm = vecScale3(cm, scale);
	vecStore(pVar->CM, cm);
	wHigh = (long)floatBits(pMoby->bSphere.rad * (1.0f / 1024.0f)) << 32;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(w) : "r"(wHigh));
	w = vecFromBits(w);
	cm = vecCopyW(cm, w);
	vecStore(pVar->CM, cm);
	return cm;
}

static inline void chunkSetLocalCM(moby *pMoby, ChunkVars *pVar, s128 cm)
{
	cm = vecSub3(cm, vecLoad(pMoby->pos.v));
	vecStore(pVar->CM, cm);
	pVar->CM = MB_GetLocalSpaceVector(pMoby, cm, 0);
}

/* Not byte-exact yet: 81 instruction words differ from retail (scheduling: retail sets the MB_GetLocalSpaceVector arguments inside each case, so its cross-jumped tail starts at the vsub). */
GAME_SECTION(CS_InitChunk) void CS_InitChunk(moby *pMoby, int type, int bangle_num, vec4 &vel, vec4 &rotQuat, float gravity_mps, char sound, int chunkTimer, int flags)
{
	ChunkVars *pVar;
	pMoby->collData = 0;
	pVar = (ChunkVars *)pMoby->pVar;
	pMoby->modeBits |= 0x100;
	pVar->vel = vel.v;
	pVar->rotQuat = rotQuat.v;
	pVar->bounceDamp = 0.45f;
	pVar->bounceDrag = 0.033333335f;
	pVar->spinDamp = 0.5f;
	pVar->spinDrag = 0.0130899707f;
	pVar->gravity = gravity_mps * 0.00027777778f;
	pVar->rotGravity = 0.00174532935f;
	pVar->timer = chunkTimer;
	pVar->sound = sound;
	pVar->flags = flags;
	pVar->chunkType = type;
	pVar->numVerts = 0;
	pVar->numPivots = 0;
	pVar->vertList = 0;
	switch (type) {
	case 0:
		chunkSetLocalCM(pMoby, pVar, chunkCMFromBSphere(pMoby, pVar));
		break;
	case 2:
		pVar->bangle_num = bangle_num;
		pMoby->bangles = 1 << bangle_num | 0x8000;
		pVar->numVerts = GetMobyCornVerts(pMoby, *(vec4 *)&pVar->CM, (vec4 *)pVar->vertList, bangle_num);
		chunkSetLocalCM(pMoby, pVar, vecLoad(pVar->CM));
		break;
	case 3:
		chunkSetLocalCM(pMoby, pVar, chunkCMFromBSphere(pMoby, pVar));
		break;
	case 1: {
		vec4 bSphere;
		pVar->bangle_num = bangle_num;
		pMoby->bangles = 1 << bangle_num | 0x8000;
		GetMobyBangleVolume(pMoby, bangle_num, bSphere);
		chunkSetLocalCM(pMoby, pVar, vecLoad(bSphere.v));
		break;
	}
	}
}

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

void CS_MovePivot(moby *pMoby) __asm__("CS_MovePivot");
int CS_DoCollision(moby *pMoby) __asm__("CS_DoCollision");
void CS_AddRotationVel(moby *pMoby, s128 *rotVel, vec4 *rotQuat) __asm__("CS_AddRotationVel");
s128 MB_FindGravity(vec4 referencePos, int up) __asm__("MB_FindGravity");
int sound_MobyPlay(int, int, moby *) __asm__("sound_MobyPlay");
void sound_SetOffset(short, s128 *) __asm__("sound_SetOffset");

int CS_BlockType_Move(moby *pMoby) __asm__("CS_BlockType_Move");
/* Not byte-exact yet: 37 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CS_BlockType_Move) int CS_BlockType_Move(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	int coll;
	vec4 rotQuat;
	vec4 grav;
	int channel;
	if (pVar->numPivots >= 3) return 1;
	if (pVar->numPivots != 0)
		CS_MovePivot(pMoby);
	else
		CS_MoveFree(pMoby);
	coll = CS_DoCollision(pMoby);
	if (coll != -1) {
		{
			s128 tmp[2];
			vec4 unit;
			vec4 *p = &unit;
			s128 one = vecOneFree();
			register s128 v __asm__("vf1") = CollOutput.normal.v;
			s128 prod;
			register s128 sum __asm__("vf2");
			register s64 len __asm__("$2");
			prod = vecSquareFree(v);
			accSum2(prod);
			sum = accAddZAny(one, prod);
			unit.v = v;
			len = vecBits(sum);
			tmp[0] = sum;
			qInvSqrt(sum);
			if (len) {
				qWait();
				v = p->v;
				v = qScale3Free(v);
				p->v = v;
			} else {
				v = vecZero3Free();
				tmp[1] = v;
				unit.v = v;
			}
			CollOutput.normal = unit;
		}
		channel = -1;
		{
			s128 a = pVar->vel;
			s128 n = CollOutput.normal.v;
			s128 r;
			VU0_OP("vopmula.xyz ACC, %1, %2" : "=j"(r) : "j"(a), "j"(n));
			VU0_OP("vopmsub.xyz %0, %1, %2" : "+j"(r) : "j"(n), "j"(a));
			rotQuat.v = r;
		}
		CS_AddRotationVel(pMoby, &pVar->rotQuat, &rotQuat);
		grav.v = MB_FindGravity(pMoby->pos, 1);
		if (CS_ReflectVector(*(vec4 *)&pVar->vel, CollOutput.normal, grav, pVar->bounceDamp, pVar->bounceDrag) == 0) {
			if ((unsigned char)pVar->sound != 0xff && pVar->numPivots == 0)
				channel = sound_MobyPlay((unsigned char)pVar->sound, 0, pMoby);
			CS_AttachPivot(pMoby, coll, grav.v);
		} else if ((unsigned char)pVar->sound != 0xff) {
			channel = sound_MobyPlay((unsigned char)pVar->sound, 0, pMoby);
		}
		if (channel != -1) sound_SetOffset(channel, &pVar->CM);
	}
	return 0;
}

float Delt(float &, float, float) __asm__("Delt");
quat QuatSlerp(quat, quat, float) __asm__("QuatSlerp");
s128 VecReflect3(s128 v, s128 n) __asm__("VecReflect3");

/* x = a.xyz . b.xyz. */
static inline float sphDot3(s128 a, s128 b, s128 one)
{
	s128 t;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(a), "j"(b), "j"(one));
	return vecXFloat(vecToGprFree(t));
}

/* v.xyz scaled to length len, or zeroed when v has no length. */
static inline s128 sphScaleTo(s128 v, float len, s128 one)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
	qRsqrt(vecFromBits(floatBits(len)), sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

/* Moves a sphere chunk and, on contact, spins it from the impact; on ground it bounces, rolls with friction and plays
   its impact sound, while on steep surfaces it reflects. */
/* Not byte-exact yet: 252 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CS_SphereType_Move) int CS_SphereType_Move(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	s128 one;
	s128 n;
	s128 g;
	vec4 rotVel;
	float d;
	float bounce;

	CS_MoveFree_Sphere(pMoby);
	if (!CS_DoCollision_Sphere(pMoby))
		return 0;
	one = vecOneFree();
	n = sphScaleTo(CollOutput.normal.v, 1.0f, one);
	CollOutput.normal.v = n;
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(rotVel.v) : "j"(pVar->vel), "j"(n));
	CS_AddRotationVel(pMoby, &pVar->rotQuat, &rotVel);
	g = MB_FindGravity(pMoby->pos, 1);
	n = CollOutput.normal.v;
	if (0.7f < sphDot3(g, n, one)) {
		d = sphDot3(pVar->vel, n, one);
		bounce = d * 0.5f;
		if (fastAbs(bounce) < 0.033333335f)
			bounce = 0.0f;
		pVar->vel = vecSub3(pVar->vel, sphScaleTo(n, d + bounce, one));
		if (bounce == 0.0f) {
			s128 v = pVar->vel;
			s128 axis;
			s128 sq;
			s128 q;
			float speed;
			float sa;
			quat from;
			quat to;
			VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
			qSqrt(sq);
			speed = vecXFloat(vecToGprFree(qWaitRead()));
			Delt(speed, 0.033333335f, 0.00194444449f);
			v = sphScaleTo(pVar->vel, speed, one);
			pVar->vel = v;
			VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(axis) : "j"(n), "j"(v));
			VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddaz.x ACC, %2, %0z\n\tvmaddw.x %0, %2, %0w" : "=&j"(sq) : "j"(axis), "j"(one));
			sa = fastSqrt(vecXFloat(vecToGprFree(sq))) * -0.5f / ((float *)&pVar->CM)[3];
			qRsqrt(vecFromBits(floatBits(sa)), sq);
			q = vecFromBits(0);
			if (vecBits(sq)) {
				qWait();
				VU0_OP("vmulq.xyzw %0, %1, Q" : "=j"(q) : "j"(axis));
			}
			VU0_OP("vmulx.w %0, vf0, %1x" : "+j"(q) : "j"(vecFromBits(floatBits(fastSqrt(1.0f - sa * sa)))));
			from.q = pVar->rotQuat;
			to.q = q;
			pVar->rotQuat = QuatSlerp(from, to, 0.1f).q;
		}
		if (0.033333335f <= fastAbs(d)) {
			int channel = -1;
			if ((unsigned char)pVar->sound != 0xff)
				channel = sound_MobyPlay((unsigned char)pVar->sound, 0, pMoby);
			if (channel != -1)
				sound_SetOffset(channel, &pVar->CM);
		}
	} else {
		pVar->vel = VecReflect3(pVar->vel, n);
	}
	return 0;
}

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/chunk", CS_MovePivot);

int MB_rand(int max) __asm__("MB_rand");
int CollLineList(s128 *start, s128 *end, int numPolys, int flags) __asm__("CollLineList");
void VU1_syncChain(int) __asm__("VU1_syncChain");
extern vec4 *CollPolyList __asm__("CollPolyList");
extern char *vu1_DmaBuffers[2] __asm__("vu1_DmaBuffers");
extern char *vu1_bufPtr __asm__("vu1_bufPtr");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern int vu1_bufId __asm__("vu1_bufId");

/* rMtx applied to v.xyz (v.w kept), then offset by pos. */
static inline s128 collToWorld(moby *pMoby, s128 v)
{
	s128 *m = (s128 *)&pMoby->rMtx;
	s128 r;
	VU0_OP("vmulax.xyzw ACC, %1, %4x\n\tvmadday.xyzw ACC, %2, %4y\n\tvmaddaz.xyzw ACC, %3, %4z\n\tvmaddw.xyzw %0, vf0, %4w" : "=j"(r) : "j"(m[0]), "j"(m[1]), "j"(m[2]), "j"(v));
	return vecAdd3(r, pMoby->pos.v);
}

/* v.xyz scaled to length len, or zeroed when v has no length. */
static inline s128 collScaleTo(s128 v, s128 num, s128 one)
{
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(v), "j"(one));
	qRsqrt(num, sq);
	if (vecBits(sq)) {
		qWait();
		v = qScale3Free(v);
	} else {
		v = vecZero3Free();
	}
	return v;
}

/* Tests the chunk's non-pivot vertices against the world around its centre of mass; on the first hit pushes the chunk
   out along the hit normal and returns that vertex, else -1. Flags may skip the test (rising, or by chance). */
/* Not byte-exact yet: 247 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CS_DoCollision) int CS_DoCollision(moby *pMoby)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	bool skip = false;
	s128 cm;
	s128 v;
	int numPolys;
	int type;
	int i;

	if (pVar->flags & 1) {
		skip = true;
	} else {
		if (pVar->flags & 2) {
			s128 one = vecOneFree();
			s128 up;
			s128 t;
			VU0_OP("vmr32.xyzw %0, vf0" : "=j"(up));
			VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(pVar->vel), "j"(up), "j"(one));
			if (0.0f < vecXFloat(vecToGprFree(t)))
				skip = true;
		}
		if (!skip && (pVar->flags & 8) && MB_rand(3))
			skip = true;
		else if (!skip && (pVar->flags & 4) && MB_rand(2))
			skip = true;
	}
	if (skip)
		return -1;
	cm = collToWorld(pMoby, pVar->CM);
	CollPolyList = (vec4 *)(vu1_DmaBuffers[vu1_bufId] + vu1_bufSize - 0x8000);
	if ((char *)CollPolyList < vu1_bufPtr) {
		VU1_syncChain(1);
		CollPolyList = (vec4 *)(vu1_DmaBuffers[1 - vu1_bufId] + vu1_bufSize - 0x8000);
	}
	if (Level == 0x2a || Level == 0x2d)
		type = 0xb20;
	else if (Level == 0x29)
		type = 0xd20;
	else
		type = 0x20;
	numPolys = CollSphere_Fix(&cm, type | 0x42, (int)pVar->pIgnore, ((float *)&pVar->CM)[3]);
	if (!numPolys) {
		pVar->numPivots = 0;
		return -1;
	}
	for (i = 0; i < pVar->numVerts; i++) {
		int j;
		for (j = 0; j < pVar->numPivots; j++) {
			if (pVar->pivots[j] == i)
				break;
		}
		if (j < pVar->numPivots)
			continue;
		v = collToWorld(pMoby, pVar->vertList[i]);
		if (CollLineList(&cm, &v, numPolys, 0)) {
			s128 one = vecOneFree();
			s128 n;
			s128 d;
			float dot;
			n = collScaleTo(CollOutput.normal.v, vecFromBits(floatBits(1.0f)), one);
			CollOutput.normal.v = n;
			d = vecSub3(v, CollOutput.ip.v);
			VU0_OP("vmul.xyzw %0, %0, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "+j"(d) : "j"(n), "j"(one));
			dot = vecXFloat(vecToGprFree(d));
			pMoby->pos.v = vecAdd3(pMoby->pos.v, collScaleTo(n, vecFromBits(floatBits(-dot)), one));
			return i;
		}
	}
	return -1;
}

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

/* x = a.xyz . b.xyz. */
static inline float crDot3(s128 a, s128 b, s128 one)
{
	s128 t;
	VU0_OP("vmul.xyzw %0, %1, %2\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %3, %0z" : "=&j"(t) : "j"(a), "j"(b), "j"(one));
	return vecXFloat(vecToGprFree(t));
}

/* rMtx rows applied to v.xyz, keeping v.w. */
static inline s128 crRotate(s128 *m, s128 v)
{
	s128 r;
	VU0_OP("vmulax.xyzw ACC, %1, %4x\n\tvmadday.xyzw ACC, %2, %4y\n\tvmaddaz.xyzw ACC, %3, %4z\n\tvmaddw.xyzw %0, vf0, %4w" : "=j"(r) : "j"(m[0]), "j"(m[1]), "j"(m[2]), "j"(v));
	return r;
}

/* v minus grav scaled to length (grav . v). */
static inline s128 crRemoveGrav(s128 v, s128 grav, s128 one)
{
	s128 sq;
	s128 g = grav;
	float dot = crDot3(grav, v, one);
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(grav), "j"(one));
	qRsqrt(vecFromBits(floatBits(dot)), sq);
	if (vecBits(sq)) {
		qWait();
		g = qScale3Free(g);
	} else {
		g = vecZero3Free();
	}
	return vecSub3(v, g);
}

/* a x b. */
static inline s128 crCross(s128 a, s128 b)
{
	s128 r;
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(r) : "j"(a), "j"(b));
	return r;
}

/* Drops the pivots that lie on the far side of the new pivot from the centre of mass (gravity component removed);
   with three left, drops the one between the other two. */
/* Not byte-exact yet: 220 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CS_RemoveUnusedPivots) void CS_RemoveUnusedPivots(moby *pMoby, int pivot, s128 &grav)
{
	ChunkVars *pVar = (ChunkVars *)pMoby->pVar;
	s128 *m = (s128 *)&pMoby->rMtx;
	s128 one = vecOneFree();
	s128 pivotOfs[3];
	s128 cmOfs;
	int i;

	cmOfs = crRemoveGrav(crRotate(m, pVar->vertList[pVar->pivots[pivot]]), grav, one);
	for (i = 0; i < pVar->numPivots; i++) {
		if (pVar->pivots[i] == pivot) {
			pivotOfs[i] = cmOfs;
		} else {
			s128 v = vecSub3(pVar->vertList[pVar->pivots[i]], pVar->vertList[pVar->pivots[pivot]]);
			v = crRemoveGrav(crRotate(m, v), grav, one);
			pivotOfs[i] = v;
			if (0.0f < crDot3(v, cmOfs, one)) {
				pVar->pivots[i] = pVar->pivots[pVar->numPivots - 1];
				pVar->numPivots--;
			}
		}
	}
	if (pVar->numPivots == 3) {
		s128 a = pivotOfs[0];
		s128 b = pivotOfs[1];
		s128 c = pivotOfs[2];
		if (crDot3(crCross(c, a), crCross(b, a), one) < 0.0f) {
			pVar->numPivots--;
			pVar->pivots[1] = pVar->pivots[2];
		} else if (crDot3(crCross(c, b), crCross(a, b), one) < 0.0f) {
			pVar->numPivots--;
			pVar->pivots[0] = pVar->pivots[2];
		}
	}
}

void FastMulQuatsPtr(s128 *ret, const vec4 *a, const vec4 *b) __asm__("FastMulQuats");

/* VU0 steps written one asm per instruction so the scheduler can interleave them as retail does
   (after OpenRAC rac4-decomp's vu0.h, MIT). */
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
static inline float rotLength4(vec4 v)
{
	s128 ones;
	s128 *at = &v.v;

	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
	return rotSqrt(rotReadX(rotSum4Acc(rotSquare(*at), ones)));
}

/* The quaternion of a turn about axis, given the sine of half the angle: the axis at that length,
   the cosine in w. */
static inline s128 rotQuatOfSine(vec4 axis, float sine)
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

static inline s128 rotProduct(const vec4 *a, const vec4 *b)
{
	s128 out;

	FastMulQuatsPtr(&out, a, b);
	return out;
}

/* Adds the spin rotVel to the chunk's turn rotQuat, at most 0.75 degrees a step and 1.5 degrees in
   all (half-angle sines). */
GAME_SECTION(CS_AddRotationVel) void CS_AddRotationVel(moby *pMoby, s128 *rotQuat, vec4 *rotVel)
{
	vec4 *turn = (vec4 *)rotQuat;
	vec4 v = *rotVel;
	vec4 now;
	float half = rotLength4(v) * 0.5f;
	float step = FastSin(0.013089971f);
	float most = FastSin(0.026179941f);

	if (step < half)
		half = step;
	{
		vec4 part;
		vec4 old;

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
/* Not byte-exact yet: 37 instruction words differ from retail (register allocation/scheduling only). */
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
		register s128 sc __asm__("vf3") = vecFromBitsFree(vecFromFloatFree(vertScale));
		register s128 tmp __asm__("vf1") = vec4Set(verts[0], verts[1], verts[2], 0);
		register s128 v __asm__("vf2") = collVerts[i].v;
		register s128 r __asm__("vf1");
		v = vecCopyXyzFree(v, tmp);
		r = vecCopy(v);
		r = vecScale3Free(r, sc);
		((volatile s128 *)collVerts)[i] = r;
		r = vecCopyW1(r);
		collVerts[i].v = r;
		verts += 4;
	}
	return vert_cnt;
}
