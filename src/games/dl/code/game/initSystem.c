// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/game_boot_init.c. Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

typedef struct options {
	/* 0x00 */ s32 state;
	/* 0x04 */ u8 pad4[0xaf];
	/* 0xb3 */ u8 language;
	/* 0xb4 */ u8 padB4[9];
	/* 0xbd */ u8 screen;
} options_t;

typedef struct onlineSessionState {
	/* 0x00 */ u8 pad0[0x2c];
	/* 0x2c */ s32 f2C;
	/* 0x30 */ s32 f30;
	/* 0x34 */ u8 pad34[0xfe - 0x34];
	/* 0xfe */ u8 name[0x260 - 0xfe];
	/* 0x260 */ u8 f260;
	/* 0x261 */ u8 f261;
	/* 0x262 */ u8 pad262;
	/* 0x263 */ u8 f263;
} onlineSessionState_t;

typedef struct streamedBankState {
	/* 0x00 */ s32 bank0_id;
	/* 0x04 */ u8 pad4[0x1c];
	/* 0x20 */ s32 bank1_id;
	/* 0x24 */ u8 pad24[0x1c];
	/* 0x40 */ s32 bank2_id;
	/* 0x44 */ u8 pad44[0x14];
	/* 0x58 */ s32 bank3_id;
	/* 0x5c */ u8 pad5C[0x14];
	/* 0x70 */ s32 bank4_id;
} streamedBankState_t;

typedef struct vramLayout {
	/* 0x00 */ u8 pad0[0x10];
	/* 0x10 */ s32 f10;
	/* 0x14 */ u8 pad14[0x30 - 0x14];
	/* 0x30 */ s32 f30;
	/* 0x34 */ s32 f34;
	/* 0x38 */ s32 f38;
	/* 0x3c */ s32 f3C;
	/* 0x40 */ s32 f40;
	/* 0x44 */ s32 f44;
	/* 0x48 */ s32 f48;
	/* 0x4c */ s32 f4C;
	/* 0x50 */ s32 f50;
} vramLayout_t;

typedef struct toc {
	/* 0x00 */ u8 pad0[0x64c];
	/* 0x64c */ s32 base;
	/* 0x650 */ u8 pad650[8];
	/* 0x658 */ s32 offset;
	/* 0x65c */ s32 sectors;
} toc_t;

extern options_t bootSettings;
extern onlineSessionState_t g_nwInfo;
extern streamedBankState_t ArmorLoad;
extern vramLayout_t GSmem;
extern toc_t D_001C2040;
extern u8 gParsedBootOptions;
extern s32 progressiveScan;
extern u8 GlobalFlags;
u8 g_load_specific_modules GAME_GP_DATA = 1;
extern s32 Level;
extern u8 vsync_callback[];
extern u8 D_10F1E0[];
extern u8 D_3D0720[];
extern u8 shared_scratch_buffer[] __asm__("D_0023AB10+0xf0");
extern u8 gMovieQueue[];
extern u8 D_1F27658[];
extern u8 net_text_VRAM[];

