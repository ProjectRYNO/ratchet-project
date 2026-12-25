#include "common.h"
#include "game_section.h"
#include "mobyutil.h"
#include "draw.h"
#include "wad.h"
#include "gameglobals.h"
#include "globals.h"
#include "hud.h"
#include "mobyfunc.h"
#include "fs.h"
#include "iopload.h"
#include "skyfunc.h"
#include "loaders.h"
#include "mobyanim_c.h"
#include "guber/Hero.h"
#include "snow_c.h"
#include "tfragfunc.h"
#include "sound.h"


struct MobyClass;
extern ArmorLoadDef ArmorLoad __asm__("ArmorLoad");
extern SceneDef Scene __asm__("Scene");
extern MemSlotsUpper MemSlotsUpperView __asm__("D_0023AB10");
extern int vu1_bufSize __asm__("vu1_bufSize");
struct LevelBankEntry {
	/* 0x00 */ int offset;
	/* 0x04 */ int size;
};
struct LevelDataHeader {
	/* 0x00 */ int unk00[8];
	/* 0x20 */ LevelBankEntry banks[1];
};
extern hudGlobals Hud __asm__("Hud");
void LoadArmor(int, int) __asm__("LoadArmor");
void RemapArmor(MobyClass *, MobyClass *) __asm__("RemapArmor");
void PopMobyStack() __asm__("PopMobyStack");
void ParseNpcChunk() __asm__("ParseNpcChunk");
int FastDecompress(char *, char *) __asm__("FastDecompress");
bool IsSceneLevel() __asm__("IsSceneLevel");
void ResetGadgetBank() __asm__("ResetGadgetBank");
void SwitchMobyToCoOpArmor(MobyInstance *) __asm__("SwitchMobyToCoOpArmor");
void SwitchArmor(int) __asm__("SwitchArmor");
void SwitchArmor2(int) __asm__("SwitchArmor2");
void UnloadNpcMobys() __asm__("UnloadNpcMobys");
void ParseSpaceSceneChunk(int) __asm__("ParseSpaceSceneChunk");
void LoadCompressedHudBank(int, char *) __asm__("LoadCompressedHudBank");

struct WadLoc {
	/* 0x0 */ int offset;
	/* 0x4 */ int length;
};
extern wadinfo g_wad __asm__("D_001C2040");
extern char g_fsLoadQueue[] __asm__("D_001CFAF8");
void Sync(int) __asm__("Sync");
void Load(int, void *, int, int, void *, void *, void *) __asm__("Load");
void LoadAsync(int, void *, int, int, void *, void *, void *) __asm__("LoadAsync");
int LoadNpcMobys(int, int) __asm__("LoadNpcMobys");
int LoadNpcSubtitles(int, int) __asm__("LoadNpcSubtitles");
int PreLoadNpcChunk(int) __asm__("PreLoadNpcChunk");
extern GSMEM GSmem __asm__("GSmem");
extern int vu1_bufId __asm__("vu1_bufId");
extern void *vu1_DmaBuffers[] __asm__("vu1_DmaBuffers");
void VU1_syncChain(int) __asm__("VU1_syncChain");
int music_Sync(int) __asm__("music_Sync");
void AttachPaintJobTextures(int, int, void *, int *, unsigned long *) __asm__("AttachPaintJobTextures");
void LoadBotTextures(int) __asm__("LoadBotTextures");
void LoadLandStalkerTextures(int) __asm__("LoadLandStalkerTextures");
void LoadDropshipTextures(int) __asm__("LoadDropshipTextures");

extern COLLOUTPUT CollOutput __asm__("CollOutput");
extern char g_HeroArr[] __asm__("g_Hero");
extern char ResetLevelBlock_229A80[] __asm__("D_229A80");
extern char MobyGrids[] __asm__("MobyGrids");
extern char MobyGridAlloc[] __asm__("MobyGridAlloc");
extern float NtscPalSpeedAdjuster __asm__("NtscPalSpeedAdjuster");
extern int g_gameTypeLd __asm__("g_gameType");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
void FastMemZero16(void *, int) __asm__("FastMemZero16");
void MobyResetAnimLayerCache() __asm__("MobyResetAnimLayerCache");
void InitMobyJointCache() __asm__("InitMobyJointCache");
extern "C" void srand(unsigned int);
void SetNtscPalTiming(int) __asm__("SetNtscPalTiming");
void ResetLevelData() __asm__("ResetLevelData");
extern wadinfo g_wadMisc __asm__("D_001C2040");
extern char LevelDataTop[] __asm__("D_1E99F80");
int LoadFrontData() __asm__("LoadFrontData");
extern MobyLoadStack MobyStack __asm__("MobyStack");
void FastMemCopyReverse16(void *, void *, int) __asm__("FastMemCopyReverse16");
void PushMobyStack(int, void *, void *, int, bool) __asm__("PushMobyStack");
void ParseNpcMobys() __asm__("ParseNpcMobys");

void SetUpVisGif(int *, short *, int, int, int, int, int) __asm__("SetUpVisGif");
void SetUpVisGifViewer(int *, int, int, int, int, int) __asm__("SetUpVisGifViewer");
void ParseMobyGifs(void *packets, short *tex_defs, char *tex_refs, int total_packet_cnt) __asm__("ParseMobyGifs");
extern char MobyClassLookup[] __asm__("MobyClassLookup");
extern int MobyClassNullIndex __asm__("MobyClassNullIndex");
extern short MobyClassNullRef[] __asm__("MobyClassNullRef");
extern int MobyClassIndex __asm__("MobyClassIndex");
extern short MobyClassRef[] __asm__("MobyClassRef");
extern MobyClass *MobyClasses[] __asm__("MobyClassPtrs");
extern unsigned int MobyMipDists[] __asm__("MobyMipDists");
void SetupMobyFunctions(int, int) __asm__("SetupMobyFunctions");
void ParseMobyClass(MobyClass *, short *, char *, int) __asm__("ParseMobyClass");
void ParseMoby(char *data, short *tex_defs, char *tex_refs, int oClass) __asm__("ParseMoby");

extern "C" {
	void FlushCache(int);
	int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
	int sceGsExecLoadImage(void *, void *);
	int sceGsSetDefStoreImage(void *, short, short, short, short, short, short, short);
	int sceGsExecStoreImage(void *, void *);
	int sceGsSyncPath(int, unsigned short);
}
struct sceGsLoadImageBuf {
	/* 0x00 */ unsigned long q[12];
};
struct sceGsStoreImageBuf {
	/* 0x00 */ unsigned long q[14];
};
void SwizzleTextureInPlace(char *tex_data, int tex_format, int x_size, int y_size) __asm__("SwizzleTextureInPlace");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern MobyInstance *MobyInstanceEnd __asm__("MobyInstanceEnd");
extern int GSbase __asm__("GSbase");
extern int MobyTexCnt __asm__("MobyTexCnt");
/* LevelLoad seen as a 4-byte object here: retail loads level_data with an lw macro (lui/lw same register) */
struct LevelLoadHead { char *level_data; };
extern LevelLoadHead LevelLoadHeadView __asm__("LevelLoad");

extern unsigned long ViewerGsRegs[] __asm__("ViewerGsRegs");
extern unsigned long GlassGsRegs[] __asm__("GlassGsRegs");
extern unsigned long ChromeGsRegs[] __asm__("D_00241CE0");

/* declared with a small-data size so GCC emits whole-address accesses (assembler macros), as retail does */
extern volatile LevelLoadHead LevelLoadLa __asm__("LevelLoad");

/* leveldatawad; type from dltypes.txt */
struct leveldatawad { // 0x70
	/* 0x00 */ datablock moby8355_pvars;
	/* 0x08 */ datablock bin;
	/* 0x10 */ datablock lwad0;
	/* 0x18 */ datablock lwad1;
	/* 0x20 */ datablock hudwad_c[6];
	/* 0x50 */ datablock lwad2;
	/* 0x58 */ datablock art_instances;
	/* 0x60 */ datablock gameplay_core;
	/* 0x68 */ datablock global_nav_data;
};
extern int hud_bank_lengths[5] __asm__("hud_bank_lengths");
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern const char HudLoadFile[] __asm__("D_21F0D8");
extern const char HudBank0Comment[] __asm__("D_21F0E8");
extern const char HudBank2Comment[] __asm__("D_21F0F8");
extern const char HudBank3Comment[] __asm__("D_21F108");
extern const char HudBank4Comment[] __asm__("D_21F118");
void *Hud_HeapAlloc(unsigned int, char *, const char *, int) __asm__("Hud_HeapAlloc");
void FastMemCopy16(void *, void *, int) __asm__("FastMemCopy16");
int Stash_SendData(void *src, int data_qwc, int alloc_qwc, const char *comment) __asm__("Stash_SendData");
void Hud_SendResidentBank(int bank, char *ram, int immediate) __asm__("Hud_SendResidentBank");
void LinkHudBank(int bank, char *ram) __asm__("LinkHudBank");
int Hud_GsStashFreeRam() __asm__("Hud_GsStashFreeRam");
void LoadHudBanks() __asm__("LoadHudBanks");




































