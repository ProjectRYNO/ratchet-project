#include "common.h"
#include "game_section.h"
#include "mobyanim_c.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"
#include "mobyupd.h"
#include "mobyfunc.h"
#include "sound.h"
#include "gameglobals.h"
#include "lights.h"




struct Moby2dCon {
	/* 0x00 */ moby *mobys[8];
	/* 0x20 */ int active;
	/* 0x24 */ int screen_ofs_x;
	/* 0x28 */ int screen_ofs_y;
	/* 0x2c */ int scissor_l;
	/* 0x30 */ int scissor_r;
	/* 0x34 */ int scissor_t;
	/* 0x38 */ int scissor_b;
	/* 0x3c */ int unk3c;
};
extern Moby2dCon g_Moby2dCon __asm__("g_Moby2dCon");
extern char g_MobyClassDistsStash[] __asm__("g_MobyClassDistsStash");
extern long _dma_1[] __asm__("D_1170D0");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
void FastMemCopy16(void *, const void *, int) __asm__("FastMemCopy16");
void VU0_loadMicroProgram(long *) __asm__("VU0_loadMicroProgram");
void DeleteMoby(MobyInstance *) __asm__("DeleteMoby");
mobyfuncs *GetMobyFunctions(int) __asm__("GetMobyFunctions___dupe2");
void InitMobyClassDists() __asm__("InitMobyClassDists");
int MobyCornExists(MobyInstance *, int) __asm__("MobyCornExists");
void StashMobyClassDists() __asm__("StashMobyClassDists");
void RestoreMobyClassDists() __asm__("RestoreMobyClassDists");
moby *Moby2dGetPtr(int) __asm__("Moby2dGetPtr");
void Moby2dReset() __asm__("Moby2dReset");
void Moby2dDelete(int) __asm__("Moby2dDelete");
void *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");


extern int *MobyVarListTop __asm__("MobyVarListTop");
extern int *MobyVarList __asm__("MobyVarList");
extern int *MobyVarListNext __asm__("MobyVarListNext");
extern int *MobyVarListHead __asm__("MobyVarListHead");
extern int *MobyVarListTail __asm__("MobyVarListTail");
extern void *EngScratchPad __asm__("EngScratchPad");
extern void *SkinVertexCache __asm__("SkinVertexCache");
extern char MobyAnimMicrocode[0x800] __asm__("D_3D6860");
extern void *MobyShadowMarker __asm__("MobyShadowMarker");
extern char *MobyTeamTexPtr __asm__("MobyTeamTexPtr");
extern char MobyTeamTexList[] __asm__("MobyTeamTexList");
extern long _dma_7[] __asm__("D_117A60");
extern int MobySplitScreen __asm__("MobySplitScreen");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern void *MobyAnimPtr __asm__("MobyAnimPtr");
extern int MobyGroupFirstDynamic __asm__("MobyGroupFirstDynamic");
extern SCRN Scrn __asm__("Scrn");
extern unsigned short *g_pLightCuboids __asm__("g_pLightCuboids");
void MobyAnimProc(void *, void *) __asm__("MobyAnimProc");
void DmaMobyTextures() __asm__("DmaMobyTextures");
void ProcessMobyShadows() __asm__("ProcessMobyShadows");
void ProcessMobyTeamTexs() __asm__("ProcessMobyTeamTexs");
void DrawMobysSetup() __asm__("DrawMobysSetup");
void *MobyProc(moby *, void *, long, int) __asm__("MobyProc");
void SetMobyLights(moby *, int, int, int, int) __asm__("SetMobyLights");
void *SetupMobyVars(int, void *) __asm__("SetupMobyVars");
void ProcessMobyAnimData() __asm__("ProcessMobyAnimData");
void DrawMobysCleanup() __asm__("DrawMobysCleanup");
void DrawMobys() __asm__("DrawMobys");
void *MobyGetInterface(int, int) __asm__("MobyGetInterface");
int MobyDynamicGroup_IsDynamicGroup(int) __asm__("MobyDynamicGroup_IsDynamicGroup");
void CollSphereFail(void *) __asm__("CollSphereFail");
void Moby2dSetWindow(int, int, int, int) __asm__("Moby2dSetWindow");
void SetMobyLightDefault(moby *) __asm__("SetMobyLightDefault");

extern int MobyShadowList[] __asm__("MobyShadowList");
extern int MobyShadowCnt __asm__("MobyShadowCnt");
void ShadowBuildPrimList(void *, int) __asm__("ShadowBuildPrimList");
void VU1_addGSregister(unsigned int, unsigned long, int) __asm__("VU1_addGSregister");
float MobyMayaFrame(MobyInstance *) __asm__("MobyMayaFrame");
void *GetMobyShadowVolumesAndJoints(MobyInstance *) __asm__("GetMobyShadowVolumesAndJoints");
void DrawMobyList(MobyInstance *, int, int) __asm__("DrawMobyList");
void DetachManipulator(MobyInstance *, Manipulator *) __asm__("DetachManipulator");

volatile unsigned char g_PreventCountMobyGridUsageAndValidateMobyGridsFromBeingStripped __asm__("g_PreventCountMobyGridUsageAndValidateMobyGridsFromBeingStripped") GAME_GP_DATA = 0;
extern int numSpawnableMobys __asm__("numSpawnableMobys");
void *AllocMobyVar(int) __asm__("AllocMobyVar");
void InitMobyInstance(MobyInstance *, int, int) __asm__("InitMobyInstance");
void CountMobyGridUsage() __asm__("CountMobyGridUsage");
void ValidateMobyGrids() __asm__("ValidateMobyGrids");
extern MobyInstance *MobyInstanceEnd __asm__("MobyInstanceEnd");
extern MobyInstance *MobyInstancePermEnd __asm__("MobyInstancePermEnd");
extern int worldUpdateTime __asm__("worldUpdateTime");
MobyInstance *CreateMoby(int mClass, int var_size) __asm__("CreateMoby");
extern char *MobyVars __asm__("MobyVars");
extern int MobyVarsBlockCnt __asm__("MobyVarsBlockCnt");
void FreeMobyVar(void *) __asm__("FreeMobyVar");
void UpdateMobyGrids(moby *, int) __asm__("UpdateMobyGrids");
void JointCacheMarkDeleted(MobyInstance *) __asm__("JointCacheMarkDeleted");
void CleanupAnimLayers(MobyInstance *) __asm__("CleanupAnimLayers");
int MobyDynamicGroup_RemoveMoby(int, moby *) __asm__("MobyDynamicGroup_RemoveMoby");
extern int g_gameType __asm__("g_gameType");
int GB_IsMobyAHero(moby *) __asm__("GB_IsMobyAHero");
SoundData *sound_GetChannelFromHandle(short) __asm__("sound_GetChannelFromHandle");
void sound_Kill(int) __asm__("sound_Kill");
short sound_MobyPlay(unsigned int, unsigned int, moby *) __asm__("sound_MobyPlay");
static inline int sound_IsMobyPlaying(moby *pMoby)
{
	int ret = 0;
	SoundData *channel = sound_GetChannelFromHandle(pMoby->soundChannel);
	if (channel && pMoby == channel->pMoby) ret = channel->status != 0;
	return ret;
}
void MobyPlayDesiredSound(MobyInstance *pMoby) __asm__("MobyPlayDesiredSound");
extern qword *vu1_bufPtr __asm__("vu1_bufPtr");
extern qword *MobyVu1Marker __asm__("MobyVu1Marker");
extern int GSloc __asm__("GSloc");
int BuildMobyTextureDma(int) __asm__("BuildMobyTextureDma");
void VU1_texFlush() __asm__("VU1_texFlush");
extern int MobyClassRectify[] __asm__("MobyClassRectify");
extern char *MobyClasses[] __asm__("MobyClassPtrs");
extern short MobyGsLocStash[] __asm__("MobyGsLocStash");
void PatchMobyGifs() __asm__("PatchMobyGifs");
extern unsigned short vis_mpg_size __asm__("D_110920");
extern char vis_mpg[] __asm__("D_110930");
extern long moby_mpg[] __asm__("D_100080");
extern int active_vu1_mpg __asm__("active_vu1_mpg");
extern int FXReg __asm__("FXReg");
extern int vu1_bufId __asm__("vu1_bufId");
extern int vu1_maxUseBeforeMobys __asm__("vu1_maxUseBeforeMobys");
extern int vu1_useBeforeMobys __asm__("vu1_useBeforeMobys");
extern qword *vu1_bufLimit __asm__("vu1_bufLimit");
extern char *vu1_DmaBuffers[2] __asm__("vu1_DmaBuffers");
extern int GSbase __asm__("GSbase");
void VU1_addDataRef(void *, int) __asm__("VU1_addDataRef");
void ZAddGSRegister(void *, unsigned int, unsigned long, int) __asm__("ZAddGSRegister");
extern void *MobyGroupData[] __asm__("MobyGroupData");
extern short MobyGroupDynamicDataChunk[][24] __asm__("MobyGroupDynamicDataChunk");
extern int MobyGrids[0x1000] __asm__("MobyGrids");

