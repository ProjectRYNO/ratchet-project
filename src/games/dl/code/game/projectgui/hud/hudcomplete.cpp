#include "common.h"
#include "game_section.h"
#include "projectgui/screenstate.h"
#include "types.h"
#include "../../ige/core/core.h"
#include "../../ige/facadeapi/facadeApi.h"
#include "../../guber/Hero.h"

#include "../../stats.h"
#include "../../stream.h"
#include "../../wad.h"

#include "../../gameglobals.h"
#include "../../missionfunc.h"

#include "projectgui/imagebuffer.h"

typedef struct rewardElements {
	/* 0x00 */ int label;
	/* 0x04 */ int icon;
	/* 0x08 */ int image;
} rewardElements_t;

extern const rewardElements_t rewardElements[] __asm__("D_3D1C78");
extern wadinfo g_wad __asm__("D_001C2040");
extern StreamInterface StreamSys __asm__("StreamSys");
extern u32 g_stream_handle __asm__("g_stream_handle");
DataSourceImageBuffer *PIB_GetImage(fileblock *, int) __asm__("PIB_GetImage");
void GuiMain_GoToState(int, int) __asm__("GuiMain_GoToState");
int MF_GetNewLevelMask() __asm__("MF_GetNewLevelMask");
int MF_GetNewTournamentMask() __asm__("MF_GetNewTournamentMask");

static inline HANDLE_ID panelId(const Panel &panel)
{
	return panel.m_iIndex;
}

typedef struct completionStat {
	/* 0x00 */ int value;
	/* 0x04 */ int target;
	/* 0x08 */ char text[20];
	/* 0x1c */ void (*format)(completionStat *);
	/* 0x20 */ int sound;
} completionStat_t;

typedef struct completionData {
	/* 0x000 */ int state;
	/* 0x004 */ u32 players;
	/* 0x008 */ ST_MissionData mission;
	/* 0x07c */ int delay;
	/* 0x080 */ int index;
	/* 0x084 */ int statCount;
	/* 0x088 */ completionStat_t stats[6];
	/* 0x160 */ u8 playing;
	/* 0x164 */ int prizeCount;
	/* 0x168 */ DataSourceImageBuffer *prizes[3];
	/* 0x174 */ DataSourceImageBuffer *planet;
	/* 0x178 */ DataSourceImageBuffer *tournament;
} completionData_t;

typedef struct statElements {
	/* 0x00 */ int label;
	/* 0x04 */ int value;
} statElements_t;

extern completionData_t HCD __asm__("HCD");
extern Panel HCP __asm__("HCP");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern const char timeFormat[] __asm__("D_3D1BF8");
extern const char numberFormat[] __asm__("D_21F7B8");
extern const char skillFormat[] __asm__("D_21F7C0");
extern statElements_t statElements[] __asm__("D_3D1C48");
extern "C" int sprintf(char *, const char *, ...);
void MF_ExitPostMissionScreen() __asm__("MF_ExitPostMissionScreen");
void GuiMain_StartNextState(int) __asm__("GuiMain_StartNextState");
void GuiMain_NoInput(int, int, int) __asm__("GuiMain_NoInput");
Hero *GB_GetLocalHeroFromSlot(int) __asm__("GB_GetLocalHeroFromSlot");
void GuiMain_PlaySound(int) __asm__("GuiMain_PlaySound");
int GuiMain_GetMenuCommand(int) __asm__("GuiMain_GetMenuCommand");
bool Screen_FadeOut(float) __asm__("Screen_FadeOut");
void PIB_DropImage(DataSourceImageBuffer *) __asm__("PIB_DropImage");
void sound_KillById(int, moby *) __asm__("sound_KillById");
short sound_CorePlay(u32, u32, moby *) __asm__("sound_CorePlay");
float SlideDelt(float &, float, float, float) __asm__("SlideDelt");
int SlideDelt(int &, int, float, int) __asm__("SlideDelt___dupe2");
HANDLE_ID Panel_Element(Panel *, int) __asm__("Element");
char *msg_string(int) __asm__("msg_string");

void hudCompleteInit(GuiState &) __asm__("Init___dupe11");
void hudCompleteDeinit(GuiState &) __asm__("Deinit___dupe10");
void hudCompleteUpdate(GuiState &state) __asm__("Update___dupe72");
void HudComplete_FillStatTime(completionStat_t *stat) __asm__("FUN_004b2bd8");
void HudComplete_FillStatNumber(completionStat_t *stat) __asm__("FUN_004b2c28");
void HudComplete_FillStatSkillpoints(completionStat_t *stat) __asm__("FUN_004b2c50");
void HudComplete_UpdateStat() __asm__("FUN_004b2c80");
void HudComplete_CreateWidgets() __asm__("FUN_004b4b80");
void HudComplete_FinishAll() __asm__("FUN_004b3ef8");
void addCompletionStat(int target, void (*format)(completionStat_t *), int sound, int label) __asm__("FUN_004b41f8");