/* D23 view: the Sky pointer as a one-element array; retail reloads it after every store through it, as for an aggregate */
extern skyDef_t *SkyPtr[1] __asm__("Sky");
extern int Level __asm__("Level");
void ParseSky(char *data) __asm__("ParseSky");
/* fastfunc_inline.h-style log2 of a power-of-two size from the leading-zero count */
static inline int skyLog2(int value)
{
	int res;
	MMI_OP("plzcw %0, %1" : "=r"(res) : "r"(value));
	return 0x1e - res;
}

/* one-element array: retail reloads the end pointer after every store in the loop, as for an aggregate */
extern MobyInstance *MobyInstanceEndView[1] __asm__("MobyInstanceEnd");

extern s128 MobyTexLookup[] __asm__("MobyTexLookup");

GAME_SECTION(IsSceneLevel) bool IsSceneLevel()
{
	return false;
}

JUNK_ASM(func_00461438,
	"\taddiu $29, $29, 0x110\n"
	"\tnop\n");

GAME_SECTION(SwizzleTextureInPlace) void SwizzleTextureInPlace(char *tex_data, int tex_format, int x_size, int y_size)
{
	int dbp = (0x400000 - x_size * y_size) >> 8;
	{
		int tbw = x_size >> 6;
		sceGsLoadImageBuf image;
		if (tbw < 1) tbw = 1;
		sceGsSetDefLoadImage(&image, dbp, tbw, 0x13, 0, 0, x_size, y_size);
		FlushCache(0);
		sceGsExecLoadImage(&image, tex_data);
		sceGsSyncPath(0, 0);
	}
	{
		int tbw = x_size >> 7;
		sceGsStoreImageBuf image;
		if (tbw < 1) tbw = 1;
		sceGsSetDefStoreImage(&image, dbp, tbw, 0, 0, 0, x_size >> 1, y_size >> 1);
		FlushCache(0);
		sceGsExecStoreImage(&image, tex_data);
		sceGsSyncPath(0, 0);
	}
}

struct PartTex { // 0x8
	/* 0x00 */ int pal;
	/* 0x04 */ int tex;
};
extern PartTex PartTexs[128] __asm__("PartTexs");
/* Defined elsewhere: retail reaches it through $gp only in delay slots, where the assembler
   cannot expand the load into a lui pair. */
extern int PartTexCnt __asm__("PartTexCnt");
extern char *PartClassTexs[150] __asm__("PartClassTexs");
extern char PartClassData[256] __asm__("PartClassData");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
void ParseParticleTexs(int *part_defs, char *tex_base, int *tex_defs, int tex_cnt) __asm__("ParseParticleTexs");

/* Relocates the particle class texture offsets into PartClassData, copies the class data
   there, and builds the PartTexs table from the GS locations of each palette and texture. */
GAME_SECTION(ParseParticleTexs) void ParseParticleTexs(int *part_defs, char *tex_base, int *tex_defs, int tex_cnt)
{
	int class_cnt = part_defs[0];
	int class_ofs = part_defs[2];
	int class_size = part_defs[3];
	int *ofs = part_defs + 4;
	int i;
	for (i = 0; i < class_cnt; i++, ofs++) {
		if (*ofs == 0) {
			PartClassTexs[i] = PartClassData;
		} else {
			PartClassTexs[i] = (char *)(*ofs - (class_ofs - (int)PartClassData));
		}
	}
	FastMemCopy(PartClassData, (char *)part_defs + class_ofs, class_size);
	for (PartTexCnt = 0; PartTexCnt < tex_cnt; PartTexCnt++) {
		int pal_loc = *tex_defs++;
		int pal_fmt = *tex_defs++;
		int tex_loc = *tex_defs++;
		int uv_size = *tex_defs++;
		PartTexs[PartTexCnt].pal = (int)(tex_base + pal_loc) * 16 + pal_fmt;
		PartTexs[PartTexCnt].tex = (int)(tex_base + tex_loc) * 16 + skyLog2(uv_size);
	}
}

void ParseEffectTexs(int *, int) __asm__("ParseEffectTexs");
GAME_SECTION(ParseEffectTexs) void ParseEffectTexs(int *, int)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\tlui $2, %%hi(EffectTexs)\n"
		"\tdaddu $6, $4, $0\n"
		"\taddiu $8, $2, %%lo(EffectTexs)\n"
		"\tblez $5, .L00461738\n"
		"\tsw $0, -0x4777($28)\n" /* EffectTexCnt */
		"\taddiu $11, $0, 0x13\n"
		"\taddiu $10, $0, 0x14\n"
		"\taddiu $9, $0, 0x1e\n"
		".L004616B0:\n"
		"\tlw $2, 0x0($6)\n"
		"\taddiu $6, $6, 0x4\n"
		"\tlw $3, 0x0($6)\n"
		"\tsra $2, $2, 6\n"
		"\taddiu $6, $6, 0x4\n"
		"\tlw $4, 0x0($6)\n"
		"\tsra $3, $3, 6\n"
		"\taddiu $6, $6, 0x4\n"
		"\tlw $7, 0x0($6)\n"
		"\tsh $2, 0xa($8)\n"
		"\taddiu $6, $6, 0x4\n"
		"\tsh $3, 0x8($8)\n"
		"\tbgez $4, .L004616FC\n"
		"\tsh $11, 0xe($8)\n"
		"\tsh $10, 0xe($8)\n"
		"\tblezl $4, .L004616F4\n"
		"\tneg $4, $4\n"
		".L004616F4:\n"
		"\tblezl $7, .L004616FC\n"
		"\tneg $7, $7\n"
		".L004616FC:\n"
		"\tplzcw $2, $4\n"
		"\tplzcw $3, $7\n"
		"\tlui $4, %%hi(EffectTexCnt)\n"
		"\tlw $4, %%lo(EffectTexCnt)($4)\n"
		"\tsubu $2, $9, $2\n"
		"\tsubu $3, $9, $3\n"
		"\tsb $2, 0xc($8)\n"
		"\taddiu $4, $4, 0x1\n"
		"\tsb $3, 0xd($8)\n"
		"\tsd $0, 0x0($8)\n"
		"\tslt $2, $4, $5\n"
		"\tlui $1, %%hi(EffectTexCnt)\n"
		"\tsw $4, %%lo(EffectTexCnt)($1)\n"
		"\tbnez $2, .L004616B0\n"
		"\taddiu $8, $8, 0x10\n"
		".L00461738:\n"
		".set at\n.set reorder" : : : "memory");
}

GAME_SECTION(ParseSky) void ParseSky(char *data)
{
	int *tex_defs;
	int itex;
	int ishell;
	int ic;
	int i;
	SkyPtr[0] = (skyDef_t *)data;
	((skyDef_t *)data)->clear_screen = 1;
	SkyPtr[0]->tex_defs = (skyTexDef_t *)((char *)SkyPtr[0]->tex_defs + (int)data);
	SkyPtr[0]->tex_data = (char *)SkyPtr[0]->tex_data + (int)data;
	SkyPtr[0]->fx_list = SkyPtr[0]->fx_list + (int)data;
	if (SkyPtr[0]->sprites) SkyPtr[0]->sprites = (struct skySprite *)((char *)SkyPtr[0]->sprites + (int)data);
	tex_defs = (int *)SkyPtr[0]->tex_defs;
	for (itex = 0; itex < SkyPtr[0]->tex_cnt; itex++) {
		int pal_ofs = *tex_defs++;
		int tex_ofs = *tex_defs++;
		int u_size = *tex_defs++;
		int v_size = *tex_defs++;
		int u_log = skyLog2(u_size);
		int v_log = skyLog2(v_size);
		SkyPtr[0]->tex_defs[itex].pal_ofs = pal_ofs >> 4;
		SkyPtr[0]->tex_defs[itex].tex_ofs = tex_ofs >> 4;
		SkyPtr[0]->tex_defs[itex].u_log = u_log;
		SkyPtr[0]->tex_defs[itex].v_log = v_log;
		SkyPtr[0]->tex_defs[itex].tex0 = 0;
	}
	for (ishell = 0; ishell < SkyPtr[0]->shell_cnt; ishell++) {
		skyShellDef_t *pshell = (skyShellDef_t *)((char *)SkyPtr[0]->shells[ishell] + (int)data);
		SkyPtr[0]->shells[ishell] = pshell;
		for (ic = 0; ic < pshell->cluster_cnt; ic++) pshell->clusters[ic].data = (char *)pshell->clusters[ic].data + (int)data;
	}
	if ((unsigned int)(Level - 1) < 0x4f && Level % 20 == 7) {
		for (i = 1; i < SkyPtr[0]->shell_cnt; i++) {
			SkyPtr[0]->shells[i]->rotx = 0x2aaa;
			SkyPtr[0]->shells[i]->roty = 0x1d4c;
		}
	}
}

char dummy_tex_refs[16] __asm__("dummy_tex_refs") GAME_GP_DATA = {0};

