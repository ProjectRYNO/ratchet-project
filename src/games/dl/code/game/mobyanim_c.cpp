#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "mobyanim_c.h"
#include "globals.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"



struct PoseCacheEntry {
	/* 0x00 */ short cacheIndex;
	/* 0x02 */ short jointCnt;
	/* 0x04 */ unsigned char used;
	/* 0x05 */ unsigned char nextIndex;
	/* 0x06 */ char unk06[2];
};
extern PoseCacheEntry PoseCacheEntryList[] __asm__("PoseCacheEntryList");
extern unsigned char MobyAnimLayerCacheUsed[] __asm__("D_266F00");
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern mtx4 *MobyJointCache __asm__("MobyJointCache");
extern mtx4 *MobyJointCacheNextAvailableJoint __asm__("MobyJointCacheNextAvailableJoint");
extern int MobyJointCacheNumAvailableJoints __asm__("MobyJointCacheNumAvailableJoints");
extern int JointCache1stEntryDeleted __asm__("JointCache1stEntryDeleted");
extern int JointCacheNumEntries __asm__("JointCacheNumEntries");
extern int JointCacheNumEntriesDeleted __asm__("JointCacheNumEntriesDeleted");
extern int JointCacheNumJointsDeleted __asm__("JointCacheNumJointsDeleted");
unsigned char *AnimGetSubskeleton(int, void *) __asm__("AnimGetSubskeleton");
void ResetPoseCache() __asm__("ResetPoseCache");
void FreePoseCacheEntry(MobyAnimLayer *) __asm__("FreePoseCacheEntry");
void MobyResetAnimLayerCache() __asm__("MobyResetAnimLayerCache");
void *GetMobyAnimJointMat(moby *, int) __asm__("GetMobyAnimJointMat");
void *GetMobyAnimJointOffset(moby *, int) __asm__("GetMobyAnimJointOffset");
void InitMobyJointCache() __asm__("InitMobyJointCache");
void ResetMobyJointCache() __asm__("ResetMobyJointCache");


struct JointMat {
	/* 0x00 */ char unk00[0x30];
	/* 0x30 */ vec4 offset;
};

extern unsigned char MobyAnimLayerCacheUsed[] __asm__("D_266F00");
extern MobyAnimLayer MobyAnimLayerCache[] __asm__("D_266B00");
void AnimEvaluate(moby *, int) __asm__("AnimEvaluate");
void AnimResolveMats(mtx4 *, int, int) __asm__("AnimResolveMats");
void FastMemZero16(void *, int) __asm__("FastMemZero16");
void AnimEvaluateResolve(moby *) __asm__("AnimEvaluateResolve");
void CleanupAnimLayers(moby *) __asm__("CleanupAnimLayers");
void MobyFreeAnimLayer(MobyAnimLayer *) __asm__("MobyFreeAnimLayer");


extern JointCacheEntry *JointCacheEntryList __asm__("JointCacheEntryList");
extern moby *AnimLayerCacheMobys[] __asm__("AnimLayerCacheMobys");
extern int PoseGarbageIndex __asm__("PoseGarbageIndex");
extern int PoseHeadIndex __asm__("PoseHeadIndex");
void RebuildMobyJointCache() __asm__("RebuildMobyJointCache");
MobyAnimLayer *MobyAllocAnimLayer(moby *) __asm__("MobyAllocAnimLayer");
struct MobySeqFrame {
	/* 0x00 */ unsigned short iscale;
	/* 0x02 */ short unk02;
};
/* MobySeq followed by its per-frame table; indexing the member keeps retail's address arithmetic */
struct MobySeqFrames {
	/* 0x00 */ MobySeq seq;
	/* 0x20 */ MobySeqFrame frames[1];
};
struct AnimMobyClass {
	/* 0x00 */ char unk00[8];
	/* 0x08 */ unsigned char jointCnt;
};
MobyAnimLayer *MobyAttachAnimLayer(moby *, MobySeq *, int, float, int, int, int) __asm__("MobyAttachAnimLayer");
void MobyDetachAnimLayer(moby *, MobyAnimLayer *, int) __asm__("MobyDetachAnimLayer");
void JointCacheMarkDeleted(moby *) __asm__("JointCacheMarkDeleted");