void GetMobyBangleStats(MobyInstance *pMoby, int &bangle_bits, int &bangle_cnt) __asm__("GetMobyBangleStats");


















s128 *GetMobyAnimJointOffset(MobyInstance *, int) __asm__("GetMobyAnimJointOffset");
void PostUpdateMoby(moby *) __asm__("PostUpdateMoby");

void AttachManipulator(MobyInstance *pMoby, int animJoint, Manipulator *pManip) __asm__("AttachManipulator");

struct M9732_Interface_t { // 0x14
	/* 0x00 */ int (*IsHillHighlightOnScreen)();
	/* 0x04 */ int (*BuildHillHighlightPrimList)(void *, int);
	/* 0x08 */ int (*GetHillHighlightColor)();
	/* 0x0c */ int (*GetHillHighlightAlpha)();
	/* 0x10 */ int (*GetHillHighlightPrimListSize)();
};
extern char *ShadowScratchPad __asm__("ShadowScratchPad");
extern int ShadowScratchPadSize __asm__("ShadowScratchPadSize");
void DrawShadow(void *, int, int, int, int) __asm__("DrawShadow");

extern unsigned char MobyClassLookup[] __asm__("MobyClassLookup");
extern short MobyClassRef[] __asm__("MobyClassRef");
extern void *MobyClassUpdate[] __asm__("MobyClassUpdate");
extern void *MobyClassNullUpdate[] __asm__("MobyClassNullUpdate");
mtx4 *AllocJointCache(MobyInstance *) __asm__("AllocJointCache");
void AnimEvaluateResolve(MobyInstance *) __asm__("AnimEvaluateResolve");

GAME_SECTION(CreateMoby) MobyInstance *CreateMoby(int mClass, int var_size)
{
	moby *pMoby = MobyInstancePermEnd;
	if (pMoby < MobyInstanceEnd) {
		do {
			if (pMoby->state >= 0xfe && (unsigned int)worldUpdateTime >= (unsigned int)pMoby->collCnt) {
				void *pVar = 0;
				if (var_size) pVar = AllocMobyVar(var_size);
				if (!pVar && var_size) break;
				if (pMoby->state == 0xff) pMoby[1].state = 0xff;
				InitMobyInstance(pMoby, mClass, 1);
				pMoby->pVar = pVar;
				if (var_size) FastMemSet(pVar, 0, var_size);
				if (numSpawnableMobys) numSpawnableMobys--;
				return pMoby;
			}
			pMoby++;
		} while (pMoby < MobyInstanceEnd);
	}
	if (g_PreventCountMobyGridUsageAndValidateMobyGridsFromBeingStripped) {
		CountMobyGridUsage();
		ValidateMobyGrids();
	}
	return 0;
}

GAME_SECTION(InitMobyInstance) void InitMobyInstance(MobyInstance *pMoby, int oClass, int full_reset)
{
	if (!full_reset && pMoby->jointCache) {
		JointCacheMarkDeleted(pMoby);
		CleanupAnimLayers(pMoby);
	}
	if (pMoby->state == 0xff) pMoby->deathCnt = 0;
	unsigned char deathCnt = pMoby->deathCnt;
	FastMemSet(pMoby, 0, 0x100);
	pMoby->deathCnt = deathCnt;
	unsigned char mClass = MobyClassLookup[oClass];
	pMoby->oClass = oClass;
	pMoby->collDamage = 0xff;
	pMoby->group = 0xff;
	pMoby->lSeq = 0xff;
	pMoby->lod_trans = 0xff;
	pMoby->lod_trans2 = 0xff;
	pMoby->soundDesired = 0xff;
	pMoby->updateID = 0;
	pMoby->soundTrigger = 0;
	pMoby->mClass = mClass;
	pMoby->occlIndex = 0x7f80;
	pMoby->soundChannel = -1;
	pMoby->alpha = 0x80;
	pMoby->grid_max_x = 0x80;
	pMoby->grid_max_y = 0x80;
	pMoby->grid_min_x = 0x7f;
	pMoby->grid_min_y = 0x7f;
	SetMobyLightDefault(pMoby);
	if (MobyClassRef[pMoby->mClass] != oClass) {
		pMoby->pClass = 0;
		pMoby->modeBits |= 0x45;
		pMoby->collData = 0;
		pMoby->pUpdate = MobyClassNullUpdate[pMoby->mClass];
		if (!pMoby->pUpdate) pMoby->modeBits |= 2;
		return;
	}
	pMoby->pUpdate = MobyClassUpdate[pMoby->mClass];
	if (!pMoby->pUpdate) pMoby->modeBits |= 2;
	pMoby->pClass = (MobyClass *)MobyClasses[pMoby->mClass];
	unsigned char lod = pMoby->pClass->lod_trans;
	pMoby->lod_trans = lod;
	pMoby->modeBits |= pMoby->pClass->mode_bits;
	pMoby->collData = (int *)pMoby->pClass->collision;
	pMoby->scale = pMoby->pClass->gScale;
	if (pMoby->pClass->packet_cnt_2 && (signed char)lod >= 0) pMoby->lod_trans2 = lod << 1;
	pMoby->animIScale = 1;
	pMoby->animSpeed = 1.0f;
	unsigned char jc;
	MobyClass *pC;
	jc = pMoby->jointCnt = pMoby->pClass->joint_cnt;
	if (jc) {
		AllocJointCache(pMoby);
		pC = pMoby->pClass;
		if ((!pC->anim_joints || !*(int *)pC->anim_joints) && (!pMoby->collData || !((short *)pMoby->collData)[1])) {
			pMoby->animFlags |= 0x40;
		}
	} else {
		pMoby->animSpeed = 0.0f;
		pMoby->modeBits |= 0x40;
	}
	pC = pMoby->pClass;
	if (pC->glow_rgba) {
		pMoby->modeBits |= 0x10;
		pMoby->glow_rgba = pC->glow_rgba;
	}
	if (pMoby->pClass->shadow) {
		pMoby->shadow = 0x18;
		pMoby->shadow_plane = 0.0f;
		pMoby->modeBits |= 0x400;
		pMoby->shadow_range = 0.0f;
		pMoby->shadow_index = 0;
	}
	if (pMoby->pClass->metal_cnt) pMoby->metal = 0x18;
	MobySeq *pSeq = pMoby->pClass->seqs[0];
	if (pSeq) {
		pMoby->animSeq = pSeq;
		pMoby->animSeqId = 0;
		pMoby->soundTrigger = pSeq->trigsCnt;
		pMoby->soundDesired = pSeq->sound;
		if (pSeq->frameCnt >= 2) pMoby->modeBits &= ~2;
		MobyClass *pClass = pMoby->pClass;
		if (pClass->seq_cnt == 1 && pClass->seqs[0]->frameCnt < 2) {
			pMoby->animSpeed = 0.0f;
			if (pClass->seqs[0]->sound < 0) pMoby->modeBits |= 0x40;
		}
	}
	if (pMoby->jointCache) AnimEvaluateResolve(pMoby);
	pMoby->modeBits2 |= pMoby->pClass->mode_bits2;
}

