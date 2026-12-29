#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "network/nw.h"
#include "camera.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
#include "mobyutil.h"

void Moby2dReset() __asm__("Moby2dReset");
void TransitionPost_MultiPlayer() __asm__("TransitionPost_MultiPlayer");
void Transition_LobbyDrawTitle() __asm__("Transition_LobbyDrawTitle");
void SetupGifPaging(int) __asm__("SetupGifPaging");
void DoGifPaging() __asm__("DoGifPaging");
void Transition_DrawBootLoadTexture() __asm__("Transition_DrawBootLoadTexture");
void TransitionDraw_Lobby() __asm__("TransitionDraw_Lobby");
typedef struct lobbyTransition {
	/* 0x00 */ int state;
	/* 0x04 */ int timer;
	/* 0x08 */ int arg;
	/* 0x0c */ int unk0c;
	/* 0x10 */ int randomValue;
	/* 0x14 */ float scale;
} lobbyTransition_t;
typedef struct gameControllerData {
	/* 0x0000 */ char unk00[0x1390];
	/* 0x1390 */ char mapName[0x20];
	/* 0x13b0 */ char gameName[0x20];
	/* 0x13d0 */ char unk13d0[0x3a0];
	/* 0x1770 */ lobbyTransition_t lobby;
} gameControllerData_t;
extern gameControllerData_t g_GameControllerData __asm__("g_GameControllerData");
int MB_randRangeInt(int min, int max) __asm__("MB_randRangeInt");
void Transition_LoadWad(int, int) __asm__("Transition_LoadWad");
int TransitionPre_Lobby(int arg) __asm__("TransitionPre_Lobby");
float g_xGameName __asm__("g_xGameName") GAME_GP_DATA = 0;
float g_yGameName __asm__("g_yGameName") GAME_GP_DATA = 0;
float g_xMapName __asm__("g_xMapName") GAME_GP_DATA = 0;
float g_yMapName __asm__("g_yMapName") GAME_GP_DATA = 0;
unsigned long g_Map_Color __asm__("g_Map_Color") GAME_GP_DATA = 0;
extern tNW_Info g_nwInfo __asm__("g_nwInfo");
void FontPrintScaled(float x, float y, unsigned long color, const char *text, int len, float scale) __asm__("FontPrintScaled");
void TransitionMP_DrawTitleText() __asm__("TransitionMP_DrawTitleText");
void *Moby2dGetPtr(int) __asm__("Moby2dGetPtr");
float FastAddRots(float, float) __asm__("FastAddRots");
void UpdateMobyAnim(void *) __asm__("UpdateMobyAnim");
void AnimEvaluateResolve(void *) __asm__("AnimEvaluateResolve");
void PostUpdateMoby(void *) __asm__("PostUpdateMoby");
void TransitionMP_UpdateMoby() __asm__("TransitionMP_UpdateMoby");
extern SCRN Scrn __asm__("Scrn");
float D_220FEC __asm__("D_220FEC") GAME_GP_DATA = 0;
float D_220FF0 __asm__("D_220FF0") GAME_GP_DATA = 0;
float D_220FF4 __asm__("D_220FF4") GAME_GP_DATA = 0;
float D_220FF8 __asm__("D_220FF8") GAME_GP_DATA = 0;
void DrawRectOverlay(int, int, int, int, unsigned long) __asm__("DrawRectOverlay");
void TransitionMP_DrawOverlay() __asm__("TransitionMP_DrawOverlay");


extern tNW_GameSettings *g_NW_GameSettings __asm__("g_NW_GameSettings");
struct tNW_GameOptions { // 0x58
	/* 0x00 */ signed char gameFlags[59];
	/* 0x3b */ char pad3b;
	/* 0x3c */ unsigned int weaponFlags;
	/* 0x40 */ signed char pointValues[11];
	/* 0x4b */ unsigned char upgradeTimerMultipliers[11];
	/* 0x56 */ char pad56[2];
};
extern tNW_GameOptions g_LocalGameOptions __asm__("g_LocalGameOptions");
int nFluxingAlpha __asm__("D_220F24") GAME_GP_DATA = 0;
int nDir __asm__("D_220F28") GAME_GP_DATA = 0;
float nFontYPosition __asm__("D_220F2C") GAME_GP_DATA = 0;
extern unsigned char SettingsLanguage[] __asm__("D_171DF5");
extern char *tm_sLoadingString[] __asm__("D_3E57C0");
void FontPrintCenterScaledLarge(int, int, unsigned long, const char *, int, float) __asm__("FontPrintCenterScaledLarge");
int FastDecTimer(int *) __asm__("FastDecTimer");
void Transition_SetScreenFade(float) __asm__("Transition_SetScreenFade");
typedef struct mpTransition { // 0xa80
	/* 0x000 */ bool m_bDefaultArray[11];
	/* 0x00c */ int m_nMapIDUsed;
	/* 0x010 */ int m_Timer;
	/* 0x014 */ int m_State;
	/* 0x020 */ vec4 m_vCamPos;
	/* 0x030 */ vec4f m_vCamRot;
	/* 0x040 */ char m_sMapNames[10][32];
	/* 0x180 */ char m_sGameTypeString[32];
	/* 0x1a0 */ char m_sTimed[32];
	/* 0x1c0 */ char m_sNumberOfCTFS[32];
	/* 0x1e0 */ char m_sPlayerNames[32];
	/* 0x200 */ char m_sVehicles[32];
	/* 0x220 */ char m_sNodes[32];
	/* 0x240 */ char m_sBaseDefenses[32];
	/* 0x260 */ char m_sUnlimitedAmmo[32];
	/* 0x280 */ char m_sChargeBootsAlways[32];
	/* 0x2a0 */ char m_sSpawnWithWeapons[32];
	/* 0x2c0 */ char m_sWeaponsString[32];
	/* 0x2e0 */ char m_sSubTitles[11][32];
	/* 0x440 */ char m_sValues[11][32];
	/* 0x5a0 */ char m_sTipToDisplay[256];
	/* 0x6a0 */ char m_sMapName[32];
	/* 0x6c0 */ char m_sGameName[32];
	/* 0x6e0 */ char m_sWeaponsLbl[32];
	/* 0x700 */ char m_sVehiclesLbl[32];
	/* 0x720 */ char m_sGameLbls[7][32];
	/* 0x800 */ char m_sGameValues[7][32];
	/* 0x8e0 */ int m_numGameSettings;
	/* 0x8e4 */ char m_sGameTypeLbls[6][32];
	/* 0x9a4 */ char m_sGameTypeValues[6][32];
	/* 0xa64 */ int m_numGameTypes;
	/* 0xa68 */ bool m_displayBecauseValid;
	/* 0xa69 */ bool m_displayBecauseNotLobby;
	/* 0xa6c */ int m_nTipToShow;
	/* 0xa70 */ int m_nTimeInMinutes;
	/* 0xa74 */ bool m_bWeaponEnabledSniper;
	/* 0xa75 */ bool m_bWeaponEnabledMachineGunN60;
	/* 0xa76 */ bool m_bWeaponEnabledShotGunBlitz;
	/* 0xa77 */ bool m_bWeaponEnabledRocketLauncher;
	/* 0xa78 */ bool m_bWeaponEnabledBombLauncherGravity;
	/* 0xa79 */ bool m_bWeaponEnabledMineGlove;
	/* 0xa7a */ bool m_bWeaponEnabledSheepinator;
	/* 0xa7b */ bool m_bWeaponEnabledLavaGun;
} mpTransition_t;
extern mpTransition_t g_TransitionData_Multiplayer __asm__("g_TransitionData_Multiplayer");
extern lobbyTransition_t g_TransitionData_Lobby __asm__("g_TransitionData_Lobby");
int TransitionUpdate_Multiplayer(int almostDone) __asm__("TransitionUpdate_Multiplayer");
int TransitionUpdate_Lobby(int almostDone) __asm__("TransitionUpdate_Lobby");
int mpIsWeaponEnabled(unsigned int weapon) __asm__("mpIsWeaponEnabled");



