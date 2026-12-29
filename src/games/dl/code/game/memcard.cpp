// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf13
/* retail memcard was built with VU0 allocation limited to vf0-vf13 (matching retail flags); it sets loop.c's hoist threshold, and memcard_Update and memcard_RestoreData match only with it */
#include "common.h"
#include "game_section.h"
#include "fs.h"
#include "wad.h"
#include "gameglobals.h"
#include "memcard.h"
#include "globals.h"



struct mc_data {
	/* 0x00 */ void *addr;
	/* 0x04 */ int size;
	/* 0x08 */ int iff;
	/* 0x0c */ int mark;
};
void FastMemZero(void *, int) __asm__("FastMemZero");
int memcard_LoadPatch(unsigned char *, unsigned int) __asm__("memcard_LoadPatch");
extern mc_data mc_leveldata[] __asm__("mc_leveldata");
int memcard_PrepData(char *, int, mc_data *) __asm__("memcard_PrepData");
void memcard_MakeWholeSave(char *) __asm__("memcard_MakeWholeSave");
int memcard_RestoreData(char *, char *, int, mc_data *) __asm__("memcard_RestoreData");
void memcard_RestoreGame(char *) __asm__("memcard_RestoreGame");
void memcard_cleanupbeforesession() __asm__("memcard_cleanupbeforesession");
extern "C" int sceMcInit();
void memcard_Init() __asm__("memcard_Init");
extern memcard_globals g_memcard __asm__("D_171948");
bool memcard_LoadNet() __asm__("memcard_LoadNet");
int memcard_GetDataSize(mc_data *p) __asm__("memcard_GetDataSize");
int memcard_PatchLoaded(int *p) __asm__("memcard_PatchLoaded");
bool memcard_TestChecksum(int *p) __asm__("memcard_TestChecksum");
int memcard_Checksum(char *addr, int size) __asm__("memcard_Checksum");
extern mc_data mc_gamedata[] __asm__("mc_gamedata");
int _memcard_Checksum(char *addr, int size) __asm__("_memcard_Checksum");





void FastMemSet(void *, int, int) __asm__("FastMemSet");
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
void memcard_RestoreInfo(char *, int, int) __asm__("memcard_RestoreInfo");
extern "C" int sceCdReadClock(sceCdCLOCK *);
extern "C" void sceScfGetLocalTimefromRTC(sceCdCLOCK *);
extern sceCdCLOCK LastSaveTime __asm__("LastSaveTime");
extern unsigned char mc_gameprepbuff[] __asm__("mc_gameprepbuff");
extern mc_data mc_netdata[] __asm__("mc_netdata");
int memcard_SaveNet() __asm__("memcard_SaveNet");
extern wadinfo g_wadMisc __asm__("D_001C2040");
extern int g_FirstPersonDesiredMode[10] __asm__("D_1711D0");
extern int g_gameType __asm__("g_gameType");
extern int Level __asm__("Level");
int PM_Malloc(unsigned int, void **) __asm__("PM_Malloc");
int music_Sync(int) __asm__("music_Sync");
void MCSTATE_ClearCommand(int) __asm__("MCSTATE_ClearCommand");
void memcard_ResetGame() __asm__("memcard_ResetGame");
extern "C" int sceDNAS2InstInit_nohdd();
extern "C" int sceDNAS2InstExtractDataLength_nohdd(int, unsigned char *, unsigned int *);
extern "C" int sceDNAS2InstExtractData_nohdd(int, unsigned int, unsigned char *);
extern "C" int sceDNAS2InstShutdown_nohdd();
int DNAS_ExtractPatch(unsigned char *, unsigned int, unsigned int *) __asm__("DNAS_ExtractPatch");
extern unsigned char mc_levelprepbuff[] __asm__("mc_levelprepbuff");
extern _HeroSave HeroSave __asm__("HeroSave");
extern int ElapsedTime __asm__("ElapsedTime");
extern int TN_savedDifficultyLevel __asm__("TN_savedDifficultyLevel");
int GetGameCompleted() __asm__("GetGameCompleted");
void MCSTATE_SetCommand(int, int, int (*)(), int (*)()) __asm__("MCSTATE_SetCommand");
static inline int GetLevel() { return Level; }
static inline int GetElapsedTime() { return ElapsedTime; }
static inline int GetLevelIndex(int l) { return (l - 1) % 20; }
int memcard_Save(int) __asm__("memcard_Save");

extern "C" char *strncpy(char *, const char *, unsigned int);
extern char BOOTELF_NAME[] __asm__("BOOTELF_NAME");
extern char SAVEGAME_NAME[] __asm__("SAVEGAME_NAME");
extern char SAVEGAME_WILD[] __asm__("SAVEGAME_WILD");
extern char SAVEGAME_SYS[] __asm__("SAVEGAME_SYS");
extern char SAVEGAME_VIEW[] __asm__("SAVEGAME_VIEW");
extern char SAVEGAME_MAIN[] __asm__("SAVEGAME_MAIN");
extern char SAVEGAME_NET[] __asm__("SAVEGAME_NET");
extern char SAVEGAME_PATCH[] __asm__("SAVEGAME_PATCH");
extern char SAVEGAME_SLOT[] __asm__("SAVEGAME_SLOT");
void memcard_GetName(char *) __asm__("memcard_GetName");
extern "C" int memcmp(const void *, const void *, unsigned int);
int g_loaderr __asm__("g_loaderr") GAME_GP_DATA = 0;

GAME_SECTION(memcard_GetName) void memcard_GetName(char *buff)
{
	int i;
	strncpy(BOOTELF_NAME, buff + 8, 0x15);
	if ((unsigned char)buff[0x12] == 'E') {
		SAVEGAME_NAME[2] = 'E';
	} else if ((unsigned char)buff[0x12] == 'P') {
		SAVEGAME_NAME[2] = 'I';
	} else if ((unsigned char)buff[0x12] == 'K') {
		SAVEGAME_NAME[2] = 'K';
	}
	for (i = 3; i < 7; i++) {
		SAVEGAME_NAME[i] = buff[i + 0xd];
	}
	for (i = 8; i < 0xb; i++) {
		SAVEGAME_NAME[i] = buff[i + 0xd];
	}
	for (i = 0xb; i < 0xd; i++) {
		SAVEGAME_NAME[i] = buff[i + 0xe];
	}
	strncpy(SAVEGAME_WILD, SAVEGAME_NAME, 0xd);
	strncpy(SAVEGAME_SYS, SAVEGAME_NAME, 0xd);
	strncpy(SAVEGAME_VIEW, SAVEGAME_NAME, 0xd);
	strncpy(SAVEGAME_MAIN, SAVEGAME_NAME, 0xd);
	strncpy(SAVEGAME_MAIN + 0x14, SAVEGAME_NAME, 0xd);
	strncpy(SAVEGAME_NET, SAVEGAME_NAME, 0xd);
	strncpy(SAVEGAME_PATCH, SAVEGAME_NAME, 0xd);
	strncpy(SAVEGAME_SLOT, SAVEGAME_NAME, 0xd);
}