void DmaToSpr(void *, int, int) __asm__("DmaToSpr");
void DmaToSprSync() __asm__("DmaToSprSync");
void AnimDecompInterp(float) __asm__("AnimDecompInterp");
void AnimDecompInterpBlend(float, float) __asm__("AnimDecompInterpBlend");
void AnimEvaluate_LowLevel(MobySeq *, float) __asm__("AnimEvaluate_LowLevel");
void AnimEvaluateBlend_LowLevel(MobySeq *, float, float) __asm__("AnimEvaluateBlend_LowLevel");
struct EvalClass {
	/* 0x00 */ char unk00[8];
	/* 0x08 */ unsigned char jointCnt;
	/* 0x09 */ char unk09[0x18 - 0x9];
	/* 0x18 */ void *common_trans;
	/* 0x1c */ void **anim_joints;
};
void InitQSTBuffer(int) __asm__("InitQSTBuffer");
void AnimDecompCached(void *, int) __asm__("AnimDecompCached");
void AnimDecompBlendCached(void *, int, float) __asm__("AnimDecompBlendCached");
void AnimPreprocessSubskeleton(int, int, void *, void *) __asm__("AnimPreprocessSubskeleton");
void ProcessManipulators(void *) __asm__("ProcessManipulators");
void DmaFromSpr(void *, int, int) __asm__("DmaFromSpr");
void DmaFromSprSync() __asm__("DmaFromSprSync");
struct SeqHdr { float bSphere[4]; char unk10[0x10]; };
void AllocPoseCacheEntry(MobyAnimLayer *, void *) __asm__("AllocPoseCacheEntry");
void MobyTransitionSequence(moby *pMoby, MobySeq *seq, int seqId, float seqT, int fadeSteps) __asm__("MobyTransitionSequence");
struct PoseClass {
	/* 0x00 */ char unk00[8];
	/* 0x08 */ unsigned char jointCnt;
	/* 0x09 */ char unk09[0x18 - 0x9];
	/* 0x18 */ void *common_trans;
};
extern char PoseCache[] __asm__("PoseCache");
void AnimCachePose(void *, int) __asm__("AnimCachePose");






GAME_SECTION(AnimEvaluate_LowLevel) void AnimEvaluate_LowLevel(MobySeq *pSeq, float T)
{
	int key0 = (int)T;
	unsigned int key1 = key0 + 1;
	float t = T - (float)key0;
	unsigned char *pHeader = (unsigned char *)pSeq->frameData;
	unsigned char nConst = pHeader[1];
	unsigned char nKey = pHeader[2];
	if (key1 == pSeq->frameCnt) key1 = 0;
	void *pKey0 = &((unsigned int (*)[4])pHeader)[nConst + key0 * nKey];
	void *pKey1 = &((unsigned int (*)[4])pHeader)[key1 * nKey + nConst];
	if (nConst) {
		DmaToSpr(pHeader, nConst, 0x2000);
		DmaToSprSync();
	}
	if (nKey) {
		DmaToSpr(pKey0, nKey, 0x3000);
		DmaToSprSync();
		DmaToSpr(pKey1, nKey, 0x3800);
		DmaToSprSync();
	}
	AnimDecompInterp(t);
}

GAME_SECTION(AnimEvaluateBlend_LowLevel) void AnimEvaluateBlend_LowLevel(MobySeq *pSeq, float T, float blend)
{
	int key0 = (int)T;
	unsigned int key1 = key0 + 1;
	float t = T - (float)key0;
	unsigned char *pHeader = (unsigned char *)pSeq->frameData;
	unsigned char nConst = pHeader[1];
	unsigned char nKey = pHeader[2];
	if (key1 == pSeq->frameCnt) key1 = 0;
	void *pKey0 = &((unsigned int (*)[4])pHeader)[nConst + key0 * nKey];
	void *pKey1 = &((unsigned int (*)[4])pHeader)[key1 * nKey + nConst];
	if (nConst) {
		DmaToSpr(pHeader, nConst, 0x2000);
		DmaToSprSync();
	}
	if (nKey) {
		DmaToSpr(pKey0, nKey, 0x3000);
		DmaToSprSync();
		DmaToSpr(pKey1, nKey, 0x3800);
		DmaToSprSync();
	}
	AnimDecompInterpBlend(t, blend * blend * (3.0f - (blend + blend)));
}

