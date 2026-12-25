#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "globals.h"
#include "wad.h"



extern void *g_pNoNetHeapAlloc __asm__("g_pNoNetHeapAlloc");
extern "C" void free(void *);
void DeinitNoNetHeap() __asm__("DeinitNoNetHeap");

void FontInitialize() __asm__("FontInitialize");
void *LoadFont(void *addr) __asm__("LoadFont");
extern "C" int sceCdMmode(int);
void SetMediaMode() __asm__("SetMediaMode");

extern int Level __asm__("Level");
extern char D_C2900[] __asm__("D_C2900");
extern "C" void *malloc(unsigned int);
extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern tNW_Info g_nwInfo __asm__("g_nwInfo");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern char D_5566FF[] __asm__("D_5566FF");
extern char D_54E6D7[] __asm__("D_54E6D7");
extern char D_1FFC000[] __asm__("D_1FFC000");
extern char D_1F38000[] __asm__("D_1F38000");
extern char ezNetCnfInit[] __asm__("ezNetCnfInit");
extern void *g_DownloadPatchData __asm__("D_21DD74");
extern void *g_PatchData __asm__("g_PatchData");
extern "C" void *memset(void *, int, unsigned int);
void InitMemSlots() __asm__("InitMemSlots");
void InitNoNetHeap() __asm__("InitNoNetHeap");
static inline int isNoNetLevel(int level)
{
	int r = 0;
	if (level == 0 || level >= 0x28) r = 1;
	return r;
}

GAME_SECTION(InitMemSlots) void InitMemSlots()
{
	int useSkin;
	int useArmor;
	memset(&MemSlots, 0, 0xe4);
	MemSlots.code = (void *)0x100000;
	MemSlots.os = 0;
	if (g_nwInfo.onlyLocalPlayers == 0) {
		MemSlots.base = (void *)((u32)D_5566FF & 0xfffff000);
	} else {
		MemSlots.base = (void *)((u32)D_54E6D7 & 0xfffff000);
	}
	MemSlots.vu1_chain[0] = MemSlots.base;
	MemSlots.vu1_chain[1] = (char *)MemSlots.base + vu1_bufSize;
	MemSlots.tie_cache = (char *)MemSlots.vu1_chain[1] + vu1_bufSize;
	if (g_pNoNetHeapAlloc) {
		MemSlots.moby_joint_cache = g_pNoNetHeapAlloc;
		MemSlots.joint_cache_entry_list = (char *)MemSlots.tie_cache + 0x100000;
	} else {
		MemSlots.moby_joint_cache = (char *)MemSlots.tie_cache + 0x100000;
		MemSlots.joint_cache_entry_list = (char *)MemSlots.moby_joint_cache + 0xc2500;
	}
	MemSlots.level_base = (char *)MemSlots.joint_cache_entry_list + 0x2000;
	MemSlots.level_end = MemSlots.level_base;
	MemSlots.stack = D_1FFC000;
	MemSlots.heap = D_1F38000;
	if (Level > 0 && Level - 0x29U >= 0x28 && Level != 0x1a0a && Level != 0x25ec) {
		MemSlots.net_overlay = D_1F38000;
	} else {
		MemSlots.net_overlay = ezNetCnfInit;
	}
	MemSlots.gui = (char *)MemSlots.net_overlay - 0x40000;
	MemSlots.hud = (char *)MemSlots.gui - 0x4b000;
	MemSlots.perm_base = MemSlots.hud;
	if (Level - 0x29U < 0xf || Level - 0x3dU < 0xf || Level == 0 || Level < 0) {
		MemSlots.perm_patch = (void *)((int)MemSlots.perm_base - 0x10000 & -0x40);
		MemSlots.perm_base = MemSlots.perm_patch;
		if (Level < 0) *(int *)MemSlots.perm_base = 0;
	} else {
		MemSlots.perm_patch = 0;
	}
	g_PatchData = MemSlots.perm_patch;
	g_DownloadPatchData = (char *)MemSlots.perm_patch + 8;
	useSkin = 0;
	if (Level - 0x29U < 0xf || Level - 0x3dU < 0xf || Level == 0) useSkin = 1;
	if (useSkin) {
		MemSlots.perm_skin = (void *)((int)MemSlots.perm_base - 0x200000 & -0x40);
		MemSlots.perm_base = MemSlots.perm_skin;
	} else {
		MemSlots.perm_skin = 0;
	}
	useArmor = 1;
	if (Level - 0x29U < 0xf || Level - 0x3dU < 0xf || Level == 0) useArmor = 0;
	if (useArmor) {
		MemSlots.perm_armor = (void *)((int)MemSlots.perm_base - 0x32000 & -0x40);
		MemSlots.perm_armor2 = (void *)((int)MemSlots.perm_armor - 0x32000 & -0x40);
		MemSlots.perm_base = MemSlots.perm_armor2;
	} else {
		MemSlots.perm_armor = 0;
		MemSlots.perm_armor2 = 0;
	}
	MemSlots.occl_points = (void *)0x7000000;
	MemSlots.occl_grids = (void *)0x7100000;
	MemSlots.profile = (void *)0x7180000;
	MemSlots.debug = (void *)0x7200000;
}

