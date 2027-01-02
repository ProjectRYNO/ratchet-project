// GAME_EXTRA_FLAGS: -ffast-math
#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "mobyupd.h"
#include "lights.h"
#include "tiefunc.h"
#include "tfragfunc.h"
#include "draw.h"
#include "globals.h"
#include "path.h"
#include "mathfunc_inline.h"
#include "camera.h"

/* tfragfunc */
extern TfragPatch TfragGifRectify[] __asm__("TfragGifRectify");
extern short TfragGsLocStash[][2] __asm__("TfragGsLocStash");
void PatchTfragGifs() __asm__("PatchTfragGifs");
extern qword *vu1_bufPtr __asm__("vu1_bufPtr");
extern qword *TfragVu1Marker __asm__("TfragVu1Marker");
extern int TfragGsMax __asm__("TfragGsMax");
extern int GSloc __asm__("GSloc");
void ComputeTfragTextureUsage() __asm__("ComputeTfragTextureUsage");
int BuildTfragTextureDma(int) __asm__("BuildTfragTextureDma");
void VU1_texFlush() __asm__("VU1_texFlush");
void DmaTfragTextures() __asm__("DmaTfragTextures");


/* tfragfunc: SetTfragDists, SetTfragDistsByFOV */
extern ViewContext VC __asm__("VC");
extern int TfragIntDists[3] __asm__("TfragIntDists");
extern float tfrag_setup_consts[] __asm__("D_3DA170");
void FastMemZero16(void *, int) __asm__("FastMemZero16");
void SetTfragDistsByFOV(int reset) __asm__("SetTfragDistsByFOV");

;

/* mobyupd */
extern mobyVtblEntry mobyupdate_vtbl[] __asm__("D_003F0E80");
extern mobyfuncs empty_moby_funcs __asm__("D_3D8C70");
extern mobyfuncs default_moby_funcs[] __asm__("D_3F0E8C");
extern short MobyClassRef[] __asm__("MobyClassRef");
extern unsigned char MobyClassLookup[] __asm__("MobyClassLookup");
extern unsigned char MobyClassFuncsIndex[] __asm__("MobyClassFuncsIndex");
extern unsigned char MobyClassNullFuncsIndex[] __asm__("MobyClassNullFuncsIndex");
mobyfuncs *GetMobyFunctions(int oClass) __asm__("GetMobyFunctions___dupe2");
/* tiefunc */
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern char TieCacheListBuf[] __asm__("TieCacheListBuf");
extern TieInstance *TieInstances __asm__("TieInstances");
extern TieInstance *TieInstanceEnd __asm__("TieInstanceEnd");
extern void *TieCache __asm__("TieCache");
extern char *TieCacheList __asm__("TieCacheList");
extern int TieCacheListHead __asm__("TieCacheListHead");
extern int TieCacheListTail __asm__("TieCacheListTail");
extern int TieCacheListTop __asm__("TieCacheListTop");
extern TieInstance *SS_TieInstances[4] __asm__("SS_TieInstances");
extern TieInstance *SS_TieInstanceEnd[4] __asm__("SS_TieInstanceEnd");
extern int SS_TieCacheListHead[4] __asm__("SS_TieCacheListHead");
extern int SS_TieCacheListTail[4] __asm__("SS_TieCacheListTail");
extern int SS_TieCacheListTop[4] __asm__("SS_TieCacheListTop");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
void ResetTieLightingCache() __asm__("ResetTieLightingCache");
/* lights */
extern PointLight PointLights[] __asm__("PointLights");
extern PL_Data PointLightData[] __asm__("PointLightData");
void TieDetachPointLight(short *, short *, int) __asm__("TieDetachPointLight");
void ShrubDetachPointLight(short *, short *, int) __asm__("ShrubDetachPointLight");
void TfragDetachPointLight(short *, short *, int) __asm__("TfragDetachPointLight");
void DetachPointLight(int index) __asm__("DetachPointLight");
void DeletePointLight(int index) __asm__("DeletePointLight");
/* path */
int StepPathNode(Path *pPath, int curNode, int step, int wrap) __asm__("StepPathNode");

;