JUNK_ASM(func_004660E0,
	"\tdaddu $2, $0, $0\n"
	"\tnop\n"
	"\tdaddu $2, $3, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(memcard_RestoreGame) void memcard_RestoreGame(char *addr)
{
	int g_size = memcard_GetDataSize(mc_gamedata);
	int l_size = memcard_GetDataSize(mc_leveldata);
	int level;
	if (*(int *)addr == g_size && *(int *)(addr + 4) == l_size) {
		addr += 8;
		memcard_RestoreData(addr, addr + g_size, 0, mc_gamedata);
		addr += g_size;
		for (level = 0; level < 0xf; level++) {
			memcard_RestoreData(addr, addr + l_size, level, mc_leveldata);
			addr += l_size;
		}
		memcard_cleanupbeforesession();
	}
}

GAME_SECTION(memcard_ResetGame) void memcard_ResetGame()
{
	void *a1;
	char *addr;
	int backupFirstPersonDesiredMode[10];
	GameSettings preserve_settings;
	if (g_gameType != 1) {
		PM_Malloc(g_wadMisc.misc.savegame.length << 11, &a1);
		music_Sync(1);
		Fs::Sync(1);
		Fs::Load(0, (unsigned int)a1, g_wadMisc.misc.savegame.offset + g_wadMisc.misc.sector, g_wadMisc.misc.savegame.length, 0, 0, 0);
		addr = (char *)a1 + *(int *)((char *)a1 + 0x10);
		FastMemCopy(backupFirstPersonDesiredMode, g_FirstPersonDesiredMode, 0x28);
		FastMemCopy(&preserve_settings, &bootSettings, 0xc4);
		memcard_RestoreGame(addr);
		FastMemCopy(g_FirstPersonDesiredMode, backupFirstPersonDesiredMode, 0x28);
		FastMemCopy(&bootSettings, &preserve_settings, 0xc4);
		Level = 1;
		if (g_memcard.autosave) {
			g_memcard.autosave = 0;
		}
		if (g_memcard.memcards[0].saveslot >= 0) {
			g_memcard.memcards[0].saveslot = -1;
		}
		MCSTATE_ClearCommand(7);
	}
}

extern "C" int sprintf(char *, const char *, ...);
extern "C" void *memset(void *, int, unsigned int);
extern "C" int strncmp(const char *, const char *, unsigned int);
int sceMcSync(int, int *, int *) __asm__("sceMcSync");
int sceMcGetInfo(int, int, int *, int *, int *) __asm__("sceMcGetInfo");
int sceMcFormat(int, int) __asm__("sceMcFormat");
int sceMcUnformat(int, int) __asm__("sceMcUnformat");
int sceMcGetDir(int, int, const char *, unsigned int, int, sceMcTblGetDir *) __asm__("sceMcGetDir");
int sceMcOpen(int, int, const char *, int) __asm__("sceMcOpen");
int sceMcRead(int, void *, int) __asm__("sceMcRead");
int sceMcWrite(int, const void *, int) __asm__("sceMcWrite");
int sceMcClose(int) __asm__("sceMcClose");
int sceMcMkdir(int, int, const char *) __asm__("sceMcMkdir");
int sceMcDelete(int, int, const char *) __asm__("sceMcDelete");
int sceMcSeek(int, int, int) __asm__("sceMcSeek");
extern MemSlotsUpper MemSlotsUpperView __asm__("D_0023AB10");
extern music_Globals Music __asm__("Music");
/* the directory listing sceMcGetDir fills */
extern sceMcTblGetDir mcDirTable[] __asm__("D_00241D40");
/* the "save" and ".bin" pieces of an old save's name, and its path format */
extern char mcSaveTag[] __asm__("D_21F178");
extern char mcBinTag[] __asm__("D_21F180");
extern char mcSavePathFormat[] __asm__("D_21F188");
/* the Ratchet & Clank 3 and Gladiator save names checked for the loyalty bonuses */
extern char mcRC3SaveUS[] __asm__("D_3D09E0");
extern char mcRC3SaveEU[] __asm__("D_3D0A00");
extern char mcRC3SaveJP[] __asm__("D_3D0A20");
extern char mcGCSaveUS[] __asm__("D_3D0A40");
extern char mcGCSaveEU[] __asm__("D_3D0A60");
extern char mcGCSaveJP[] __asm__("D_3D0A80");
extern char mcGCSaveKR[] __asm__("D_3D0AA0");
void memcard_Update() __asm__("memcard_Update");

GAME_SECTION(memcard_Update) void memcard_Update()
{
	int name_buffer[5];
	char path[0x40];
	int totalSize;

	if (g_memcard.sync != 0) {
		g_memcard.sync = sceMcSync(1, &g_memcard.cmd, &g_memcard.res) == 0;
		return;
	}
	g_memcard.sync = 1;
	switch (g_memcard.stage) {
		case 0:
			if ((unsigned int)g_memcard.checkslot >= 2) g_memcard.checkslot = 0;
			if (sceMcGetInfo(g_memcard.memcards[g_memcard.checkslot].port, g_memcard.memcards[g_memcard.checkslot].slot, &g_memcard.memcards[g_memcard.checkslot].type, &g_memcard.memcards[g_memcard.checkslot].free, &g_memcard.memcards[g_memcard.checkslot].format) == 0) g_memcard.stage = 1;
			break;
		case 1:
			if (g_memcard.res != 0) {
				g_memcard.memcards[g_memcard.checkslot].saveslot = -4;
				g_memcard.memcards[g_memcard.checkslot].changed = g_memcard.res;
				g_memcard.memcards[g_memcard.checkslot].oldsave = -1;
				g_memcard.memcards[g_memcard.checkslot].corrupt_size = 0;
				g_memcard.memcards[g_memcard.checkslot].info[0].level = -1;
				g_memcard.memcards[g_memcard.checkslot].info[1].level = -1;
				g_memcard.memcards[g_memcard.checkslot].info[2].level = -1;
				g_memcard.memcards[g_memcard.checkslot].info[3].level = -1;
				g_memcard.memcards[g_memcard.checkslot].RC1and2_weapons_checked = 0;
			}
			g_memcard.checkslot++;
			if (g_memcard.nextslot < g_memcard.checkslot && g_memcard.nextstage >= 0) {
				g_memcard.stage = 2;
				if (g_memcard.nextslot >= 0) {
					if (g_memcard.memcards[g_memcard.nextslot].changed == 0 || g_memcard.nextstage == 0x18) {
						g_memcard.slot = g_memcard.nextslot;
						g_memcard.stage = g_memcard.nextstage;
						g_memcard.err = 0;
					} else {
						g_memcard.err = 0x271A;
					}
				} else {
					g_memcard.err = 0x271A;
				}
				g_memcard.nextstage = -1;
				g_memcard.nextslot = -1;
			} else {
				if (g_memcard.checkslot < 2) g_memcard.stage = 0; else g_memcard.stage = 2;
				g_memcard.sync = 0;
			}
			break;
		case 2:
			g_memcard.timer++;
			if (g_memcard.nextstage >= 0 || g_memcard.timer > 10) {
				g_memcard.timer = 0;
				g_memcard.checkslot = 0;
				g_memcard.stage = 0;
			}
			g_memcard.sync = 0;
			break;
		case 3:
			if (g_memcard.memcards[g_memcard.slot].format == 0) {
				if (sceMcFormat(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot) == 0) g_memcard.stage = 4;
			} else {
				g_memcard.sync = 0;
				g_memcard.stage = 2;
			}
			break;
		case 4:
			if (g_memcard.res != 0) {
				g_memcard.err = 1;
				g_memcard.errslot = g_memcard.slot;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			g_memcard.stage = 0;
			g_memcard.slot = 0;
			g_memcard.sync = 0;
			break;
		case 5:
			if (g_memcard.memcards[g_memcard.slot].format == 0) {
				if (sceMcUnformat(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot) == 0) g_memcard.stage = 6;
			} else {
				g_memcard.sync = 0;
				g_memcard.stage = 2;
			}
			break;
		case 6:
			if (g_memcard.res != 0) {
				g_memcard.err = 2;
				g_memcard.errslot = g_memcard.slot;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			g_memcard.stage = 0;
			g_memcard.slot = 0;
			g_memcard.sync = 0;
			break;
		case 7:
			if (sceMcGetDir(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_WILD, 0, 0xD, mcDirTable) == 0) {
				g_memcard.substage = 0;
				g_memcard.stage = 8;
			}
			break;
		case 8:
			switch (g_memcard.substage) {
				case 0:
					if (g_memcard.res > 0) {
						int i, total, fa, fb, fc, fd, n, total2, blocks;
						fa = 0;
						memset(name_buffer, 0, sizeof(name_buffer));
						fb = 0;
						fc = 0;
						fd = 0;
						i = 0;
						total = 0;
						for (; i < g_memcard.res; i++) {
							sceMcTblGetDir *de = &mcDirTable[i];
							blocks = (unsigned int)(de->FileSizeByte + 0x3FF) >> 10;
							if (strcmp((char *)mcDirTable[i].EntryName, (SAVEGAME_SYS + 0x15)) == 0) fa = 1;
							if (strcmp((char *)mcDirTable[i].EntryName, (SAVEGAME_VIEW + 0x15)) == 0) fb = 1;
							if (strcmp((char *)mcDirTable[i].EntryName, (SAVEGAME_MAIN + 0x15)) == 0) fc = 1;
							if (strcmp((char *)mcDirTable[i].EntryName, (SAVEGAME_NET + 0x15)) == 0) fd = 1;
							if (strcmp((char *)mcDirTable[i].EntryName, (SAVEGAME_PATCH + 0x15)) == 0) {
								g_memcard.memcards[g_memcard.slot].patch_size = de->FileSizeByte;
								if ((unsigned int)de->FileSizeByte > 0x10000) blocks = 0x40;
							}
							total += blocks;
							if (strncmp((char *)mcDirTable[i].EntryName, mcSaveTag, 4) == 0 && strncmp((char *)mcDirTable[i].EntryName + 5, mcBinTag, 4) == 0) {
								n = de->EntryName[4] - '0';
								if (n >= 0) {
									if (n < 5) name_buffer[n] = 1;
								}
							}
						}
						total2 = total + 1;
						total = total2 + (g_memcard.res + 1) / 2;
						if ((unsigned int)(total - 0x18F) < 2 && g_memcard.res == 12 && fa && fb && fc && fd
							&& name_buffer[0] && name_buffer[1] && name_buffer[2] && name_buffer[3]) {
							g_memcard.memcards[g_memcard.slot].corrupt_size = 0;
							g_memcard.memcards[g_memcard.slot].saveslot = -1;
							g_memcard.substage = 1;
							g_memcard.sync = 0;
							break;
						}
						g_memcard.memcards[g_memcard.slot].corrupt_size = total;
						g_memcard.memcards[g_memcard.slot].saveslot = -2;
					} else {
						g_memcard.memcards[g_memcard.slot].saveslot = -2;
						if (g_memcard.res == -2) {
							g_memcard.err = 3;
							g_memcard.errslot = g_memcard.slot;
						} else if (g_memcard.res >= 0) {
							g_memcard.memcards[g_memcard.slot].saveslot = -2;
						} else if (g_memcard.res != -4) {
							g_memcard.err = 4;
							g_memcard.errslot = g_memcard.slot;
						}
					}
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 1:
					sprintf((char *)path, SAVEGAME_SLOT, 0);
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, path, 1) == 0) g_memcard.substage++;
					break;
				case 2:
					if (g_memcard.res >= 0) {
						g_memcard.file = g_memcard.res;
						g_memcard.substage = 3;
					} else {
						g_memcard.memcards[g_memcard.slot].saveslot = -2;
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res == -7) g_memcard.err = 0x2710;
						else if (g_memcard.res == -5) g_memcard.err = 0x2711;
						else if (g_memcard.res == -4) g_memcard.err = 0x2712;
						else if (g_memcard.res == -3) g_memcard.err = 0x2713;
						else if (g_memcard.res == -2) g_memcard.err = 3;
						else g_memcard.err = 4;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
					}
					g_memcard.sync = 0;
					break;
				case 3:
					g_memcard.size = 8;
					if (sceMcRead(g_memcard.file, &g_memcard.memcards[g_memcard.slot].gamesize, 8) == 0) g_memcard.substage = 4;
					break;
				case 4:
					if (g_memcard.res == g_memcard.size) {
						g_memcard.memcards[g_memcard.slot].oldsave = 0;
						if (g_memcard.memcards[g_memcard.slot].gamesize != memcard_GetDataSize(mc_gamedata)) g_memcard.memcards[g_memcard.slot].oldsave++;
						if (g_memcard.memcards[g_memcard.slot].levelsize != memcard_GetDataSize(mc_leveldata)) g_memcard.memcards[g_memcard.slot].oldsave++;
						g_memcard.sync = 0;
						g_memcard.substage = 5;
					} else {
						g_memcard.memcards[g_memcard.slot].saveslot = -2;
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0x2716;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -5) g_memcard.err = 0x2711;
							else if (g_memcard.res == -4) g_memcard.err = 0x2714;
							else if (g_memcard.res == -3) g_memcard.err = 0x2715;
							else if (g_memcard.res == -2) g_memcard.err = 3;
							else g_memcard.err = 4;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 5:
					if (sceMcClose(g_memcard.file) == 0) {
						g_memcard.sync = 0;
						g_memcard.stage = 0x15;
					}
					break;
			}
			break;
		case 9:
			g_memcard.stage = 10;
			g_memcard.savesize = 7;
			g_memcard.substage = 0;
			g_memcard.memcards[g_memcard.slot].saveslot = 0;
		case 10:
			switch (g_memcard.substage) {
				case 0:
					if (g_memcard.memcards[g_memcard.slot].free + g_memcard.memcards[g_memcard.slot].corrupt_size >= 0x190) {
						g_memcard.substage = 1;
					} else {
						g_memcard.err = 7;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
					}
					g_memcard.sync = 0;
					break;
				case 1:
					if (sceMcMkdir(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_NAME) == 0) g_memcard.substage = 2;
					break;
				case 2:
					if (g_memcard.res == 0 || g_memcard.res == -4) {
						g_memcard.substage = 3;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res == -3) g_memcard.err = 7;
						else if (g_memcard.res == -2) g_memcard.err = 6;
						else g_memcard.err = 0xD;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
					}
					break;
				case 3: {
						int *saveWad;
						saveWad = (int *)MemSlotsUpperView.moby_joint_cache;
						Fs::Sync(1);
						Fs::Load(0, (int)saveWad, g_wadMisc.misc.savegame.offset + g_wadMisc.misc.sector, g_wadMisc.misc.savegame.length, 0, 0, 0);
						g_memcard.substage = 4;
						g_memcard.sync = 0;
						break;
					}
				case 4:
					if (Music.loading == 0) g_memcard.substage = 5;
					g_memcard.sync = 0;
					break;
				case 5: case 9: case 13: case 17: case 21: case 26:
					switch (g_memcard.substage) {
						case 5: strcpy((char *)name_buffer, SAVEGAME_SYS); break;
						case 9: strcpy((char *)name_buffer, SAVEGAME_VIEW); break;
						case 26: strcpy((char *)name_buffer, SAVEGAME_MAIN); break;
						case 13: strcpy((char *)name_buffer, SAVEGAME_NET); break;
						case 17: strcpy((char *)name_buffer, SAVEGAME_PATCH); break;
						case 21: sprintf((char *)name_buffer, SAVEGAME_SLOT, g_memcard.memcards[g_memcard.slot].saveslot); break;
					}
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, (char *)name_buffer, 0x203) == 0) {
						g_memcard.file = -1;
						g_memcard.substage++;
					}
					break;
				case 6: case 10: case 14: case 18: case 22: case 27:
					if (g_memcard.res >= 0) {
						int *saveWad = (int *)MemSlotsUpperView.moby_joint_cache;
						if (g_memcard.file < 0) g_memcard.file = g_memcard.res;
						switch (g_memcard.substage) {
							case 6:
								g_memcard.size = 0x3C4;
								g_memcard.addr = (char *)saveWad + saveWad[0];
								g_memcard.savesize++;
								break;
							case 10:
								g_memcard.size = saveWad[3];
								g_memcard.addr = (char *)saveWad + saveWad[2];
								g_memcard.savesize += (g_memcard.size + 0x3FF) >> 10;
								break;
							case 27:
								g_memcard.size = (0x190 - g_memcard.savesize) << 10;
								g_memcard.addr = (char *)&Level;
								break;
							case 14: {
									int n = memcard_PrepData((char *)mc_gameprepbuff, 0, mc_netdata);
									g_memcard.addr = (char *)mc_gameprepbuff;
									g_memcard.size = n;
									g_memcard.savesize += (g_memcard.size + 0x3FF) >> 10;
									break;
								}
							case 18:
								((int *)mc_gameprepbuff)[0] = 0;
								g_memcard.size = 0x10000;
								g_memcard.savesize += 0x40;
								g_memcard.addr = (char *)mc_gameprepbuff;
								((int *)mc_gameprepbuff)[1] = 0;
								break;
							case 22: {
									int n = memcard_GetDataSize(mc_gamedata);
									n += memcard_GetDataSize(mc_leveldata) * 15;
									g_memcard.size = n + 8;
									g_memcard.addr = (char *)saveWad + saveWad[4];
									g_memcard.savesize += (g_memcard.size + 0x3FF) >> 10;
									break;
								}
						}
						if (sceMcWrite(g_memcard.file, g_memcard.addr, g_memcard.size) == 0) g_memcard.substage++;
					} else {
						g_memcard.err = 0xA;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
					}
					break;
				case 7: case 11: case 15: case 19: case 23: case 28:
					if (g_memcard.res == g_memcard.size) {
						if (sceMcClose(g_memcard.file) == 0) g_memcard.substage++;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0xB;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -4) g_memcard.err = 8;
							else if (g_memcard.res == -3) g_memcard.err = 7;
							else if (g_memcard.res == -2) g_memcard.err = 6;
							else g_memcard.err = 0xD;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 8: case 12: case 16: case 20: case 24:
					if (g_memcard.res == 0) {
						g_memcard.substage++;
					} else {
						g_memcard.err = 0xC;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
					}
					g_memcard.sync = 0;
					break;
				case 25:
					if (++g_memcard.memcards[g_memcard.slot].saveslot < 5) g_memcard.substage = 0x15;
					else g_memcard.substage++;
					g_memcard.sync = 0;
					break;
				case 29:
					g_memcard.memcards[g_memcard.slot].gamesize = memcard_GetDataSize(mc_gamedata);
					g_memcard.memcards[g_memcard.slot].levelsize = memcard_GetDataSize(mc_leveldata);
					g_memcard.memcards[g_memcard.slot].saveslot = -1;
					g_memcard.memcards[g_memcard.slot].oldsave = 0;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					break;
			}
			break;
		case 11:
			g_memcard.stage = 12;
			g_memcard.substage = 0;
			g_memcard.memcards[g_memcard.slot].saveslot = -2;
		case 12:
			switch (g_memcard.substage) {
				case 0:
					if (sceMcGetDir(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_WILD, 0, 1, mcDirTable) == 0) g_memcard.substage = 1;
					break;
				case 1:
					if (g_memcard.res == 1) {
						sprintf((char *)name_buffer, mcSavePathFormat, SAVEGAME_NAME, mcDirTable[0].EntryName);
						if (sceMcDelete(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, (char *)name_buffer) == 0) g_memcard.substage = 2;
						break;
					}
					if (g_memcard.res == 0) {
						g_memcard.substage = 3;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res == -5) g_memcard.err = 0x10;
						else if (g_memcard.res == -4) g_memcard.err = 0xF;
						else if (g_memcard.res == -2) g_memcard.err = 0xE;
						else g_memcard.err = 0x12;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
					}
					g_memcard.sync = 0;
					break;
				case 2:
					if (sceMcGetDir(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_WILD, 1, 1, mcDirTable) == 0) g_memcard.substage = 1;
					break;
				case 3:
					if (sceMcDelete(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_NAME) == 0) g_memcard.substage = 4;
					break;
				case 4:
					if (g_memcard.res != 0) {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res == -6) g_memcard.err = 0x11;
						else if (g_memcard.res == -5) g_memcard.err = 0x10;
						else if (g_memcard.res == -4) g_memcard.err = 0xF;
						else if (g_memcard.res == -2) g_memcard.err = 0xE;
						else g_memcard.err = 0x12;
					}
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
			}
			break;
		case 21:
			g_memcard.stage = 0x16;
			g_memcard.memcards[g_memcard.slot].curslot = -1;
			g_memcard.level = 0;
			break;
		case 22:
			g_memcard.memcards[g_memcard.slot].curslot++;
			if (g_memcard.memcards[g_memcard.slot].curslot < 5) {
				g_memcard.substage = 0;
				g_memcard.stage = 0x17;
			} else {
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
			}
			break;
		case 13:
			if (g_memcard.memcards[g_memcard.slot].saveslot < 0) {
				g_memcard.err = 0x13;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			g_memcard.level = 0;
			g_memcard.substage = 0;
			g_memcard.stage = 14;
		case 14:
		case 23:
			switch (g_memcard.substage) {
				case 0:
					if (g_memcard.stage == 0x17) sprintf((char *)name_buffer, SAVEGAME_SLOT, g_memcard.memcards[g_memcard.slot].curslot);
					else sprintf((char *)name_buffer, SAVEGAME_SLOT, g_memcard.memcards[g_memcard.slot].saveslot);
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, (char *)name_buffer, 1) == 0) g_memcard.substage++;
					break;
				case 1:
					if (g_memcard.res >= 0) {
						g_memcard.file = g_memcard.res;
						g_memcard.substage = 2;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res == -7) g_memcard.err = 0x14;
						else if (g_memcard.res == -5) g_memcard.err = 0x15;
						else if (g_memcard.res == -4) g_memcard.err = 0x16;
						else if (g_memcard.res == -3) g_memcard.err = 0x17;
						else if (g_memcard.res == -2) g_memcard.err = 0x18;
						else g_memcard.err = 0x1C;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
					}
					g_memcard.sync = 0;
					break;
				case 2:
					g_memcard.size = 8;
					if (sceMcRead(g_memcard.file, &g_memcard.memcards[g_memcard.slot].gamesize, 8) == 0) g_memcard.substage = 3;
					break;
				case 3:
					if (g_memcard.res == g_memcard.size) {
						g_memcard.sync = 0;
						g_memcard.substage = 4;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0x1B;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -5) g_memcard.err = 0x15;
							else if (g_memcard.res == -4) g_memcard.err = 0x19;
							else if (g_memcard.res == -3) g_memcard.err = 0x1A;
							else if (g_memcard.res == -2) g_memcard.err = 0x18;
							else g_memcard.err = 0x1C;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 4:
					g_memcard.size = g_memcard.memcards[g_memcard.slot].gamesize;
					if (sceMcRead(g_memcard.file, mc_gameprepbuff, g_memcard.size) == 0) g_memcard.substage = 5;
					break;
				case 5:
					if (g_memcard.res == g_memcard.size) {
						if (g_memcard.stage == 0x17) {
							memcard_RestoreInfo((char *)mc_gameprepbuff, g_memcard.slot, g_memcard.memcards[g_memcard.slot].curslot);
							g_memcard.substage = 8;
						} else {
							g_memcard.memcards[g_memcard.slot].oldsave = memcard_RestoreData((char *)mc_gameprepbuff, (char *)mc_gameprepbuff + g_memcard.res, 0, mc_gamedata);
							g_memcard.substage = 6;
						}
						g_memcard.sync = 0;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0x1B;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -5) g_memcard.err = 0x15;
							else if (g_memcard.res == -4) g_memcard.err = 0x19;
							else if (g_memcard.res == -3) g_memcard.err = 0x1A;
							else if (g_memcard.res == -2) g_memcard.err = 0x18;
							else g_memcard.err = 0x1C;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 6:
					g_memcard.size = g_memcard.memcards[g_memcard.slot].levelsize;
					if (sceMcRead(g_memcard.file, mc_levelprepbuff, g_memcard.size) == 0) g_memcard.substage = 7;
					break;
				case 7:
					if (g_memcard.res == g_memcard.size) {
						g_memcard.memcards[g_memcard.slot].oldsave += memcard_RestoreData((char *)mc_levelprepbuff, (char *)mc_levelprepbuff + g_memcard.res, g_memcard.level, mc_leveldata);
						g_memcard.level++;
						if (g_memcard.level < 15) g_memcard.substage = 6;
						else g_memcard.substage = 8;
						g_memcard.sync = 0;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0x1B;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -5) g_memcard.err = 0x15;
							else if (g_memcard.res == -4) g_memcard.err = 0x19;
							else if (g_memcard.res == -3) g_memcard.err = 0x1A;
							else if (g_memcard.res == -2) g_memcard.err = 0x18;
							else g_memcard.err = 0x1C;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 8:
					if (sceMcClose(g_memcard.file) == 0) {
						if (g_memcard.stage == 0x17) {
							g_memcard.sync = 0;
							g_memcard.stage = 0x16;
						} else {
							memcard_cleanupbeforesession();
							g_memcard.stage = 0;
							g_memcard.slot = 0;
						}
					}
					break;
			}
			break;
		case 15:
			if (g_memcard.memcards[g_memcard.slot].oldsave != 0) {
				g_memcard.err = 0x2717;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			if (g_memcard.memcards[g_memcard.slot].saveslot < 0) {
				g_memcard.err = 0x1D;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			g_memcard.substage = 0;
			g_memcard.stage = 0x10;
		case 16:
			switch (g_memcard.substage) {
				case 0:
					sprintf((char *)name_buffer, SAVEGAME_SLOT, g_memcard.memcards[g_memcard.slot].saveslot);
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, (char *)name_buffer, 2) == 0) g_memcard.substage = 1;
					break;
				case 1:
					if (g_memcard.res >= 0) {
						g_memcard.file = g_memcard.res;
						g_memcard.substage = 2;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res == -7) g_memcard.err = 0x1E;
						else if (g_memcard.res == -5) g_memcard.err = 0x1F;
						else if (g_memcard.res == -4) g_memcard.err = 0x20;
						else if (g_memcard.res == -3) g_memcard.err = 0x21;
						else if (g_memcard.res == -2) g_memcard.err = 0x22;
						else g_memcard.err = 0x26;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
					}
					g_memcard.sync = 0;
					break;
				case 2:
					if (sceMcSeek(g_memcard.file, 8, 0) == 0) g_memcard.substage = 3;
					break;
				case 3:
					if (g_memcard.res >= 0) {
						g_memcard.substage = 4;
					} else if (sceMcClose(g_memcard.file) == 0) {
						g_memcard.err = 0x26;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
						break;
					}
					break;
				case 4:
					if (sceMcWrite(g_memcard.file, mc_gameprepbuff, memcard_GetDataSize(mc_gamedata)) == 0) g_memcard.substage = 5;
					break;
				case 5:
					if (g_memcard.res == memcard_GetDataSize(mc_gamedata)) {
						g_memcard.substage = 6;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0x25;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -5) g_memcard.err = 0x1F;
							else if (g_memcard.res == -4) g_memcard.err = 0x23;
							else if (g_memcard.res == -3) g_memcard.err = 0x24;
							else if (g_memcard.res == -2) g_memcard.err = 0x22;
							else g_memcard.err = 0x26;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 6:
					if (sceMcSeek(g_memcard.file, g_memcard.memcards[0].gamesize + 8 + g_memcard.level * g_memcard.memcards[0].levelsize, 0) == 0) g_memcard.substage = 7;
					break;
				case 7:
					if (g_memcard.res == g_memcard.memcards[0].gamesize + 8 + g_memcard.level * g_memcard.memcards[0].levelsize) g_memcard.substage = 8;
					else if (sceMcClose(g_memcard.file) == 0) {
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
					}
					break;
				case 8:
					if (sceMcWrite(g_memcard.file, mc_levelprepbuff, memcard_GetDataSize(mc_leveldata)) == 0) g_memcard.substage = 9;
					break;
				case 9:
					if (g_memcard.res == memcard_GetDataSize(mc_leveldata)) {
						g_memcard.substage = 0xA;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0x25;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -5) g_memcard.err = 0x1F;
							else if (g_memcard.res == -4) g_memcard.err = 0x23;
							else if (g_memcard.res == -3) g_memcard.err = 0x24;
							else if (g_memcard.res == -2) g_memcard.err = 0x18;
							else g_memcard.err = 0x1C;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 10:
					if (sceMcClose(g_memcard.file) == 0) {
						g_memcard.stage = 0;
						g_memcard.slot = 0;
					}
					break;
			}
			break;
		case 17: {
				int *saveWad;
				saveWad = (int *)MemSlotsUpperView.moby_joint_cache;
				Fs::Sync(1);
				Fs::Load(0, (int)saveWad, g_wadMisc.misc.savegame.offset + g_wadMisc.misc.sector, g_wadMisc.misc.savegame.length, 0, 0, 0);
				g_memcard.substage = 0x12;
				g_memcard.sync = 0;
				break;
			}
		case 18:
			if (Music.loading == 0) {
				int *saveWad;
				saveWad = (int *)MemSlotsUpperView.moby_joint_cache;
				g_memcard.substage = 0x13;
				g_memcard.addr = (char *)saveWad + saveWad[4];
			}
			g_memcard.sync = 0;
			break;
		case 19:
			if (g_memcard.memcards[g_memcard.slot].oldsave != 0) {
				g_memcard.err = 0x2718;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			if (g_memcard.memcards[g_memcard.slot].saveslot < 0) {
				g_memcard.err = 0x27;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			g_memcard.level = 0;
			g_memcard.substage = 0;
			g_memcard.stage = 0x14;
		case 20:
			switch (g_memcard.substage) {
				case 0:
					sprintf((char *)name_buffer, SAVEGAME_SLOT, g_memcard.memcards[g_memcard.slot].saveslot);
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, (char *)name_buffer, 2) == 0) g_memcard.substage = 1;
					break;
				case 1:
					if (g_memcard.res >= 0) {
						g_memcard.file = g_memcard.res;
						totalSize = memcard_GetDataSize(mc_gamedata);
						totalSize += memcard_GetDataSize(mc_leveldata) * 15;
						g_memcard.size = totalSize + 8;
						if (sceMcWrite(g_memcard.file, g_memcard.addr, g_memcard.size) == 0) g_memcard.substage = 2;
					} else {
						g_memcard.err = 0x2B;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
					}
					break;
				case 2:
					if (g_memcard.res == g_memcard.size) {
						if (sceMcClose(g_memcard.file) == 0) g_memcard.substage = 3;
					} else {
						g_memcard.errslot = g_memcard.slot;
						if (g_memcard.res >= 0) {
							g_memcard.err = 0xB;
							if (sceMcClose(g_memcard.file) == 0) {
								g_memcard.stage = 0;
								g_memcard.slot = 0;
								g_memcard.sync = 0;
							}
						} else {
							if (g_memcard.res == -4) g_memcard.err = 0x28;
							else if (g_memcard.res == -3) g_memcard.err = 0x29;
							else if (g_memcard.res == -2) g_memcard.err = 0x2A;
							else g_memcard.err = 0x2D;
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
					}
					break;
				case 3:
					if (g_memcard.res != 0) {
						g_memcard.err = 0x2C;
						g_memcard.errslot = g_memcard.slot;
					}
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
			}
			break;
		case 32:
			g_memcard.stage = 33;
			g_memcard.substage = 0;
			g_memcard.level = 0;
			/* fall through */
		case 33:
			switch (g_memcard.substage) {
				case 0:
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port,
						g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_NET, 1) == 0)
						g_memcard.substage = 1;
					break;
				case 1:
					if (g_memcard.res >= 0) {
						g_memcard.addr = (char *)mc_gameprepbuff;
						g_memcard.file = g_memcard.res;
						g_memcard.size = memcard_GetDataSize(mc_netdata);
						if (sceMcRead(g_memcard.file,
							g_memcard.addr, g_memcard.size) == 0)
							g_memcard.substage = 2;
						break;
					}
					g_memcard.err = 0x2E;
					g_memcard.errslot = g_memcard.slot;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 2:
					if (g_memcard.res == g_memcard.size) {
						if (sceMcClose(g_memcard.file) == 0) g_memcard.substage = 3;
						break;
					}
					g_memcard.errslot = g_memcard.slot;
					if (g_memcard.res >= 0) {
						g_memcard.err = 0x2F;
						if (sceMcClose(g_memcard.file) == 0) {
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
						break;
					}
					if (g_memcard.res == -5) g_memcard.err = 0x30;
					else if (g_memcard.res == -4) g_memcard.err = 0x31;
					else if (g_memcard.res == -3) g_memcard.err = 0x32;
					else if (g_memcard.res == -2) g_memcard.err = 0x33;
					else g_memcard.err = 0x34;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 3:
					if (g_memcard.res != 0) {
						g_memcard.err = 0x35;
						g_memcard.errslot = g_memcard.slot;
					} else {
						g_memcard.memcards[g_memcard.slot].oldsave = memcard_RestoreData((char *)mc_gameprepbuff, (char *)mc_gameprepbuff + g_memcard.size, 0, mc_netdata);
					}
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
			}
			break;
		case 34:
			g_memcard.stage = 35;
			g_memcard.substage = 0;
			g_memcard.level = 0;
			/* fall through */
		case 35:
			switch (g_memcard.substage) {
				case 0:
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port,
						g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_NET, 2) == 0)
						g_memcard.substage = 1;
					break;
				case 1:
					if (g_memcard.res >= 0) {
						g_memcard.file = g_memcard.res;
						g_memcard.size = memcard_GetDataSize(mc_netdata) + 8;
						if (sceMcWrite(g_memcard.file,
							g_memcard.addr, g_memcard.size) == 0)
							g_memcard.substage = 2;
						break;
					}
					g_memcard.err = 0x36;
					g_memcard.errslot = g_memcard.slot;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 2:
					if (g_memcard.res == g_memcard.size) {
						if (sceMcClose(g_memcard.file) == 0) g_memcard.substage = 3;
						break;
					}
					g_memcard.errslot = g_memcard.slot;
					if (g_memcard.res >= 0) {
						g_memcard.err = 0x37;
						if (sceMcClose(g_memcard.file) == 0) {
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
						break;
					}
					if (g_memcard.res == -4) g_memcard.err = 0x38;
					else if (g_memcard.res == -3) g_memcard.err = 0x39;
					else if (g_memcard.res == -2) g_memcard.err = 0x3A;
					else g_memcard.err = 0x3B;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 3:
					if (g_memcard.res != 0) {
						g_memcard.err = 0x3C;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
						break;
					}
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
			}
			break;
		case 24:
			g_memcard.stage = 0x19;
			g_memcard.substage = 0;
			g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked = 1;
		case 25: {
				int region = g_memcard.substage / 5;
				int saveNumber = g_memcard.substage % 5;
				switch (region) {
					case 0: sprintf((char *)name_buffer, mcRC3SaveUS, saveNumber); break;
					case 1: sprintf((char *)name_buffer, mcRC3SaveEU, saveNumber); break;
					case 2: sprintf((char *)name_buffer, mcRC3SaveJP, saveNumber); break;
					case 3: *(unsigned char *)name_buffer = 0; break;
				}
				if (*(unsigned char *)name_buffer == 0) {
					g_memcard.stage = 0x1C;
					g_memcard.sync = 0;
				} else if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, (char *)name_buffer, 1) == 0) {
					g_memcard.stage = 0x1A;
				}
				break;
			}
		case 26:
			if (g_memcard.res >= 0) {
				g_memcard.file = g_memcard.res;
				if (sceMcRead(g_memcard.file, mc_gameprepbuff, 0x2800) == 0) g_memcard.stage = 0x1B;
			} else {
				g_memcard.sync = 0;
				g_memcard.stage = 0x19;
				g_memcard.substage = (g_memcard.substage / 5 + 1) * 5;
			}
			break;
		case 27:
			if (g_memcard.res >= 0x2800) {
				memcardChunk_t *ent;
				if (sceMcClose(g_memcard.file) != 0) return;
				if (memcard_TestChecksum((int *)(mc_gameprepbuff + 8)) != 0) {
					ent = (memcardChunk_t *)((mc_gameprepbuff + 8) + 8);
					while (ent->type != -1) {
						if (ent->type == 10) {
							HeroSave.OldGameSaveData |= 0x40;
							if (ent->d[0x1F] != 0) {
								HeroSave.OldGameSaveData |= 1;
								g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked++;
							}
							break;
						}
						ent = (memcardChunk_t *)((unsigned char *)ent + ((ent->size + 3) / 4 * 4 + 8));
					}
				}
				g_memcard.substage++;
			} else {
				g_memcard.substage = (g_memcard.substage / 5 + 1) * 5;
			}
			g_memcard.stage = 0x19;
			g_memcard.sync = 0;
			break;
		case 28:
			g_memcard.stage = 0x1D;
			g_memcard.substage = 0;
			g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked++;
		case 29:
			switch (g_memcard.substage / 5) {
				case 0: sprintf((char *)name_buffer, mcGCSaveUS, g_memcard.substage % 4); break;
				case 1: sprintf((char *)name_buffer, mcGCSaveEU, g_memcard.substage % 4); break;
				case 2: sprintf((char *)name_buffer, mcGCSaveJP, g_memcard.substage % 4); break;
				case 3: sprintf((char *)name_buffer, mcGCSaveKR, g_memcard.substage % 4); break;
				case 4: *(unsigned char *)name_buffer = 0; break;
			}
			if (*(unsigned char *)name_buffer == 0) {
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port, g_memcard.memcards[g_memcard.slot].slot, (char *)name_buffer, 1) == 0) {
				g_memcard.stage = 0x1E;
			}
			break;
		case 30:
			if (g_memcard.res >= 0) {
				g_memcard.file = g_memcard.res;
				if (sceMcRead(g_memcard.file, mc_gameprepbuff, 0x2800) == 0) g_memcard.stage = 0x1F;
			} else {
				g_memcard.sync = 0;
				g_memcard.stage = 0x1D;
				g_memcard.substage = (g_memcard.substage / 5 + 1) * 5;
			}
			break;
		case 31:
			if (g_memcard.res >= 0x2800) {
				memcardChunk_t *ent;
				if (sceMcClose(g_memcard.file) != 0) return;
				if (memcard_TestChecksum((int *)(mc_gameprepbuff + 8)) != 0) {
					ent = (memcardChunk_t *)((mc_gameprepbuff + 8) + 8);
					while (ent->type != -1) {
						if (ent->type == 10) {
							unsigned char *d = ent->d;
							HeroSave.OldGameSaveData |= 0x80;
							if (d[0x29] != 0) { HeroSave.OldGameSaveData |= 2; g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked++; }
							if (d[0x1D] != 0) { HeroSave.OldGameSaveData |= 4; g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked++; }
							if (d[0x25] != 0) { HeroSave.OldGameSaveData |= 8; g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked++; }
							if (d[0x2D] != 0) { HeroSave.OldGameSaveData |= 0x10; g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked++; }
							if (d[0x1C] != 0) { HeroSave.OldGameSaveData |= 0x20; g_memcard.memcards[g_memcard.slot].RC1and2_weapons_checked++; }
							break;
						}
						ent = (memcardChunk_t *)((unsigned char *)ent + ((ent->size + 3) / 4 * 4 + 8));
					}
				}
				g_memcard.substage++;
			} else {
				g_memcard.substage = (g_memcard.substage / 5 + 1) * 5;
			}
			g_memcard.stage = 0x1D;
			g_memcard.sync = 0;
			break;
		case 38:
			g_memcard.stage = 39;
			g_memcard.substage = 0;
			g_memcard.level = 0;
			/* fall through */
		case 39:
			switch (g_memcard.substage) {
				case 0:
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port,
						g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_PATCH, 1) == 0)
						g_memcard.substage = 1;
					break;
				case 1:
					if (g_memcard.res >= 0) {
						g_memcard.file = g_memcard.res;
						g_memcard.size = g_memcard.memcards[g_memcard.slot].patch_size;
						if (sceMcRead(g_memcard.file,
							g_memcard.addr, g_memcard.size) == 0)
							g_memcard.substage = 2;
						break;
					}
					g_memcard.err = 0x3D;
					g_memcard.errslot = g_memcard.slot;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 2:
					if (g_memcard.res == g_memcard.size) {
						if (sceMcClose(g_memcard.file) == 0) g_memcard.substage = 3;
						break;
					}
					g_memcard.errslot = g_memcard.slot;
					if (g_memcard.res >= 0) {
						g_memcard.err = 0x3E;
						if (sceMcClose(g_memcard.file) == 0) {
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
						break;
					}
					if (g_memcard.res == -5) g_memcard.err = 0x3F;
					else if (g_memcard.res == -4) g_memcard.err = 0x40;
					else if (g_memcard.res == -3) g_memcard.err = 0x41;
					else if (g_memcard.res == -2) g_memcard.err = 0x42;
					else g_memcard.err = 0x43;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 3:
					if (g_memcard.res != 0) {
						g_memcard.err = 0x44;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
						break;
					}
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
			}
			break;
		case 36:
			if ((unsigned int)((g_memcard.memcards[g_memcard.slot].free << 10) + 0x10000)
				< (unsigned int)g_memcard.memcards[g_memcard.slot].patch_size) {
				g_memcard.errslot = g_memcard.slot;
				g_memcard.err = 0x48;
				g_memcard.stage = 0;
				g_memcard.slot = 0;
				g_memcard.sync = 0;
				break;
			}
			g_memcard.substage = 0;
			g_memcard.stage = 37;
			g_memcard.level = 0;
			/* fall through */
		case 37:
			switch (g_memcard.substage) {
				case 0:
					if (sceMcOpen(g_memcard.memcards[g_memcard.slot].port,
						g_memcard.memcards[g_memcard.slot].slot, SAVEGAME_PATCH, 0x202) == 0)
						g_memcard.substage = 1;
					break;
				case 1:
					if (g_memcard.res >= 0) {
						g_memcard.file = g_memcard.res;
						g_memcard.size = g_memcard.memcards[g_memcard.slot].patch_size;
						if (sceMcWrite(g_memcard.file, g_memcard.addr, g_memcard.size) == 0) g_memcard.substage = 2;
					} else {
						g_memcard.err = 0x45;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
					}
					break;
				case 2:
					if (g_memcard.res == g_memcard.size) {
						if (sceMcClose(g_memcard.file) == 0)
							g_memcard.substage = 3;
						break;
					}
					g_memcard.errslot = g_memcard.slot;
					if (g_memcard.res >= 0) {
						g_memcard.err = 0x46;
						if (sceMcClose(g_memcard.file) == 0) {
							g_memcard.stage = 0;
							g_memcard.slot = 0;
							g_memcard.sync = 0;
						}
						break;
					}
					if (g_memcard.res == -4) g_memcard.err = 0x47;
					else if (g_memcard.res == -3) g_memcard.err = 0x48;
					else if (g_memcard.res == -2) g_memcard.err = 0x49;
					else g_memcard.err = 0x4A;
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
				case 3:
					if (g_memcard.res != 0) {
						g_memcard.err = 0x4B;
						g_memcard.errslot = g_memcard.slot;
						g_memcard.stage = 0;
						g_memcard.slot = 0;
						g_memcard.sync = 0;
						break;
					}
					g_memcard.stage = 0;
					g_memcard.slot = 0;
					g_memcard.sync = 0;
					break;
			}
			break;
	}
}