GAME_SECTION(LoadArmor) void LoadArmor(int armor_index, int armor_slot)
{
	void *data;
	int *tex_cnt;
	unsigned long *tex0;
	int tex_loc;
	int pal_loc;
	int *pi;
	int i;
	PifHeader *pif;
	sceGsLoadImageBuf image;
	int *pal;
	int tbw;
	int value;
	int res;

	if (armor_slot == 0) {
		data = ArmorLoad.armor_ram_base;
		tex0 = ArmorLoad.armor_tex0;
		tex_cnt = &ArmorLoad.armor_tex_cnt;
		tex_loc = GSmem.stash_armor;
		pal_loc = GSmem.perm_armor;
		ArmorLoad.armor_index = armor_index;
	} else {
		data = ArmorLoad.armor2_ram_base;
		tex0 = ArmorLoad.armor2_tex0;
		tex_cnt = &ArmorLoad.armor2_tex_cnt;
		ArmorLoad.armor2_index = armor_index;
		tex_loc = GSmem.stash_armor2;
		pal_loc = GSmem.perm_armor2;
	}
	VU1_syncChain(1);
	music_Sync(1);
	Fs::Sync(1);
	Fs::Load(0, (unsigned int)data, g_wad.armor.index[armor_index].vram.offset + g_wad.armor.sector, g_wad.armor.index[armor_index].vram.length, 0, 0, 0);
	*tex_cnt = *(int *)data;
	pi = (int *)data + 1;
	for (i = 0; i < *tex_cnt; i++) {
		pif = (PifHeader *)((char *)data + *pi);
		pal = (int *)(pif + 1);
		sceGsSetDefLoadImage(&image, pal_loc >> 8, 1, 0, 0, 0, 0x10, 0x10);
		FlushCache(0);
		sceGsExecLoadImage(&image, pal);
		sceGsSyncPath(0, 0);
		value = pif->uSize;
		tbw = value >> 6;
		if (tbw < 1) tbw = 1;
		res = skyLog2(value);
		sceGsSetDefLoadImage(&image, tex_loc >> 8, tbw, 0x1b, 0, 0, pif->uSize, pif->vSize);
		FlushCache(0);
		sceGsExecLoadImage(&image, pal + 0x100);
		sceGsSyncPath(0, 0);
		tex0[i] = (unsigned long)(tex_loc >> 8) | ((unsigned long)tbw << 14) | ((unsigned long)0x1b << 20) | ((unsigned long)res << 26) | ((unsigned long)res << 30) | ((unsigned long)1 << 34) | ((unsigned long)(pal_loc >> 8) << 37) | ((unsigned long)4 << 61);
		pal_loc += 0x400;
		pi++;
		ViewerGsRegs[i * 3] = tex0[i];
		ViewerGsRegs[i * 3 + 1] = 0xffa0000000e0;
		ViewerGsRegs[i * 3 + 2] = 0x40000400004000;
		tex_loc += pif->uSize * pif->vSize * 4;
	}
	Fs::Sync(1);
	Fs::Load(0, (unsigned int)data, g_wad.armor.index[armor_index].main.offset + g_wad.armor.sector, g_wad.armor.index[armor_index].main.length, 0, 0, 0);
	ParseMobyClass((MobyClass *)data, 0, dummy_tex_refs, -1);
}

GAME_SECTION(RemapArmor) void RemapArmor(MobyClass *armor, MobyClass *ratchet)
{
	int iseq;
	MobyInstance *pMoby;
	if (ratchet && armor) {
		armor->seq_cnt = ratchet->seq_cnt;
		armor->sound_cnt = ratchet->sound_cnt;
		armor->collision = ratchet->collision;
		armor->anim_joints = ratchet->anim_joints;
		armor->sound_defs = ratchet->sound_defs;
		armor->mode_bits = ratchet->mode_bits;
		armor->mode_bits2 = (ratchet->mode_bits2 & ~8) | (armor->mode_bits2 & 8);
		armor->type = ratchet->type;
		for (iseq = 0; iseq < ratchet->seq_cnt; iseq++) armor->seqs[iseq] = ratchet->seqs[iseq];
		for (pMoby = MobyInstances; pMoby < MobyInstanceEndView[0]; pMoby++) {
			if (pMoby->pClass && pMoby->state < 0xfd && pMoby->pClass == armor) {
				unsigned short bits = pMoby->modeBits2;
				if (bits & 8) {
					if (!(armor->mode_bits2 & 8)) pMoby->modeBits2 = bits & ~8;
				} else if (armor->mode_bits2 & 8) {
					pMoby->modeBits2 = bits | 8;
				}
			}
		}
	}
}

GAME_SECTION(SwitchArmor) void SwitchArmor(int armor_index)
{
	if (armor_index != ArmorLoad.armor_index) {
		LoadArmor(armor_index, 0);
		RemapArmor((MobyClass *)ArmorLoad.armor_ram_base, (MobyClass *)ArmorLoad.armor_ratchet_class);
	}
}

GAME_SECTION(SwitchArmor2) void SwitchArmor2(int armor_index)
{
	if (armor_index != ArmorLoad.armor2_index) {
		LoadArmor(armor_index, 1);
		RemapArmor((MobyClass *)ArmorLoad.armor2_ram_base, (MobyClass *)ArmorLoad.armor2_ratchet_class);
	}
}

GAME_SECTION(SwitchMobyToCoOpArmor) void SwitchMobyToCoOpArmor(MobyInstance *pMoby)
{
	pMoby->pClass = (MobyClass *)ArmorLoad.armor2_ram_base;
}