/* Defined after InitMemSlots, as in retail: the assembler only treats it as $gp data from here on. */
void *g_pNoNetHeapAlloc __asm__("g_pNoNetHeapAlloc") GAME_GP_DATA = 0;

GAME_SECTION(SetMediaMode) void SetMediaMode()
{
	sceCdMmode(2);
}

extern "C" {
	void sceGsResetPath();
	void sceDmaReset(int);
	int sceGsSyncVCallback(void (*)(int));
	int sceCdInit(int);
	int sceCdDiskReady(int);
	int sceSifRebootIop(const char *);
	int sceSifSyncIop();
	void sceSifInitRpc(unsigned int);
	int DIntr();
	int sceSifInitIopHeap();
	int EIntr();
	void sceSifLoadFileReset();
	int sceFsReset();
	void FlushCache(int);
	char *strcpy(char *, const char *);
	int sceScfGetLanguage();
	int sceScfGetAspect();
	int sceGsSetDefLoadImage(void *, short, short, short, short, short, short, short);
	int sceGsExecLoadImage(void *, void *);
	int sceGsSyncPath(int, unsigned short);
}
void vsync_callback(int) __asm__("vsync_callback");
void SetVideoMode() __asm__("SetVideoMode");
void InitDma() __asm__("InitDma");
void SetPalMode(int) __asm__("SetPalMode");
void VU1_setBufSizeByLevel() __asm__("VU1_setBufSizeByLevel");
void VU1_initChain() __asm__("VU1_initChain");
void DMAC_VIF1_Enable() __asm__("DMAC_VIF1_Enable");
void ResetGsRegisters() __asm__("ResetGsRegisters");
void wad_GetSectors(int sector, int count, void *buf) __asm__("wad_GetSectors");
void memcard_GetName(char *) __asm__("memcard_GetName");
void VU0_loadMicroProgram(long *) __asm__("VU0_loadMicroProgram");
void wad_GetHeaders(char *) __asm__("wad_GetHeaders");
int FastDecompress(char *, char *) __asm__("FastDecompress");
void InitializeIOP() __asm__("InitializeIOP");
void LoadCoreIOPModules(void *irx_data) __asm__("LoadCoreIOPModules");
void Stash_InitOnce() __asm__("Stash_InitOnce");
void music_Init() __asm__("music_Init");
char *msg_string(int) __asm__("msg_string");
void InitMultiplayerProfiles() __asm__("InitMultiplayerProfiles");
void memcard_Init() __asm__("memcard_Init");
void InitViewContext() __asm__("InitViewContext");
void UpdateViewContext() __asm__("UpdateViewContext");
void ResetGadgetBank() __asm__("ResetGadgetBank");
void FastMemSet(void *, int, int) __asm__("FastMemSet");
void InitializeCoreIOPModules() __asm__("InitializeCoreIOPModules");
void LoadMultiPlayerIOPModules(void *irx_data) __asm__("LoadMultiPlayerIOPModules");
void LoadSinglePlayerIOPModules(void *irx_data) __asm__("LoadSinglePlayerIOPModules");
void LoadDebugFont() __asm__("LoadDebugFont");
void MovieQueue_Construct(void *pQueue) __asm__("Construct");
void InitOnce() __asm__("InitOnce");

extern unsigned char GlobalFlags[] __asm__("GlobalFlags");
extern char gParsedBootOptions __asm__("gParsedBootOptions");
extern GameSettings Settings __asm__("bootSettings");
extern char g_load_specific_modules __asm__("g_load_specific_modules");
extern char iopRebootImage[] __asm__("D_3D0720");
extern long initVu0Mpg[] __asm__("D_10F1E0");
extern char wadHeaderBuf[] __asm__("D_1F27658");
extern wadinfo g_wad __asm__("D_001C2040");
extern char permGreyTex[] __asm__("D_0023AB10");
extern ArmorLoadDef ArmorLoad __asm__("ArmorLoad");
extern GSMEM GSmem __asm__("GSmem");
extern char gMovieQueue[] __asm__("gMovieQueue");