GAME_SECTION(AnimEvaluate) void AnimEvaluate(moby *pMoby, int QST)
{
	EvalClass *pClass = (EvalClass *)pMoby->pClass;
	if (!pClass->jointCnt) return;
	DmaToSpr(pClass->common_trans, pClass->jointCnt, 0x2000);
	DmaToSprSync();
	InitQSTBuffer(pClass->jointCnt);
	if (pMoby->animFlags & 4) {
		PoseCacheEntry *p_entry = &PoseCacheEntryList[pMoby->poseCacheEntryIndex];
		AnimDecompCached(PoseCache + p_entry->cacheIndex * 0x20, p_entry->jointCnt);
	} else {
		AnimEvaluate_LowLevel(pMoby->animSeq, pMoby->animSeqT);
	}
	MobyAnimLayer *pLayer;
	for (pLayer = pMoby->animLayers; pLayer; pLayer = pLayer->nextLayer) {
		unsigned char *pFrameData = (unsigned char *)pLayer->animSeq->frameData;
		if ((unsigned char)pLayer->animJointIndexA == 0xff) {
			AnimPreprocessSubskeleton(pFrameData[6], pFrameData[7], 0, 0);
		} else if ((unsigned char)pLayer->animJointIndexB == 0xff) {
			AnimPreprocessSubskeleton(pFrameData[6], pFrameData[7], pClass->anim_joints[(unsigned char)pLayer->animJointIndexA + 1], 0);
		} else {
			AnimPreprocessSubskeleton(pFrameData[6], pFrameData[7], pClass->anim_joints[(unsigned char)pLayer->animJointIndexA + 1], pClass->anim_joints[(unsigned char)pLayer->animJointIndexB + 1]);
		}
		if (pLayer->animFlags & 4) {
			PoseCacheEntry *p_entry = &PoseCacheEntryList[pLayer->poseCacheEntryIndex];
			AnimDecompBlendCached(PoseCache + p_entry->cacheIndex * 0x20, p_entry->jointCnt, pLayer->blendWeight);
		} else {
			AnimEvaluateBlend_LowLevel(pLayer->animSeq, pLayer->animSeqT, pLayer->blendWeight);
		}
	}
	if (pMoby->pManipulator) ProcessManipulators(pMoby->pManipulator);
	if (QST != 0x70000000) {
		DmaFromSpr((void *)QST, pClass->jointCnt * 4, 0);
		DmaFromSprSync();
	}
}

GAME_SECTION(AnimEvaluateResolve) void AnimEvaluateResolve(moby *pMoby)
{
	if (pMoby && pMoby->jointCache) {
		AnimEvaluate(pMoby, 0x70000000);
		AnimResolveMats(pMoby->jointCache, pMoby->jointCnt, 0x70000000);
		pMoby->animFlags &= 0xdf;
	}
}

s128 QuatLerpQ(float, s128, s128) __asm__("QuatLerp");
void FastMulQuatsV(vec4 &, vec4 &, vec4 &) __asm__("FastMulQuats");

/* the joint's quaternion, scale and translation rows, stored as fixed-point-scaled floats */
static inline float *manipJoint(Manipulator *pManip)
{
	return (float *)pManip->jointId;
}