/* Not byte-exact yet: 21 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(AttachPaintJobTextures) int AttachPaintJobTextures2(int tex_loc, int pal_loc, void *data, int *tex_cnt, unsigned long *tex0) __asm__("AttachPaintJobTextures");
GAME_SECTION(AttachPaintJobTextures) int AttachPaintJobTextures2(int tex_loc, int pal_loc, void *data, int *tex_cnt, unsigned long *tex0)
{
	int *pi = (int *)data;
	int i;
	PifHeader *pif;
	sceGsLoadImageBuf image;
	int *pal;
	int tbw;
	int u_log;
	*tex_cnt = *pi++;
	for (i = 0; i < *tex_cnt; i++) {
		int pal_gs = pal_loc >> 8;
		pif = (PifHeader *)((char *)data + *pi);
		sceGsSetDefLoadImage(&image, pal_gs, 1, 0, 0, 0, 0x10, 0x10);
		pal = (int *)(pif + 1);
		FlushCache(0);
		sceGsExecLoadImage(&image, pal);
		pal_loc += 0x400;
		pi++;
		sceGsSyncPath(0, 0);
		tbw = pif->uSize >> 6;
		if (tbw <= 0) tbw = 1;
		u_log = skyLog2(pif->uSize);
		sceGsSetDefLoadImage(&image, tex_loc >> 8, tbw, 0x1b, 0, 0, pif->uSize, pif->vSize);
		FlushCache(0);
		sceGsExecLoadImage(&image, (char *)pif + 0x420);
		sceGsSyncPath(0, 0);
		tex0[i] = (long)(tex_loc >> 8) | (long)tbw << 14 | (long)0x1b << 20 | (long)u_log << 26 | (long)u_log << 30 | (long)1 << 34 | (long)pal_gs << 37 | (long)4 << 61;
		tex_loc += pif->uSize * pif->vSize * 4;
	}
	return tex_loc;
}

GAME_SECTION(LoadBotTextures) void LoadBotTextures(int bot_index)
{
	void *data;
	if (ArmorLoad.bot_tex_index != bot_index) {
		ArmorLoad.bot_tex_index = bot_index;
		VU1_syncChain(1);
		data = vu1_DmaBuffers[1 - vu1_bufId];
		music_Sync(1);
		Fs::Sync(1);
		Fs::Load(0, (unsigned int)data, g_wad.armor.bot_texs[bot_index].offset + g_wad.armor.sector, g_wad.armor.bot_texs[bot_index].length, 0, 0, 0);
		AttachPaintJobTextures(GSmem.stash_bots, GSmem.perm_bots, data, &ArmorLoad.bot_tex_cnt, ArmorLoad.bot_tex0);
	}
}

GAME_SECTION(LoadLandStalkerTextures) void LoadLandStalkerTextures(int landstalker_index)
{
	void *data;
	if (ArmorLoad.landstalker_tex_index != landstalker_index) {
		ArmorLoad.landstalker_tex_index = landstalker_index;
		VU1_syncChain(1);
		data = vu1_DmaBuffers[1 - vu1_bufId];
		music_Sync(1);
		Fs::Sync(1);
		Fs::Load(0, (unsigned int)data, g_wad.armor.landstalker_texs[landstalker_index].offset + g_wad.armor.sector, g_wad.armor.landstalker_texs[landstalker_index].length, 0, 0, 0);
		AttachPaintJobTextures(GSmem.stash_landstalker, GSmem.perm_landstalker, data, &ArmorLoad.landstalker_tex_cnt, ArmorLoad.landstalker_tex0);
	}
}

GAME_SECTION(LoadDropshipTextures) void LoadDropshipTextures(int dropship_index)
{
	void *data;
	if (ArmorLoad.dropship_tex_index != dropship_index) {
		ArmorLoad.dropship_tex_index = dropship_index;
		VU1_syncChain(1);
		data = vu1_DmaBuffers[1 - vu1_bufId];
		music_Sync(1);
		Fs::Sync(1);
		Fs::Load(0, (unsigned int)data, g_wad.armor.dropship_texs[dropship_index].offset + g_wad.armor.sector, g_wad.armor.dropship_texs[dropship_index].length, 0, 0, 0);
		AttachPaintJobTextures(GSmem.stash_dropship, GSmem.perm_dropship, data, &ArmorLoad.dropship_tex_cnt, ArmorLoad.dropship_tex0);
	}
}

GAME_SECTION(LoadHudBanks) void LoadHudBanks()
{
	leveldatawad *leveldata = (leveldatawad *)LevelLoadHeadView.level_data;
	hud_header_t *pFile;
	char *pDecompress;
	int ib;
	int length;
	char *pBlock1;
	int bank0_qwc;
	MEMSLOTS *slots;
	int bank2_qwc;
	int bank3_qwc;
	int bank4_qwc;

	for (ib = 0; ib < 5; ib++) {
		hud_bank_lengths[ib] = (leveldata->hudwad_c[ib + 1].length + 0x3f) & 0xffffffc0;
	}
	length = (leveldata->hudwad_c[0].length + 0x3f) & 0xffffffc0;
	slots = &MemSlots;
	pFile = (hud_header_t *)Hud_HeapAlloc(length, 0, HudLoadFile, 0x411);
	FastMemCopy16(pFile, (void *)(leveldata->hudwad_c[0].offset + (int)leveldata), length);
	Hud.header = pFile;
	pDecompress = (char *)slots->vu1_chain[1] + 0x30000;
	Hud.iconTable = (icon_t *)((char *)pFile + pFile->icon_list_ofs);
	Hud.frames = (frame_t *)((char *)pFile + pFile->frame_list_ofs);
	Hud.pals = (framePal_t *)((char *)pFile + pFile->pal_list_ofs);
	Hud.texs = (frameTex_t *)((char *)pFile + pFile->tex_list_ofs);
	if (pFile->bank_size[0]) {
		bank0_qwc = ((leveldata->hudwad_c[1].length + 0x3f) & 0xffffffc0) >> 4;
		LoadCompressedHudBank(0, pDecompress);
		Hud.header->bank_handle[0] = Stash_SendData((void *)(leveldata->hudwad_c[1].offset + (int)leveldata), bank0_qwc, bank0_qwc, HudBank0Comment);
		Hud_SendResidentBank(0, pDecompress, 1);
	}
	if (Hud.header->bank_size[1]) {
		pBlock1 = (char *)Hud_HeapAlloc(Hud.header->bank_size[1], 0, HudLoadFile, 0x43e);
		LoadCompressedHudBank(1, pBlock1);
		FlushCache(0);
		LinkHudBank(1, pBlock1);
	}
	if (Hud.header->bank_size[2]) {
		bank2_qwc = ((leveldata->hudwad_c[3].length + 0x3f) & 0xffffffc0) >> 4;
		Hud.header->bank_handle[2] = Stash_SendData((void *)(leveldata->hudwad_c[3].offset + (int)leveldata), bank2_qwc, bank2_qwc, HudBank2Comment);
	}
	if (Hud.header->bank_size[3]) {
		bank3_qwc = ((leveldata->hudwad_c[4].length + 0x3f) & 0xffffffc0) >> 4;
		Hud.header->bank_handle[3] = Stash_SendData((void *)(leveldata->hudwad_c[4].offset + (int)leveldata), bank3_qwc, bank3_qwc, HudBank3Comment);
	}
	if (Hud.header->bank_size[4]) {
		bank4_qwc = ((leveldata->hudwad_c[5].length + 0x3f) & 0xffffffc0) >> 4;
		Hud.header->bank_handle[4] = Stash_SendData((void *)(leveldata->hudwad_c[5].offset + (int)leveldata), bank4_qwc, bank4_qwc, HudBank4Comment);
	}
	Hud_GsStashFreeRam();
}

GAME_SECTION(LoadCompressedHudBank) void LoadCompressedHudBank(int bank, char *decomp)
{
	decomp = (char *)(((unsigned int)decomp + 0xf) & ~0xf);
	if (decomp) {
		FastDecompress((char *)(((LevelDataHeader *)LevelLoadHeadView.level_data)->banks[bank + 1].offset + (int)LevelLoadHeadView.level_data), decomp);
	}
	Hud.header->bank_load[bank] = 0;
}

/* Not byte-exact yet: 188 instruction words differ from retail (register allocation and scheduling of the GS register packing; retail also keeps extra int-to-long copies of the arguments). */
GAME_SECTION(SetUpVisGif) void SetUpVisGif(int *pGif, short *tex_def, int mip_dist, int filter, int u_clamp, int v_clamp, int index)
{
	long lindex = index;
	long lfilter = filter;
	long lmip = mip_dist;
	int mip_cnt = tex_def[4];
	int mip_3_loc = tex_def[7];
	int packed = (unsigned short)tex_def[2] << 16;
	int gs_loc = GSmem.perm_bank >> 8;
	int mip_2_loc = tex_def[6];
	int pal_loc = tex_def[5];
	int u_log = skyLog2(tex_def[3]);
	int v_log = skyLog2(packed >> 16);
	long tbw_1 = packed >> 23;
	if (tbw_1 < 1) tbw_1 = 1;
	long tbw_0 = packed >> 22;
	if (tbw_0 < 1) tbw_0 = 1;
	if (lindex < 0) {
		if (lindex < -1) {
			unsigned long *pregs = ChromeGsRegs;
			if (lindex == -3) pregs = GlassGsRegs;
			*(unsigned long *)pGif = lfilter << 6 | lmip << 32 | 0x20;
			*(unsigned long *)(pGif + 4) = 5;
			*(unsigned long *)(pGif + 8) = pregs[0];
			*(unsigned long *)(pGif + 12) = pregs[2];
		} else {
			*(unsigned long *)pGif = lfilter << 6 | lmip << 32 | 0x20;
			*(unsigned long *)(pGif + 4) = 5;
			*(unsigned long *)(pGif + 12) = 0;
			*(unsigned long *)(pGif + 8) = (long)(GSmem.perm_grey_tex >> 8) | 0x80000004cc004000;
		}
	} else {
		unsigned long tex_0;
		unsigned long mip_1;
		if (mip_cnt == 0) {
			int addr = GSmem.stash_mobys + *(int *)tex_def * 4;
			*(unsigned long *)pGif = lfilter << 6 | lmip << 32 | 0x20;
			tex_0 = (long)(addr >> 8) | tbw_0 << 14 | (long)v_log << 26 | 0x1b00000 | (long)u_log << 30 | (long)(pal_loc + gs_loc) << 37 | 0x400000000;
			*(long *)(pGif + 4) = (long)u_clamp | (long)v_clamp << 2 | lindex << 24;
			mip_1 = 0x40000400004000;
		} else {
			*(unsigned long *)pGif = (long)(mip_cnt - 1) << 2 | lfilter << 6 | 0x20 | lmip << 32;
			*(long *)(pGif + 4) = (long)u_clamp | (long)v_clamp << 2 | lindex << 24;
			tex_0 = tbw_0 << 14 | (long)v_log << 26 | 0x1300000 | (long)u_log << 30 | (long)(pal_loc + gs_loc) << 37 | 0x400000000;
			mip_1 = tbw_1 << 14 | (long)(mip_2_loc + gs_loc) << 20 | (long)(mip_3_loc + gs_loc) << 40 | 0x400000000 | 0x40000000000000;
		}
		*(unsigned long *)(pGif + 8) = tex_0 | 0x8000000000000000;
		*(unsigned long *)(pGif + 12) = mip_1;
	}
}

GAME_SECTION(SetUpVisGifViewer) void SetUpVisGifViewer(int *pGif, int mip_dist, int filter, int u_clamp, int v_clamp, int index)
{
	unsigned long tex_0 = ViewerGsRegs[index * 3];
	unsigned long tex_1 = ViewerGsRegs[index * 3 + 1];
	unsigned long mip_0 = ViewerGsRegs[index * 3 + 2];
	if (index >= 0) {
		*(unsigned long *)pGif = (tex_1 & 0x1c) | 0x20 | (long)filter << 6 | (long)mip_dist << 32;
		pGif += 4;
		*(unsigned long *)pGif = (long)u_clamp | (long)v_clamp << 2 | (long)index << 24;
		pGif += 4;
		((unsigned long *)pGif)[0] = tex_0;
		((unsigned long *)pGif)[2] = mip_0;
	} else if (index < -1) {
		unsigned long *src = ChromeGsRegs;
		if (index == -3) src = GlassGsRegs;
		*(unsigned long *)pGif = 0x20 | (long)filter << 6 | (long)mip_dist << 32;
		pGif += 4;
		*(unsigned long *)pGif = 5;
		pGif += 4;
		((unsigned long *)pGif)[0] = src[0];
		((unsigned long *)pGif)[2] = src[2];
	} else {
		*(unsigned long *)pGif = 0x20 | (long)filter << 6 | (long)mip_dist << 32;
		pGif += 4;
		*(unsigned long *)pGif = 5;
		pGif += 4;
		((unsigned long *)pGif)[0] = (long)((GSmem.perm_grey_tex >> 8) | 0xc004000) | 0x80000004c0000000;
		((unsigned long *)pGif)[2] = 0;
	}
}