GAME_SECTION(memcard_MakeWholeSave) void memcard_MakeWholeSave(char *addr)
{
	int i;
	*(int *)addr = memcard_GetDataSize(mc_gamedata);
	*(int *)(addr + 4) = memcard_GetDataSize(mc_leveldata);
	addr += 8;
	addr += memcard_PrepData(addr, 0, mc_gamedata);
	for (i = 0; i < 0xf; i++) {
		addr += memcard_PrepData(addr, i, mc_leveldata);
	}
}

GAME_SECTION(memcard_Init) void memcard_Init()
{
	sceMcInit();
}

GAME_SECTION(memcard_GetDataSize) int memcard_GetDataSize(mc_data *p)
{
	int size = 8;
	while (p->addr) {
		size += 8;
		size += p->size;
		p++;
		size = (size + 3) & ~3;
	}
	return size + 8;
}

GAME_SECTION(_memcard_Checksum) int _memcard_Checksum(char *addr, int size)
{
	char *end = addr + size;
	unsigned int crc = 0xedb88320;
	while (addr < end) {
		int j;
		crc ^= (unsigned char)*addr++ << 8;
		for (j = 7; j >= 0; j--) {
			if (crc & 0x8000) crc = (crc << 1) ^ 0x1f45;
			else crc <<= 1;
		}
	}
	return crc & 0xffff;
}