char *msg_string(int) __asm__("msg_string");
char *GetMapName(int nLevel) __asm__("GetMapName");

float text_x __asm__("text_x") GAME_GP_DATA = 100.0f;
float text_x2 __asm__("text_x2") GAME_GP_DATA = 410.0f;
float text_yStart __asm__("text_yStart") GAME_GP_DATA = 75.0f;
float text_yOffset __asm__("text_yOffset") GAME_GP_DATA = 18.0f;
void FontPrintRightSmall(int, int, unsigned long, char *, int) __asm__("FontPrintRightSmall");
void TransitionMP_DrawTextData() __asm__("TransitionMP_DrawTextData");

float fScreenBlock __asm__("D_220FFC") GAME_GP_DATA = 0.125f;
float g_Splash_fWidthFactor[2] __asm__("g_Splash_fWidthFactor") GAME_GP_DATA = { 0.13f, 0.11f };
float g_Splash_fHeight __asm__("g_Splash_fHeight") GAME_GP_DATA = 60.0f;
float incX __asm__("incX") GAME_GP_DATA = 64.0f;
float incY __asm__("incY") GAME_GP_DATA = 64.0f;
float g_Splash_Top_x __asm__("g_Splash_Top_x") GAME_GP_DATA = 0.0f;
float g_Splash_Top_y[2] __asm__("g_Splash_Top_y") GAME_GP_DATA = { 15.0f, 0.0f };
float g_Splash_Bottom_y __asm__("g_Splash_Bottom_y") GAME_GP_DATA = 350.0f;
float g_Splash_fTopHeight __asm__("g_Splash_fTopHeight") GAME_GP_DATA = 60.0f;
unsigned long g_Splash_Color __asm__("g_Splash_Color") GAME_GP_DATA = 0xffffffff803c3c3c;
extern float g_Splash_fWidth __asm__("g_Splash_fWidth");
void VU1_addGSregister(unsigned int, unsigned long, bool) __asm__("VU1_addGSregister");
unsigned long GetEffectTex(int, int) __asm__("GetEffectTex");
void DrawSprite(float, float, float, float, int, int, int, int, unsigned long, unsigned long) __asm__("DrawSprite___dupe2");
void TransitionMP_DrawSplashArt() __asm__("TransitionMP_DrawSplashArt");














GAME_SECTION(TransitionPre_Lobby) int TransitionPre_Lobby(int arg)
{
	lobbyTransition_t *t = &g_GameControllerData.lobby;
	t->arg = arg;
	t->state = 0;
	t->timer = 0x5a;
	t->scale = 1.0f;
	t->unk0c = 0;
	t->randomValue = MB_randRangeInt(0x1a, 0x23);
	Transition_LoadWad(0, 0);
	return 1;
}

GAME_SECTION(TransitionUpdate_Lobby) int TransitionUpdate_Lobby(int almostDone)
{
	lobbyTransition_t *t = &g_TransitionData_Lobby;
	int done = 0;
	switch (g_TransitionData_Lobby.state) {
	case 0:
		if (FastDecTimer(&t->timer)) {
			g_TransitionData_Lobby.state = 1;
			t->timer = 0x5a;
		} else {
			t->scale = (float)t->timer / 90.0f;
		}
		break;
	case 1:
		if (FastDecTimer(&t->timer)) {
			g_TransitionData_Lobby.state = 2;
			t->timer = 0x1e;
		}
		t->scale = 0.0f;
		break;
	case 2:
		done = 0;
		if (FastDecTimer(&t->timer)) done = almostDone;
		t->scale = 1.0f - (float)g_TransitionData_Multiplayer.m_Timer / 30.0f;
		break;
	}
	Transition_SetScreenFade(0.0f);
	return done;
}

GAME_SECTION(TransitionDraw_Lobby) void TransitionDraw_Lobby()
{
	SetupGifPaging(1);
	Transition_DrawBootLoadTexture();
	Transition_LobbyDrawTitle();
	DoGifPaging();
}

GAME_SECTION(Transition_LobbyDrawTitle) void Transition_LobbyDrawTitle()
{
	int nCenterX = Scrn.size_x >> 1;
	unsigned long mptrans_titleRgba = (nFluxingAlpha << 24) | 0x66ccff;
	nFluxingAlpha += nDir * 2;
	if (nFluxingAlpha < 0x20) {
		nDir = 1;
	} else if (nFluxingAlpha > 0x80) {
		nDir = -1;
	}
	FontPrintCenterScaledLarge(nCenterX, (int)(nFontYPosition * (float)Scrn.size_y), mptrans_titleRgba, tm_sLoadingString[SettingsLanguage[0]], -1, 1.2f);
}