/* Not byte-exact yet: 98 instruction words differ from retail (register allocation, scheduling and caller-save spill slots only). */
GAME_SECTION(ProcessManipulators) void ProcessManipulators(void *pv)
{
	Manipulator *pManip = (Manipulator *)pv;
	vec4 qA;
	vec4 qB;
	vec4 ret;
	if (!pManip) return;
next:
	{
		s128 *pJoint = (s128 *)pManip->jointId;
		s128 q;
		s128 sc;
		s128 tr;
		s128 k;
		vec4 mScale;
		vec4 mTrans;
		s128 mq;
		k = vecFromBitsFree((int)0x37800000);
		tr = pJoint[2];
		VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(tr) : "j"(tr), "j"(k));
		k = vecFromBitsFree((int)0x30000000);
		q = pJoint[0];
		sc = pJoint[1];
		VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(q) : "j"(q), "j"(k));
		k = vecFromBitsFree((int)0x31800000);
		VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(sc) : "j"(sc), "j"(k));
		mScale = pManip->scale;
		mq = pManip->q.q;
		mTrans = pManip->trans;
		s128 sc2;
		s128 tr2;
		VU0_OP("vmove.xyzw %0, %1" : "=j"(sc2) : "j"(sc));
		VU0_OP("vmove.xyzw %0, %1" : "=j"(tr2) : "j"(tr));
		if (pManip->absolute) {
			s128 t;
			s128 acc;
			q = QuatLerpQ(pManip->interp, vecToGprFree(q), mq);
			t = vecFromBitsFree(floatBits(pManip->interp));
			VU0_OP("vaddax.xyz ACC, %1, $vf0x\n\tvmsubax.xyz ACC, %1, %2x" : "=j"(acc) : "j"(sc2), "j"(t));
			VU0_OP("vmaddx.xyz %0, %2, %3x" : "=j"(sc) : "0"(sc2), "j"(mScale.v), "j"(t), "j"(acc));
			VU0_OP("vaddax.xyz ACC, %1, $vf0x\n\tvmsubax.xyz ACC, %1, %2x" : "=j"(acc) : "j"(tr2), "j"(t));
			VU0_OP("vmaddx.xyz %0, %2, %3x" : "=j"(tr) : "0"(tr2), "j"(mTrans.v), "j"(t), "j"(acc));
		} else {
			qA.v = mq;
			qB.v = q;
			FastMulQuatsV(ret, qA, qB);
			VU0_OP("vmul.xyzw %0, %1, %2" : "=j"(sc) : "j"(mScale.v), "j"(sc));
			q = ret.v;
			VU0_OP("vadd.xyzw %0, %1, %2" : "=j"(tr) : "j"(mTrans.v), "j"(tr));
		}
		k = vecFromBitsFree((int)0x4f000000);
		VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(q) : "j"(q), "j"(k));
		*(s128 *)pManip->jointId = q;
		k = vecFromBitsFree((int)0x4d800000);
		VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(sc) : "j"(sc), "j"(k));
		{
			float x = vecLowFloat(vecToGprFree(sc));
			s128 g = vecToGprFree(sc);
			float y = vecLowFloat(wordsYzxFree(g));
			float z = vecLowFloat(wordsZFirst(g));
			manipJoint(pManip)[4] = x;
			k = vecFromBitsFree((int)0x47800000);
			VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(tr) : "j"(tr), "j"(k));
			{
				float tx = vecLowFloat(vecToGprFree(tr));
				s128 h = vecToGprFree(tr);
				float ty = vecLowFloat(wordsYzxFree(h));
				float tz = vecLowFloat(wordsZFirst(vecToGprFree(tr)));
				manipJoint(pManip)[5] = y;
				manipJoint(pManip)[6] = z;
				manipJoint(pManip)[8] = tx;
				manipJoint(pManip)[9] = ty;
				manipJoint(pManip)[10] = tz;
			}
		}
	}
	pManip = pManip->pChain;
	if (pManip) goto next;
}

GAME_SECTION(MobyAllocAnimLayer) MobyAnimLayer *MobyAllocAnimLayer(moby *pMoby)
{
	int i;
	if (!pMoby->drawn || (pMoby->state & 0x80)) return 0;
	for (i = 0; i < 0x20; i++) {
		if (!MobyAnimLayerCacheUsed[i]) {
			MobyAnimLayerCacheUsed[i] = 1;
			AnimLayerCacheMobys[i] = pMoby;
			return &MobyAnimLayerCache[i];
		}
	}
	return 0;
}

GAME_SECTION(MobyFreeAnimLayer) void MobyFreeAnimLayer(MobyAnimLayer *pLayer)
{
	if (pLayer->animFlags & 4) FreePoseCacheEntry(pLayer);
	MobyAnimLayerCacheUsed[pLayer - MobyAnimLayerCache] = 0;
	FastMemZero16(pLayer, 0x20);
}

GAME_SECTION(MobyResetAnimLayerCache) void MobyResetAnimLayerCache()
{
	int i = 0x1f;
	unsigned char *p = MobyAnimLayerCacheUsed;
	p += 0x1f;
	do {
		*p = 0;
		i--;
		p--;
	} while (i >= 0);
}