GAME_SECTION(memcard_Checksum) int memcard_Checksum(char *addr, int size)
{
	if (memcard_GetDataSize(mc_gamedata) < size) return 0;
	return _memcard_Checksum(addr, size);
}

GAME_SECTION(memcard_TestChecksum) bool memcard_TestChecksum(int *p)
{
	int sum = p[1];
	int size = p[0];
	bool ret = false;
	if (sum != 0) ret = memcard_Checksum((char *)(p + 2), size) == sum;
	return ret;
}

GAME_SECTION(memcard_PrepData) int memcard_PrepData(char *addr, int index, mc_data *mcd)
{
	int *p = (int *)(addr + 8);
	int size = 0;
	int i;
	for (i = 0; mcd[i].addr; i++) {
		char *src = (char *)mcd[i].addr + index * mcd[i].size;
		size += 8;
		p[0] = mcd[i].iff;
		p[1] = mcd[i].size;
		p += 2;
		if (mcd[i].iff == 6000) {
			FastMemSet(p, 0, mcd[i].size);
		} else {
			FastMemCopy(p, src, mcd[i].size);
		}
		p = (int *)((char *)p + mcd[i].size);
		size += mcd[i].size;
		p = (int *)(((int)p + 3) & ~3);
		size = (size + 3) & ~3;
	}
	size += 8;
	p[1] = 0;
	p[0] = -1;
	*(int *)(addr + 4) = memcard_Checksum(addr + 8, size);
	*(int *)addr = size;
	return size + 8;
}