void TransitionPre_Multiplayer(unsigned int, unsigned int) __asm__("TransitionPre_Multiplayer");
GAME_SECTION(TransitionPre_Multiplayer) void TransitionPre_Multiplayer(unsigned int, unsigned int)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddiu $29, $29, -0x20\n"
		"\tdaddu $5, $0, $0\n"
		"\tsd $16, 0x0($29)\n"
		"\tdaddu $16, $4, $0\n"
		"\tsd $17, 0x8($29)\n"
		"\tsd $31, 0x10($29)\n"
		"\tdaddu $4, $0, $0\n"
		"\tjal Transition_LoadWad\n"
		"\tsw $0, -0x4fff($28)\n" /* g_SpaceScene */
		"\tmfc0 $4, $9\n"
		"\tsync.p\n"
		"\tjal srand\n"
		"\taddiu $16, $16, -0x1\n"
		"\tlui $2, %%hi(g_TransitionData_Multiplayer)\n"
		"\tdaddu $17, $2, $0\n"
		"\taddiu $3, $0, 0x1\n"
		"\taddiu $2, $2, %%lo(g_TransitionData_Multiplayer)\n"
		"\tsltiu $4, $16, 0xe\n"
		"\tbeqz $4, .L0054B43C\n"
		"\tsb $3, 0xa69($2)\n"
		"\tlui $2, %%hi(jtbl_003D4DC0_text)\n"
		"\tsll $3, $16, 2\n"
		"\taddiu $2, $2, %%lo(jtbl_003D4DC0_text)\n"
		"\taddu $3, $3, $2\n"
		"\tlw $4, 0x0($3)\n"
		"\tjr $4\n"
		"\tnop\n"
		"\tb .L0054B454\n"
		"\tdaddu $16, $0, $0\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x1\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x2\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x3\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x4\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x5\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x6\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x7\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x8\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0x9\n"
		"\tb .L0054B454\n"
		"\taddiu $16, $0, 0xa\n"
		".L0054B43C:\n"
		"\tdaddu $4, $0, $0\n"
		"\tjal MB_randRangeInt\n"
		"\taddiu $5, $0, 0xa\n"
		"\taddiu $3, $17, %%lo(g_TransitionData_Multiplayer)\n"
		"\tdaddu $16, $2, $0\n"
		"\tsb $0, 0xa69($3)\n"
		".L0054B454:\n"
		"\tsw $0, -0x4a4f($28)\n" /* g_GsTransitionAddress */
		"\taddiu $2, $0, -0x1\n"
		"\tsw $0, -0x4a47($28)\n" /* g_RawTransitionImageData */
		"\tbeq $16, $2, .L0054B4CC\n"
		"\tsb $0, -0x4a4b($28)\n" /* g_UploadTransitionImage */
		"\tjal Sync\n"
		"\taddiu $4, $0, 0x1\n"
		"\tlui $2, %%hi(D_001C2040)\n"
		"\tori $4, $0, 0x8000\n"
		"\taddiu $2, $2, %%lo(D_001C2040)\n"
		"\tsll $3, $16, 3\n"
		"\taddu $2, $2, $4\n"
		"\tlui $16, %%hi(D_0023AB00)\n"
		"\taddu $4, $2, $3\n"
		"\tlw $6, 0x43cc($2)\n"
		"\tlw $9, 0x43d8($4)\n"
		"\tdaddu $3, $4, $0\n"
		"\taddiu $16, $16, %%lo(D_0023AB00)\n"
		"\tlw $7, 0x43dc($3)\n"
		"\taddu $6, $9, $6\n"
		"\tlw $5, 0xa8($16)\n"
		"\tdaddu $4, $0, $0\n"
		"\tdaddu $8, $0, $0\n"
		"\tdaddu $9, $0, $0\n"
		"\tjal Load\n"
		"\tdaddu $10, $0, $0\n"
		"\tlw $3, 0xa8($16)\n"
		"\taddiu $2, $0, 0x1\n"
		"\tsb $2, -0x4a4b($28)\n" /* g_UploadTransitionImage */
		"\tsw $3, -0x4a47($28)\n" /* g_RawTransitionImageData */
		".L0054B4CC:\n"
		"\taddiu $17, $17, %%lo(g_TransitionData_Multiplayer)\n"
		"\taddiu $2, $0, 0x1\n"
		"\tlui $4, %%hi(g_gameType)\n"
		"\tlw $4, %%lo(g_gameType)($4)\n"
		"\taddiu $3, $0, 0x1\n"
		"\tbne $4, $3, .L0054B4F8\n"
		"\tsb $2, 0xa68($17)\n"
		"\tjal VoiceProcess\n"
		"\tnop\n"
		"\tjal nwUpdate\n"
		"\tnop\n"
		".L0054B4F8:\n"
		"\tlbu $2, 0xa69($17)\n"
		"\tbeqz $2, .L0054B560\n"
		"\tlw $2, -0x7997($28)\n" /* g_NW_GameSettings */
		"\taddiu $16, $17, 0x6a0\n"
		"\tjal GetMapName\n"
		"\tlh $4, 0x1a4($2)\n"
		"\tdaddu $4, $16, $0\n"
		"\tjal strcpy\n"
		"\tdaddu $5, $2, $0\n"
		"\tlui $3, %%hi(g_nwInfo)\n"
		"\taddiu $3, $3, %%lo(g_nwInfo)\n"
		"\tlw $2, 0x258($3)\n"
		"\tbnel $2, $0, .L0054B540\n"
		"\tlbu $2, 0xa68($17)\n"
		"\taddiu $5, $3, 0x19c\n"
		"\tjal strcpy\n"
		"\taddiu $4, $17, 0x6c0\n"
		"\tlbu $2, 0xa68($17)\n"
		".L0054B540:\n"
		"\tbeqz $2, .L0054B584\n"
		"\tnop\n"
		"\tjal TransitionMP_SetupCommonRulesText\n"
		"\tnop\n"
		"\tjal TransitionMP_SetupGameRulesText\n"
		"\tnop\n"
		"\tb .L0054B584\n"
		"\tnop\n"
		".L0054B560:\n"
		"\taddiu $4, $0, 0x1a5a\n"
		"\tjal msg_string\n"
		"\taddiu $16, $17, 0x6a0\n"
		"\tdaddu $4, $16, $0\n"
		"\tjal strcpy\n"
		"\tdaddu $5, $2, $0\n"
		"\tlui $3, %%hi(D_220EE8)\n"
		"\tlbu $2, %%lo(D_220EE8)($3)\n"
		"\tsb $2, 0x6c0($17)\n"
		".L0054B584:\n"
		"\tjal TransitionMP_SetupSpinningMoby\n"
		"\tnop\n"
		"\tld $16, 0x0($29)\n"
		"\taddiu $2, $0, 0x1\n"
		"\tld $17, 0x8($29)\n"
		"\tld $31, 0x10($29)\n"
		"\tjr $31\n"
		"\taddiu $29, $29, 0x20\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(TransitionPre_Multiplayer) : : : "memory");
}

GAME_SECTION(TransitionPost_MultiPlayer) void TransitionPost_MultiPlayer()
{
	Moby2dReset();
}