GAME_SECTION(MobyAttachAnimLayer) MobyAnimLayer *MobyAttachAnimLayer(moby *pMoby, MobySeq *seq, int seqId, float seqT, int fadeSteps, int jointIdA, int jointIdB)
{
	MobyAnimLayer *pNewLayer = MobyAllocAnimLayer(pMoby);
	if (pNewLayer) {
		MobyAnimLayer **ppNewLayer;
		pNewLayer->animJointIndexA = jointIdA;
		pNewLayer->animJointIndexB = jointIdB;
		pNewLayer->animSeqId = seqId;
		pNewLayer->animSeq = seq;
		pNewLayer->animSeqT = seqT;
		pNewLayer->animFlags = 0;
		pNewLayer->animIScale = ((MobySeqFrames *)seq)->frames[(int)seqT].iscale;
		pNewLayer->animSpeed = 1.0f;
		pNewLayer->blendFade = 0.0f;
		if (fadeSteps > 0) pNewLayer->blendFade = -1.0f / (float)fadeSteps;
		pNewLayer->blendWeight = -pNewLayer->blendFade;
		ppNewLayer = &pMoby->animLayers;
		while (*ppNewLayer) ppNewLayer = &(*ppNewLayer)->nextLayer;
		*ppNewLayer = pNewLayer;
		pNewLayer->nextLayer = 0;
	}
	return pNewLayer;
}

GAME_SECTION(MobyDetachAnimLayer) void MobyDetachAnimLayer(moby *pMoby, MobyAnimLayer *pLayer, int fadeSteps)
{
	MobyAnimLayer **ppLayer;
	if (fadeSteps > 0) {
		pLayer->blendFade = 1.0f / (float)fadeSteps;
		pLayer->blendWeight -= pLayer->blendFade;
		if (!(pLayer->blendWeight <= 0.0f)) return;
	}
	ppLayer = &pMoby->animLayers;
	while (*ppLayer) {
		if (*ppLayer == pLayer) {
			*ppLayer = pLayer->nextLayer;
			MobyFreeAnimLayer(pLayer);
			break;
		}
		ppLayer = &(*ppLayer)->nextLayer;
	}
}