GAME_SECTION(memcard_RestoreInfo) void memcard_RestoreInfo(char *addr, int slot, int index)
{
	g_memcard.memcards[slot].info[index].bad = memcard_TestChecksum((int *)addr) == 0;
	addr += 0x10;
	g_memcard.memcards[slot].info[index].level = *(int *)addr;
	addr += 0xc;
	g_memcard.memcards[slot].info[index].bolts = *(int *)addr;
	g_memcard.memcards[slot].info[index].completes = (unsigned char)addr[0x26];
	addr += 0x44;
	g_memcard.memcards[slot].info[index].elapsedTime = *(int *)addr;
	addr += 0xc;
	g_memcard.memcards[slot].info[index].saveTime = *(sceCdCLOCK *)addr;
	g_memcard.memcards[slot].info[index].savedDifficultyLevel = *(int *)(addr + 0x1c);
}

GAME_SECTION(memcard_RestoreData) int memcard_RestoreData(char *addr, char *end, int index, mc_data *mcd)
{
	int errors;
	int size;
	int i;
	int blocksize;
	char *dest;
	char *src;

	if (memcard_TestChecksum((int *)addr) == 0) return 1;
	addr += 8;
	errors = 0;
	size = 8;
	for (i = 0; mcd[i].addr != 0; i++) mcd[i].mark = 0;
	while (addr < end && *(int *)addr != -1) {
		for (i = 0; mcd[i].addr != 0; i++) {
			if (mcd[i].iff == *(int *)addr) break;
		}
		if (mcd[i].addr != 0) {
			dest = (char *)mcd[i].addr + index * mcd[i].size;
			if (((int *)addr)[1] == mcd[i].size) {
				mcd[i].mark = 1;
				blocksize = mcd[i].size;
			} else if (((int *)addr)[1] < mcd[i].size) {
				blocksize = ((int *)addr)[1];
				mcd[i].mark = -1;
			} else {
				mcd[i].mark = -2;
				blocksize = mcd[i].size;
			}
			src = addr + 8;
			if (memcmp(dest, src, blocksize)) g_loaderr++;
			if (mcd[i].iff != 6000) {
				FastMemCopy(dest, src, blocksize);
				size += 8 + ((blocksize + 3) & ~3);
			} else {
				size += 8 + ((((int *)addr)[1] + 3) & ~3);
			}
		} else {
			errors++;
		}
		addr += 8 + ((((int *)addr)[1] + 3) & ~3);
	}
	size += 8;
	if (size != memcard_GetDataSize(mcd)) errors++;
	addr += 8;
	for (i = 0; mcd[i].addr != 0 && mcd[i].iff != *(int *)addr; i++) {
		if (mcd[i].mark <= 0) errors++;
	}
	g_memcard.memcards[g_memcard.slot].oldsave = errors;
	return errors;
}