extern int GSloc __asm__("GSloc");
void ParsePermGsRam(void *gsram, int normal_tex_cnt, int stash_tex_cnt, int *parse_data) __asm__("ParsePermGsRam");
/* Not byte-exact yet: 81 instruction words differ from retail (the first loop: retail hoists the tbw 1 and the 0x100 size constants; tail and stash loop nearly exact). */
GAME_SECTION(ParsePermGsRam) void ParsePermGsRam(void *gsram, int normal_tex_cnt, int stash_tex_cnt, int *parse_data)
{
	sceGsLoadImageBuf image;
	int gs_stash_loc;
	int i;
	GSbase = GSloc = GSmem.perm_bank;
	for (i = 0; i < normal_tex_cnt; i++) {
		int type = parse_data[0];
		int size_x = parse_data[1] & 0xffff;
		int size_y = parse_data[1] >> 16;
		int ram_loc = parse_data[3];
		void *pdata = (char *)gsram + ram_loc;
		if (type == 0x13) {
			int tbw = size_x >> 6;
			int size;
			if (tbw == 0)
				tbw = 1;
			sceGsSetDefLoadImage(&image, GSloc >> 8, tbw, 0x13, 0, 0, size_x, size_y);
			size = size_x * size_y;
			if (size < 0x100)
				size = 0x100;
			GSloc += size;
		} else if (type == 2) {
			sceGsSetDefLoadImage(&image, GSloc >> 8, 1, 2, 0, 0, 0x10, 0x10);
			GSloc += 0x200;
		} else if (type == 0) {
			sceGsSetDefLoadImage(&image, GSloc >> 8, 1, 0, 0, 0, 0x10, 0x10);
			GSloc += 0x400;
		}
		FlushCache(0);
		sceGsExecLoadImage(&image, pdata);
		sceGsSyncPath(0, 0);
		parse_data += 4;
	}
	GSbase = GSloc;
	gs_stash_loc = GSmem.stash_mobys;
	for (i = stash_tex_cnt; i > 0; i--) {
		int size_x = parse_data[1] & 0xffff;
		int size_y = parse_data[1] >> 16;
		int ram_loc = parse_data[2];
		void *pdata = (char *)gsram + ram_loc;
		int tbw = size_x >> 6;
		if (tbw == 0)
			tbw = 1;
		sceGsSetDefLoadImage(&image, gs_stash_loc >> 8, tbw, 0x1b, 0, 0, size_x, size_y);
		gs_stash_loc += size_x * size_y * 4;
		FlushCache(0);
		sceGsExecLoadImage(&image, pdata);
		sceGsSyncPath(0, 0);
		parse_data += 4;
	}
	snow.GSloc = GSloc;
	sceGsSetDefLoadImage(&image, GSloc >> 8, 1, 0, 0, 0, 8, 8);
	GSloc += 0x100;
	FlushCache(0);
	sceGsExecLoadImage(&image, SnowTexture);
	sceGsSyncPath(0, 0);
	GSbase = GSloc;
}

GAME_SECTION(ParseMobyGifs) void ParseMobyGifs(void *packets, short *tex_defs, char *tex_refs, int total_packet_cnt)
{
	int *pi = (int *)packets;
	int i;
	for (i = 0; i < total_packet_cnt; i++, pi += 4) {
		int gif_cnt = pi[1] >> 16;
		int *pgif;
		int j;
		pi[1] &= 0xffff;
		pgif = (int *)pi[0] + (pi[1] - gif_cnt) * 4;
		for (j = 0; j < gif_cnt; j += 4) {
			int index = pgif[8];
			if (index >= 0) index = (unsigned char)tex_refs[index];
			if (tex_defs) SetUpVisGif(pgif, tex_defs + index * 8, pgif[0], pgif[1], pgif[4], pgif[5], index);
			else SetUpVisGifViewer(pgif, pgif[0], pgif[1], pgif[4], pgif[5], index);
			pgif += 0x10;
		}
	}
}

GAME_SECTION(ParseMobyClass) void ParseMobyClass(MobyClass *pClass, short *tex_defs, char *tex_refs, int oClass)
{
	int total_packet_cnt;
	int i;
	int *pi;
	int iseq;
	total_packet_cnt = pClass->packet_cnt_0 + pClass->packet_cnt_1 + pClass->metal_cnt + pClass->packet_cnt_2;
	if (pClass->bangles) {
		char *pbangles = (char *)pClass + pClass->bangles * 0x10;
		total_packet_cnt += ((unsigned char *)pbangles)[1];
	}
	if (pClass->packets) {
		pClass->packets = (char *)pClass + (int)pClass->packets;
		pi = (int *)pClass->packets;
		for (i = 0; i < total_packet_cnt; i++) {
			pi[0] = pi[0] + (int)pClass;
			pi[2] = pi[2] + (int)pClass;
			pi += 4;
		}
	}
	if (pClass->collision) pClass->collision = (short *)((char *)pClass + (int)pClass->collision);
	if (pClass->skeleton) pClass->skeleton = (char *)pClass + (int)pClass->skeleton;
	if (pClass->common_trans) pClass->common_trans = (char *)pClass + (int)pClass->common_trans;
	if (pClass->anim_joints) {
		int jointCnt;
		pClass->anim_joints = (char *)pClass + (int)pClass->anim_joints;
		jointCnt = *(int *)pClass->anim_joints;
		for (i = 0; i < jointCnt; i++) ((int *)pClass->anim_joints)[i + 1] = ((int *)pClass->anim_joints)[i + 1] + (int)pClass;
	}
	if (pClass->gif_usage) {
		unsigned char *pgif;
		pClass->gif_usage = (char *)pClass + (int)pClass->gif_usage;
		pgif = (unsigned char *)pClass->gif_usage;
		for (;; pgif += 0x10) {
			unsigned char *ptex = pgif;
			*(int *)(pgif + 0xc) = *(int *)(pgif + 0xc) + (int)pClass;
			while (*ptex != 0xff) {
				*ptex = tex_refs[*ptex];
				ptex++;
			}
			if (*(int *)(pgif + 0xc) < 0) break;
		}
	}
	if (pClass->team_texs) {
		int tex_cnt = pClass->team_texs >> 4;
		int pal_cnt = pClass->team_texs & 0xf;
		unsigned short *pal_refs = (unsigned short *)((char *)pClass->gif_usage - pal_cnt * tex_cnt * 0x400 - 0x10);
		int it;
		for (it = 0; it < tex_cnt; it++) {
			if (tex_defs) {
				int pal_loc = tex_defs[(unsigned char)tex_refs[it] * 8 + 5] + (GSmem.perm_bank >> 8);
				pal_refs[it] = pal_loc;
			} else {
				pal_refs[it] = (ViewerGsRegs[(unsigned char)tex_refs[it] * 3] >> 37) & 0x3fff;
			}
		}
	}
	if (pClass->sound_defs) pClass->sound_defs = (SoundDef *)((char *)pClass + (int)pClass->sound_defs);
	for (iseq = 0; iseq < pClass->seq_cnt; iseq++) {
		int *pseq = (int *)&pClass->seqs[iseq];
		if (*pseq) {
			char *seq = (char *)pClass + *pseq;
			*pseq = (int)seq;
			if (((unsigned char *)seq)[0x13]) return;
			if (!pClass->joint_cnt && 1 < ((unsigned char *)seq)[0x10]) seq[0x10] = 1;
			if (*(int *)(seq + 0x18)) {
				int *ptrig = (int *)(seq + *(int *)(seq + 0x18));
				*(int **)(seq + 0x18) = ptrig;
				if (ptrig[0]) ptrig[0] = (int)seq + ptrig[0];
				if ((*(int **)(seq + 0x18))[1]) (*(int **)(seq + 0x18))[1] = (int)seq + (*(int **)(seq + 0x18))[1];
			}
			if (*(int *)(seq + 0x14)) *(int *)(seq + 0x14) = (int)seq + *(int *)(seq + 0x14);
			if (*(int *)(seq + 0x1c)) *(int *)(seq + 0x1c) = (int)seq + *(int *)(seq + 0x1c);
		}
	}
	if (oClass >= 0) MobyTexLookup[((unsigned char *)MobyClassLookup)[oClass]] = *(s128 *)tex_refs;
	if (pClass->packets) ParseMobyGifs(pClass->packets, tex_defs, tex_refs, total_packet_cnt);
	if (pClass->mode_bits2 == 0xff) pClass->mode_bits2 = 0;
}

GAME_SECTION(ParseMoby) void ParseMoby(char *data, short *tex_defs, char *tex_refs, int oClass)
{
	if (!data) {
		SetupMobyFunctions(oClass, 1);
		MobyClassLookup[oClass] = MobyClassNullIndex;
		MobyClassNullRef[MobyClassNullIndex++] = oClass;
	} else {
		int index = MobyClassIndex;
		MobyClassRef[index] = oClass;
		MobyClassLookup[oClass] = MobyClassIndex;
		MobyClasses[index] = (MobyClass *)data;
		MobyMipDists[index] = ((unsigned char *)data)[0x2d] << 10;
		if (((unsigned char *)data)[0x2d] == 0xff) MobyMipDists[index] = 0x100000;
		ParseMobyClass((MobyClass *)data, tex_defs, tex_refs, oClass);
		SetupMobyFunctions(oClass, 0);
		MobyClassIndex++;
	}
}