JUNK_ASM(func_0046F2A8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(MobyTransitionSequence) void MobyTransitionSequence(moby *pMoby, MobySeq *seq, int seqId, float seqT, int fadeSteps)
{
	if (fadeSteps >= 2) {
		MobyAnimLayer *pNewLayer = MobyAllocAnimLayer(pMoby);
		if (pNewLayer) {
			pNewLayer->nextLayer = pMoby->animLayers;
			pMoby->animLayers = pNewLayer;
			pNewLayer->animSeq = pMoby->animSeq;
			float t = pMoby->animSeqT;
			pNewLayer->animSpeed = 0.0f;
			pNewLayer->animSeqT = t;
			pNewLayer->animIScale = pMoby->animIScale;
			unsigned char flags = pMoby->animFlags;
			pNewLayer->blendWeight = 1.0f - 1.0f / (float)fadeSteps;
			pNewLayer->animFlags = flags;
			*(unsigned char *)&pNewLayer->animJointIndexA = 0xff;
			*(unsigned char *)&pNewLayer->animJointIndexB = 0xff;
			pNewLayer->blendFade = 1.0f / (float)fadeSteps;
			AllocPoseCacheEntry(pNewLayer, pMoby->pClass);
		}
	} else {
		MobyAnimLayer **ppLayer = &pMoby->animLayers;
		while (*ppLayer) {
			MobyAnimLayer *pLayer = *ppLayer;
			if (pLayer->blendFade > 0.0f) {
				*ppLayer = pLayer->nextLayer;
				MobyFreeAnimLayer(pLayer);
			} else {
				ppLayer = &pLayer->nextLayer;
			}
		}
	}
	pMoby->animSeqId = seqId;
	pMoby->animSeq = seq;
	pMoby->animSpeed = 1.0f;
	pMoby->animSeqT = seqT;
	pMoby->animFlags = 0;
	MobySeqFrame *fr = ((MobySeqFrames *)seq)->frames;
	pMoby->animIScale = fr[(int)seqT].iscale;
	pMoby->soundTrigger = seq->trigsCnt;
	pMoby->soundDesired = seq->sound;
	if (pMoby->jointCache) AnimEvaluateResolve(pMoby);
}

GAME_SECTION(CleanupAnimLayers) void CleanupAnimLayers(moby *pMoby)
{
	MobyAnimLayer *pLayer = pMoby->animLayers;
	while (pLayer) {
		MobyAnimLayer *pNext = pLayer->nextLayer;
		MobyFreeAnimLayer(pLayer);
		pLayer = pNext;
	}
	pMoby->animLayers = 0;
}

JUNK_ASM(func_0046F4A0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(GetMobyAnimJointOffset) void *GetMobyAnimJointOffset(moby *pMoby, int joint_index)
{
	int joint = *AnimGetSubskeleton((char)joint_index, pMoby->pClass);
	return (void *)(joint * 0x40 + (int)pMoby->jointCache + 0x30);
}

GAME_SECTION(GetMobyAnimJointMat) void *GetMobyAnimJointMat(moby *pMoby, int joint_index)
{
	return pMoby->jointCache + *AnimGetSubskeleton((char)joint_index, pMoby->pClass);
}

void UpdateMobyGrids(MobyInstance *pMoby) __asm__("UpdateMobyGrids");
void NewPostUpdateMobyBsphere(MobyInstance *pMoby) __asm__("NewPostUpdateMobyBsphere");
/* Not byte-exact yet: 48 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(NewPostUpdateMobyBsphere) void NewPostUpdateMobyBsphere(MobyInstance *pMoby)
{
	/* retail keeps the inlined mtx4 copy (rows plus vf0) on the stack */
	s128 stk[4];
	MobyAnimLayer *pLayer;
	int *coll;
	if (pMoby->state & 0x80)
		return;
	register s128 sphere __asm__("vf3");
	if (pMoby->animSeqId == pMoby->lSeq) {
		sphere = *(s128 *)&pMoby->lSphere;
	} else {
		sphere = *(s128 *)&pMoby->animSeq->bSphere;
		pMoby->lSeq = pMoby->animSeqId;
		*(s128 *)&pMoby->lSphere = sphere;
	}
	pLayer = pMoby->animLayers;
	mtx3 *m = &pMoby->rMtx;
	register s128 r0 __asm__("vf5");
	VU0_OP("lqc2 %0, 0xc0(%1)" : "=j"(r0) : "r"(pMoby));
	int kb = 0x44800000;
	while (pLayer) {
		MobySeq *pSeq = pLayer->animSeq;
		register s128 w __asm__("vf2") = vecFromBitsFree(*(int *)&pLayer->blendWeight);
		pLayer = pLayer->nextLayer;
		register s128 d __asm__("vf1") = *(s128 *)&pSeq->bSphere;
		VU0_ASM("vsub.xyzw %0, %0, %1" : "+j"(d) : "j"(sphere));
		VU0_ASM("vmulx.xyzw %0, %0, %1x" : "+j"(d) : "j"(w));
		VU0_ASM("vadd.xyzw %0, %0, %1" : "+j"(sphere) : "j"(d));
	}
	__asm__ volatile("" : : : "memory");
	register s128 r1 __asm__("vf4") = m->m_v1.v;
	register s128 sc __asm__("vf2") = vecFromBitsFree(*(int *)&pMoby->scale);
	coll = pMoby->collData;
	register s128 v __asm__("vf2");
	VU0_OP("vmulx.xyzw %0, %1, %2x" : "=j"(v) : "j"(sphere), "j"(sc));
	s128 acc = accMulXTokenFree(r0, v);
	register s128 r2 __asm__("vf3") = m->m_v2.v;
	acc = accMaddYFree(acc, r1, v);
	register s128 p __asm__("vf1") = pMoby->pos.v;
	VU0_OP("vmaddz.xyz %0, %1, %0z" : "+j"(v) : "j"(r2), "j"(acc));
	s128 g = vecToGprFree(v);
	pMoby->updateID++;
	register s128 k __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(k) : "r"(kb));
	p = vecScale3Free(p, k);
	stk[0] = r0;
	register s128 b __asm__("vf2");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(b) : "r"(g));
	b = vecAdd3Free(b, p);
	stk[1] = r1;
	s128 out = vecToGprFree(b);
	stk[2] = r2;
	register s128 vz __asm__("vf0");
	VU0_OP("" : "=j"(vz));
	stk[3] = vz;
	*(s128 *)&pMoby->bSphere = out;
	if (coll) {
		float fr = vecXFloat(wordsYzxFree(wordsJoinHighFree(out, out)));
		float fx = vecXFloat(out);
		float fy = vecYFloat(out);
		int ir = (int)fr;
		int ix = (int)fx;
		int iy = (int)fy;
		u32 grid = ((iy + ir) >> 14) << 24 | ((ix + ir) >> 14 & 0xff) << 16 | ((iy - ir) >> 6 & 0xff00) | ((ix - ir) >> 14 & 0xff);
		if (grid != pMoby->grid_min_x && !(grid & 0xc0c0))
			UpdateMobyGrids(pMoby);
	}
}