GAME_SECTION(memcard_LoadNet) bool memcard_LoadNet()
{
	if (g_memcard.nextstage < 0) {
		g_memcard.nextslot = 0;
		g_memcard.nextstage = 0x20;
	}
	return g_memcard.nextstage == 0x20;
}

GAME_SECTION(memcard_SaveNet) int memcard_SaveNet()
{
	sceCdReadClock(&LastSaveTime);
	sceScfGetLocalTimefromRTC(&LastSaveTime);
	if (g_memcard.useslot == -1) return 0;
	if (g_memcard.autosave && g_memcard.stage < 3 && g_memcard.nextstage < 0) {
		g_memcard.addr = (char *)mc_gameprepbuff;
		memcard_PrepData((char *)mc_gameprepbuff, 0, mc_netdata);
		if (g_memcard.nextstage < 0) {
			g_memcard.nextstage = 0x22;
			g_memcard.nextslot = g_memcard.useslot;
		}
	}
	return g_memcard.nextstage == 0x22;
}

GAME_SECTION(memcard_LoadPatch) int memcard_LoadPatch(unsigned char *buffer_start, unsigned int buffer_size)
{
	FastMemZero(buffer_start, buffer_size);
	if (g_memcard.useslot == -1) return 0;
	if (buffer_size < g_memcard.memcards[g_memcard.useslot].patch_size) return 0;
	if (g_memcard.nextstage < 0) {
		g_memcard.nextslot = g_memcard.useslot;
		g_memcard.nextstage = 0x26;
	}
	g_memcard.addr = (char *)buffer_start;
	return g_memcard.nextstage == 0x26;
}