extern LevelChunkDef LevelChunk __asm__("LevelChunk");
void ParseTfrag(char *data, short *tex_defs) __asm__("ParseTfrag");
/* one-element array views: retail reloads both after every store through the tfrag list, as for an aggregate */
extern Tfrag *TfragsView[1] __asm__("Tfrags");
extern int TfragCntView[1] __asm__("TfragCnt");

/* Not byte-exact yet: 126 instruction words differ from retail (scheduling: retail hoists 0 and 1 for the mip clamps instead of the 0x1300000 and cld constants, and steps pgif with addiu between the GIF stores). */
GAME_SECTION(ParseTfrag) void ParseTfrag(char *data, short *tex_defs)
{
	Tfrag *pTfrags;
	int i;
	int j;
	TfragCntView[0] = *(int *)(data + 4);
	TfragRadius = *(float *)(data + 8);
	TfragDists[0] = TfragRadius * 6.0f;
	TfragDists[1] = TfragRadius * 4.0f;
	LevelChunk.tfrag_total_cnt = *(int *)(data + 0xc);
	TfragDists[2] = TfragRadius + TfragRadius;
	SetTfragDists();
	pTfrags = (Tfrag *)(data + *(int *)data);
	TfragsView[0] = pTfrags;
	for (i = 0; i < TfragCntView[0]; i++) {
		TfragsView[0][i].data = (char *)pTfrags + (int)TfragsView[0][i].data;
	}
	for (i = 0; i < TfragCntView[0]; i++) {
		int ofs = 0;
		for (j = 0; j < (u8)TfragsView[0][i].tex_cnt; j++) {
			int bank = GSmem.perm_bank >> 8;
			long *pgif = (long *)((char *)TfragsView[0][i].data + TfragsView[0][i].tex_ofs + ofs);
			int index = *(int *)pgif;
			short *tex_def = &tex_defs[index * 8];
			int res = (unsigned short)tex_def[2] << 16;
			long mip = 1;
			int tbw0 = res >> 22;
			int tbw1 = res >> 23;
			if (0 < tbw0) mip = tbw0;
			ofs += 0x50;
			pgif[0] = mip << 14 | (long)0x13 << 20 | (long)skyLog2(res >> 16) << 26 | (long)skyLog2(tex_def[3]) << 30 | (long)1 << 34 | (long)(tex_def[5] + bank) << 37 | (long)4 << 61;
			mip = 1;
			if (0 < tbw1) mip = tbw1;
			pgif[2] = (long)(tex_def[4] - 1) << 2 | (long)((int *)pgif)[5] << 6 | 0x20 | (long)((int *)pgif)[4] << 32;
			pgif[4] = (long)((int *)pgif)[8] | (long)((int *)pgif)[9] << 2 | (long)index << 24;
			pgif[8] = 0;
			pgif[6] = mip << 14 | (long)(tex_def[6] + bank) << 20 | (long)1 << 34 | (long)(tex_def[7] + bank) << 40 | (long)1 << 54;
		}
	}
}

GAME_SECTION(LoadFrontData) int LoadFrontData()
{
	unsigned int data_length = (g_wad.misc.frontbin.length * 0x800 + 0x106f) & 0xfffff000;
	char *addr;
	char *data;
	if (MemSlotsUpperView.perm_patch) {
		char *top = (char *)MemSlotsUpperView.perm_patch - 0x80;
		LevelLoadLa.level_data = (char *)((unsigned int)(top - data_length) & 0xfffffff0);
	} else {
		LevelLoadLa.level_data = (char *)((unsigned int)(LevelDataTop - data_length) & 0xfffffff0);
	}
	*(int *)((char *)LevelLoadLa.level_data + 8) = 0x80;
	data = (char *)LevelLoadLa.level_data;
	addr = data + *(int *)(data + 8);
	Sync(1);
	Load(0, addr, g_wad.misc.frontbin.offset + g_wad.misc.sector, g_wad.misc.frontbin.length, 0, 0, 0);
	return 1;
}