extern void sceGsResetPath(void);
extern s32 sceDmaReset(s32);
extern void SetVideoMode(void);
extern void InitDma(void);
extern void SetPalMode(s32);
extern void sceGsSyncVCallback(void *);
extern void VU1_setBufSizeByLevel(void);
extern void InitMemSlots(void);
extern void VU1_initChain(void);
extern void DMAC_VIF1_Enable(void);
extern void ResetGsRegisters(void);
extern void sceCdInit(s32);
extern s32 sceCdDiskReady(s32);
extern s32 sceSifRebootIop(void *);
extern s32 sceSifSyncIop(void);
extern void sceSifInitRpc(s32);
extern void DIntr(void);
extern void sceSifInitIopHeap(void);
extern void EIntr(void);
extern void sceSifLoadFileReset(void);
extern void SetMediaMode(void);
extern void sceFsReset(void);
extern void wad_GetSectors(s32, s32, void *);
extern void FlushCache(s32);
extern void memcard_GetName(void *);
extern void VU0_loadMicroProgram(void *);
extern void wad_GetHeaders(void *);
extern void FastDecompress(void *, s32);
extern void InitializeIOP(void);
extern void LoadCoreIOPModules(s32);
extern void Stash_InitOnce(void);
extern void music_Init(void);
extern s32 msg_string(s32);
extern void strcpy(void *, s32);
extern void InitMultiplayerProfiles(void);
extern void memcard_Init(void);
extern void InitViewContext(void);
extern void UpdateViewContext(void);
extern void ResetGadgetBank(void);
extern s32 sceScfGetLanguage(void);
extern s32 sceScfGetAspect(void);
extern void FastMemSet(void *, s32, s32);
extern void sceGsSetDefLoadImage(void *, s16, s16, s16, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern s32 sceGsSyncPath(s32, s32);
extern void InitializeCoreIOPModules(void);
extern void LoadMultiPlayerIOPModules(s32);
extern void LoadSinglePlayerIOPModules(s32);
extern void LoadDebugFont(void);
extern void LoadFont(s32);
extern void Construct(void *);

static inline void reset_profile(s32 level)
{
	g_nwInfo.f263 = 1;
	g_nwInfo.f261 = 1;
	g_nwInfo.name[0] = 0;
	g_nwInfo.f260 = 0;
	g_nwInfo.f2C = 0;
	g_nwInfo.f30 = level % 22;
}

/* Boot initialization: resets the video and IOP, loads the disc table and front end, sets up the
   default profile and video layout and applies the console language and screen type. */
GAME_SECTION(InitOnce) void InitOnce(void)
{
	u32 buffer[512];
	u8 *load_address;

	sceGsResetPath();
	sceDmaReset(1);
	GlobalFlags = 0xff;
	if (!gParsedBootOptions) {
		progressiveScan = 0;
		bootSettings.language = 0;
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
	while (!sceSifRebootIop(D_3D0720)) {}
	while (!sceSifSyncIop()) {}
	sceSifInitRpc(0);
	DIntr();
	sceSifInitIopHeap();
	EIntr();
	sceSifLoadFileReset();
	sceCdInit(0);
	sceCdDiskReady(0);
	SetMediaMode();
	sceFsReset();
	bootSettings.state = 0;
	wad_GetSectors(1000, 1, buffer);
	FlushCache(0);
	memcard_GetName(buffer);
	VU0_loadMicroProgram(D_10F1E0);
	wad_GetHeaders(D_1F27658);
	load_address = net_text_VRAM - (D_001C2040.sectors << 11);
	wad_GetSectors(D_001C2040.offset + D_001C2040.base, D_001C2040.sectors, load_address);
	FastDecompress(load_address, 0x1000000);
	InitializeIOP();
	LoadCoreIOPModules(0x1000000);
	Stash_InitOnce();
	music_Init();
	reset_profile(1);
	strcpy(g_nwInfo.name, msg_string(0x14be));
	InitMultiplayerProfiles();
	sceCdDiskReady(0);
	GSmem.f30 = 0;
	GSmem.f34 = 0x50000;
	GSmem.f38 = 0xa0000;
	GSmem.f3C = 0xc0000;
	GSmem.f40 = 0xe0000;
	GSmem.f44 = 0x110000;
	GSmem.f48 = 0x1c0000;
	GSmem.f4C = 0x1d0000;
	GSmem.f50 = 0x1e0000;
	ArmorLoad.bank0_id = -1;
	ArmorLoad.bank1_id = -1;
	ArmorLoad.bank2_id = -1;
	ArmorLoad.bank3_id = -1;
	ArmorLoad.bank4_id = -1;
	sceCdDiskReady(0);
	memcard_Init();
	InitViewContext();
	UpdateViewContext();
	VU1_initChain();
	sceCdDiskReady(0);
	ResetGadgetBank();
	if (!gParsedBootOptions) {
		switch (sceScfGetLanguage()) {
		case 2:
			bootSettings.screen = 2;
			break;
		case 3:
			bootSettings.screen = 4;
			break;
		case 0:
		case 1:
			bootSettings.screen = 0;
			break;
		default:
			bootSettings.screen = 0;
			break;
		}
	}
	if (!gParsedBootOptions) {
		switch (sceScfGetAspect()) {
		case 1:
			bootSettings.language = 1;
			break;
		case 0:
		case 2:
			bootSettings.language = 0;
			break;
		}
	}
	FastMemSet(shared_scratch_buffer, 0x80808080, 0x100);
	sceGsSetDefLoadImage(buffer, GSmem.f10 >> 8, 1, 0, 0, 0, 8, 8);
	FlushCache(0);
	sceGsExecLoadImage(buffer, shared_scratch_buffer);
	sceGsSyncPath(0, 0);
	if (!g_load_specific_modules) {
		InitializeCoreIOPModules();
	} else {
		s32 level = Level;

		if (level - 0x29 < 0xfu || level - 0x3d < 0xfu || level == 0 || level == 0x1a0a || level == 0x25ec) {
			LoadMultiPlayerIOPModules(0x1000000);
		} else {
			LoadSinglePlayerIOPModules(0x1000000);
		}
	}
	LoadDebugFont();
	LoadFont(0);
	*(volatile u32 *)0x10000810 = 0x82;
	*(volatile u32 *)0x10000800 = 0;
	Construct(gMovieQueue);
}