GAME_SECTION(memcard_PatchLoaded) int memcard_PatchLoaded(int *p)
{
	if (g_memcard.stage < 3 && g_memcard.nextstage < 0) return *p;
	return -1;
}

JUNK_ASM(func_004692B8,
	"\tsltiu $2, $2, 0x1\n"
	"\tnop\n"
	"\taddiu $2, $0, -0x1\n"
	"\tnop\n");

GAME_SECTION(memcard_Save) int memcard_Save(int force)
{
	sceCdReadClock(&LastSaveTime);
	sceScfGetLocalTimefromRTC(&LastSaveTime);
	if (g_memcard.useslot == -1 || g_memcard.memcards[g_memcard.useslot].saveslot < 0) return force == 0;
	g_memcard.autosave |= force;
	if (g_memcard.autosave) {
		if (!force) MCSTATE_SetCommand(7, 0, 0, 0);
		if (g_memcard.autosave && g_memcard.stage < 3 && g_memcard.nextstage < 0) {
			g_memcard.level = GetLevelIndex(GetLevel());
			g_memcard.memcards[0].info[g_memcard.memcards[0].saveslot].bolts = HeroSave.bolts;
			g_memcard.memcards[0].info[g_memcard.memcards[0].saveslot].level = GetLevel();
			g_memcard.memcards[0].info[g_memcard.memcards[0].saveslot].elapsedTime = GetElapsedTime();
			g_memcard.memcards[0].info[g_memcard.memcards[0].saveslot].saveTime = LastSaveTime;
			g_memcard.memcards[0].info[g_memcard.memcards[0].saveslot].completes = GetGameCompleted();
			g_memcard.memcards[0].info[g_memcard.memcards[0].saveslot].savedDifficultyLevel = TN_savedDifficultyLevel;
			memcard_PrepData((char *)mc_gameprepbuff, 0, mc_gamedata);
			memcard_PrepData((char *)mc_levelprepbuff, g_memcard.level, mc_leveldata);
			if (g_memcard.nextstage < 0) {
				g_memcard.nextstage = 0xf;
				g_memcard.nextslot = g_memcard.useslot;
			}
		}
	}
	return g_memcard.nextstage == 0xf;
}