u8 prizeEntering __asm__("D_21F7B0") GAME_GP_DATA = 1;
u8 prizeLoaded __asm__("D_21F7B1") GAME_GP_DATA = 0;

ST_MissionRewardData *ST_GetMissionRewardData(ST_RewardType, int) __asm__("ST_GetMissionRewardData___dupe2");
float Lerp(float, float, float) __asm__("Lerp___dupe2");

int planetState __asm__("D_221738") GAME_GP_DATA = 0;
float planetProgress __asm__("D_22173C") GAME_GP_DATA = 0.0f;
u8 planetLoaded __asm__("D_21F7C8") GAME_GP_DATA = 0;
int tournamentState __asm__("D_21F7CC") GAME_GP_DATA = 0;
float tournamentProgress __asm__("D_221740") GAME_GP_DATA = 0.0f;
u8 tournamentLoaded __asm__("D_21F7D0") GAME_GP_DATA = 0;

extern int Level __asm__("Level");
extern int mf_activeMissionIndex __asm__("mf_activeMissionIndex");
extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
extern int lastMission[] __asm__("D_3D1CD0");
extern int colorElements[11] __asm__("D_3D1CA0");
void ST_GetMissionStatistics(ST_MissionData *) __asm__("ST_GetMissionStatistics");
MissionDef *GetMissionDef(int) __asm__("GetMissionDef");
int ConvertMissionIndex(int, int) __asm__("ConvertMissionIndex");
u32 GuiMain_GetPlayerColor(int, int) __asm__("GuiMain_GetPlayerColor");
void GuiMain_SetupReward(ST_MissionRewardData *) __asm__("GuiMain_SetupReward");
void HudComplete_ReadData() __asm__("FUN_004b4348");

extern "C" void HudComplete_UpdateBannerIn();
extern "C" void HudComplete_UpdateBannerPrizes();
extern "C" void HudComplete_UpdatePrize();
extern "C" void HudComplete_UpdateBannerStats();
extern "C" void HudComplete_UpdateStatsIn();
extern "C" void HudComplete_UpdateFooterIn();
extern "C" void HudComplete_UpdateIdle();
extern "C" void HudComplete_UpdateUnlockedIn();
extern "C" void HudComplete_UpdatePlanet();
extern "C" void HudComplete_UpdateTournament();
extern "C" void HudComplete_UpdateClose();
extern "C" void HudComplete_UpdateFadeout();
extern "C" void HudComplete_DropPIBs();
extern "C" void HudComplete_KillSounds();
extern "C" void HudComplete_HandleInput();
extern "C" void HudComplete_ResetPanelPositions();
extern "C" void HudComplete_ClearWidgets();


extern "C" GAME_SECTION(HudComplete_Hide) void HudComplete_Hide(int player)
{
	HCD.players &= ~(1 << player);
	if (!HCD.players) {
		HCD.delay = 20;
		HCD.state = 15;
	}
}

GAME_SECTION(Init___dupe11) void hudCompleteInit(GuiState &)
{
	HudComplete_CreateWidgets();
	HudComplete_ResetPanelPositions();
	HCD.state = 0;
	HCD.index = 0;
}

GAME_SECTION(Deinit___dupe10) void hudCompleteDeinit(GuiState &)
{
	HudComplete_ClearWidgets();
	HudComplete_DropPIBs();
	MF_ExitPostMissionScreen();
	for (int i = 0; i < *gNumLocalHeroes; ++i)
		GuiMain_StartNextState(i);
}

GAME_SECTION(Update___dupe72) void hudCompleteUpdate(GuiState &state)
{
	for (int i = 0; i < *gNumLocalHeroes; ++i) {
		GB_GetLocalHeroFromSlot(i)->timers.noInput = 5;
		GuiMain_NoInput(i, 5, 2);
	}
	if (HCD.delay) {
		--HCD.delay;
	} else {
		switch (HCD.state) {
		case 0:
			HudComplete_ReadData();
			HCD.state = 1;
			break;
		case 1:
			HudComplete_UpdateBannerIn();
			break;
		case 2:
			HudComplete_UpdateBannerPrizes();
			break;
		case 3:
			HudComplete_UpdatePrize();
			break;
		case 4:
			HudComplete_UpdateBannerStats();
			break;
		case 5:
			HudComplete_UpdateStatsIn();
			break;
		case 6:
			HudComplete_UpdateStat();
			break;
		case 7:
			HudComplete_UpdateFooterIn();
			break;
		case 8:
			HudComplete_FinishAll();
			HCD.state = 9;
			break;
		case 9:
			HudComplete_UpdateIdle();
			break;
		case 10:
			HudComplete_UpdateUnlockedIn();
			break;
		case 11:
			HudComplete_UpdatePlanet();
			break;
		case 12:
			HudComplete_UpdateTournament();
			break;
		case 13:
			HudComplete_UpdateClose();
			break;
		case 15:
			HudComplete_UpdateFadeout();
			break;
		case 16:
			ExitState(&state);
			break;
		}
	}
	HudComplete_HandleInput();
}