extern char s_fmtNumber[] __asm__("D_220F40");
extern char s_fmtMinutes[] __asm__("D_220F48");
char s_numPlayersStr[8] __asm__("TransitionMP_NumPlayersStr") GAME_GP_DATA = {0};
char s_timeLimitStr[8] __asm__("TransitionMP_TimeLimitStr") GAME_GP_DATA = {0};
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
void TransitionMP_SetupCommonRulesText() __asm__("TransitionMP_SetupCommonRulesText");
GAME_SECTION(TransitionMP_SetupCommonRulesText) void TransitionMP_SetupCommonRulesText()
{
	int i;
	char *pszOff;
	char *pszOn;
	char *pszGameType;
	char *pszPickups;
	i = 2;
	strcpy(g_TransitionData_Multiplayer.m_sWeaponsLbl, msg_string(0x116d));
	strcpy(g_TransitionData_Multiplayer.m_sVehiclesLbl, msg_string(0xf41));
	strcpy(g_TransitionData_Multiplayer.m_sGameLbls[0], msg_string(0x2ea3));
	strcpy(g_TransitionData_Multiplayer.m_sGameLbls[1], msg_string(0x1005));
	if (*(unsigned char *)&g_NW_GameSettings->gameRules) {
		strcpy(g_TransitionData_Multiplayer.m_sGameLbls[2], msg_string(0xf51));
		i = 3;
	}
	strcpy(g_TransitionData_Multiplayer.m_sGameLbls[i++], msg_string(0x2ec5));
	strcpy(g_TransitionData_Multiplayer.m_sGameLbls[i++], msg_string(0x3486));
	strcpy(g_TransitionData_Multiplayer.m_sGameLbls[i++], msg_string(0x341f));
	strcpy(g_TransitionData_Multiplayer.m_sGameLbls[i++], msg_string(0x3420));
	g_TransitionData_Multiplayer.m_numGameSettings = i;
	pszOff = msg_string(0xf3f);
	pszOn = msg_string(0xf3e);
	i = 0;
	switch (*(unsigned char *)&g_NW_GameSettings->gameRules) {
	case 0:
		pszGameType = msg_string(0x2ea1);
		break;
	case 1:
		pszGameType = msg_string(0x23f3);
		break;
	case 2:
		pszGameType = msg_string(0xf31);
		break;
	case 3:
		pszGameType = msg_string(0x2ec7);
		break;
	case 4:
		pszGameType = msg_string(0x2ec8);
		break;
	default:
		pszGameType = pszOff;
		break;
	}
	strcpy(g_TransitionData_Multiplayer.m_sGameValues[i], pszGameType);
	i = 2;
	sprintf(s_numPlayersStr, s_fmtNumber, (unsigned char)g_NW_GameSettings->numPlayers);
	strcpy(g_TransitionData_Multiplayer.m_sGameValues[1], s_numPlayersStr);
	if (*(unsigned char *)&g_NW_GameSettings->gameRules) {
		if (g_LocalGameOptions.gameFlags[0x18]) {
			sprintf(s_timeLimitStr, s_fmtMinutes, g_LocalGameOptions.gameFlags[0x18]);
			i = 3;
			strcpy(g_TransitionData_Multiplayer.m_sGameValues[2], s_timeLimitStr);
		} else {
			i = 3;
			strcpy(g_TransitionData_Multiplayer.m_sGameValues[2], msg_string(0x1328));
		}
	}
	if (g_LocalGameOptions.gameFlags[0x30]) pszPickups = msg_string(0x311a);
	else pszPickups = (g_LocalGameOptions.gameFlags[0x2f] > 0) ? pszOn : pszOff;
	strcpy(g_TransitionData_Multiplayer.m_sGameValues[i++], pszPickups);
	char *pszWeapons;
	if (g_LocalGameOptions.gameFlags[0x1f]) pszWeapons = msg_string(0x3487);
	else if (mpIsWeaponEnabled(0x11)) pszWeapons = msg_string(0xf2c);
	else pszWeapons = msg_string(0x3488);
	strcpy(g_TransitionData_Multiplayer.m_sGameValues[i++], pszWeapons);
	strcpy(g_TransitionData_Multiplayer.m_sGameValues[i++], (g_LocalGameOptions.gameFlags[0x21] > 0) ? pszOn : pszOff);
	strcpy(g_TransitionData_Multiplayer.m_sGameValues[i], (g_LocalGameOptions.gameFlags[0x20] > 0) ? pszOn : pszOff);
}