JUNK_ASM(func_004636B8,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

extern int LevelLoadState __asm__("LevelLoadState");
/* The first two pointers of LEVELLOAD (dltypes.txt) after its state word, which the symbol map
   names LevelLoadState. Kept at 8 bytes so GCC treats it as small data, as retail does; the third
   pointer, level_gameplay_mission, is reached through its address. */
struct levelLoadPtrs { // 0x8
	/* 0x0 */ void *level_data;
	/* 0x4 */ void *level_header_backup;
};
extern levelLoadPtrs LevelLoadPtrs __asm__("LevelLoad");
static inline void *&levelLoadMission()
{
	return ((void **)&LevelLoadPtrs)[2];
}
extern int g_loadTimeLd __asm__("D_0021DAA0");
extern int g_loadErrLd __asm__("g_loadErr");
extern int g_spinSpeedLd __asm__("g_spinSpeed");
extern int g_LoadMissionIndex __asm__("g_LoadMissionIndex");
extern int g_LoadChunk __asm__("g_LoadChunk");
extern int g_MissionFuncMissionIndex __asm__("g_MissionFuncMissionIndex");
extern int g_newmissionindexLd __asm__("g_newmissionindex");
extern int LevelLd __asm__("Level");
extern SoundGlobals Sound __asm__("Sound");
extern "C" void snd_FlushSoundCommands();
int IsLoading() __asm__("IsLoading");
void Abort() __asm__("Abort");
void MF_UpdateProgress() __asm__("MF_UpdateProgress");
int MF_GetNextMissionIndex() __asm__("MF_GetNextMissionIndex");
void sound_LevelInit() __asm__("sound_LevelInit");
void music_LoadCoreBank() __asm__("music_LoadCoreBank");
int LoadLevelData() __asm__("LoadLevelData");
static inline int isMultiplayerLevel(int level)
{
	int r = 0;
	if (level == 0 || level >= 0x28) r = 1;
	return r;
}
/* Not byte-exact yet: 19 instruction words differ from retail, ignoring alignment (register allocation: the mask temporary, the Sound.handles compare; scheduling: the LevelLoad store before Sync, the case 0 return and the case 1 IsSceneLevel delay slot). */
GAME_SECTION(LoadLevelData) int LoadLevelData()
{
	long mp;
	int data_length;
	int max_mission_size;
	int i;
	int mission_size;
	char *data;
	snd_FlushSoundCommands();
	Sync(0);
	if (IsLoading()) {
		g_loadTimeLd = g_loadTimeLd + 1;
		if (g_spinSpeedLd != 1) {
			return 0;
		}
		if (g_loadTimeLd > 0x2d0) {
			g_loadErrLd = g_spinSpeedLd;
			g_spinSpeedLd = 0;
			if (LevelLoadState < 3) {
				LevelLoadState = LevelLoadState - 1;
			}
			Abort();
			return 0;
		}
		return 0;
	}
	switch (LevelLoadState) {
	case 0:
		g_LoadMissionIndex = 0;
		g_LoadChunk = 0;
		max_mission_size = 0;
		for (i = 0; i < 128; i++) {
			mission_size = g_wad.level.gameplay_mission_data[i].length << 11;
			if (max_mission_size < mission_size) {
				max_mission_size = mission_size;
			}
		}
		LevelLoadPtrs.level_header_backup = (char *)MemSlots.perm_base - 0x100;
		FastMemSet(LevelLoadPtrs.level_header_backup, 0, 0x100);
		levelLoadMission() = (char *)LevelLoadPtrs.level_header_backup - ((max_mission_size + 0xff) & ~0xff);
		FastMemSet(levelLoadMission(), 0, (max_mission_size + 0xff) & ~0xff);
		LevelLoadPtrs.level_data = (char *)levelLoadMission() - ((g_wad.level.data.length * 0x800 + 0xfff) & ~0xfff);
		Sync(1);
		LoadAsync(0, LevelLoadPtrs.level_data, g_wad.level.data.offset + g_wad.level.sector, g_wad.level.data.length, 0, 0, 0);
		LevelLoadState = LevelLoadState + 1;
		return 0;
	case 1:
		mp = isMultiplayerLevel(LevelLd);
		if (!mp) {
			MF_UpdateProgress();
			g_MissionFuncMissionIndex = MF_GetNextMissionIndex();
			if (g_MissionFuncMissionIndex == -1) {
				g_MissionFuncMissionIndex = g_newmissionindexLd;
			}
			g_newmissionindexLd = -1;
			data = 0;
			g_LoadMissionIndex = -1;
			g_LoadChunk = 0;
			if (!IsSceneLevel()) {
				data = (char *)LevelLoadPtrs.level_data + *(int *)LevelLoadPtrs.level_data;
				g_LoadMissionIndex = *(int *)(data + 0x800);
			}
			if (data && g_MissionFuncMissionIndex != -1) {
				int *entry = (int *)(data + g_MissionFuncMissionIndex * 0x20);
				g_LoadChunk = *(unsigned char *)(entry + 6);
				g_LoadMissionIndex = *entry;
			}
			if (g_LoadMissionIndex >= 0) {
				Sync(1);
				LoadAsync(0, levelLoadMission(), g_wad.level.gameplay_mission_data[g_LoadMissionIndex].offset + g_wad.level.sector, g_wad.level.gameplay_mission_data[g_LoadMissionIndex].length, 0, 0, 0);
			}
		}
		LevelLoadState = LevelLoadState + 1;
		break;
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
		LevelLoadState = 8;
		break;
	case 8:
		sound_LevelInit();
		mp = isMultiplayerLevel(LevelLd);
		if (mp) {
			music_LoadCoreBank();
		} else {
			LoadAsync(1, (void *)g_LoadMissionIndex, 0, 0, 0, 0, 0);
		}
		LevelLoadState = LevelLoadState + 1;
		break;
	case 9:
		mp = isMultiplayerLevel(LevelLd);
		if (mp) {
			snd_FlushSoundCommands();
			if (Sound.handles[3] != 0xffffffff) {
				LevelLoadState = LevelLoadState + 1;
			}
		} else {
			LevelLoadState = LevelLoadState + 1;
		}
		break;
	case 10:
		return 1;
	}
	return 0;
}

GAME_SECTION(LoadNpcMobys) int LoadNpcMobys(int level_id, int scene_id)
{
	int offset;
	int size;
	int size_bytes;
	Scene.mobyload = 0;
	size = g_wad.levelscene.scenes[Scene.scene_id].mobyload.length;
	offset = g_wad.levelscene.scenes[Scene.scene_id].mobyload.offset;
	size_bytes = size * 0x800;
	if (size > 0) {
		Scene.mobyload = (char *)Scene.mem_alloc_top - size_bytes;
		offset += g_wad.levelscene.sector;
		Sync(1);
		Load(0, Scene.mobyload, offset, size, g_fsLoadQueue, 0, 0);
		return 1;
	}
	return 0;
}

GAME_SECTION(ParseNpcMobys) void ParseNpcMobys()
{
	int size;
	void *new_mobyload;
	int moby_stack_size;
	int *pi;
	int moby_num;
	int vram_ofs;
	int main_ofs;
	void *vram_ptr;
	size = FastDecompress((char *)Scene.mobyload, (char *)Scene.mem_alloc_base);
	new_mobyload = (char *)Scene.mem_alloc_top - size;
	FastMemCopyReverse16(new_mobyload, Scene.mem_alloc_base, size);
	Scene.mobyload = new_mobyload;
	Scene.mem_alloc_top = new_mobyload;
	pi = (int *)new_mobyload;
	moby_stack_size = MobyStack.in_use;
	while ((moby_num = *pi++) >= 0) {
		vram_ofs = *pi++;
		main_ofs = *pi++;
		pi++;
		vram_ptr = 0;
		if (vram_ofs) vram_ptr = (char *)Scene.mobyload + vram_ofs;
		PushMobyStack(moby_num, (char *)Scene.mobyload + main_ofs, vram_ptr, 0, true);
	}
	Scene.moby_cnt = MobyStack.in_use - moby_stack_size;
}

GAME_SECTION(UnloadNpcMobys) void UnloadNpcMobys()
{
	while (Scene.moby_cnt > 0) {
		PopMobyStack();
		Scene.moby_cnt--;
	}
}

GAME_SECTION(LoadNpcSubtitles) int LoadNpcSubtitles(int level_id, int scene_id)
{
	int offset;
	int size;
	Scene.subtitles = 0;
	size = g_wad.levelscene.scenes[Scene.scene_id].subtitles.length;
	offset = g_wad.levelscene.scenes[Scene.scene_id].subtitles.offset;
	if (size > 0) {
		Scene.subtitles = (Subtitle *)((char *)Scene.mem_alloc_top - size * 0x800);
		offset += g_wad.levelscene.sector;
		Scene.mem_alloc_top = (char *)Scene.subtitles;
		Sync(1);
		Load(0, Scene.subtitles, offset, size, g_fsLoadQueue, 0, 0);
		return 1;
	}
	return 0;
}

GAME_SECTION(PreLoadNpcChunk) int PreLoadNpcChunk(int chunk_id)
{
	void *dest = Scene.mem_chunk_comp;
	int offset = g_wad.levelscene.scenes[Scene.scene_id].chunks[chunk_id].offset;
	int size = g_wad.levelscene.scenes[Scene.scene_id].chunks[chunk_id + 1].offset - offset;
	if (size > 0) LoadAsync(0, dest, offset + g_wad.levelscene.sector, size, g_fsLoadQueue, 0, 0);
	return 1;
}

extern Hero *g_HeroPtrs[10] __asm__("g_Hero");
extern long _dma_1[] __asm__("D_1170D0");
void VU0_loadMicroProgram(long *) __asm__("VU0_loadMicroProgram");
MobyInstance *CreateMoby(int, int) __asm__("CreateMoby");
unsigned char g_NoSetTransformInParseNpcChunk __asm__("g_NoSetTransformInParseNpcChunk") GAME_GP_DATA = 0;
struct NpcActorHeader { // 0x10
	/* 0x00 */ int oclass;
	/* 0x04 */ int trans_offset;
	/* 0x08 */ int pad[2];
};
void ParseNpcChunk() __asm__("ParseNpcChunk");

/* Not byte-exact yet: 3 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(ParseNpcChunk) void ParseNpcChunk()
{
	int base;
	int iact;
	NpcActorHeader *actor_header;
	MobySeq *pSeq;
	moby *pMoby;
	VU0_loadMicroProgram(_dma_1);
	FastDecompress((char *)Scene.mem_chunk_comp, (char *)Scene.mem_chunk_uncomp);
	base = (int)Scene.mem_chunk_uncomp;
	Scene.cframe = 0;
	Scene.frame_cnt = *(short *)(base + 0);
	Scene.actor_cnt = *(short *)(base + 2);
	Scene.speech_adjust = *(short *)(base + 8);
	Scene.cam_path = (vec4 *)(base + *(int *)(base + 0xc));
	if (*(short *)(base + 4) != 0) {
		if (*(short *)(base + 6) < 7) *(short *)(base + 4) += 5;
		*(short *)(base + 4) += 1;
		*(short *)(base + 6) += 1;
		Scene.biggest_chunk_uncomp = *(short *)(base + 4);
		Scene.biggest_chunk_comp = *(short *)(base + 6);
	}
	if (!g_NoSetTransformInParseNpcChunk) Scene.transform = *(mtx4 *)(base + 0x10);
	else g_NoSetTransformInParseNpcChunk--;
	for (iact = 0; iact < Scene.actor_cnt; iact++) {
		actor_header = (NpcActorHeader *)(base + ((int *)(base + 0x50))[iact]);
		pSeq = (MobySeq *)(actor_header + 1);
		if (pSeq->animInfo) *(int *)pSeq->animInfo = 0;
		pSeq->trigs = 0;
		pSeq->frameData = (char *)pSeq + (int)pSeq->frameData;
		pMoby = Scene.actors[iact];
		if (!pMoby) {
			pMoby = CreateMoby(actor_header->oclass, 0);
			pMoby->drawDist = 0x1ff;
			pMoby->lod_trans = 0xff;
			pMoby->modeBits |= 6;
			pMoby->lod_trans2 = 0xff;
			pMoby->collData = 0;
			pMoby->bolts = 0;
			if (!g_HeroPtrs[0] || !g_HeroPtrs[0]->pMoby) pMoby->lights = 0x38383800000000;
			else pMoby->lights = g_HeroPtrs[0]->pMoby->lights;
			if (pMoby->pClass->metal_cnt) pMoby->metal = 0x18;
			Scene.actors[iact] = pMoby;
		}
		pMoby->pVar = (void *)(base + actor_header->trans_offset);
		pMoby->animSeq = pSeq;
	}
}

GAME_SECTION(ParseSpaceSceneChunk) void ParseSpaceSceneChunk(int chunk_id)
{
	Scene.mem_chunk_comp = Scene.chunks[chunk_id];
	ParseNpcChunk();
	Scene.mem_chunk_comp = (char *)MemSlotsUpperView.vu1_chain1 + vu1_bufSize;
}

GAME_SECTION(ResetGadgetBank) void ResetGadgetBank()
{
}

JUNK_ASM(func_00464090,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

extern int MobyTexLocs[] __asm__("MobyTexLocs");

/* Not byte-exact yet: 269 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(PushMobyStack) void PushMobyStack(int class_id, void *main_data, void *vram_data, int paging_marker, bool useStack)
{
	char tex_refs[16];
	short tex_defs[120];
	sceGsLoadImageBuf image;
	int moby_tex_start;
	int tex_cnt;
	int i;

	if ((unsigned char)MobyClassLookup[class_id] != 0xff)
		return;
	if (useStack) {
		if (MobyStack.in_use >= 40)
			return;
		VU1_syncChain(1);
		MobyStack.oclass[MobyStack.in_use] = class_id;
		MobyStack.mclass[MobyStack.in_use] = MobyClassIndex;
		MobyStack.texcnt[MobyStack.in_use] = MobyTexCnt;
		MobyStack.gsbase[MobyStack.in_use] = GSbase;
		MobyStack.rambase[MobyStack.in_use] = 0;
		MobyStack.in_use++;
	}
	moby_tex_start = MobyTexCnt;
	FastMemSet(tex_refs, -1, 16);
	if (vram_data) {
		int *pi = (int *)vram_data;
		short *pDef = tex_defs;
		tex_cnt = *pi++;
		for (i = 0; i < tex_cnt; i++, pi++, pDef += 8) {
			char *pif = (char *)vram_data + *pi;
			char *tex_data;
			int *pLoc;
			short mipCnt;
			tex_refs[i] = MobyTexCnt;
			pLoc = &MobyTexLocs[MobyTexCnt];
			tex_data = pif + 0x420;
			*pLoc = (int)tex_data;
			*pLoc = (int)tex_data + (skyLog2(*(int *)(pif + 8)) << 28);
			SwizzleTextureInPlace(tex_data, *(int *)(pif + 0x10), *(int *)(pif + 8), *(int *)(pif + 0xc));
			if (*(int *)(pif + 0x1c) >= 2)
				SwizzleTextureInPlace(pif + *(int *)(pif + 8) * *(int *)(pif + 0xc) + 0x420, *(int *)(pif + 0x10), *(int *)(pif + 8) >> 1, *(int *)(pif + 0xc) >> 1);
			if (MobyTexCnt < 0x100)
				MobyTexCnt++;
			mipCnt = *(short *)(pif + 0x1c);
			pDef[2] = *(short *)(pif + 8);
			pDef[3] = *(short *)(pif + 0xc);
			pDef[4] = mipCnt;
			if (mipCnt > 3)
				mipCnt = 3;
			pDef[4] = mipCnt;
			sceGsSetDefLoadImage(&image, (GSbase << 8) >> 16, 1, 0, 0, 0, 0x10, 0x10);
			FlushCache(0);
			sceGsExecLoadImage(&image, pif + 0x20);
			sceGsSyncPath(0, 0);
			{
				int base = GSbase;
				GSbase = base + 0x400;
				pDef[5] = (base - GSmem.perm_bank) >> 8;
			}
			if (*(int *)(pif + 0x1c) >= 3) {
				int size;
				sceGsSetDefLoadImage(&image, (GSbase << 8) >> 16, 1, 0x13, 0, 0, (*(int *)(pif + 8) << 14) >> 16, (*(int *)(pif + 0xc) << 14) >> 16);
				FlushCache(0);
				sceGsExecLoadImage(&image, pif + ((*(int *)(pif + 8) * *(int *)(pif + 0xc) * 5) >> 2) + 0x420);
				sceGsSyncPath(0, 0);
				size = (*(int *)(pif + 8) * *(int *)(pif + 0xc)) >> 4;
				pDef[7] = 0;
				pDef[6] = (GSbase - GSmem.perm_bank) >> 8;
				if (size < 0x100)
					size = 0x100;
				GSbase += size;
			}
		}
		GSloc = GSbase;
	} else if (paging_marker) {
		int j;
		unsigned long *pDst;
		if (paging_marker == 1) {
			unsigned long *pSrc = ArmorLoad.bot_tex0;
			pDst = ViewerGsRegs;
			for (j = 1; j >= 0; j--, pSrc++, pDst += 3)
				*pDst = *pSrc;
		} else if (paging_marker == 2) {
			unsigned long *pSrc = ArmorLoad.landstalker_tex0;
			pDst = ViewerGsRegs;
			for (j = 1; j >= 0; j--, pSrc++, pDst += 3)
				*pDst = *pSrc;
		} else if (paging_marker == 3) {
			unsigned long *pSrc = ArmorLoad.dropship_tex0;
			pDst = ViewerGsRegs;
			for (j = 2; j >= 0; j--, pSrc++, pDst += 3)
				*pDst = *pSrc;
		}
		pDst = ViewerGsRegs + 2;
		for (j = 3; j >= 0; j--, pDst += 3) {
			pDst[-1] = 0xffa0000000e0;
			pDst[0] = 0x40000400004000;
		}
		ParseMoby((char *)main_data, 0, dummy_tex_refs, class_id);
		MobyMipDists[MobyClassIndex - 1] = 0xfffc0000;
		FastMemSet(&MobyTexLookup[MobyClassIndex - 1], -1, 16);
		return;
	}
	ParseMoby((char *)main_data, tex_defs - moby_tex_start * 8, tex_refs, class_id);
}

GAME_SECTION(PopMobyStack) void PopMobyStack()
{
	int moby_class;
	int in_use;
	if (MobyStack.in_use) {
		unsigned char *pLookup;
		in_use = MobyStack.in_use - 1;
		MobyStack.in_use = in_use;
		moby_class = MobyStack.oclass[in_use];
		pLookup = (unsigned char *)&MobyClassLookup[moby_class];
		if (MobyClassRef[*pLookup] == moby_class) {
			MobyClassIndex--;
			*pLookup = 0xff;
			MobyClassRef[MobyClassIndex] = -1;
			MobyClasses[MobyClassIndex] = 0;
		} else if (MobyClassNullRef[*pLookup] == moby_class) {
			*pLookup = 0xff;
			MobyClassNullIndex--;
			MobyClassNullRef[MobyClassNullIndex] = -1;
		}
		{
			int *pOclass = &MobyStack.oclass[MobyStack.in_use];
			int texcnt = MobyStack.texcnt[MobyStack.in_use];
			int gsbase = MobyStack.gsbase[MobyStack.in_use];
			int oclass = *pOclass;
			*pOclass = 0;
			((unsigned char *)MobyClassLookup)[oclass] = 0xff;
			MobyMipDists[MobyClassIndex] = 0;
			MobyStack.mclass[MobyStack.in_use] = 0;
			MobyTexCnt = texcnt;
			GSbase = gsbase;
		}
		MobyStack.texcnt[MobyStack.in_use] = 0;
		MobyStack.gsbase[MobyStack.in_use] = 0;
		MobyStack.rambase[MobyStack.in_use] = 0;
	}
}

extern int GifLoadCnt __asm__("GifLoadCnt");
extern GifLoad GifLoads[64] __asm__("GifLoads");
extern unsigned long g_emergency_texture __asm__("g_emergency_texture");

/* Reserves GS memory for a PIF2 texture, queues its upload and returns its TEX0. The GSloc
   store before the TEX0 math makes retail reload uLog and vLog from pp. */
GAME_SECTION(QueuePifLoad) unsigned long QueuePifLoad(PifHeader *pPif)
{
	PifParser pp;
	unsigned long tex0;
	int Format, gsPal, gsTex, tex_size, tbw, err;
	Format = pPif->texFormat & 0x7f;
	int cSize = 0x400;
	if (Format == 0x14) cSize = 0x40;
	int uLog = skyLog2(pPif->uSize);
	int vLog = skyLog2(pPif->vSize);
	pp.pClut = (char *)pPif + 0x20;
	pp.pTex[0] = (char *)pPif + 0x20 + cSize;
	pp.cSize = cSize;
	pp.uLog = uLog;
	pp.vLog = vLog;
	err = 0;
	if (pPif->pifID != 0x50494632 || (unsigned)(Format - 0x13) > 1 || (unsigned)(uLog - 3) > 6 || (unsigned)(vLog - 3) > 6) err = 1;
	if (err) return g_emergency_texture;
	gsPal = GSloc >> 8;
	if (Format == 0x14) GSloc += 0x100;
	else GSloc += 0x400;
	gsTex = GSloc >> 8;
	if (pp.uLog == pp.vLog) {
		tex_size = 1 << (pp.vLog * 2);
	} else {
		tex_size = 1 << (((pp.uLog > 5) ? pp.uLog : 6) + ((pp.vLog > 5) ? pp.vLog : 6));
	}
	if (Format == 0x14) tex_size >>= 1;
	GSloc += tex_size;
	tbw = pp.uLog - 6;
	if (tbw < 0) tbw = 0;
	tbw = 1 << tbw;
	tex0 = (long)gsTex | (long)tbw << 14 | (long)Format << 20 | (long)pp.uLog << 26 | (long)pp.vLog << 30 | (long)1 << 34 | (long)gsPal << 37 | (long)4 << 61;
	if (GifLoadCnt < 0x40) {
		GifLoads[GifLoadCnt].pal = pp.pClut;
		GifLoads[GifLoadCnt].palFmt = 0;
		GifLoads[GifLoadCnt].texFmt = pPif->texFormat;
		GifLoads[GifLoadCnt].ploc = gsPal;
		GifLoads[GifLoadCnt].tex = pp.pTex[0];
		GifLoads[GifLoadCnt].uLog = pp.uLog;
		GifLoads[GifLoadCnt].vLog = pp.vLog;
		GifLoads[GifLoadCnt].tloc = gsTex;
		GifLoadCnt++;
	}
	return tex0;
}

GAME_SECTION(ResetLevelData) void ResetLevelData()
{
	FastMemSet(g_HeroArr, 0, 4);
	FastMemSet(ResetLevelBlock_229A80, 0, 0x1d0);
	MobyResetAnimLayerCache();
	InitMobyJointCache();
	if (g_gameTypeLd != 1) {
		srand(0x4d2);
	}
	if (bootSettings.PalMode != 0) {
		if (NtscPalSpeedAdjuster == 1.0f) {
			SetNtscPalTiming(1);
		}
	} else if (NtscPalSpeedAdjuster != 1.0f) {
		SetNtscPalTiming(0);
	}
	CollOutput.call_cnt = 0;
	CollOutput.damage_next = 0;
	FastMemZero16(MobyGrids, 0x1c000);
	FastMemZero16(MobyGridAlloc, 0xc0);
}