GAME_SECTION(DeleteMoby) void DeleteMoby(MobyInstance *pMoby)
{
	pMoby->deathCnt++;
	if (pMoby < MobyInstancePermEnd) {
		pMoby->state = 0xfd;
	} else {
		pMoby->state = 0xfe;
		if (MobyDynamicGroup_IsDynamicGroup(pMoby->group)) MobyDynamicGroup_RemoveMoby(pMoby->group, pMoby);
		if (pMoby->pVar) {
			if ((int)pMoby->pVar >= (int)MobyVars && (int)pMoby->pVar < (int)(MobyVars + MobyVarsBlockCnt * 0x40)) {
				FreeMobyVar(pMoby->pVar);
				pMoby->pVar = 0;
			}
		}
		while (pMoby->pManipulator) DetachManipulator(pMoby, pMoby->pManipulator);
	}
	pMoby->collCnt = worldUpdateTime + 2;
	UpdateMobyGrids(pMoby, 0x80807f7f);
	JointCacheMarkDeleted(pMoby);
	CleanupAnimLayers(pMoby);
}

GAME_SECTION(SetupMobyVars) void *SetupMobyVars(int spawn_cnt, void *heap)
{
	register int *top __asm__("$2") = (int *)heap + spawn_cnt;

	MobyVarListTop = top;
	MobyVarListHead = 0;
	MobyVarListTail = 0;
	MobyVarList = (int *)heap;
	MobyVarListNext = (int *)heap;
	FastMemSet(heap, 0, spawn_cnt * 4);
	return (void *)((unsigned int)MobyVarListTop + 0x3f & 0xffffffc0);
}

GAME_SECTION(MobyPlayDesiredSound) void MobyPlayDesiredSound(MobyInstance *pMoby)
{
	unsigned int b_no_anim_update = 0;
	if (g_gameType != 1 || !GB_IsMobyAHero(pMoby)) {
		if (pMoby->modeBits & 0x40) b_no_anim_update = 1;
	}
	if (sound_IsMobyPlaying(pMoby)) {
		SoundData *channel = sound_GetChannelFromHandle(pMoby->soundChannel);
		if (channel->pMoby == pMoby) {
			if (channel->def_index == pMoby->soundDesired && !b_no_anim_update && !(pMoby->bangles & 0x8000)) return;
			sound_Kill(pMoby->soundChannel);
		}
		pMoby->soundChannel = -1;
	} else {
		if (pMoby->soundDesired == 0xff) return;
		if (b_no_anim_update) return;
		if (pMoby->bangles & 0x8000) return;
		if (pMoby->modeBits2 & 4) return;
		pMoby->soundChannel = sound_MobyPlay(pMoby->soundDesired, 4, pMoby);
	}
}

GAME_SECTION(MobyMayaFrame) float MobyMayaFrame(MobyInstance *pMoby)
{
	short *timestamp_table = (short *)((char *)pMoby->animSeq + 0x20);
	int key = (int)pMoby->animSeqT;
	float t = pMoby->animSeqT - (float)key;
	float step = timestamp_table[key * 2];
	float maya = timestamp_table[key * 2 + 1];
	return maya * 0.0625f + t * step * 0.5f;
}

void SetMobyCollPill(MobyInstance *pMoby, int index, vec4 &pos, float rad, float height) __asm__("SetMobyCollPill");
/* Not byte-exact yet: 58 instruction words differ from retail (register allocation and scheduling only; one instruction shorter). */
GAME_SECTION(SetMobyCollPill) void SetMobyCollPill(MobyInstance *pMoby, int index, vec4 &pos, float rad, float height)
{
	int *collData = pMoby->collData;
	if (index < collData[1] >> 5) {
		s128 m[4];
		s128 v_[1];
		s128 *rm = (s128 *)&pMoby->rMtx;
		s128 r0 = rm[0];
		float msc = pMoby->scale;
		m[0] = r0;
		float *prim = (float *)((char *)collData + index * 32 + 0x10);
		s128 r3;
		MMI_ASM("qmfc2.ni %0, vf0" : "=r"(r3));
		s128 r1 = rm[1];
		register s128 mpos __asm__("vf2") = vecLoad(pMoby->pos.v);
		s128 t0, t1, t2, t3, c0, c1, c2, c3;
		MMI_ASM("pextlw %0, %1, %2" : "=r"(t0) : "r"(r1), "r"(r0));
		m[1] = r1;
		MMI_ASM("pextuw %0, %1, %2" : "=r"(t1) : "r"(r1), "r"(r0));
		float scale = 1024.0f / msc;
		s128 r2 = rm[2];
		register s128 v __asm__("vf1") = vecLoad(pos.v);
		MMI_ASM("pextlw %0, %1, %2" : "=r"(t2) : "r"(r3), "r"(r2));
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(v) : "j"(mpos));
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(c0) : "r"(t2), "r"(t0));
		register s128 row __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(row) : "r"(c0));
		MMI_ASM("pcpyud %0, %1, %2" : "=r"(c1) : "r"(t0), "r"(t2));
		s128 acc;
		VU0_ASM("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(row), "j"(v));
		MMI_ASM("pextuw %0, %1, %2" : "=r"(t3) : "r"(r3), "r"(r2));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(row) : "r"(c1));
		MMI_ASM("pcpyld %0, %1, %2" : "=r"(c2) : "r"(t3), "r"(t1));
		VU0_ASM("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(row), "j"(v));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(row) : "r"(c2));
		m[2] = r2;
		MMI_ASM("pcpyud %0, %1, %2" : "=r"(c3) : "r"(t1), "r"(t3));
		VU0_ASM("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(row), "j"(v));
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(row) : "r"(c3));
		register long zero __asm__("$0");
		register s32 raw __asm__("$5");
		FLOAT_BITS_ORDERED(raw, scale);
		VU0_ASM("vmaddw.xyzw %0, %1, %0w" : "+j"(v) : "j"(row), "j"(acc));
		register long bits __asm__("$3") = raw + zero;
		m[3] = r3;
		float r = rad * scale;
		v_[0] = v;
		float h = height * scale;
		register s128 s __asm__("vf2");
		VU0_ASM("qmtc2.ni %1, %0" : "=j"(s) : "e"(bits));
		m[0] = c0;
		m[1] = c1;
		VU0_ASM("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(s));
		m[2] = c2;
		m[3] = c3;
		*(s128 *)(prim + 4) = v;
		prim[7] = r;
		prim[1] = h;
	}
}

GAME_SECTION(GetMobyBangleStats) void GetMobyBangleStats(MobyInstance *pMoby, int &bangle_bits, int &bangle_cnt)
{
	if (pMoby->pClass->bangles) {
		int res;
		char *pbangles = (char *)pMoby->pClass + pMoby->pClass->bangles * 0x10;
		int bits = *(short *)(pbangles + 2);
		bangle_bits = bits;
		/* MMI_OP (non-volatile): retail schedules the li 0x1e and a store across the plzcw. */
		MMI_OP("plzcw %0, %1" : "=r"(res) : "r"(bits << 1));
		bangle_cnt = 0x1e - res;
	} else {
		bangle_bits = 0;
		bangle_cnt = 0;
	}
}