char s_rulesStr0[8] __asm__("TransitionMP_RulesStr0") GAME_GP_DATA = {0};
char s_rulesStr1[8] __asm__("TransitionMP_RulesStr1") GAME_GP_DATA = {0};
char s_rulesStr2[8] __asm__("TransitionMP_RulesStr2") GAME_GP_DATA = {0};
char s_rulesStr3[8] __asm__("TransitionMP_RulesStr3") GAME_GP_DATA = {0};
char s_rulesStr4[8] __asm__("TransitionMP_RulesStr4") GAME_GP_DATA = {0};
char s_kills2Win[8] __asm__("TransitionMP_Kills2Win") GAME_GP_DATA = {0};
char s_rulesStr6[8] __asm__("TransitionMP_RulesStr6") GAME_GP_DATA = {0};
char s_rulesStr7[8] __asm__("TransitionMP_RulesStr7") GAME_GP_DATA = {0};
char s_rulesStr8[8] __asm__("TransitionMP_RulesStr8") GAME_GP_DATA = {0};
void TransitionMP_SetupGameRulesText() __asm__("TransitionMP_SetupGameRulesText");
/* Not byte-exact yet: 420 instruction words differ from retail (cross-jumping: ours merges the msg_string calls of the if/else chains and the inner gameFlags[0x33] switch into shared calls, retail keeps separate calls, so the alignment drifts). */
GAME_SECTION(TransitionMP_SetupGameRulesText) void TransitionMP_SetupGameRulesText()
{
	int i;
	char *pszSpecialRules;
	char pszHillArmor[4];
	int id;
	bool bVar;
	i = 0;
	switch (*(unsigned char *)&g_NW_GameSettings->gameRules) {
	case 0:
		if (!g_LocalGameOptions.gameFlags[0xa]) strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x3421));
		if (!g_LocalGameOptions.gameFlags[0x23] && !g_LocalGameOptions.gameFlags[0xa]) strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ee2));
		if (!g_LocalGameOptions.gameFlags[0xa]) strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ea4));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ea5));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x311d));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x3120));
		i = 0;
		if (!g_LocalGameOptions.gameFlags[0xa]) {
			sprintf(s_rulesStr0, s_fmtNumber, g_LocalGameOptions.gameFlags[0x29]);
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr0);
		}
		if (!g_LocalGameOptions.gameFlags[0x23] && !g_LocalGameOptions.gameFlags[0xa]) {
			sprintf(s_rulesStr1, s_fmtNumber, g_LocalGameOptions.gameFlags[0x1b] * 10);
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr1);
		}
		if (!g_LocalGameOptions.gameFlags[0xa]) {
			sprintf(s_rulesStr2, s_fmtNumber, g_LocalGameOptions.gameFlags[0x26]);
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr2);
		}
		sprintf(s_rulesStr3, s_fmtNumber, g_LocalGameOptions.gameFlags[0x24]);
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr3);
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string((g_LocalGameOptions.gameFlags[0x2a] > 0) ? 0x311b : 0x311c));
		if (g_LocalGameOptions.gameFlags[0x23]) pszSpecialRules = msg_string(0x311e);
		else if (g_LocalGameOptions.gameFlags[0xa]) pszSpecialRules = msg_string(0x311f);
		else pszSpecialRules = msg_string(0x1328);
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], pszSpecialRules);
		break;
	case 1:
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec1));
		bVar = false;
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec2));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec3));
		if (g_LocalGameOptions.gameFlags[2] > 0 || g_LocalGameOptions.gameFlags[0] > 0 || g_LocalGameOptions.gameFlags[1] > 0 || g_LocalGameOptions.gameFlags[3] > 0) bVar = true;
		if (bVar) strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x3121));
		i = 0;
		if (g_LocalGameOptions.gameFlags[0x1a] > 0) {
			sprintf(s_rulesStr4, s_fmtNumber, g_LocalGameOptions.gameFlags[0x1a]);
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr4);
		} else {
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(0x1328));
		}
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string((g_LocalGameOptions.gameFlags[0x37] < 1) ? 0xf3e : 0xf3f));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string((g_LocalGameOptions.gameFlags[0x39] > 0) ? 0xf3e : 0xf3f));
		if (bVar) {
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(g_LocalGameOptions.gameFlags[0x3a] ? 0xf3e : 0xf3f));
		}
		break;
	case 2:
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec4));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x3512));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec6));
		i = 0;
		if (g_LocalGameOptions.gameFlags[0x19] > 0 && !g_LocalGameOptions.gameFlags[0x1e]) {
			sprintf(s_kills2Win, s_fmtNumber, g_LocalGameOptions.gameFlags[0x19]);
			pszSpecialRules = s_kills2Win;
		} else {
			pszSpecialRules = msg_string(0x1328);
		}
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], pszSpecialRules);
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(g_LocalGameOptions.gameFlags[0x1e] ? 0xf3e : 0xf3f));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(g_LocalGameOptions.gameFlags[0x22] ? 0xf3e : 0xf3f));
		break;
	case 3:
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec9));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2eca));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec6));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x3122));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x3123));
		i = 0;
		if (g_LocalGameOptions.gameFlags[0x1d] > 0) {
			sprintf(s_rulesStr6, s_fmtNumber, g_LocalGameOptions.gameFlags[0x1d] * 30);
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr6);
		} else {
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(0x1328));
		}
		sprintf(s_rulesStr7, s_fmtNumber, (unsigned char)g_LocalGameOptions.gameFlags[0x2c]);
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr7);
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string((g_LocalGameOptions.gameFlags[0x22] < 1) ? 0xf3f : 0xf3e));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string((g_LocalGameOptions.gameFlags[0x2d] > 0) ? 0xf3e : 0xf3f));
		if (g_LocalGameOptions.gameFlags[0x2e] > 0) {
			sprintf(pszHillArmor, s_fmtNumber, g_LocalGameOptions.gameFlags[0x2e]);
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], pszHillArmor);
		} else {
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(0xf3f));
		}
		break;
	case 4:
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ec4));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x2ecb));
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeLbls[i++], msg_string(0x3519));
		i = 0;
		if (g_LocalGameOptions.gameFlags[0x19] > 0) {
			sprintf(s_rulesStr8, s_fmtNumber, g_LocalGameOptions.gameFlags[0x19]);
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], s_rulesStr8);
		} else {
			strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(0x1328));
		}
		id = 0x3487;
		if (g_LocalGameOptions.gameFlags[0x34]) {
			id = 0x3517;
			if (!g_LocalGameOptions.gameFlags[0x35]) id = 0x3518;
		}
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], msg_string(id));
		switch (g_LocalGameOptions.gameFlags[0x33]) {
		case 0:
			pszSpecialRules = msg_string(0xf3f);
			break;
		case 2:
			pszSpecialRules = msg_string(0x3513);
			break;
		case 4:
			pszSpecialRules = msg_string(0xf2c);
			break;
		case 6:
			pszSpecialRules = msg_string(0x3514);
			break;
		default:
			pszSpecialRules = msg_string(0xf3f);
			break;
		}
		strcpy(g_TransitionData_Multiplayer.m_sGameTypeValues[i++], pszSpecialRules);
		break;
	}
	g_TransitionData_Multiplayer.m_numGameTypes = i;
}

JUNK_ASM(func_0054C248,
	"\tsb $2, 0xa($4)\n"
	"\tnop\n");

GAME_SECTION(TransitionUpdate_Multiplayer) int TransitionUpdate_Multiplayer(int almostDone)
{
	int done = 0;
	mpTransition_t *t;
	TransitionMP_UpdateMoby();
	t = &g_TransitionData_Multiplayer;
	switch (t->m_State) {
	case 0:
		if (FastDecTimer(&t->m_Timer)) {
			t->m_State = 1;
			t->m_Timer = 0x1e;
		}
		Transition_SetScreenFade(1.0f);
		break;
	case 1:
		if (FastDecTimer(&t->m_Timer)) {
			t->m_State = 2;
			t->m_Timer = 300;
		}
		Transition_SetScreenFade((float)t->m_Timer / 30.0f);
		break;
	case 2:
		if (FastDecTimer(&t->m_Timer)) {
			t->m_State = 3;
			t->m_Timer = 0x1e;
		}
		Transition_SetScreenFade(0.0f);
		break;
	case 3:
		if (almostDone) {
			done = 0;
			if (FastDecTimer(&t->m_Timer)) done = 1;
		}
		Transition_SetScreenFade(1.0f - (float)t->m_Timer / 30.0f);
		break;
	}
	return done;
}