GAME_SECTION(ResetMobyJointCache) void ResetMobyJointCache()
{
	MobyJointCacheNextAvailableJoint = MobyJointCache;
	MobyJointCacheNumAvailableJoints = 0x3094;
	JointCache1stEntryDeleted = 0x7fffffff;
	JointCacheNumEntries = 0;
	JointCacheNumEntriesDeleted = 0;
	JointCacheNumJointsDeleted = 0;
}

GAME_SECTION(InitMobyJointCache) void InitMobyJointCache()
{
	MobyJointCache = (mtx4 *)MemSlots.moby_joint_cache;
	JointCacheEntryList = (JointCacheEntry *)MemSlots.joint_cache_entry_list;
	ResetMobyJointCache();
	ResetPoseCache();
}

GAME_SECTION(RebuildMobyJointCache) void RebuildMobyJointCache()
{
	int i;
	for (i = 0; i < JointCacheNumEntries; i++) {
		if (!JointCacheEntryList[i].deleted) AnimEvaluateResolve(JointCacheEntryList[i].pMoby);
	}
}

void JointCacheCleanup() __asm__("JointCacheCleanup");
mtx4 *AllocJointCache(MobyInstance *) __asm__("AllocJointCache");
/* D23 views: retail AllocJointCache reloads these after every store, which gcc only does for non-scalar (array) references */
extern mtx4 *MobyJointCacheV[1] __asm__("MobyJointCache");
extern mtx4 *MobyJointCacheNextAvailableJointV[1] __asm__("MobyJointCacheNextAvailableJoint");
extern int MobyJointCacheNumAvailableJointsV[1] __asm__("MobyJointCacheNumAvailableJoints");
extern int JointCacheNumEntriesV[1] __asm__("JointCacheNumEntries");
extern JointCacheEntry *JointCacheEntryListV[1] __asm__("JointCacheEntryList");
extern int JointCacheNumEntriesDeletedV[1] __asm__("JointCacheNumEntriesDeleted");
extern int JointCache1stEntryDeletedV[1] __asm__("JointCache1stEntryDeleted");
GAME_SECTION(AllocJointCache) mtx4 *AllocJointCache(MobyInstance *pMoby)
{
	int jointCnt = pMoby->pClass->joint_cnt;
	if (MobyJointCacheNumAvailableJointsV[0] < jointCnt) JointCacheCleanup();
	pMoby->jointCache = MobyJointCacheNextAvailableJointV[0];
	MobyJointCacheNextAvailableJointV[0] = MobyJointCacheNextAvailableJointV[0] + jointCnt;
	MobyJointCacheNumAvailableJointsV[0] = MobyJointCacheNumAvailableJointsV[0] - jointCnt;
	JointCacheEntryListV[0][JointCacheNumEntriesV[0]].pMoby = pMoby;
	JointCacheEntryListV[0][JointCacheNumEntriesV[0]].jointIndex = ((int)pMoby->jointCache - (int)MobyJointCacheV[0]) >> 6;
	JointCacheEntryListV[0][JointCacheNumEntriesV[0]].jointCnt = jointCnt;
	JointCacheEntryListV[0][JointCacheNumEntriesV[0]].deleted = 0;
	JointCacheNumEntriesV[0] = JointCacheNumEntriesV[0] + 1;
	return pMoby->jointCache;
}

GAME_SECTION(JointCacheMarkDeleted) void JointCacheMarkDeleted(moby *pMoby)
{
	int lo;
	int hi;
	int mid;
	int target;
	JointCacheEntry *pEntry;
	if (pMoby->jointCache && pMoby->pClass && pMoby->pClass->joint_cnt) {
		lo = 0;
		target = ((int)pMoby->jointCache - (int)MobyJointCache) >> 6;
		hi = JointCacheNumEntries;
		mid = hi >> 1;
		for (;;) {
			pEntry = (JointCacheEntry *)(mid * sizeof(JointCacheEntry) + (int)JointCacheEntryList);
			if (target < pEntry->jointIndex) {
				hi = mid - 1;
			} else if (target > pEntry->jointIndex) {
				lo = mid + 1;
			} else {
				break;
			}
			mid = (hi + lo) >> 1;
		}
		pEntry->deleted = 1;
		JointCacheNumEntriesDeletedV[0]++;
		JointCacheNumJointsDeleted += pMoby->pClass->joint_cnt;
		if (mid < JointCache1stEntryDeletedV[0]) JointCache1stEntryDeletedV[0] = mid;
	}
}