void FastVectorFromSignedShorts(void *, long) __asm__("FastVectorFromSignedShorts");
void GetMobyBangleVolume(MobyInstance *pMoby, int bangle_index, vec4 &bsphere) __asm__("GetMobyBangleVolume");
/* Not byte-exact yet: 79 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(GetMobyBangleVolume) void GetMobyBangleVolume(MobyInstance *pMoby, int bangle_index, vec4 &bsphere)
{
	volatile s128 tmp[3];
	vec4 v0;
	vec4 v1;
	MobyClass *pClass = pMoby->pClass;
	short *pbangle = (short *)((char *)pClass + pClass->bangles * 16 + (bangle_index * 16 + 0x40));
	FastVectorFromSignedShorts(&v0, *(long *)pbangle);
	FastVectorFromSignedShorts(&v1, *(long *)(pbangle + 4));
	{
		s128 a = v0.v;
		s128 b = v1.v;
		VU0_OP("vmove.w %0, vf0" : "+j"(a));
		VU0_OP("vmove.w %0, vf0" : "+j"(b));
		v0.v = a;
		v1.v = b;
		if (pbangle[3] >= 0) {
			s128 *m = (s128 *)&pMoby->jointCache[pbangle[3]];
			s128 acc = accMulXTokenFree(m[0], a);
			s128 r;
			acc = accMaddYFree(acc, m[1], a);
			acc = accMaddZFree(acc, m[2], a);
			VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[3]), "j"(a), "j"(acc));
			v0.v = r;
			tmp[0] = r;
		}
	}
	if (pbangle[7] >= 0) {
		s128 *m = (s128 *)&pMoby->jointCache[pbangle[7]];
		s128 b = v1.v;
		s128 acc = accMulXTokenFree(m[0], b);
		s128 r;
		acc = accMaddYFree(acc, m[1], b);
		acc = accMaddZFree(acc, m[2], b);
		VU0_OP("vmaddw.xyzw %0, %1, %2w" : "=j"(r) : "j"(m[3]), "j"(b), "j"(acc));
		v1.v = r;
		tmp[0] = r;
	}
	{
		float scale = pMoby->scale * 0.0009765625f;
		register long zero __asm__("$0");
		register s32 raw __asm__("$4");
		raw = floatBits(scale);
		register long bits __asm__("$4") = raw + zero;
		s128 one = vecOneFree();
		s128 a = v0.v;
		s128 b = v1.v;
		s128 s;
		s128 *m = (s128 *)&pMoby->rMtx;
		s128 pos;
		s128 acc, ra, rb, c, half, d, len;
		float w;
		s128 _tmp2, wv;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "r"(bits));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(a) : "j"(s));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(b) : "j"(s));
		v0.v = a;
		v1.v = b;
		acc = accMulXTokenFree(m[0], a);
		acc = accMaddYFree(acc, m[1], a);
		acc = accMaddZFree(acc, m[2], a);
		ra = accAddWFree(a, acc);
		v0.v = ra;
		pos = pMoby->pos.v;
		ra = vecAdd3Free(ra, pos);
		VU0_OP("vmove.xyzw %0, %1" : "=j"(c) : "j"(ra));
		v0.v = ra;
		acc = accMulXTokenFree(m[0], b);
		acc = accMaddYFree(acc, m[1], b);
		acc = accMaddZFree(acc, m[2], b);
		rb = accAddWFree(b, acc);
		v1.v = rb;
		rb = vecAdd3Free(rb, pos);
		c = vecAdd3Free(c, rb);
		half = vecFromBitsFree(0x3f000000);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(c) : "j"(half));
		v1.v = rb;
		bsphere.v = c;
		d = vecSub3Free(c, ra);
		d = vecMul4Free(d, d);
		one = vecSum3Free(one, d);
		qSqrt(one);
		tmp[1] = one;
		len = qWaitRead();
		w = vecXFloat(len);
		tmp[2] = len;
		c = bsphere.v;
		MMI_OP("dsll32 %0, %1, 0" : "=r"(_tmp2) : "r"(w));
		MMI_OP("pcpyld %0, %1, $0" : "=r"(wv) : "r"(_tmp2));
		wv = vecFromBitsFree(wv);
		c = vecCopyWFree(c, wv);
		bsphere.v = c;
	}
}

GAME_SECTION(MobyCornExists) int MobyCornExists(MobyInstance *pMoby, int bangle_index)
{
	if (!pMoby->pClass->corncob) return 0;
	unsigned char *corn_array = (unsigned char *)pMoby->pClass + pMoby->pClass->corncob * 16;
	return corn_array[bangle_index + 1] != 0xff;
}

int GetMobyCornVerts(MobyInstance *pMoby, vec4 &bsphere, vec4 *verts, int bangle_index) __asm__("GetMobyCornVerts");
/* Not byte-exact yet: 22 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(GetMobyCornVerts) int GetMobyCornVerts(MobyInstance *pMoby, vec4 &bsphere, vec4 *verts, int bangle_index)
{
	MobyClass *pClass = pMoby->pClass;
	if (!pClass->corncob) return 0;
	unsigned char *corn_array = (unsigned char *)pClass + pClass->corncob * 16;
	if (corn_array[bangle_index + 1] == 0xff) return 0;
	short *corn_data = (short *)(corn_array + corn_array[bangle_index + 1] * 16);
	float scale = pMoby->scale * 0.0009765625f;
	register long zero __asm__("$0");
	register s32 raw __asm__("$5");
	raw = floatBits(scale);
	register long bits __asm__("$2") = raw + zero;
	register s128 v __asm__("vf2") = *(s128 *)corn_data;
	register s128 s __asm__("vf1");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "e"(bits));
	corn_data += 8;
	VU0_OP("vmulx.xyzw %0, %0, %1x" : "+j"(v) : "j"(s));
	bsphere.v = v;
	s128 *m = (s128 *)&pMoby->rMtx;
	s128 acc = accMulXTokenFree(m[0], v);
	acc = accMaddYFree(acc, m[1], v);
	acc = accMaddZFree(acc, m[2], v);
	register s128 r __asm__("vf1") = accAddWFree(v, acc);
	bsphere.v = r;
	register s128 p __asm__("vf2") = pMoby->pos.v;
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(p));
	bsphere.v = r;
	int vert_cnt = corn_data[3];
	if (verts && vert_cnt > 0) {
		vec4 *pv = verts;
		int iv = vert_cnt;
		do {
			long word = *(long *)corn_data;
			iv--;
			corn_data += 4;
			FastVectorFromSignedShorts(pv, word);
			float vscale = pMoby->scale * 0.0009765625f;
			register s128 vv __asm__("vf1") = pv->v;
			register s32 vraw __asm__("$3");
			vraw = floatBits(vscale);
			register long vbits __asm__("$2") = vraw + zero;
			register s128 vs __asm__("vf2");
			VU0_OP("qmtc2.ni %1, %0" : "=j"(vs) : "e"(vbits));
			VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(vv) : "j"(vs));
			pv->v = vv;
			VU0_OP("vmove.w %0, vf0" : "+j"(vv));
			pv->v = vv;
			pv++;
		} while (iv != 0);
	}
	return vert_cnt;
}

/* The scratchpad prim count at 0x70002000; retail rebuilds the lui at each read. */
static inline int shadowPrimCount()
{
	int n;
	__asm__ volatile("lui %0, 0x7000\n\tlw %0, 0x2000(%0)" : "=r"(n) : : "memory");
	return n;
}
int GetMobyShadowVolumes(MobyInstance *pMoby, vec4 *out_buffer) __asm__("GetMobyShadowVolumes");
GAME_SECTION(GetMobyShadowVolumes) int GetMobyShadowVolumes(MobyInstance *pMoby, vec4 *out_buffer)
{
	vec4 *out = (vec4 *)0x70000000;
	if (out_buffer) out = out_buffer;
	if (pMoby) {
		if (!pMoby->pClass) return 0;
		if (pMoby->pClass->shadow) goto doit;
	}
	return 0;
doit:
	MobyShadowList[0] = (int)pMoby;
	MobyShadowCnt = 1;
	MobyShadowList[1] = 0x1000;
	ShadowBuildPrimList((void *)0x70002000, 0x2000);
	int n = *(int *)0x70002000;
	if (n == 0) return 0;
	{
		short *list = (short *)0x70002030;
		int ip = 0;
		int c;
		if (n > 0) {
			do {
				if (*list == 0) {
					out[0] = *(vec4 *)(list + 8);
					out[1].v = 0;
					list += 0x10;
					out += 2;
				} else if (*list == 1) {
					out[0] = *(vec4 *)(list + 8);
					out[1] = *(vec4 *)(list + 0x10);
					list += 0x18;
					out += 2;
				}
				c = shadowPrimCount();
				ip++;
			} while (ip < c);
		}
	}
	return *(int *)0x70002000;
}