JUNK_ASM(func_0054C3B8,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

extern int gsFrame __asm__("gsFrame");
void DrawScreenOverlay(int, int, int, int) __asm__("DrawScreenOverlay");
void Hud_DrawRotatedSprite16(float, float, float, float, float, int, int, unsigned long) __asm__("Hud_DrawRotatedSprite16");
/* function statics of Transition_DrawBootLoadTexture; the first two live in retail .sbss */
float fScroll2 __asm__("D_2220F4") GAME_GP_DATA = 0;
int fScroll2Init __asm__("D_2220F8") GAME_GP_DATA = 0;
float fScroll1 __asm__("D_220F84") GAME_GP_DATA = 0.0f;
float fScrollSpeed __asm__("D_220F88") GAME_GP_DATA = -1.0f;
float fHudGhostImageX __asm__("D_220F8C") GAME_GP_DATA = 0.25f;
float fHudGhostImageY __asm__("D_220F90") GAME_GP_DATA = 0.25f;
float fHudGhostImageWidth __asm__("D_220F94") GAME_GP_DATA = 0.5f;
float fHudGhostImageHeight __asm__("D_220F98") GAME_GP_DATA = 0.5f;
float fArrowX __asm__("D_220F9C") GAME_GP_DATA = 0.5f;
float fArrowY __asm__("D_220FA0") GAME_GP_DATA = 0.45f;
float fArrowW __asm__("D_220FA4") GAME_GP_DATA = 0.1f;

GAME_SECTION(Transition_DrawBootLoadTexture) void Transition_DrawBootLoadTexture()
{
	float fScreenWidth;
	float fDoubleScreenWidth;
	float fHalfHeight;
	float fX;
	float fY;
	float fW;
	float fH;
	double d;

	fScreenWidth = (float)Scrn.size_x;
	fDoubleScreenWidth = fScreenWidth + fScreenWidth;
	fHalfHeight = (float)Scrn.size_y * 0.5f;
	if (!fScroll2Init) {
		fScroll2Init = 1;
		fScroll2 = fDoubleScreenWidth;
	}
	fScroll1 += fScrollSpeed;
	fScroll2 += fScrollSpeed;
	d = fScroll1;
	if (d < 0) d = 0.0 - d;
	if (d > fDoubleScreenWidth) fScroll1 = fScroll2 + fDoubleScreenWidth;
	d = fScroll2;
	if (d < 0) d = 0.0 - d;
	if (d > fDoubleScreenWidth) fScroll2 = fScroll1 + fDoubleScreenWidth;
	VU1_addGSregister(8, 5, false);
	VU1_addGSregister(0x42, 0x8000000044, false);
	VU1_addGSregister(0x47, 0x3004b, false);
	DrawSprite(fScroll1, 0.0f, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2d, 1));
	DrawSprite(fScroll1 + fScreenWidth, 0.0f, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2c, 1));
	DrawSprite(fScroll1, fHalfHeight, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2f, 1));
	DrawSprite(fScroll1 + fScreenWidth, fHalfHeight, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2e, 1));
	DrawSprite(fScroll2, 0.0f, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2d, 1));
	DrawSprite(fScroll2 + fScreenWidth, 0.0f, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2c, 1));
	DrawSprite(fScroll2, fHalfHeight, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2f, 1));
	DrawSprite(fScroll2 + fScreenWidth, fHalfHeight, fScreenWidth, fHalfHeight, 0, 0, 0x100, 0x100, 0x69696969, GetEffectTex(0x2e, 1));
	DrawScreenOverlay(0, 0, 0, (int)((g_TransitionData_Lobby.scale * 0.5f + 0.5f) * 128.0f));
	fX = fHudGhostImageX * (float)Scrn.size_x;
	fY = fHudGhostImageY * (float)Scrn.size_y;
	fW = fHudGhostImageWidth * (float)Scrn.size_x;
	fH = fHudGhostImageHeight * (float)Scrn.size_y;
	DrawSprite(fX, fY, fW, fH, 0, 0, 0x100, 0x100, 0x80d6cbbe, GetEffectTex(0x30, 1));
	fX = fArrowX * (float)Scrn.size_x * 16.0f;
	fY = fArrowY * (float)Scrn.size_y * 16.0f;
	fW = fArrowW * (float)Scrn.size_x * 16.0f;
	Hud_DrawRotatedSprite16(fX, fY, fW, fW, ((float)(gsFrame % 120) * -6.2831855f) / 120.0f, 0x80, 0x80, GetEffectTex(0x31, 1));
}