extern "C" GAME_SECTION(HudComplete_UpdateBannerIn) void HudComplete_UpdateBannerIn()
{
	float x, y;

	if (!HCD.playing) {
		HCD.playing = true;
		GuiMain_PlaySound(42);
	}
	GetPosition(Panel_Element(&HCP, 7), x, y);
	if (SlideDelt(x, 0.5f, 0.3f, 0.01f) != 0.0f) {
		SetPosition(Panel_Element(&HCP, 7), x, y);
		return;
	}
	GuiMain_PlaySound(54);
	HCD.delay = 60;
	HCD.playing = false;
	++HCD.state;
}

extern "C" GAME_SECTION(HudComplete_UpdateBannerPrizes) void HudComplete_UpdateBannerPrizes()
{
	float x, y;

	if (!HCD.prizeCount) {
		HCD.playing = false;
		++HCD.state;
		return;
	}
	GetPosition(Panel_Element(&HCP, 7), x, y);
	if (SlideDelt(y, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
		SetPosition(Panel_Element(&HCP, 7), x, y);
		return;
	}
	HCD.playing = false;
	++HCD.state;
}

extern "C" GAME_SECTION(HudComplete_UpdatePrize) void HudComplete_UpdatePrize()
{
	float x, y;

	if (!HCD.prizeCount) {
		HCD.playing = false;
		++HCD.state;
		return;
	}
	if (!prizeLoaded) {
		prizeLoaded = true;
		ST_MissionRewardData &reward = HCD.mission.vRewards[HCD.index];
		SetText(Panel_Element(&HCP, 58), msg_string(reward.iName));
		if (HCD.planet)
			PIB_DropImage(HCD.planet);
		HCD.planet = PIB_GetImage(&g_wad.hud.rewards[reward.iPlate], -1);
		SetTexture(Panel_Element(&HCP, 52), 1);
		SetRectangleDataSource(Panel_Element(&HCP, 52), *HCD.planet);
	}
	if (!HCD.playing) {
		HCD.playing = true;
		if (prizeEntering)
			GuiMain_PlaySound(43);
		else
			GuiMain_PlaySound(45);
	}
	GetPosition(Panel_Element(&HCP, 46), x, y);
	x -= 0.5f;
	if (SlideDelt(x, prizeEntering ? 0.0f : 0.75f, 0.0f, 0.05f) != 0.0f) {
		SetPosition(Panel_Element(&HCP, 46), x + 0.5f, y);
		SetPosition(Panel_Element(&HCP, 54), 0.5f - x, y);
	} else if (prizeEntering) {
		HCD.delay = 120;
		HCD.playing = false;
		prizeEntering = false;
		GuiMain_PlaySound(44);
	} else if (HCD.index < HCD.prizeCount - 1) {
		prizeEntering = true;
		prizeLoaded = false;
		SetPosition(Panel_Element(&HCP, 46), -0.25f, y);
		SetPosition(Panel_Element(&HCP, 54), 1.25f, y);
		HCD.playing = false;
		++HCD.index;
	} else {
		prizeEntering = true;
		prizeLoaded = false;
		++HCD.state;
		HCD.index = 0;
		HCD.playing = false;
	}
}

extern "C" GAME_SECTION(HudComplete_UpdateBannerStats) void HudComplete_UpdateBannerStats()
{
	float x, y;

	if (!HCD.statCount) {
		++HCD.state;
		return;
	}
	if (!HCD.playing) {
		HCD.playing = true;
		GuiMain_PlaySound(42);
	}
	GetPosition(Panel_Element(&HCP, 7), x, y);
	if (SlideDelt(y, 0.5f, 0.3f, 0.01f) != 0.0f) {
		SetPosition(Panel_Element(&HCP, 7), x, y);
		return;
	}
	GuiMain_PlaySound(55);
	HCD.playing = false;
	++HCD.state;
}

extern "C" GAME_SECTION(HudComplete_UpdateStatsIn) void HudComplete_UpdateStatsIn()
{
	float x, y;

	if (!HCD.statCount) {
		HCD.playing = false;
		++HCD.state;
		return;
	}
	if (!HCD.playing) {
		HCD.playing = true;
		GuiMain_PlaySound(46);
	}
	GetPosition(Panel_Element(&HCP, 15), x, y);
	if (SlideDelt(x, 0.5f, 0.3f, 0.01f) != 0.0f) {
		SetPosition(Panel_Element(&HCP, 15), x, y);
		return;
	}
	HCD.delay = 20;
	HCD.playing = false;
	++HCD.state;
}

GAME_SECTION(FUN_004b2bd8) void HudComplete_FillStatTime(completionStat_t *stat)
{
	sprintf(stat->text, timeFormat, stat->value / 3600, stat->value % 3600 / 60, stat->value % 60);
}

GAME_SECTION(FUN_004b2c28) void HudComplete_FillStatNumber(completionStat_t *stat)
{
	sprintf(stat->text, numberFormat, stat->value);
}

GAME_SECTION(FUN_004b2c50) void HudComplete_FillStatSkillpoints(completionStat_t *stat)
{
	sprintf(stat->text, skillFormat, stat->value, HCD.mission.iSkillPointMax);
}

GAME_SECTION(FUN_004b2c80) void HudComplete_UpdateStat()
{
	HCD.delay = 1;
	completionStat_t &stat = HCD.stats[HCD.index];
	if (SlideDelt(stat.value, stat.target, 0.1f, 1)) {
		if (!HCD.playing) {
			HCD.playing = true;
			sound_CorePlay(stat.sound, 4, 0);
		}
		SetColor(Panel_Element(&HCP, statElements[HCD.index].value), 0x8020f0f0);
		if (stat.format)
			stat.format(&stat);
	} else {
		if (HCD.playing)
			sound_KillById(stat.sound, 0);
		else
			GuiMain_PlaySound(47);
		SetColor(Panel_Element(&HCP, statElements[HCD.index].value), 0x80d0d0d0);
		HudComplete_KillSounds();
		HCD.delay = 10;
		HCD.playing = false;
		if (HCD.index < HCD.statCount) {
			++HCD.index;
		} else {
			HCD.index = 0;
			++HCD.state;
		}
	}
}

extern "C" GAME_SECTION(HudComplete_UpdateFooterIn) void HudComplete_UpdateFooterIn()
{
	float x, y;

	if (!HCD.playing) {
		HCD.playing = true;
		GuiMain_PlaySound(53);
	}
	GetPosition(Panel_Element(&HCP, 1), x, y);
	if (SlideDelt(y, 0.5f, 0.3f, 0.01f) != 0.0f) {
		SetPosition(Panel_Element(&HCP, 1), x, y);
		return;
	}
	HCD.playing = false;
	++HCD.state;
}

extern "C" GAME_SECTION(HudComplete_UpdateIdle) void HudComplete_UpdateIdle()
{
	if (GuiMain_GetMenuCommand(2) == 1) {
		HCD.playing = false;
		GuiMain_PlaySound(14);
		if (HCD.mission.bSuccess)
			++HCD.state;
		else
			HCD.state = 13;
	}
}

extern "C" GAME_SECTION(HudComplete_UpdateUnlockedIn) void HudComplete_UpdateUnlockedIn()
{
	float x, y;

	if (!MF_GetNewLevelMask() && !MF_GetNewTournamentMask()) {
		HCD.playing = false;
		++HCD.state;
		return;
	}
	bool moving = false;
	if (HCD.index) {
		GetPosition(Panel_Element(&HCP, 7), x, y);
		if (SlideDelt(y, 0.22999999f, 0.3f, 0.01f) != 0.0f) {
			moving = true;
			SetPosition(Panel_Element(&HCP, 7), x, y);
		}
		if (!moving) {
			HudComplete_DropPIBs();
			HCD.index = 0;
			HCD.playing = false;
			++HCD.state;
		}
	} else {
		if (!HCD.playing) {
			HCD.playing = true;
			GuiMain_PlaySound(45);
		}
		GetPosition(Panel_Element(&HCP, 15), x, y);
		if (SlideDelt(x, 1.35f, 0.3f, 0.01f) != 0.0f) {
			moving = true;
			SetPosition(Panel_Element(&HCP, 15), x, y);
		}
		GetPosition(Panel_Element(&HCP, 1), x, y);
		if (SlideDelt(y, 0.7f, 0.3f, 0.01f) != 0.0f) {
			moving = true;
			SetPosition(Panel_Element(&HCP, 1), x, y);
		}
		if (!moving) {
			HCD.playing = false;
			HCD.index = 1;
		}
	}
}

// D29: 313/316 slot words. The compiler moves the address calculation into the
// delay slot. Both versions reset progress only when SlideDelt returns zero.
/* Not byte-exact yet: 3 instruction words differ. */
extern "C" GAME_SECTION(HudComplete_UpdatePlanet) void HudComplete_UpdatePlanet()
{
	int mask = MF_GetNewLevelMask() & 0x6df4;
	float x, y;

	if (!mask) {
		HCD.playing = false;
		++HCD.state;
		return;
	}
	while (!((mask >> HCD.index) & 1)) {
		if (++HCD.index >= 16) {
			HCD.index = 0;
			planetState = 0;
			++HCD.state;
			planetLoaded = false;
			return;
		}
	}
	GetPosition(Panel_Element(&HCP, 46), x, y);
	x -= 0.5f;
	if (!planetLoaded) {
		planetLoaded = true;
		ST_MissionRewardData *reward = ST_GetMissionRewardData(ST_RWRD_LEVEL, HCD.index);
		SetText(Panel_Element(&HCP, 58), msg_string(reward->iName));
		SetScale(Panel_Element(&HCP, 53), 0.11f, 0.1466663f);
		SetTexture(Panel_Element(&HCP, 53), 0x7548);
		SetColor(Panel_Element(&HCP, 53), 0x80d0d0d0);
		SetAlpha(Panel_Element(&HCP, 53), 1.0f);
		x = -0.75f;
		SetPosition(Panel_Element(&HCP, 46), -0.25f, y);
		SetPosition(Panel_Element(&HCP, 54), 1.25f, y);
		if (HCD.planet)
			PIB_DropImage(HCD.planet);
		HCD.planet = PIB_GetImage(&g_wad.hud.rewards[reward->iPlate], -1);
		SetTexture(Panel_Element(&HCP, 52), 1);
		SetRectangleDataSource(Panel_Element(&HCP, 52), *HCD.planet);
	}
	switch (planetState) {
	case 0:
		GuiMain_PlaySound(43);
		++planetState;
		// Fall through.
	case 1:
		if (SlideDelt(x, 0.0f, 0.0f, 0.05f) != 0.0f) {
			SetPosition(Panel_Element(&HCP, 46), x + 0.5f, y);
			SetPosition(Panel_Element(&HCP, 54), 0.5f - x, y);
		} else {
			GuiMain_PlaySound(54);
			HCD.delay = 60;
			++planetState;
		}
		break;
	case 2:
		GuiMain_PlaySound(44);
		SetTexture(Panel_Element(&HCP, 53), 0x7549);
		SetColor(Panel_Element(&HCP, 53), 0x80d0d0d0);
		++planetState;
		// Fall through.
	case 3:
		if (SlideDelt(planetProgress, 1.0f, 0.0f, 0.05f) != 0.0f) {
			float size = Lerp(0.11f, 0.3f, planetProgress);
			SetScale(Panel_Element(&HCP, 53), size, size * 1.33333f);
			SetAlpha(Panel_Element(&HCP, 53), 1.0f - planetProgress);
		} else {
			HCD.delay = 60;
			++planetState;
		}
		break;
	case 4:
		GuiMain_PlaySound(45);
		++planetState;
		// Fall through.
	case 5:
		if (SlideDelt(x, 0.75f, 0.0f, 0.05f) != 0.0f) {
			SetPosition(Panel_Element(&HCP, 46), x + 0.5f, y);
			SetPosition(Panel_Element(&HCP, 54), 0.5f - x, y);
		} else {
			planetProgress = 0.0f;
			planetState = 0;
			planetLoaded = false;
			++HCD.index;
		}
		break;
	}
}

// D29: 311/314 words. Same branch scheduling difference as UpdatePlanet.
/* Not byte-exact yet: 3 instruction words differ. */
extern "C" GAME_SECTION(HudComplete_UpdateTournament) void HudComplete_UpdateTournament()
{
	int mask = MF_GetNewTournamentMask();
	float x, y;

	if (!mask) {
		++HCD.state;
		return;
	}
	while (!((mask >> HCD.index) & 1)) {
		if (++HCD.index >= 5) {
			HCD.index = 0;
			tournamentProgress = 0.0f;
			tournamentState = 0;
			++HCD.state;
			tournamentLoaded = false;
			return;
		}
	}
	GetPosition(Panel_Element(&HCP, 46), x, y);
	x -= 0.5f;
	if (!tournamentLoaded) {
		tournamentLoaded = true;
		ST_MissionRewardData *reward = ST_GetMissionRewardData(ST_RWRD_TOURNAMENT, HCD.index);
		SetText(Panel_Element(&HCP, 58), msg_string(reward->iName));
		SetScale(Panel_Element(&HCP, 53), 0.11f, 0.1466663f);
		SetTexture(Panel_Element(&HCP, 53), 0x7548);
		SetColor(Panel_Element(&HCP, 53), 0x80d0d0d0);
		SetAlpha(Panel_Element(&HCP, 53), 1.0f);
		x = -0.75f;
		SetPosition(Panel_Element(&HCP, 46), -0.25f, y);
		SetPosition(Panel_Element(&HCP, 54), 1.25f, y);
		if (HCD.planet)
			PIB_DropImage(HCD.planet);
		HCD.planet = PIB_GetImage(&g_wad.hud.rewards[reward->iPlate], -1);
		SetTexture(Panel_Element(&HCP, 52), 1);
		SetRectangleDataSource(Panel_Element(&HCP, 52), *HCD.planet);
	}
	switch (tournamentState) {
	case 0:
		GuiMain_PlaySound(43);
		++tournamentState;
		// Fall through.
	case 1:
		if (SlideDelt(x, 0.0f, 0.0f, 0.05f) != 0.0f) {
			SetPosition(Panel_Element(&HCP, 46), x + 0.5f, y);
			SetPosition(Panel_Element(&HCP, 54), 0.5f - x, y);
		} else {
			GuiMain_PlaySound(54);
			HCD.delay = 60;
			++tournamentState;
		}
		break;
	case 2:
		GuiMain_PlaySound(44);
		SetTexture(Panel_Element(&HCP, 53), 0x7549);
		SetColor(Panel_Element(&HCP, 53), 0x80d0d0d0);
		++tournamentState;
		// Fall through.
	case 3:
		if (SlideDelt(tournamentProgress, 1.0f, 0.0f, 0.05f) != 0.0f) {
			float size = Lerp(0.11f, 0.3f, tournamentProgress);
			SetScale(Panel_Element(&HCP, 53), size, size * 1.33333f);
			SetAlpha(Panel_Element(&HCP, 53), 1.0f - tournamentProgress);
		} else {
			HCD.delay = 60;
			++tournamentState;
		}
		break;
	case 4:
		GuiMain_PlaySound(45);
		++tournamentState;
		// Fall through.
	case 5:
		if (SlideDelt(x, 0.75f, 0.0f, 0.05f) != 0.0f) {
			SetPosition(Panel_Element(&HCP, 46), x + 0.5f, y);
			SetPosition(Panel_Element(&HCP, 54), 0.5f - x, y);
		} else {
			tournamentProgress = 0.0f;
			tournamentState = 0;
			tournamentLoaded = false;
			++HCD.index;
		}
		break;
	}
}

extern "C" GAME_SECTION(HudComplete_UpdateClose) void HudComplete_UpdateClose()
{
	float x, y;
	bool moving = false;

	if (!HCD.playing) {
		HCD.playing = true;
		GuiMain_PlaySound(45);
		StreamSys.Stop(g_stream_handle, 0.5f);
	}
	GetPosition(Panel_Element(&HCP, 7), x, y);
	if (SlideDelt(x, -0.5f, 0.3f, 0.01f) != 0.0f) {
		moving = true;
		SetPosition(Panel_Element(&HCP, 7), x, y);
	}
	GetPosition(Panel_Element(&HCP, 15), x, y);
	if (SlideDelt(x, 1.35f, 0.3f, 0.01f) != 0.0f) {
		moving = true;
		SetPosition(Panel_Element(&HCP, 15), x, y);
	}
	GetPosition(Panel_Element(&HCP, 1), x, y);
	if (SlideDelt(y, 0.7f, 0.3f, 0.01f) != 0.0f) {
		moving = true;
		SetPosition(Panel_Element(&HCP, 1), x, y);
	}
	if (StreamSys.GetState(g_stream_handle, 0))
		moving = true;
	if (!moving) {
		HCD.playing = false;
		++HCD.state;
		GuiMain_GoToState(0, 0);
	}
}

extern "C" GAME_SECTION(HudComplete_UpdateFadeout) void HudComplete_UpdateFadeout()
{
	if (Screen_FadeOut(0.05f))
		++HCD.state;
}

extern "C" GAME_SECTION(HudComplete_DropPIBs) void HudComplete_DropPIBs()
{
	if (HCD.tournament) {
		PIB_DropImage(HCD.tournament);
		HCD.tournament = 0;
	}
	if (HCD.planet) {
		PIB_DropImage(HCD.planet);
		HCD.planet = 0;
	}
	for (int i = 0; i < 3; ++i) {
		if (HCD.prizes[i]) {
			PIB_DropImage(HCD.prizes[i]);
			HCD.prizes[i] = 0;
		}
	}
}

extern "C" GAME_SECTION(HudComplete_KillSounds) void HudComplete_KillSounds()
{
	sound_KillById(48, 0);
	sound_KillById(50, 0);
	sound_KillById(49, 0);
	sound_KillById(51, 0);
	sound_KillById(52, 0);
}

GAME_SECTION(FUN_004b3ef8) void HudComplete_FinishAll()
{
	HudComplete_ResetPanelPositions();
	HCD.index = 0;
	SetPosition(Panel_Element(&HCP, 1), 0.5f, 0.5f);
	if (HCD.statCount) {
		SetPosition(Panel_Element(&HCP, 15), 0.5f, 0.5f);
		SetPosition(Panel_Element(&HCP, 7), 0.5f, 0.5f);
		HudComplete_KillSounds();
		for (int i = 0; i < 6; ++i) {
			completionStat_t &stat = HCD.stats[i];
			stat.value = stat.target;
			if (stat.format)
				stat.format(&stat);
			SetColor(Panel_Element(&HCP, statElements[i].value), 0x80d0d0d0);
		}
	} else {
		SetPosition(Panel_Element(&HCP, 7), 0.5f, 0.15f);
	}
}

extern "C" GAME_SECTION(HudComplete_FillRewardIcon) void HudComplete_FillRewardIcon(int i, ST_MissionRewardData *data)
{
	SetVisibility(Panel_Element(&HCP, rewardElements[i].label), true);
	SetVisibility(Panel_Element(&HCP, rewardElements[i].icon), true);
	SetText(Panel_Element(&HCP, rewardElements[i].label), msg_string(data->iName));
	SetColor(Panel_Element(&HCP, rewardElements[i].icon), data->iColor);
	SetTexture(Panel_Element(&HCP, rewardElements[i].icon), data->iIcon);
	SetVisibility(Panel_Element(&HCP, rewardElements[i].image), true);
	if (HCD.prizes[i])
		PIB_DropImage(HCD.prizes[i]);
	HCD.prizes[i] = PIB_GetImage(&g_wad.hud.rewards[data->iPlate], -1);
	SetTexture(Panel_Element(&HCP, rewardElements[i].image), 1);
	SetRectangleDataSource(Panel_Element(&HCP, rewardElements[i].image), *HCD.prizes[i]);
}

GAME_SECTION(FUN_004b41f8) void addCompletionStat(int target, void (*format)(completionStat_t *), int sound, int label)
{
	int i = HCD.statCount;
	++HCD.statCount;
	completionStat_t &stat = HCD.stats[i];

	stat.target = target;
	stat.format = format;
	stat.sound = sound;
	stat.value = 0;
	stat.text[0] = 0;
	SetVisibility(Panel_Element(&HCP, statElements[i].value), true);
	SetVisibility(Panel_Element(&HCP, statElements[i].label), true);
	SetText(Panel_Element(&HCP, statElements[i].label), msg_string(label));
	SetText(Panel_Element(&HCP, statElements[i].value), HCD.stats[i].text);
	SetColor(Panel_Element(&HCP, statElements[i].value), 0x80404040);
	if (stat.format)
		stat.format(&stat);
}

GAME_SECTION(FUN_004b4348) void HudComplete_ReadData()
{
	ST_GetMissionStatistics(&HCD.mission);
	for (int i = 0; i < 3; ++i) {
		SetVisibility(Panel_Element(&HCP, rewardElements[i].icon), false);
		SetDropShadow(Panel_Element(&HCP, rewardElements[i].icon), true);
		SetVisibility(Panel_Element(&HCP, rewardElements[i].label), false);
		SetDropShadow(Panel_Element(&HCP, rewardElements[i].label), true);
		SetVisibility(Panel_Element(&HCP, rewardElements[i].image), false);
	}
	SetScale(Panel_Element(&HCP, 14), 0.75f, 0.75f);
	SetPosition(Panel_Element(&HCP, 14), 0.5f, 0.825f);
	if ((u8)bootSettings.Language == 3)
		SetScale(Panel_Element(&HCP, 14), 0.7f, 0.7f);

	if (HCD.mission.bSuccess) {
		int level = Level % 20;
		int mission = mf_activeMissionIndex;
		MissionDef *def = GetMissionDef(ConvertMissionIndex(level, mission));
		if (def->mission_type) {
			SetText(Panel_Element(&HCP, 14), msg_string(0x2f05));
			SetText(Panel_Element(&HCP, 44), msg_string(0x2f05));
		} else if (MF_GetMissionStat(Level, mission)->completes == 1 &&
			(level == 1 ? (mission == 15 || mission == 23 || mission == 38 || mission == 39)
				: mission == lastMission[level])) {
			SetText(Panel_Element(&HCP, 14), msg_string(0x3472));
			SetText(Panel_Element(&HCP, 44), msg_string(0x3472));
		} else {
			SetText(Panel_Element(&HCP, 14), msg_string(0x3473));
			SetText(Panel_Element(&HCP, 44), msg_string(0x3473));
		}
		u32 color;
		if (!g_gameType && g_gameRules == 1 && HCD.mission.vKills[1] > HCD.mission.vKills[0])
			color = GuiMain_GetPlayerColor(1, 0);
		else
			color = GuiMain_GetPlayerColor(0, 0);
		for (int i = 0; i < 11; ++i)
			SetColor(Panel_Element(&HCP, colorElements[i]), color);
		for (int i = 0; i < 6; ++i) {
			SetColor(Panel_Element(&HCP, statElements[i].value), 0x80404040);
			SetVisibility(Panel_Element(&HCP, statElements[i].value), false);
			SetVisibility(Panel_Element(&HCP, statElements[i].label), false);
		}
		HCD.statCount = 0;
		addCompletionStat(HCD.mission.iTime, HudComplete_FillStatTime, 52, 0x255d);
		addCompletionStat(HCD.mission.vKills[0], HudComplete_FillStatNumber, 50,
			!g_gameType && g_gameRules == 1 ? 0x3474 : 0x1336);
		if (!g_gameType && g_gameRules == 1)
			addCompletionStat(HCD.mission.vKills[1], HudComplete_FillStatNumber, 50, 0x3475);
		if (Level % 20 != 15)
			addCompletionStat(HCD.mission.iSkillPoints, HudComplete_FillStatSkillpoints, 51, 0x101);
		addCompletionStat(HCD.mission.iRewardBolts, HudComplete_FillStatNumber, 48, 0x3476);
		if (HCD.mission.iRewardPoints)
			addCompletionStat(HCD.mission.iRewardPoints, HudComplete_FillStatNumber, 49, 0x31dd);

		HCD.prizeCount = HCD.mission.iRewards;
		if (HCD.tournament)
			PIB_DropImage(HCD.tournament);
		if (HCD.prizeCount) {
			SetText(Panel_Element(&HCP, 44), msg_string(0x2f06));
			HCD.tournament = PIB_GetImage(&g_wad.hud.reward_back, -1);
		} else if (!g_gameType && g_gameRules == 1) {
			HCD.tournament = PIB_GetImage(&g_wad.hud.complete_back_coop, -1);
		} else {
			HCD.tournament = PIB_GetImage(&g_wad.hud.complete_back, -1);
		}
		SetRectangleDataSource(Panel_Element(&HCP, 18), *HCD.tournament);
		SetTexture(Panel_Element(&HCP, 18), 1);
		for (int i = 0; i < HCD.prizeCount; ++i)
			GuiMain_SetupReward(&HCD.mission.vRewards[i]);
		switch (HCD.prizeCount) {
		case 1:
			HudComplete_FillRewardIcon(1, &HCD.mission.vRewards[0]);
			break;
		case 2:
			HudComplete_FillRewardIcon(0, &HCD.mission.vRewards[0]);
			HudComplete_FillRewardIcon(2, &HCD.mission.vRewards[1]);
			break;
		}
	} else {
		HCD.prizeCount = 0;
		HCD.statCount = 0;
		SetColor(Panel_Element(&HCP, 14), 0x803050ff);
		SetText(Panel_Element(&HCP, 14), msg_string(0x2f09));
	}
}

extern "C" GAME_SECTION(HudComplete_HandleInput) void HudComplete_HandleInput()
{
	int command = GuiMain_GetMenuCommand(2);
	if ((command == 1 || command == 13) && HCD.state < 8) {
		HCD.state = 8;
		HCD.delay = 1;
	}
}

extern "C" GAME_SECTION(HudComplete_ResetPanelPositions) void HudComplete_ResetPanelPositions()
{
	SetPosition(Panel_Element(&HCP, 1), 0.5f, 0.7f);
	SetPosition(Panel_Element(&HCP, 7), -0.5f, 0.15f);
	SetPosition(Panel_Element(&HCP, 15), 1.35f, 0.5f);
	SetPosition(Panel_Element(&HCP, 46), -0.25f, 0.5f);
	SetPosition(Panel_Element(&HCP, 54), 1.25f, 0.5f);
}

GAME_SECTION(FUN_004b4b80) void HudComplete_CreateWidgets()
{
	Panel_Create(&HCP, 23, -1);
	SetCanvasLayer(12, panelId(HCP));
	SetFontText(Panel_Element(&HCP, 14), 1);
	SetText(Panel_Element(&HCP, 45), msg_string(0x2f0b));
	SetText(Panel_Element(&HCP, 6), msg_string(0x2f12));
	SetVisibility(Panel_Element(&HCP, 53), true);
	SetAlpha(Panel_Element(&HCP, 53), 0.0f);
}

extern "C" GAME_SECTION(HudComplete_ClearWidgets) void HudComplete_ClearWidgets()
{
	ClearCanvasLayer(12);
}


// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004B4C88,
	"\taddu $2, $2, $5\n"
	"\tnop\n");

extern "C" {
	void Init___dupe12(GuiState &);
	void Deinit___dupe11(GuiState &);
	void Update___dupe73(GuiState &);
	extern GuiState hudMPScoreState3 __asm__("D_00309828");
	int hudMPScoreState3Ready __asm__("D_221754") GAME_GP_DATA = 0;
}

extern "C" GAME_SECTION(GetHudMPScoreState3) GuiState &GetHudMPScoreState3()
{
	if (!hudMPScoreState3Ready) {
		initScreenState(&hudMPScoreState3, Init___dupe12, Deinit___dupe11, Update___dupe73, 0, 0);
		register int ready __asm__("$3") = 1;
		hudMPScoreState3Ready = ready;
	}
	return hudMPScoreState3;
}