GAME_SECTION(memcard_cleanupbeforesession) void memcard_cleanupbeforesession()
{
}

GAME_SECTION(DNAS_ExtractPatch) int DNAS_ExtractPatch(unsigned char *buffer_start, unsigned int buffer_size, unsigned int *DNAS_res)
{
	int ret = 0;
	unsigned char *patch_addr = buffer_start + 8;
	int personalize_len = *(int *)buffer_start;
	unsigned int extract_len;
	int r;
	unsigned int i;
	if (*(int *)(buffer_start + 4) != _memcard_Checksum((char *)patch_addr, personalize_len)) {
		*DNAS_res = 0;
		return 9;
	}
	if ((*DNAS_res = sceDNAS2InstInit_nohdd()) == 0) {
		if ((*DNAS_res = sceDNAS2InstExtractDataLength_nohdd(personalize_len, patch_addr, &extract_len)) & 0x80000000) {
			ret = 4;
		} else if (buffer_size - 8 < extract_len) {
			*DNAS_res = extract_len;
			ret = 7;
		} else if ((*DNAS_res = sceDNAS2InstExtractData_nohdd(personalize_len, extract_len, patch_addr)) & 0x80000000) {
			ret = 5;
		} else {
			*DNAS_res = extract_len;
		}
		r = sceDNAS2InstShutdown_nohdd();
		if (r < 0 && ret == 0) {
			*DNAS_res = r;
			ret = 6;
		}
	} else {
		ret = 1;
	}
	if (ret != 0) {
		for (i = 0; i < buffer_size; i++) {
			buffer_start[i] = 0;
		}
	}
	return ret;
}
