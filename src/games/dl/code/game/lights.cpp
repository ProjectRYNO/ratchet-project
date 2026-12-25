#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "mathfunc_inline.h"
#include "mobyupd.h"
#include "lights.h"
#include "tiefunc.h"
#include "tfragfunc.h"
#include "globals.h"
#include "path.h"

/* lights */
extern PointLight PointLights[] __asm__("PointLights");
extern PL_Data PointLightData[] __asm__("PointLightData");
extern short PointLightLists[8][0x200] __asm__("PointLightLists");
void FastMemZero16(void *, int) __asm__("FastMemZero16");
void DetachPointLight(int index) __asm__("DetachPointLight");
void DeletePointLight(int index) __asm__("DeletePointLight");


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
int TieDetachPointLight(short *, short *, int) __asm__("TieDetachPointLight");
int ShrubDetachPointLight(short *, short *, int) __asm__("ShrubDetachPointLight");
void TfragDetachPointLight(short *, short *, int) __asm__("TfragDetachPointLight");
/* path */
int StepPathNode(Path *pPath, int curNode, int step, int wrap) __asm__("StepPathNode");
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

static inline s128 cplVec4Set(float x_, float y_, float z_, float w_)
{
	int _tmp1 = floatBits(x_);
	int _tmp2 = floatBits(y_);
	int _tmp3 = floatBits(z_);
	int _tmp4 = floatBits(w_);
	s128 _xy = wordsMergeLowNewFree(_tmp2, _tmp1);
	s128 _zw = wordsMergeLowNewFree(_tmp4, _tmp3);
	return wordsJoinLowFree(_zw, _xy);
}
static inline s128 cplVecW(float w_)
{
	int _tmp1 = floatBits(w_);
	long _tmp2 = (long)_tmp1 << 32;
	s128 v;
	MMI_OP("pcpyld %0, %1, $0" : "=r"(v) : "r"(_tmp2));
	return v;
}
int CreatePointLight(vec4 &pos, float radius, float backlight, float r, float g, float b) __asm__("CreatePointLight");
/* Not byte-exact yet: 21 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(CreatePointLight) int CreatePointLight(vec4 &pos, float radius, float backlight, float r, float g, float b)
{
	int index;
	if (*gNumLocalHeroes < 2) {
		index = 0;
		while (index < 8 && PointLightData[index].state)
			index++;
		if (index != 8) {
			PointLight *plight = &PointLights[index];
			PL_Data *pdata = &PointLightData[index];
			s128 p = vecCopyWFree(pos.v, vecFromBitsFree(cplVecW(radius)));
			plight->color.v = cplVec4Set(r, g, b, backlight);
			plight->pos.v = p;
			FastMemZero16(pdata, 0x30);
			pdata->state = 1;
			pdata->list = PointLightLists[index];
			return index;
		}
	}
	return -1;
}

GAME_SECTION(DeletePointLight) void DeletePointLight(int index)
{
	if ((unsigned int)index < 8) {
		DetachPointLight(index);
		FastMemZero16(&PointLights[index], 0x20);
		FastMemZero16(&PointLightData[index], 0x30);
	}
}

JUNK_ASM(func_004612A8,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

/* TieInstances and gNumLocalHeroes read through a cast: retail reloads them after each store */
extern int TieInstancesInt __asm__("TieInstances");
extern int gNumLocalHeroesInt __asm__("gNumLocalHeroes");
GAME_SECTION(DetachPointLight) void DetachPointLight(int index)
{
	PL_Data *pdata = &PointLightData[index];
	short *plist;
	int ip;
	if (!pdata->list) return;
	TieDetachPointLight(pdata->list + pdata->tie_offset, pdata->list + pdata->tie_offset + pdata->tie_count, index);
	if (**(int **)&gNumLocalHeroesInt > 1) {
		for (ip = 1; ip < **(int **)&gNumLocalHeroesInt; ip++) {
			TieInstance *ss_instances = SS_TieInstances[ip];
			short *tie_list = pdata->list + pdata->tie_offset;
			int it;
			for (it = 0; it < pdata->tie_count; it++) {
				int tie_index = *tie_list++;
				ss_instances[tie_index].point_lights = (*(TieInstance **)&TieInstancesInt)[tie_index].point_lights;
			}
		}
	}
	plist = pdata->list;
	plist += pdata->shrub_offset;
	pdata->tie_offset = 0;
	pdata->tie_count = 0;
	ShrubDetachPointLight(plist, plist + pdata->shrub_count, index);
	plist = pdata->list;
	plist += pdata->tfrag_offset;
	pdata->shrub_offset = 0;
	pdata->shrub_count = 0;
	TfragDetachPointLight(plist, plist + pdata->tfrag_count, index);
	pdata->tfrag_offset = 0;
	pdata->tfrag_count = 0;
}