/* Not byte-exact yet: 257 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(InitOnce) void InitOnce()
{
	char buff[2048];
	char *load_addr;

	sceGsResetPath();
	sceDmaReset(1);
	GlobalFlags[0] = 0xff;
	if (!gParsedBootOptions) {
		progressiveScan = 0;
		Settings.Wide = 0;
	}
	SetVideoMode();
	InitDma();
	SetPalMode(1);
	sceGsSyncVCallback(vsync_callback);
	VU1_setBufSizeByLevel();
	InitMemSlots();
	VU1_setBufSizeByLevel();
	VU1_initChain();
	DMAC_VIF1_Enable();
	ResetGsRegisters();
	sceCdInit(0);
	sceCdDiskReady(0);
	while (!sceSifRebootIop(iopRebootImage))
		;
	while (!sceSifSyncIop())
		;
	sceSifInitRpc(0);
	DIntr();
	sceSifInitIopHeap();
	EIntr();
	sceSifLoadFileReset();
	sceCdInit(0);
	sceCdDiskReady(0);
	SetMediaMode();
	sceFsReset();
	Settings.PalMode = 0;
	wad_GetSectors(1000, 1, buff);
	FlushCache(0);
	memcard_GetName(buff);
	VU0_loadMicroProgram(initVu0Mpg);
	wad_GetHeaders(wadHeaderBuf);
	load_addr = ezNetCnfInit - g_wad.misc.irx.length * 0x800;
	wad_GetSectors(g_wad.misc.irx.offset + g_wad.misc.sector, g_wad.misc.irx.length, load_addr);
	FastDecompress(load_addr, (char *)0x1000000);
	InitializeIOP();
	LoadCoreIOPModules((void *)0x1000000);
	Stash_InitOnce();
	music_Init();
	g_nwInfo.m_UseAuxUdp = 1;
	g_nwInfo.m_bUseEncryption = 1;
	g_nwInfo.MyUserName[0] = 0;
	g_nwInfo.m_bPeer2PeerGame = 0;
	g_nwInfo.MyTeam = 0;
	g_nwInfo.MySkin = 1;
	strcpy(g_nwInfo.MyUserName, msg_string(0x14be));
	InitMultiplayerProfiles();
	sceCdDiskReady(0);
	ArmorLoad.dropship_tex_index = -1;
	GSmem.stash_end = 0x1e0000;
	GSmem.stash_armor2 = 0x50000;
	GSmem.stash_bots = 0xa0000;
	GSmem.stash_landstalker = 0xc0000;
	GSmem.stash_dropship = 0xe0000;
	GSmem.stash_mobys = 0x110000;
	GSmem.stash_hud = 0x1c0000;
	GSmem.stash_font = 0x1d0000;
	ArmorLoad.armor_index = -1;
	GSmem.stash_armor = 0;
	ArmorLoad.armor2_index = -1;
	ArmorLoad.bot_tex_index = -1;
	ArmorLoad.landstalker_tex_index = -1;
	sceCdDiskReady(0);
	memcard_Init();
	InitViewContext();
	UpdateViewContext();
	VU1_initChain();
	sceCdDiskReady(0);
	ResetGadgetBank();
	if (!gParsedBootOptions) {
		int lang = sceScfGetLanguage();
		if (lang == 2)
			Settings.Language = 2;
		else if (lang < 3)
			Settings.Language = 0;
		else if (lang == 3)
			Settings.Language = 4;
		else
			Settings.Language = 0;
		if (!gParsedBootOptions) {
			int aspect = sceScfGetAspect();
			if (aspect == 1)
				Settings.Wide = 1;
			else if (aspect == 0 || aspect == 2)
				Settings.Wide = 0;
		}
	}
	FastMemSet(permGreyTex + 0xf0, 0x80808080, 0x100);
	sceGsSetDefLoadImage(buff, (GSmem.perm_grey_tex << 8) >> 16, 1, 0, 0, 0, 8, 8);
	FlushCache(0);
	sceGsExecLoadImage(buff, permGreyTex + 0xf0);
	sceGsSyncPath(0, 0);
	if (!g_load_specific_modules)
		InitializeCoreIOPModules();
	else if (Level - 0x29U < 0xf || Level - 0x3dU < 0xf || Level == 0 || Level == 0x1a0a || Level == 0x25ec)
		LoadMultiPlayerIOPModules((void *)0x1000000);
	else
		LoadSinglePlayerIOPModules((void *)0x1000000);
	LoadDebugFont();
	LoadFont(0);
	*(volatile int *)0x10000810 = 0x82;
	*(volatile int *)0x10000800 = 0;
	MovieQueue_Construct(gMovieQueue);
}

GAME_SECTION(LoadFont) void *LoadFont(void *addr)
{
	FontInitialize();
	return addr;
}

GAME_SECTION(InitNoNetHeap) void InitNoNetHeap()
{
	long noNet = isNoNetLevel(Level);
	if (!noNet && (int)D_C2900 > 0xc24ff) {
		g_pNoNetHeapAlloc = malloc(0xc2500);
	}
}

GAME_SECTION(DeinitNoNetHeap) void DeinitNoNetHeap()
{
	if (g_pNoNetHeapAlloc) {
		free(g_pNoNetHeapAlloc);
		g_pNoNetHeapAlloc = 0;
	}
}