GAME_SECTION(JointCacheCleanup) void JointCacheCleanup()
{
	int compactedJointBase;
	int i;
	int compactedEntryBase;
	int jointCnt;
	MobyInstance *pMoby;
	int j;
	mtx4 *oldJointCache;

	if (JointCacheNumEntriesDeleted < 0x400 - JointCacheNumEntries && JointCacheNumJointsDeleted < MobyJointCacheNumAvailableJoints) return;
	compactedEntryBase = JointCache1stEntryDeleted;
	compactedJointBase = JointCacheEntryList[compactedEntryBase].jointIndex;
	for (i = compactedEntryBase + 1; i < JointCacheNumEntries; i++) {
		if (!JointCacheEntryList[i].deleted) {
			jointCnt = JointCacheEntryList[i].jointCnt;
			pMoby = JointCacheEntryList[i].pMoby;
			oldJointCache = pMoby->jointCache;
			*(void **)&pMoby->jointCache = &MobyJointCache[compactedJointBase];
			JointCacheEntryList[i].jointIndex = compactedJointBase;
			for (j = 0; j < jointCnt; j++) {
				u128 *d = (u128 *)((compactedJointBase++ << 6) + (int)MobyJointCache);
				u128 *s = (u128 *)&oldJointCache[j];
				d[0] = s[0];
				d[1] = s[1];
				d[2] = s[2];
				d[3] = s[3];
			}
			JointCacheEntryList[compactedEntryBase++] = JointCacheEntryList[i];
		}
	}
	MobyJointCacheNextAvailableJoint = &MobyJointCache[compactedJointBase];
	MobyJointCacheNumAvailableJoints = 0x3094 - compactedJointBase;
	JointCacheNumEntries = compactedEntryBase;
	JointCache1stEntryDeleted = 0x7fffffff;
	JointCacheNumEntriesDeleted = 0;
	JointCacheNumJointsDeleted = 0;
}

GAME_SECTION(ResetPoseCache) void ResetPoseCache()
{
	int i;
	PoseCacheEntryList[0].jointCnt = 0x200;
	PoseCacheEntryList[0].nextIndex = 0xff;
	PoseGarbageIndex = 1;
	PoseHeadIndex = 0;
	PoseCacheEntryList[0].used = 0;
	PoseCacheEntryList[0].cacheIndex = 0;
	for (i = 1; i < 0x1f; i++) PoseCacheEntryList[i].nextIndex = i + 1;
	PoseCacheEntryList[i].nextIndex = 0xff;
}

GAME_SECTION(AllocPoseCacheEntry) void AllocPoseCacheEntry(MobyAnimLayer *pLayer, void *pClass_)
{
	PoseClass *pClass = (PoseClass *)pClass_;
	int garbage = PoseGarbageIndex;
	int joint_cnt = pClass->jointCnt;
	if (garbage == 0xff) return;
	int index = PoseHeadIndex;
	if (index == 0xff) return;
	PoseCacheEntry *pEntry = &PoseCacheEntryList[index];
	while (pEntry->used || pEntry->jointCnt < joint_cnt) {
		index = pEntry->nextIndex;
		if (index == 0xff) return;
		pEntry = &PoseCacheEntryList[index];
	}
	if (index == 0xff) return;
	if (joint_cnt < pEntry->jointCnt) {
		PoseCacheEntry *pNewEntry = &PoseCacheEntryList[garbage];
		PoseGarbageIndex = pNewEntry->nextIndex;
		pNewEntry->nextIndex = pEntry->nextIndex;
		pEntry->nextIndex = garbage;
		pNewEntry->used = 0;
		pNewEntry->cacheIndex = pEntry->cacheIndex + joint_cnt;
		pNewEntry->jointCnt = pEntry->jointCnt - joint_cnt;
	}
	pEntry->jointCnt = joint_cnt;
	pEntry->used = 1;
	DmaToSpr(pClass->common_trans, joint_cnt, 0x2000);
	DmaToSprSync();
	InitQSTBuffer(joint_cnt);
	AnimEvaluate_LowLevel(pLayer->animSeq, pLayer->animSeqT);
	AnimCachePose(PoseCache + pEntry->cacheIndex * 0x20, joint_cnt);
	pLayer->poseCacheEntryIndex = index;
	pLayer->animFlags |= 4;
}

GAME_SECTION(FreePoseCacheEntry) void FreePoseCacheEntry(MobyAnimLayer *pLayer)
{
	PoseCacheEntryList[pLayer->poseCacheEntryIndex].used = 0;
}