GAME_SECTION(GetMobyShadowVolumesAndJoints) void *GetMobyShadowVolumesAndJoints(MobyInstance *pMoby)
{
	void *out_buffer = (void *)0x70002000;
	if (pMoby) {
		if (!pMoby->pClass) return 0;
		if (pMoby->pClass->shadow) goto doit;
	}
	return 0;
doit:
	MobyShadowList[0] = (int)pMoby;
	MobyShadowCnt = 1;
	MobyShadowList[1] = 0x1000;
	ShadowBuildPrimList((void *)0x70002000, 0x2000);
	if (*(int *)0x70002000 == 0) return 0;
	return out_buffer;
}

GAME_SECTION(AttachManipulator) void AttachManipulator(MobyInstance *pMoby, int animJoint, Manipulator *pManip)
{
	if (pManip->state == 0) {
		register s128 _xy __asm__("$3");
		s128 _zw;
		s128 tmp, sc;

		MMI_OP("lui $6, 0x3f80
	lui $5, 0x3f80
	pextlw %0, $6, $5" : "=r"(_xy) : : "$5", "$6");
		MMI_OP("addiu $8, $0, 0
	lui $7, 0x3f80
	pextlw %0, $8, $7" : "=r"(_zw) : : "$7", "$8");
		tmp = wordsJoinLowFree(_zw, _xy);
		pMoby->animFlags |= 0x80;
		((float *)&pManip->q)[3] = 1.0f;
		sc = pManip->scale.v;
		sc = vecCopyXyzFree(sc, tmp);
		pManip->state = 1;
		pManip->scale.v = sc;
		pManip->animJoint = animJoint;
		if (animJoint < *(int *)pMoby->pClass->anim_joints) {
			char *pAnimJoint = ((char **)pMoby->pClass->anim_joints)[pManip->animJoint + 1];
			pManip->jointId = (unsigned char)pAnimJoint[(unsigned char)pAnimJoint[0] + 4] * 0x40 + 0x70000000;
			pManip->pChain = pMoby->pManipulator;
			pMoby->pManipulator = pManip;
		}
	}
}

GAME_SECTION(DetachManipulator) void DetachManipulator(MobyInstance *pMoby, Manipulator *pManip)
{
	Manipulator *pRun;
	if (!pManip) return;
	if (pMoby->pManipulator == pManip) {
		pMoby->pManipulator = pManip->pChain;
	} else if (pMoby->pManipulator) {
		for (pRun = pMoby->pManipulator; pRun->pChain; pRun = pRun->pChain) {
			if (pRun->pChain == pManip) break;
		}
		if (pRun->pChain == pManip) pRun->pChain = pManip->pChain;
	}
	if (!pMoby->pManipulator) pMoby->animFlags &= 0x7f;
	FastMemSet(pManip, 0, 0x40);
}

mtx4 *GetMobyAnimJointMat(MobyInstance *pMoby, int index) __asm__("GetMobyAnimJointMat");
void GetMobyJointMatrix(MobyInstance *pMoby, int index, mtx4 &mtx) __asm__("GetMobyJointMatrix");
/* Not byte-exact yet: 5 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(GetMobyJointMatrix) void GetMobyJointMatrix(MobyInstance *pMoby, int index, mtx4 &mtx)
{
	float scale = pMoby->scale;
	mtx4 *src;
	scale = scale * 0.0009765625f;
	src = GetMobyAnimJointMat(pMoby, index);
	{
		register long zero __asm__("$0");
		register s128 v0 __asm__("vf2") = src->m_v0.v;
		s128 acc;
		VU0_ASM("vsuba.xyzw ACC, vf0, vf0" : "=j"(acc));
		register s32 raw __asm__("$4");
		raw = floatBits(scale);
		register long bits __asm__("$3") = raw + zero;
		mtx.m_v0.v = v0;
		register mtx3 *pA __asm__("$4") = &pMoby->rMtx;
		__asm__("" : "+r"(pA));
		register s128 sv __asm__("vf5");
		VU0_OP("qmtc2.ni %1, %0" : "=j"(sv) : "e"(bits));
		register s128 v1 __asm__("vf3") = src->m_v1.v;
		mtx.m_v1.v = v1;
		register s128 v2 __asm__("vf4") = src->m_v2.v;
		mtx.m_v2.v = v2;
		register s128 t3 __asm__("vf1") = src->m_v3.v;
		register s128 v3 __asm__("vf8");
		VU0_OP("vmove.xyzw %0, %1" : "=j"(v3) : "j"(t3));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(v3) : "j"(sv));
		mtx.m_v3.v = v3;
		register s128 a0 __asm__("vf6") = pMoby->rMtx.m_v0.v;
		register s128 a1 __asm__("vf7") = pA->m_v1.v;
		register s128 r __asm__("vf1");
		VU0_OP("vmaddax.xyz ACC, %1, %2x" : "+j"(acc) : "j"(a0), "j"(v0));
		register s128 a2 __asm__("vf5") = pA->m_v2.v;
		VU0_OP("vmadday.xyz ACC, %1, %2y" : "+j"(acc) : "j"(a1), "j"(v0));
		VU0_OP("vmaddaz.xyz ACC, %1, %2z" : "+j"(acc) : "j"(a2), "j"(v0));
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(v0), "j"(acc));
		VU0_OP("vsuba.xyzw ACC, vf0, vf0" : "=j"(acc));
		mtx.m_v0.v = r;
		VU0_OP("vmaddax.xyz ACC, %1, %2x" : "+j"(acc) : "j"(a0), "j"(v1));
		VU0_OP("vmadday.xyz ACC, %1, %2y" : "+j"(acc) : "j"(a1), "j"(v1));
		VU0_OP("vmaddaz.xyz ACC, %1, %2z" : "+j"(acc) : "j"(a2), "j"(v1));
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(v1), "j"(acc));
		VU0_OP("vsuba.xyzw ACC, vf0, vf0" : "=j"(acc));
		mtx.m_v1.v = r;
		VU0_OP("vmaddax.xyz ACC, %1, %2x" : "+j"(acc) : "j"(a0), "j"(v2));
		VU0_OP("vmadday.xyz ACC, %1, %2y" : "+j"(acc) : "j"(a1), "j"(v2));
		VU0_OP("vmaddaz.xyz ACC, %1, %2z" : "+j"(acc) : "j"(a2), "j"(v2));
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(v2), "j"(acc));
		VU0_OP("vsuba.xyzw ACC, vf0, vf0" : "=j"(acc));
		mtx.m_v2.v = r;
		VU0_OP("vmaddax.xyz ACC, %1, %2x" : "+j"(acc) : "j"(a0), "j"(v3));
		VU0_OP("vmadday.xyz ACC, %1, %2y" : "+j"(acc) : "j"(a1), "j"(v3));
		VU0_OP("vmaddaz.xyz ACC, %1, %2z" : "+j"(acc) : "j"(a2), "j"(v3));
		VU0_OP("vmaddw.xyzw %0, vf0, %1w" : "=j"(r) : "j"(v3), "j"(acc));
		mtx.m_v3.v = r;
		register s128 p __asm__("vf2") = pMoby->pos.v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(p));
		mtx.m_v3.v = r;
	}
}

void GetMobyJointWorld(MobyInstance *pMoby, int index, vec4 &jpos) __asm__("GetMobyJointWorld");
GAME_SECTION(GetMobyJointWorld) void GetMobyJointWorld(MobyInstance *pMoby, int index, vec4 &jpos)
{
	float scale = pMoby->scale * 0.0009765625f;
	s128 *off = GetMobyAnimJointOffset(pMoby, index);
	register s128 o __asm__("vf2") = *off;
	register int bits __asm__("$3");
	FLOAT_BITS_ORDERED(bits, scale);
	register s128 s __asm__("vf1") = vecFromBitsV0Free(bits);
	VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(o) : "j"(s));
	jpos.v = o;
	s128 *m = (s128 *)&pMoby->rMtx;
	s128 acc = accMulXTokenFree(m[0], o);
	acc = accMaddYFree(acc, m[1], o);
	acc = accMaddZFree(acc, m[2], o);
	register s128 r __asm__("vf1") = accAddWFree(o, acc);
	jpos.v = r;
	register s128 p __asm__("vf2") = pMoby->pos.v;
	VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(p));
	jpos.v = r;
}

JUNK_ASM(func_0046CA08,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

void GetMobyJointLocs(MobyInstance *pMoby, int num_joints, int *joint_list, vec4 *vec_list) __asm__("GetMobyJointLocs");
GAME_SECTION(GetMobyJointLocs) void GetMobyJointLocs(MobyInstance *pMoby, int num_joints, int *joint_list, vec4 *vec_list)
{
	float scale = pMoby->scale * 0.0009765625f;
	int bits = *(int *)&scale;
	for (int i = 0; i < num_joints; i++) {
		s128 *off = GetMobyAnimJointOffset(pMoby, joint_list[i]);
		register s128 o __asm__("vf3") = *off;
		register s128 s __asm__("vf1") = vecFromBitsV0Free(bits);
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(o) : "j"(s));
		vec_list[i].v = o;
		s128 *m = (s128 *)&pMoby->rMtx;
		register s128 a __asm__("vf1") = m[0];
		register s128 c __asm__("vf2") = m[1];
		s128 acc;
		VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc) : "j"(a), "j"(o));
		register s128 d __asm__("vf1") = m[2];
		VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc) : "j"(c), "j"(o));
		VU0_OP("vmaddaz.xyzw ACC, %1, %2z" : "+j"(acc) : "j"(d), "j"(o));
		register s128 r __asm__("vf2") = accAddWFree(o, acc);
		vec_list[i].v = r;
		register s128 p __asm__("vf1") = pMoby->pos.v;
		VU0_OP("vadd.xyz %0, %0, %1" : "+j"(r) : "j"(p));
		vec_list[i].v = r;
	}
}

JUNK_ASM(func_0046CAE0,
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n");

GAME_SECTION(DmaMobyTextures) void DmaMobyTextures()
{
	qword *dmaMarker;
	dmaMarker = vu1_bufPtr++;
	(*MobyVu1Marker)[0] = 0x20000000;
	(*MobyVu1Marker)[1] = (int)vu1_bufPtr;
	(*MobyVu1Marker)[2] = 0;
	(*MobyVu1Marker)[3] = 0;
	GSloc = BuildMobyTextureDma(GSloc);
	VU1_texFlush();
	(*vu1_bufPtr)[0] = 0x20000000;
	(*vu1_bufPtr)[1] = (int)(MobyVu1Marker + 1);
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0;
	vu1_bufPtr++;
	(*dmaMarker)[0] = 0x20000000;
	(*dmaMarker)[1] = (int)vu1_bufPtr;
	(*dmaMarker)[2] = 0;
	(*dmaMarker)[3] = 0;
}

GAME_SECTION(PatchMobyGifs) void PatchMobyGifs()
{
	int *pClass;
	for (pClass = MobyClassRectify; *pClass >= 0; pClass++) {
		unsigned char *gifUsage = *(unsigned char **)(MobyClasses[*pClass] + 0x20);
		for (;; gifUsage += 0x10) {
			unsigned int *pGif = (unsigned int *)(*(int *)(gifUsage + 0xc) & 0x7fffffff);
			unsigned char *pTex = gifUsage;
			while (*pTex != 0xff) {
				short *pLocs = &MobyGsLocStash[*pTex * 2];
				if (pLocs[0]) pGif[0xc] = (pGif[0xc] & 0xffffc000) | pLocs[0];
				if (pLocs[1]) pGif[0x10] = (pGif[0x10] & 0xffffc000) | pLocs[1];
				pTex++;
				pGif += 0x10;
			}
			if (*(int *)(gifUsage + 0xc) < 0) break;
		}
	}
}

JUNK_ASM(func_0046CCB0,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

GAME_SECTION(ProcessMobyShadows) void ProcessMobyShadows()
{
	M9732_Interface_t *pInterface;
	qword *dmaMarker;
	int bClearStencil;
	int active;
	pInterface = (M9732_Interface_t *)MobyGetInterface(0x2604, 0, sizeof(M9732_Interface_t));
	active = pInterface ? pInterface->IsHillHighlightOnScreen() : 0;
	if (MobyShadowCnt == 0 && active == 0) {
		(*((qword *)MobyShadowMarker))[0] = 0x10000000;
		(*((qword *)MobyShadowMarker))[1] = 0;
		(*((qword *)MobyShadowMarker))[2] = 0;
		(*((qword *)MobyShadowMarker))[3] = 0;
	} else {
		bClearStencil = 1;
		dmaMarker = vu1_bufPtr++;
		(*((qword *)MobyShadowMarker))[0] = 0x20000000;
		(*((qword *)MobyShadowMarker))[1] = (int)vu1_bufPtr;
		(*((qword *)MobyShadowMarker))[2] = 0;
		(*((qword *)MobyShadowMarker))[3] = 0;
		if (active && pInterface->BuildHillHighlightPrimList(ShadowScratchPad, ShadowScratchPadSize)) {
			bClearStencil = 0;
			int iShadowColor = pInterface->GetHillHighlightColor();
			int iShadowAlpha = pInterface->GetHillHighlightAlpha();
			DrawShadow(ShadowScratchPad, iShadowColor, iShadowAlpha, 1, 1);
		}
		if (MobyShadowCnt) {
			ShadowBuildPrimList(ShadowScratchPad, ShadowScratchPadSize);
			DrawShadow(ShadowScratchPad, 0, 0x20, bClearStencil, 0);
		}
		(*vu1_bufPtr)[0] = 0x20000000;
		(*vu1_bufPtr)[1] = (int)(((qword *)MobyShadowMarker) + 1);
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = 0;
		vu1_bufPtr++;
		(*dmaMarker)[0] = 0x20000000;
		(*dmaMarker)[1] = (int)vu1_bufPtr;
		(*dmaMarker)[2] = 0;
		(*dmaMarker)[3] = 0;
	}
}

extern char D_3D82F0[] __asm__("D_3D82F0");
extern char Gif_Tex_Flush[] __asm__("Gif_Tex_Flush");

/* Not byte-exact yet: 125 instruction words differ from retail (retail keeps 0x20000000 live across the copy call with a 128-bit spill, frame 0x60 vs 0x50). */
GAME_SECTION(ProcessMobyTeamTexs) void ProcessMobyTeamTexs()
{
	qword *dmaMarker;
	int *plist;
	qword *vu_addr;
	moby *pmoby;
	int team_tex_id, tex_cnt, pal_cnt;
	short *pal_refs;
	char *tex;
	int itex;
	plist = (int *)MobyTeamTexList;
	if ((char *)plist == MobyTeamTexPtr) return;
	dmaMarker = vu1_bufPtr++;
	if (plist >= (int *)MobyTeamTexPtr) goto done;
outer:
	{
		vu_addr = (qword *)plist[0];
		pmoby = (moby *)((unsigned int)plist[1] & 0xfffffff0);
		team_tex_id = plist[1] & 0xf;
		(*vu_addr)[0] = 0x20000000;
		(*vu_addr)[3] = 0x11000000;
		(*vu_addr)[1] = (int)vu1_bufPtr;
		tex_cnt = pmoby->pClass->team_texs >> 4;
		pal_cnt = pmoby->pClass->team_texs & 0xf;
		pal_refs = (short *)((char *)pmoby->pClass->gif_usage - pal_cnt * tex_cnt * 0x400 - 0x10);
		tex = (char *)pal_refs + team_tex_id * 0x400 + 0x10;
		for (itex = tex_cnt; itex != 0; itex--) {
			short ref = *pal_refs++;
			FastMemCopy16(vu1_bufPtr, D_3D82F0, 0x70);
			*(short *)&vu1_bufPtr[2][1] = ref;
			vu1_bufPtr[6][1] = (int)tex;
			tex += pal_cnt * 0x400;
			vu1_bufPtr += 7;
		}
		(*vu1_bufPtr)[0] = 0x30000003;
		(*vu1_bufPtr)[1] = (int)Gif_Tex_Flush;
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = 0x50000003;
		vu1_bufPtr++;
		(*vu1_bufPtr)[0] = 0x20000000;
		(*vu1_bufPtr)[1] = (int)(vu_addr + 1);
		(*vu1_bufPtr)[2] = 0;
		(*vu1_bufPtr)[3] = 0;
		vu1_bufPtr++;
	}
	plist += 2;
	if (plist < (int *)MobyTeamTexPtr) goto outer;
done:
	(*dmaMarker)[0] = 0x20000000;
	(*dmaMarker)[3] = 0;
	(*dmaMarker)[1] = (int)vu1_bufPtr;
	(*dmaMarker)[2] = 0;
}

GAME_SECTION(ProcessMobyAnimData) void ProcessMobyAnimData()
{
	FlushCache(0);
	FastMemCopy16((void *)0x70003800, MobyAnimMicrocode, 0x800);
	MobyAnimProc(EngScratchPad, SkinVertexCache);
}

GAME_SECTION(InitMobyClassDists) void InitMobyClassDists()
{
	FastMemSet((void *)0x70003a00, 0x40000000, 0x3c0);
}

GAME_SECTION(StashMobyClassDists) void StashMobyClassDists()
{
	FastMemCopy16(g_MobyClassDistsStash, (void *)0x70003a00, 0x3c0);
}

GAME_SECTION(RestoreMobyClassDists) void RestoreMobyClassDists()
{
	FastMemCopy16((void *)0x70003a00, g_MobyClassDistsStash, 0x3c0);
}

/* Not byte-exact yet: 31 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(DrawMobysSetup) void DrawMobysSetup()
{
	int use;
	int max;
	qword *next;
	VU1_addDataRef(vis_mpg, vis_mpg_size);
	active_vu1_mpg = 6;
	VU0_loadMicroProgram(moby_mpg);
	ZAddGSRegister(&FXReg, 0x47, 0x5360b, 0);
	next = vu1_bufPtr;
	MobyVu1Marker = next;
	next++;
	use = (int)next - (int)vu1_DmaBuffers[vu1_bufId];
	max = vu1_maxUseBeforeMobys;
	if (max < use) max = use;
	MobyAnimPtr = EngScratchPad;
	vu1_useBeforeMobys = use;
	vu1_bufLimit = (qword *)((char *)SkinVertexCache - 0x8000);
	GSloc = GSbase;
	MobyTeamTexPtr = MobyTeamTexList;
	vu1_bufPtr = next;
	MobyShadowMarker = 0;
	vu1_maxUseBeforeMobys = max;
}

GAME_SECTION(DrawMobyList) void DrawMobyList(MobyInstance *pMoby, int moby_cnt, int flags)
{
	VU0_loadMicroProgram(_dma_7);
	VU1_addGSregister(0x47, 0x5360b, 0);
	FlushCache(0);
	RestoreMobyClassDists();
	MobyAnimPtr = MobyProc(pMoby, MobyAnimPtr, moby_cnt, flags);
	StashMobyClassDists();
	MobyAnimPtr = (char *)MobyAnimPtr - 0x10;
}

GAME_SECTION(DrawMobysCleanup) void DrawMobysCleanup()
{
	DmaMobyTextures();
	ProcessMobyAnimData();
	if (MobyShadowMarker) ProcessMobyShadows();
	if (MobyTeamTexList < MobyTeamTexPtr) ProcessMobyTeamTexs();
}

GAME_SECTION(DrawMobys) void DrawMobys()
{
	int flags;
	DrawMobysSetup();
	VU0_loadMicroProgram(_dma_7);
	InitMobyClassDists();
	flags = 1;
	if (MobySplitScreen) {
		MobySplitScreen = 0;
		flags = 3;
	}
	MobyAnimPtr = MobyProc(MobyInstances, MobyAnimPtr, -1, flags);
	DrawMobysCleanup();
}

GAME_SECTION(MobyGetInterface) void *MobyGetInterface(int iMobyOClass, int iExpectedInterfaceSize)
{
	return MobyGetInterface(iMobyOClass, 0, iExpectedInterfaceSize);
}

GAME_SECTION(MobyGetInterface___dupe2) void *MobyGetInterface(int oClass, int id, int param)
{
	long args[2];
	mobyfuncs *funcs = GetMobyFunctions(oClass);
	if (funcs && funcs->getMobyInterface) {
		return funcs->getMobyInterface(oClass, id, args);
	}
	return 0;
}

JUNK_ASM(func_0046D488,
	"\taddiu $2, $0, 0xff\n"
	"\tnop\n"
	"\tsw $0, 0x0($3)\n"
	"\tnop\n");

GAME_SECTION(MobyDynamicGroup_RemoveMoby) int MobyDynamicGroup_RemoveMoby(int iGroup, moby *pRemoveMoby)
{
	int iMemberIndex;
	short *pDynamicGroup;
	if (!MobyGroupData[iGroup]) return 0;
	pDynamicGroup = MobyGroupDynamicDataChunk[iGroup - MobyGroupFirstDynamic];
	for (iMemberIndex = 0; iMemberIndex < 24; iMemberIndex++) {
		if ((pDynamicGroup[iMemberIndex] & 0x7fff) == pRemoveMoby - MobyInstances) {
			pRemoveMoby->group = 0xff;
			if (pDynamicGroup[iMemberIndex] & 0x8000) {
				if (iMemberIndex == 0) MobyGroupData[iGroup] = 0;
				else pDynamicGroup[iMemberIndex - 1] |= 0x8000;
			} else {
				for (; iMemberIndex < 23; iMemberIndex++) {
					pDynamicGroup[iMemberIndex] = pDynamicGroup[iMemberIndex + 1];
				}
			}
			return 1;
		}
	}
	return 0;
}

JUNK_ASM(func_0046D588,
	"\taddiu $2, $0, 0x1\n"
	"\tnop\n");

GAME_SECTION(MobyDynamicGroup_IsDynamicGroup) int MobyDynamicGroup_IsDynamicGroup(int iGroup)
{
	if (iGroup == 0xff) return 0;
	return !(iGroup < MobyGroupFirstDynamic);
}

JUNK_ASM(func_0046D5B0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(CollSphereFail) void CollSphereFail(void *pSkip_)
{
}

GAME_SECTION(CountMobyGridUsage) void CountMobyGridUsage()
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"	lui $3, %%hi(MobyInstances)\n"
		"	lw $3, %%lo(MobyInstances)($3)\n"
		"	lui $2, %%hi(MobyInstanceEnd)\n"
		"	lw $2, %%lo(MobyInstanceEnd)($2)\n"
		"	beq $3, $2, .L0046d5f8\n"
		"	daddu $4, $2, $0\n"
		"	lw $2, 0x24($3)\n"
		"	nop\n"
		".L0046d5e0:\n"
		"	addiu $3, $3, 0x100\n"
		"	nop\n"
		"	nop\n"
		"	nop\n"
		"	bnel $3, $4, .L0046d5e0\n"
		"	lw $2, 0x24($3)\n"
		".L0046d5f8:\n"
		"	jr $31\n"
		"	nop\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(CountMobyGridUsage) : : : "memory");
}

GAME_SECTION(ValidateMobyGrids) void ValidateMobyGrids()
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"	lui $2, %%hi(MobyGrids)\n"
		"	daddu $3, $0, $0\n"
		"	addiu $8, $2, %%lo(MobyGrids)\n"
		"	sll $2, $3, 2\n"
		".L0046d610:\n"
		"	addiu $7, $3, 0x1\n"
		"	addu $2, $2, $8\n"
		"	lw $3, 0x0($2)\n"
		"	beqz $3, .L0046d650\n"
		"	sra $3, $3, 16\n"
		"	andi $3, $3, 0xff\n"
		"	beql $3, $0, .L0046d654\n"
		"	daddu $3, $7, $0\n"
		"	daddu $4, $3, $0\n"
		"	addiu $4, $4, -0x1\n"
		".L0046d638:\n"
		"	nop\n"
		"	nop\n"
		"	nop\n"
		"	nop\n"
		"	bnel $4, $0, .L0046d638\n"
		"	addiu $4, $4, -0x1\n"
		".L0046d650:\n"
		"	daddu $3, $7, $0\n"
		".L0046d654:\n"
		"	slti $2, $3, 0x1000\n"
		"	bnez $2, .L0046d610\n"
		"	sll $2, $3, 2\n"
		"	jr $31\n"
		"	nop\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(ValidateMobyGrids) : : : "memory");
}

GAME_SECTION(Moby2dReset) void Moby2dReset()
{
	int id;
	g_Moby2dCon.active = 0;
	for (id = 0; id < 8; id++) {
		Moby2dDelete(id);
	}
}

GAME_SECTION(Moby2dSetWindow) void Moby2dSetWindow(int left, int right, int top, int bottom)
{
	int center_x = (left + right) >> 1;
	int center_y = (top + bottom) >> 1;
	g_Moby2dCon.screen_ofs_x = (center_x - (Scrn.size_x >> 1)) * 0x10;
	g_Moby2dCon.screen_ofs_y = (center_y - (Scrn.size_y >> 1)) * 0x10;
	g_Moby2dCon.scissor_l = left;
	g_Moby2dCon.scissor_r = right;
	g_Moby2dCon.scissor_t = top;
	g_Moby2dCon.scissor_b = bottom;
}

moby *Moby2dCreate(int id, int oClass, vec4 &pos) __asm__("Moby2dCreate");
GAME_SECTION(Moby2dCreate) moby *Moby2dCreate(int id, int oClass, vec4 &pos)
{
	moby *pMoby;
	moby **ppSlot;
	vec4 p;
	VU0_loadMicroProgram(_dma_1);
	g_Moby2dCon.active = 1;
	ppSlot = &g_Moby2dCon.mobys[id];
	if (*ppSlot) return *ppSlot;
	pMoby = CreateMoby(oClass, 0);
	if (pMoby) {
		*ppSlot = pMoby;
		SetMobyLights(pMoby, 0x202020, 0xe, 0xe, 0);
		pMoby->drawDist = 0x40;
		pMoby->modeBits = 0x10;
		p = pos;
		pMoby->collData = 0;
		pMoby->pos = p;
		PostUpdateMoby(pMoby);
	}
	return pMoby;
}

GAME_SECTION(Moby2dDelete) void Moby2dDelete(int id)
{
	if (g_Moby2dCon.mobys[id]) {
		DeleteMoby(g_Moby2dCon.mobys[id]);
		g_Moby2dCon.mobys[id] = 0;
	}
}

GAME_SECTION(Moby2dGetPtr) moby *Moby2dGetPtr(int id)
{
	VU0_loadMicroProgram(_dma_1);
	return g_Moby2dCon.mobys[id];
}

typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));
extern vec4 scene_monitor_light_color_a __asm__("scene_monitor_light_color_a");
extern vec4 scene_monitor_light_color_b __asm__("scene_monitor_light_color_b");
extern vec4 scene_monitor_light_dir_a __asm__("scene_monitor_light_dir_a");
extern vec4 scene_monitor_light_dir_b __asm__("scene_monitor_light_dir_b");
extern unsigned int gs_regs_xy_offset[12] __asm__("gs_regs_xy_offset");
extern unsigned char OcclVisibility[0x80] __asm__("OcclVisibility");
struct Moby2dCamera {
	/* 0x00 */ vec4 pos;
	/* 0x10 */ vec4 rot;
	/* 0x20 */ float uMtx[4][4];
};
extern Moby2dCamera Camera __asm__("Camera");
void sceVu0UnitMatrix(sceVu0FMATRIX m) __asm__("sceVu0UnitMatrix");
void sceVu0RotMatrixX(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rx) __asm__("sceVu0RotMatrixX");
void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry) __asm__("sceVu0RotMatrixY");
void sceVu0RotMatrixZ(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float rz) __asm__("sceVu0RotMatrixZ");
void ComposeCameraMatrix() __asm__("ComposeCameraMatrix");
void VU1_setScissor(int, int, int, int) __asm__("VU1_setScissor");
void Moby2dDraw() __asm__("Moby2dDraw");
/* Not byte-exact yet: 12 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Moby2dDraw) void Moby2dDraw()
{
	sceVu0FMATRIX cMtx;
	register s128 zero __asm__("$0");
	int id;

	if (g_Moby2dCon.active) {
		OcclVisibility[0x7f] |= 0x80;
		sceVu0UnitMatrix(cMtx);
		sceVu0RotMatrixX(cMtx, cMtx, 0.0f);
		sceVu0RotMatrixY(cMtx, cMtx, 0.0f);
		sceVu0RotMatrixZ(cMtx, cMtx, -3.1415927f);
		FastMemCopy16(Camera.uMtx, cMtx, 0x40);
		Camera.pos.v = zero;
		ComposeCameraMatrix();
		DirLights[0xe].color_a = scene_monitor_light_color_a;
		DirLights[0xe].color_b = scene_monitor_light_color_b;
		DirLights[0xe].dir_a = scene_monitor_light_dir_a;
		DirLights[0xe].dir_b = scene_monitor_light_dir_b;
		DrawMobysSetup();
		InitMobyClassDists();
		StashMobyClassDists();
		gs_regs_xy_offset[8] = Scrn.ofs_x - g_Moby2dCon.screen_ofs_x;
		gs_regs_xy_offset[9] = Scrn.ofs_y - g_Moby2dCon.screen_ofs_y;
		FastMemCopy16(vu1_bufPtr, gs_regs_xy_offset, 0x30);
		vu1_bufPtr += 3;
		VU1_setScissor(g_Moby2dCon.scissor_l, g_Moby2dCon.scissor_r, g_Moby2dCon.scissor_t, g_Moby2dCon.scissor_b);
		for (id = 0; id < 8; id++) {
			if (g_Moby2dCon.mobys[id]) DrawMobyList((MobyInstance *)g_Moby2dCon.mobys[id], 1, 0);
		}
		gs_regs_xy_offset[8] = Scrn.ofs_x;
		gs_regs_xy_offset[9] = Scrn.ofs_y;
		FastMemCopy16(vu1_bufPtr, gs_regs_xy_offset, 0x30);
		vu1_bufPtr += 3;
		VU1_setScissor(0, Scrn.size_x - 1, 0, Scrn.size_y - 1);
		RestoreMobyClassDists();
		DrawMobysCleanup();
	}
}

GAME_SECTION(SetMobyLightDefault) void SetMobyLightDefault(moby *pMoby_)
{
	if (g_pLightCuboids == 0) {
		pMoby_->lights = 0x40404000000000UL;
	} else {
		char *pCuboid = (char *)g_pLightCuboids + *g_pLightCuboids;
		unsigned char light = *(unsigned char *)(pCuboid + 0x4a);
		SetMobyLights(pMoby_, *(int *)(pCuboid + 0x40), light, light, 0);
	}
}