JUNK_ASM(func_0054C8B0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

extern int g_CurrentFontName __asm__("g_CurrentFontName");
extern int g_GsTransitionAddress __asm__("g_GsTransitionAddress");
extern bool g_UploadTransitionImage __asm__("g_UploadTransitionImage");
extern char *g_RawTransitionImageData __asm__("g_RawTransitionImageData");
void FontSet(int) __asm__("FontSet");
void ClearDrawBufferLarge(int) __asm__("ClearDrawBufferLarge");
void ResetGsRegisters() __asm__("ResetGsRegisters");
unsigned long UploadGSMemLinear(void *ram, int gs_loc, int width, int height) __asm__("UploadGSMemLinear");
void DrawSpriteInt(int, int, int, int, int, int, int, int, unsigned long, unsigned long) __asm__("DrawSprite");
void ComposeCameraMatrix() __asm__("ComposeCameraMatrix");
void Moby2dDraw() __asm__("Moby2dDraw");
void VU1_syncChain(int) __asm__("VU1_syncChain");
void PatchMobyGifs() __asm__("PatchMobyGifs");
void TransitionMP_DrawWeaponsAndVehicleIcons() __asm__("TransitionMP_DrawWeaponsAndVehicleIcons");
void TransitionDraw_Multiplayer() __asm__("TransitionDraw_Multiplayer");
/* function statics of TransitionDraw_Multiplayer, in retail .sbss */
int TransitionMP_CenterX __asm__("TransitionMP_CenterX") GAME_GP_DATA = 0;
int TransitionMP_CenterXInit __asm__("TransitionMP_CenterXInit") GAME_GP_DATA = 0;
int TransitionMP_CenterY __asm__("TransitionMP_CenterY") GAME_GP_DATA = 0;
int TransitionMP_CenterYInit __asm__("TransitionMP_CenterYInit") GAME_GP_DATA = 0;

/* Quadword (x, y, z, 0) from float values, packed in GPRs as the inlined vec4 constructor does. */
static inline s128 tdmVec3(float x, float y, float z)
{
	int bx;
	int by;
	int bz;
	FLOAT_BITS_REG(bx, x);
	FLOAT_BITS_REG(by, y);
	FLOAT_BITS_REG(bz, z);
	return wordsJoinLowFree(wordsMergeLowFree(0, bz), wordsMergeLowFree(by, bx));
}

/* Not byte-exact yet: 173 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(TransitionDraw_Multiplayer) void TransitionDraw_Multiplayer()
{
	int fontName = g_CurrentFontName;
	FontSet(0);
	ClearDrawBufferLarge(0);
	ResetGsRegisters();
	VU1_addGSregister(0x47, 0x33001, false);
	if (g_UploadTransitionImage) {
		g_GsTransitionAddress = 0x300000;
		UploadGSMemLinear(g_RawTransitionImageData + 0x10, 0x300000, 0x200, 0x200);
		g_UploadTransitionImage = false;
	}
	if (g_GsTransitionAddress) {
		DrawSpriteInt(0, 0, 0x200, Scrn.size_y, 0, 0, 0x200, 0x200, 0x80808080, (long)(g_GsTransitionAddress >> 8) | 0x8000000664020000);
	}
	{
		mpTransition_t *t = &g_TransitionData_Multiplayer;
		s128 scx = vecSinCos(vecFromBits(vecFromFloatFree(t->m_vCamRot.x)));
		s128 scy = vecSinCos(vecFromBits(vecFromFloatFree(t->m_vCamRot.y)));
		s128 scz;
		float sx = vecXFloat(scx);
		float cx = vecXFloat(wordsYzxFree(scx));
		float sy = vecXFloat(scy);
		float cy = vecXFloat(wordsYzxFree(scy));
		float sz;
		float cz;
		scz = vecSinCos(vecFromBits(vecFromFloatFree(t->m_vCamRot.z)));
		sz = vecXFloat(scz);
		cz = vecXFloat(wordsYzxFree(scz));
		Camera.pos = t->m_vCamPos;
		Camera.uMtx.m_v2.v = tdmVec3(cx * sy * cz + sx * sz, cx * sy * sz - cz * sx, cx * cy);
		Camera.uMtx.m_v0.v = tdmVec3(cy * cz, cy * sz, -sy);
		Camera.uMtx.m_v1.v = tdmVec3(cz * sx * sy - cx * sz, cx * cz + sx * sy * sz, cy * sx);
	}
	ComposeCameraMatrix();
	if (TransitionMP_CenterXInit == 0) {
		TransitionMP_CenterXInit = 1;
		TransitionMP_CenterX = Scrn.size_x >> 1;
	}
	if (TransitionMP_CenterYInit == 0) {
		TransitionMP_CenterYInit = 1;
		TransitionMP_CenterY = Scrn.size_y >> 1;
	}
	SetupGifPaging(1);
	if (g_TransitionData_Multiplayer.m_displayBecauseNotLobby) {
		DrawScreenOverlay(0, 0, 0, 0x40);
		VU1_addGSregister(0x47, 0x33001, false);
		TransitionMP_DrawOverlay();
	}
	TransitionMP_DrawSplashArt();
	DoGifPaging();
	if (g_TransitionData_Multiplayer.m_displayBecauseValid) {
		SetupGifPaging(1);
		if (g_TransitionData_Multiplayer.m_displayBecauseNotLobby) {
			TransitionMP_DrawWeaponsAndVehicleIcons();
			TransitionMP_DrawTextData();
		}
		TransitionMP_DrawTitleText();
		DoGifPaging();
	}
	Moby2dDraw();
	VU1_syncChain(0x10);
	PatchMobyGifs();
	FontSet(fontName);
}

GAME_SECTION(TransitionMP_DrawOverlay) void TransitionMP_DrawOverlay()
{
	DrawRectOverlay((int)((float)Scrn.size_y * D_220FF4), (int)((float)Scrn.size_y * D_220FF8), (int)((float)Scrn.size_x * D_220FEC), (int)((float)Scrn.size_x * D_220FF0), 0x64191919);
}

GAME_SECTION(TransitionMP_DrawSplashArt) void TransitionMP_DrawSplashArt()
{
	int i;
	unsigned long rgba = g_Splash_Color;
	VU1_addGSregister(0x42, 0x8000000044, false);
	VU1_addGSregister(0x47, 0x3004b, false);
	incX = fScreenBlock * (float)Scrn.size_x;
	int topSprites2Draw[8] = { 0x16, 0x17, 0x17, 0x18, 0x19, 0x1a, 0x1a, 0x1b };
	incY = fScreenBlock * (float)Scrn.size_y;
	g_Splash_fWidth = g_Splash_fWidthFactor[0] * (float)Scrn.size_x * 0.96f;
	for (i = 0; i < 8; i++) {
		g_Splash_Top_x = (float)i * incX;
		DrawSprite(g_Splash_Top_x, g_Splash_Top_y[0], g_Splash_fWidth, g_Splash_fTopHeight, 0, 0, 0x40, 0x40, rgba, GetEffectTex(topSprites2Draw[i], 1));
	}
	int bottomSprites2Draw[8] = { 0x1c, 0x1d, 0x1d, 0x1d, 0x1e, 0x1f, 0x20, 0x21 };
	for (i = 0; i < 8; i++) {
		g_Splash_Top_x = (float)i * incX;
		DrawSprite(g_Splash_Top_x, g_Splash_Bottom_y, g_Splash_fWidth, g_Splash_fHeight, 0, 0, 0x40, 0x40, rgba, GetEffectTex(bottomSprites2Draw[i], 1));
	}
}

GAME_SECTION(TransitionMP_DrawTitleText) void TransitionMP_DrawTitleText()
{
	if (!g_nwInfo.onlyLocalPlayers) FontPrintScaled(g_xGameName, g_yGameName, g_Map_Color, g_GameControllerData.gameName, -1, 1.0f);
	FontPrintScaled(g_xMapName, g_yMapName, g_Map_Color, g_GameControllerData.mapName, -1, 1.0f);
}

extern int D_3D4E78[8] __asm__("D_3D4E78");
extern float D_221048 __asm__("D_221048");
extern int D_221050[4] __asm__("D_221050");

/* Lays out the enabled-weapon (4x2) and enabled-vehicle (2x2) icon grids under their captions on the multiplayer loading screen. */
/* Not byte-exact yet: 245 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(TransitionMP_DrawWeaponsAndVehicleIcons) void TransitionMP_DrawWeaponsAndVehicleIcons()
{
	float scrW = (float)Scrn.size_x;
	float scrH = (float)Scrn.size_y;
	float iconW;
	float iconH;
	float gapX;
	float stepX;
	float stepY;
	float y;
	float vehicleX;
	int weaponTex[8];
	int vehicleTex[4];
	bool weaponOn[8];
	bool vehicleOn[4];
	int row;
	int col;

	incX = fScreenBlock * scrW;
	incY = fScreenBlock * scrH;
	iconW = scrW * 0.045f;
	iconH = scrH * 0.045f;
	y = incY * 5.75f;
	for (col = 0; col < 8; col++)
		weaponTex[col] = D_3D4E78[col];
	weaponOn[0] = mpIsWeaponEnabled(2);
	weaponOn[1] = mpIsWeaponEnabled(3);
	weaponOn[2] = mpIsWeaponEnabled(4);
	weaponOn[3] = mpIsWeaponEnabled(5);
	weaponOn[4] = mpIsWeaponEnabled(6);
	weaponOn[5] = mpIsWeaponEnabled(7);
	weaponOn[6] = mpIsWeaponEnabled(8);
	weaponOn[7] = mpIsWeaponEnabled(15);
	FontPrintScaled(100.0f, y, 0x80808080, g_TransitionData_Multiplayer.m_sWeaponsLbl, -1, D_221048);
	y += iconH;
	gapX = incX * 0.125f;
	stepY = incY * 0.125f + iconH;
	stepX = gapX + iconW;
	for (row = 0; row < 2; row++) {
		float x = 100.0f;
		float rowY = y + (float)row * stepY;
		for (col = 0; col < 4; col++) {
			if (weaponOn[row * 4 + col])
				DrawSprite(x, rowY, iconW, iconH, 0, 0, 0x20, 0x20, 0x80d6cbbe, GetEffectTex(weaponTex[row * 4 + col], 1));
			x += stepX;
		}
	}
	for (col = 0; col < 4; col++)
		vehicleTex[col] = D_221050[col];
	vehicleOn[0] = g_LocalGameOptions.gameFlags[2] > 0;
	vehicleOn[1] = g_LocalGameOptions.gameFlags[0] > 0;
	vehicleOn[2] = g_LocalGameOptions.gameFlags[1] > 0;
	vehicleOn[3] = g_LocalGameOptions.gameFlags[3] > 0;
	y = incY * 5.75f;
	vehicleX = incX * 4.75f;
	FontPrintScaled(vehicleX, y, 0x80808080, g_TransitionData_Multiplayer.m_sVehiclesLbl, -1, D_221048);
	y += iconH;
	for (row = 0; row < 2; row++) {
		float x = vehicleX + gapX;
		float rowY = y + (float)row * stepY;
		for (col = 0; col < 2; col++) {
			if (vehicleOn[row * 2 + col])
				DrawSprite(x, rowY, iconW, iconH, 0, 0, 0x20, 0x20, 0x80d6cbbe, GetEffectTex(vehicleTex[row * 2 + col], 1));
			x += stepX;
		}
	}
}


void Moby2dReset() __asm__("Moby2dReset");
void Moby2dSetWindow(int, int, int, int) __asm__("Moby2dSetWindow");
MobyInstance *Moby2dCreate(int, int, vec4 &) __asm__("Moby2dCreate");
void UpdateMobyAnim(void *) __asm__("UpdateMobyAnim");
void AnimEvaluateResolve(void *) __asm__("AnimEvaluateResolve");
void PostUpdateMoby(void *) __asm__("PostUpdateMoby");
/* Settings.Wide in the prototype (bootSettings + 0xb3) */
extern unsigned char SettingsWide[] __asm__("D_171DEB");
void TransitionMP_SetupSpinningMoby() __asm__("TransitionMP_SetupSpinningMoby");

GAME_SECTION(TransitionMP_SetupSpinningMoby) void TransitionMP_SetupSpinningMoby()
{
	vec4 skin_pos;
	MobyInstance *pMoby;
	s128 xy;
	s128 zw;
	register s128 tmp __asm__("$2");
	Moby2dReset();
	Moby2dSetWindow(200, 500, 0, 400);
	MMI_OP("lui $4, 0x3eb8
	ori $4, $4, 0x51ec
	lui $3, 0xc000
	pextlw %0, $4, $3" : "=r"(xy) : : "$3", "$4");
	MMI_OP("addiu $6, $0, 0
	lui $5, 0xbf59
	ori $5, $5, 0x999a
	pextlw %0, $6, $5" : "=r"(zw) : : "$5", "$6");
	tmp = wordsJoinLowFree(zw, xy);
	skin_pos.v = tmp;
	if (SettingsWide[0]) {
		MMI_OP("addiu $4, $0, 0
	lui $3, 0xbf33
	ori $3, $3, 0x3333
	pextlw %0, $4, $3" : "=r"(zw) : : "$3", "$4");
		tmp = wordsJoinLow(zw, xy);
		skin_pos.v = tmp;
	}
	pMoby = Moby2dCreate(0, 0x255d, skin_pos);
	pMoby->scale = pMoby->scale * 0.35f;
	UpdateMobyAnim(pMoby);
	AnimEvaluateResolve(pMoby);
	PostUpdateMoby(pMoby);
}

GAME_SECTION(TransitionMP_UpdateMoby) void TransitionMP_UpdateMoby()
{
	char *moby = (char *)Moby2dGetPtr(0);
	*(float *)(moby + 0xf8) = FastAddRots(*(float *)(moby + 0xf8), 0.024543693f);
	UpdateMobyAnim(moby);
	AnimEvaluateResolve(moby);
	PostUpdateMoby(moby);
}

GAME_SECTION(TransitionMP_DrawTextData) void TransitionMP_DrawTextData()
{
	int numPriorSettings;
	int i;
	for (i = 0; i < g_TransitionData_Multiplayer.m_numGameSettings; i++) {
		float yOffset = (float)i;
		FontPrintScaled(text_x, text_yStart + yOffset * text_yOffset, (int)0x80808080, g_TransitionData_Multiplayer.m_sGameLbls[i], -1, 1.0f);
		FontPrintRightSmall((int)text_x2, (int)(text_yStart + yOffset * text_yOffset), (int)0x80808080, g_TransitionData_Multiplayer.m_sGameValues[i], -1);
	}
	numPriorSettings = g_TransitionData_Multiplayer.m_numGameSettings;
	for (i = 0; i < g_TransitionData_Multiplayer.m_numGameTypes; i++) {
		float yOffset = text_yStart + (float)(i + numPriorSettings) * text_yOffset;
		FontPrintScaled(text_x, yOffset, (int)0x80808080, g_TransitionData_Multiplayer.m_sGameTypeLbls[i], -1, 1.0f);
		FontPrintRightSmall((int)text_x2, (int)yOffset, (int)0x80808080, g_TransitionData_Multiplayer.m_sGameTypeValues[i], -1);
	}
}

GAME_SECTION(mpIsWeaponEnabled) int mpIsWeaponEnabled(unsigned int weapon)
{
	int enabled = 1;
	if (g_NW_GameSettings) {
		unsigned int weapons = g_LocalGameOptions.weaponFlags;
		if (weapon < 0x14) {
			unsigned int bit = weapons & (1 << weapon);
			enabled = bit != 0;
		}
	}
	return enabled;
}

GAME_SECTION(GetMapName) char *GetMapName(int nLevel)
{
	char *name;
	switch (nLevel) {
	case 0x29:
		name = msg_string(0x2eb5);
		break;
	case 0x2a:
		name = msg_string(0x2eb6);
		break;
	case 0x2c:
		name = msg_string(0x2eb7);
		break;
	case 0x2d:
		name = msg_string(0x2eb8);
		break;
	case 0x2e:
		name = msg_string(0x2eb9);
		break;
	case 0x2f:
		name = msg_string(0x2eba);
		break;
	case 0x30:
		name = msg_string(0x2ebb);
		break;
	case 0x32:
		name = msg_string(0x2ebc);
		break;
	case 0x33:
		name = msg_string(0x2ebd);
		break;
	case 0x35:
		name = msg_string(0x2ebe);
		break;
	case 0x36:
		name = msg_string(0x2ebf);
		break;
	default:
		name = msg_string(-1);
		break;
	}
	return name;
}