GAME_SECTION(SetTfragDists) void SetTfragDists()
{
	float dist_0;
	float dist_1;
	float dist_2;
	float den_0;
	float den_1;
	float b_0;
	float b_1;
	float *pf;
	dist_0 = TfragDists[0] * VC.fogMult;
	dist_1 = TfragDists[1] * VC.fogMult;
	dist_2 = TfragDists[2] * VC.fogMult;
	den_0 = 1.0f / (dist_0 - dist_1);
	den_1 = 1.0f / (dist_1 - dist_2);
	TfragIntDists[0] = (int)(TfragDists[0] * 1024.0f);
	TfragIntDists[1] = (int)(TfragDists[1] * 1024.0f);
	TfragIntDists[2] = (int)(TfragDists[2] * 1024.0f);
	b_0 = dist_0 * den_0;
	b_1 = dist_1 * den_1;
	pf = tfrag_setup_consts;
	FastMemZero16(pf, 0x40);
	pf[0] = den_0 * 0.5f;
	pf[1] = -den_0;
	pf[8] = dist_1 * den_0 * -0.5f;
	pf[9] = b_0;
	pf[3] = dist_0;
	pf[4] = den_1 * 0.5f;
	pf[5] = -den_1;
	pf[12] = dist_2 * den_1 * -0.5f;
	pf[13] = b_1;
	pf[7] = dist_1;
}

GAME_SECTION(SetTfragDistsByFOV) void SetTfragDistsByFOV(int reset)
{
	float fov_scale = 0.62f / VC.xratio;
	fov_scale = fov_scale > 1.0f ? fov_scale : 1.0f;
	fov_scale = fov_scale < 4.0f ? fov_scale : 4.0f;
	if (reset) fov_scale = 1.0f;
	float d1 = TfragRadius * 4.0f; float d0 = TfragRadius * 6.0f; float d2 = TfragRadius + TfragRadius; TfragDists[1] = d1 * fov_scale; TfragDists[0] = d0 * fov_scale; TfragDists[2] = d2 * fov_scale;
	SetTfragDists();
}

GAME_SECTION(DmaTfragTextures) void DmaTfragTextures()
{
	qword *dma_marker = vu1_bufPtr;
	int gs_mem;
	vu1_bufPtr = vu1_bufPtr + 1;
	(*TfragVu1Marker)[0] = 0x20000000;
	(*TfragVu1Marker)[1] = (int)vu1_bufPtr;
	(*TfragVu1Marker)[2] = 0;
	(*TfragVu1Marker)[3] = 0;
	ComputeTfragTextureUsage();
	gs_mem = BuildTfragTextureDma(GSloc);
	VU1_texFlush();
	if (TfragGsMax < gs_mem) TfragGsMax = gs_mem;
	(*vu1_bufPtr)[0] = 0x20000000;
	(*vu1_bufPtr)[1] = (int)(TfragVu1Marker + 1);
	(*vu1_bufPtr)[2] = 0;
	(*vu1_bufPtr)[3] = 0;
	vu1_bufPtr = vu1_bufPtr + 1;
	(*dma_marker)[0] = 0x20000000;
	{
		qword *end = vu1_bufPtr;
		(*dma_marker)[2] = 0;
		(*dma_marker)[1] = (int)end;
	}
	(*dma_marker)[3] = 0;
}

GAME_SECTION(PatchTfragGifs) void PatchTfragGifs()
{
	TfragPatch *p = TfragGifRectify;
	while (p->ptr) {
		int cnt = p->count;
		TfragPatch *next = p + 1;
		int *tex = p->ptr;
		if (cnt > 0) {
			int i = cnt;
			do {
				short *plocs = TfragGsLocStash[((unsigned char *)tex)[0x23]];
				if (plocs[0]) tex[0] = (tex[0] & 0xffffc000) | plocs[0];
				if (plocs[1]) tex[12] = (tex[12] & 0xffffc000) | plocs[1];
				i--;
				tex += 0x14;
			} while (i != 0);
		}
		p = next;
	}
}

extern CAMERA CameraState __asm__("D_229A80");
extern int GSbase __asm__("GSbase");
void TfragProc() __asm__("TfragProc");
void PreserveRegs() __asm__("PreserveRegs");
void RestoreRegs() __asm__("RestoreRegs");
void FastFromSpr(void *, int, int) __asm__("FastFromSpr");
void VU1_addDataDirect(int, void *, int) __asm__("VU1_addDataDirect");
extern char LightTfragsData[] __asm__("LightTfragsData");
void DrawTfrag() __asm__("DrawTfrag");

/* DrawTfrag is built from bootPartDrawTfrag.c. */
