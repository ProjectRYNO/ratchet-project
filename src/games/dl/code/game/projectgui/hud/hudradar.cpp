#include "common.h"
#include "types.h"
#include "fastfunc.h"
#include "guber/Vehicle.h"
#include "mathfunc_inline.h"
#include "guber/LocalHero.h"
#include "missionfunc.h"
#include "wad.h"
#include "fs.h"
#include "game_section.h"
#include "projectgui/screenstate.h"
#include "projectgui/imagebuffer.h"

struct MobyInstance;

typedef void (*radarResponse_t)(int, MobyInstance *, void *);
typedef bool (*radarValidate_t)(int, MobyInstance *, void *);

typedef struct radarBlip {
	/* 0x00 */ short iType;
	/* 0x04 */ int iTeam;
	/* 0x08 */ float fX;
	/* 0x0c */ float fY;
	/* 0x10 */ float fRot;
	/* 0x14 */ MobyInstance *pMoby;
	/* 0x18 */ short iLife;
} radarBlip_t;

typedef struct radarParams {
	/* 0x00 */ int iIcon;
	/* 0x04 */ u8 iTeam;
	/* 0x05 */ u8 iVariant;
	/* 0x08 */ float fSize;
	/* 0x0c */ u8 iFlags;
} radarParams_t;

typedef struct radarPoint {
	/* 0x00 */ float x;
	/* 0x04 */ float y;
} radarPoint_t;

typedef struct radarCommon {
	/* 0x00 */ int iShown;
	/* 0x04 */ int iMap;
	/* 0x08 */ float fAnimTime;
	/* 0x0c */ int iUpdateCounter;
	/* 0x10 */ float rcMap[4];
} radarCommon_t;

typedef struct radarState {
	/* 0x00 */ int state;
	/* 0x04 */ int counter;
	/* 0x08 */ u8 trigger;
} radarState_t;

typedef struct radarPlayer {
	/* 0x000 */ radarState_t hsState;
	/* 0x00c */ float fOpen;
	/* 0x010 */ float fOpenLerp;
	/* 0x014 */ float fObjectiveTextLerp;
	/* 0x018 */ int iMe;
	/* 0x01c */ int vSlots[64];
	/* 0x11c */ radarPoint_t vMapCenter;
	/* 0x124 */ radarPoint_t vScreenCenter;
	/* 0x12c */ float fL;
	/* 0x130 */ float fR;
	/* 0x134 */ float fT;
	/* 0x138 */ float fB;
	/* 0x13c */ float fMapRot;
	/* 0x140 */ float fZoom;
	/* 0x144 */ float fZoomSpeed;
	/* 0x148 */ int iTargetBlip;
	/* 0x14c */ int iUpdate;
	/* 0x150 */ float fPulse;
	/* 0x154 */ float fCursorPulse;
	/* 0x158 */ int iSelectType;
	/* 0x15c */ radarResponse_t fcSelectCB;
	/* 0x160 */ radarValidate_t fcValidateCB;
	/* 0x164 */ int iSelectFlags;
	/* 0x168 */ void *pSelectArgs;
	/* 0x16c */ int iCursor;
} radarPlayer_t;

typedef struct radarProfile {
	/* 0x000 */ u8 reserved[0x3d];
	/* 0x03d */ u8 mapButton;
	/* 0x03e */ u8 rest[0x1a2];
} radarProfile_t;

extern "C" {
	extern u8 *g_NW_GameSettings;
	int GetJuggSafeTeam(LocalHero *);
	extern int Level;
	extern int mpProfileUsed[2];
	extern radarProfile_t radarProfiles[] __asm__("D_001DFD70");
	extern int HelpDataMessages[];
	extern int radarTime[] __asm__("D_172378");
	LocalHero *GB_GetLocalHeroFromSlot(int);
	bool Help_QueueMessageOnce(short, short, int);
	bool GuiHud_Lerp(float &, float);
	bool GuiMain_TakesInput(int, int);
	bool GB_VehicleIsHeroInDeadVehicle(LocalHero *);
	void GuiMain_PlaySound(int);
	void GuiMain_SetModeBits(int, int);
	float GuiMain_TransTo(float &, bool);
	MissionDef *GetCurrentMissionDef();
	char *msg_string(int);
	void GuiMain_NoInput(int, int, int);
	void HudRadar_UpdateOpen();
	bool HudRadar_ValidSelection(int);
	bool HudRadar_MoveCursor(int);
	void HudRadar_StopSelect(int);
	void HudRadar_SelectResponse(int);
	void HudRadar_UpdateNearest();
	void HudRadar_UpdateTransition();
	void HudRadar_UpdateImage();
	void HudRadar_UpdateBlips();
	void HudRadar_UpdateCursor();
	static inline radarProfile_t *radarProfileFor(int slot)
	{
		return &radarProfiles[mpProfileUsed[slot]];
	}
	static inline int radarHelpMask()
	{
		return 1 << ((Level - 1) % 20);
	}
	extern int g_gameType;
	extern int g_gameRules;
	extern wadinfo radarWad __asm__("D_001C2040");
	extern float HudRadar_MapRects[][4];
	bool CreateFrameContainer(u32);
	bool SetFrameContainerClipping(u32, bool);
	bool SetFrameContainerControlFlags(u32, u32, bool);
	bool Create_WidgetRectangle_(u32);
	bool AddFrameToContainer(u32, u32);
	bool SetTexture2(u32, int);
	bool SetRectangleDataSource(u32, DataSource &);
	void Create___dupe3(int *, int, int);
	bool Create_WidgetTextArea_(u32);
	bool SetTextScale(u32, float);
	bool SetDropShadow(u32, bool);
	bool SetWidgetTextAreaAlignment(u32, int, int);
	bool Create_WidgetText_(u32);
	bool SetAlignmentFlags(u32, u32, u32);
	bool SetCanvasLayer(int, int);
	extern float mapEdgeScale[] __asm__("D_3D19D0");
	extern float objectiveScale[] __asm__("D_3D1988");
	extern float promptScale[] __asm__("D_3D19A0");
	extern radarPoint_t objectiveOffsets[] __asm__("D_3D9250");
	extern radarPoint_t labelOffsets[] __asm__("D_3D9228");
	void HudRadar_UpdateBlip(int index, int slot);
	bool GetPosition(u32, float &, float &);
	float FastWrapRot(float);
	u32 GuiMain_GetPlayerColor(int, int);
	u32 GuiMain_UpdatePulse(float &, float, u32, u32);
	bool SetColor(u32, u32);
	extern radarCommon_t radar __asm__("HudRadar_CommonData");
	extern radarPlayer_t players[4] __asm__("D_00308B80");
	extern radarBlip_t HudRadar_Blips[64];
	extern radarParams_t blipParams[] __asm__("D_3D1848");
	extern float promptWidths[] __asm__("D_3D19B8");
	extern radarPoint_t promptOffsets[] __asm__("D_3D9278");
	extern radarPoint_t zoomSettings[] __asm__("D_3D1A00");
	extern int *gNumLocalHeroes;
	extern int gameMode;
	extern int HudRadar_Screen;
	void SetFrame(int *panel, float frame, int layer);
	u32 Element(int *panel, int id);
	bool GetBoundingRectangle(u32 id, float &left, float &top, float &right, float &bottom);
	bool SetRectLTRB(u32 id, float left, float top, float right, float bottom);
	float Lerp___dupe2(float from, float to, float time);
	int HudRadar_ClipPointRectangular(radarPoint_t &point, float left, float top, float right, float bottom, bool project);
	extern u8 mirrored __asm__("D_21DE31");
	float FastSin(float angle);
	float FastCos(float angle);
	bool SetRotation(u32 id, float rotation);
	void FastMemSet(void *dst, int value, int size);
	void ResetState(GuiState &state);
	void StartThread___dupe3(GuiState &state);
	void ExitState(GuiState &state);
	int GetCurrentCanvas();
	bool SetCurrentCanvas___dupe2(int player);
	bool ClearCanvasLayer(int layer);
	void GuiHud_PanelClosed(int player, int panel);
	void GuiMain_ClearModeBits(int player, int bits);
	u32 GuiMain_GetTeamColor(int team, int variant);
	int GuiMain_GetScreenMode(int player);
	int GUI_GetPlayerScreenMode(int player);
	void HudState_SetState(radarState_t &state, int target);
	float SlideDelt(float &value, float target, float rate, float minDelta);
	bool SetVisibility(u32 id, bool visible);
	bool SetAlpha(u32 id, float alpha);
	bool SetPosition(u32 id, float x, float y);
	bool SetText(u32 id, char *text);
	bool SetScale(u32 id, float x, float y);
	bool GetTextSizes(u32 id, float &width, float &height);
	bool FastDecTimer(int &timer);
	bool FastDecTimer___dupe2(short &timer);
	ConcretePreLoadedImageBuffer &GetPreLoadedImageBufferSource(int index);
	bool SetDataParams(ConcretePreLoadedImageBuffer *source, void *address, void *buffer);
	u8 *GetMultiplayerMap();
	void HudRadar_ClearWidgets();
	void HudRadar_CreateWidgets();
	void HudRadar_UpdateMap(bool force);
	void InitCommon(GuiState &);
	void DeinitCommon(GuiState &);
	void UpdateCommon(GuiState &);
	extern GuiState hudRadarState __asm__("D_003083E8");
	int hudRadarStateReady __asm__("D_22165C") GAME_GP_DATA = 0;
	void Init___dupe7(GuiState &);
	void Deinit___dupe6(GuiState &);
	void Update___dupe68(GuiState &);
	extern GuiState radarHudState0 __asm__("D_00308400");
	int radarHudState0Ready __asm__("D_221660") GAME_GP_DATA = 0;
	extern GuiState radarHudState1 __asm__("D_00308418");
	int radarHudState1Ready __asm__("D_221664") GAME_GP_DATA = 0;
	extern GuiState radarHudState2 __asm__("D_00308430");
	int radarHudState2Ready __asm__("D_221668") GAME_GP_DATA = 0;
	extern GuiState radarHudState3 __asm__("D_00308448");
	int radarHudState3Ready __asm__("D_22166C") GAME_GP_DATA = 0;
	extern GuiState *radarHudStateTable[4] __asm__("D_21F6F0");
}

extern "C" GAME_SECTION(GetHudRadarState) GuiState &GetHudRadarState()
{
	if (!hudRadarStateReady) {
		initScreenState(&hudRadarState, InitCommon, DeinitCommon, UpdateCommon, 0, 0);
		register int ready __asm__("$3") = 1;
		hudRadarStateReady = ready;
	}
	return hudRadarState;
}

extern "C" GAME_SECTION(InitCommon) void InitCommon(GuiState &state)
{
}

extern "C" GAME_SECTION(DeinitCommon) void DeinitCommon(GuiState &state)
{
	for (int i = 0; i < 64; ++i) {
		HudRadar_Blips[i].iType = -1;
		HudRadar_Blips[i].pMoby = 0;
	}
}

extern "C" GAME_SECTION(UpdateCommon) void UpdateCommon(GuiState &state)
{
	if (!gameMode) {
		for (int i = 0; i < 64; ++i) {
			if (HudRadar_Blips[i].iType != -1 && FastDecTimer___dupe2(HudRadar_Blips[i].iLife)) {
				HudRadar_Blips[i].iType = -1;
				HudRadar_Blips[i].pMoby = 0;
			}
		}
		if (FastDecTimer(radar.iUpdateCounter)) {
			radar.iUpdateCounter = 30;
			for (int i = 0; i < *gNumLocalHeroes; ++i)
				players[i].iUpdate |= 0x20;
		}
	}
	radar.fAnimTime += 1.0f / 60.0f;
}

extern "C" GAME_SECTION(HudRadar_GetBlipColor) u32 HudRadar_GetBlipColor(int blip)
{
	int team = HudRadar_Blips[blip].iTeam;
	if (team < 0)
		team = blipParams[HudRadar_Blips[blip].iType].iTeam;
	return GuiMain_GetTeamColor(team, blipParams[HudRadar_Blips[blip].iType].iVariant);
}

extern "C" GAME_SECTION(GetRadarHudState) GuiState &GetRadarHudState(int index)
{
	if (!radarHudState0Ready) {
		initScreenState(&radarHudState0, Init___dupe7, Deinit___dupe6, Update___dupe68, 0, 0);
		register int ready __asm__("$3") = 1;
		radarHudState0Ready = ready;
	}
	if (!radarHudState1Ready) {
		initScreenState(&radarHudState1, Init___dupe7, Deinit___dupe6, Update___dupe68, 0, 0);
		register int ready __asm__("$3") = 1;
		radarHudState1Ready = ready;
	}
	if (!radarHudState2Ready) {
		initScreenState(&radarHudState2, Init___dupe7, Deinit___dupe6, Update___dupe68, 0, 0);
		register int ready __asm__("$3") = 1;
		radarHudState2Ready = ready;
	}
	if (!radarHudState3Ready) {
		initScreenState(&radarHudState3, Init___dupe7, Deinit___dupe6, Update___dupe68, 0, 0);
		register int ready __asm__("$3") = 1;
		radarHudState3Ready = ready;
	}
	GuiState *states[4];
	__builtin_memcpy(states, radarHudStateTable, sizeof(states));
	return *states[index];
}

extern "C" GAME_SECTION(Init___dupe7) void Init___dupe7(GuiState &state)
{
	int player = GetCurrentCanvas();
	HudRadar_UpdateMap(true);
	HudRadar_CreateWidgets();
	players[player].fOpenLerp = 0.0f;
	players[player].iSelectType = -1;
	players[player].iSelectFlags = 0;
	players[player].pSelectArgs = 0;
	players[player].fcSelectCB = 0;
	players[player].fcValidateCB = 0;
	players[player].fZoom = zoomSettings[GuiMain_GetScreenMode(player)].x;
	players[player].iUpdate = 0x3f;
	GuiMain_ClearModeBits(player, 0x18);
	HudState_SetState(players[player].hsState, 0);
}

extern "C" GAME_SECTION(Deinit___dupe6) void Deinit___dupe6(GuiState &state)
{
	int player = GetCurrentCanvas();
	HudRadar_ClearWidgets();
	GuiMain_ClearModeBits(player, 0x18);
	GuiHud_PanelClosed(player, 0x10);
}

// D29: 585/588 words match retail (99.49%). The stick threshold tests
// schedule the player stride in a different branch delay slot.
/* Not byte-exact yet: 3 instruction words differ. */
extern "C" GAME_SECTION(Update___dupe68) void Update___dupe68(GuiState &state)
{
	int player = GetCurrentCanvas();
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	if (!hero || !hero->pPad)
		return;
	players[player].iUpdate |= 0xe;
	int buttons = 0x500;
	if (g_gameType == 1) {
		switch (radarProfileFor(hero->slot)->mapButton) {
		case 0:
			buttons = 0x100;
			break;
		case 2:
			break;
		case 1:
			buttons = 0x400;
			break;
		}
		if (g_gameType == 1 && radarProfileFor(hero->slot)->mapButton == 1 &&
			(HelpDataMessages[0x24c8 / 4] & (radarHelpMask())) == 0 && radarTime[0] > 60000)
			Help_QueueMessageOnce(0x2999, 0x310, 2);
	}
	switch (players[player].hsState.state) {
	case 0:
		{
			register int index __asm__("$4") = player;
			if (!(GuiHud_Lerp(players[index].fOpen, 1.0f) & 0xff))
				HudState_SetState(players[player].hsState, 2);
			HudRadar_UpdateOpen();
		}
		break;
	case 1:
		if (!(GuiHud_Lerp(players[player].fOpen, 0.0f) & 0xff))
			ExitState(state);
		HudRadar_UpdateOpen();
		break;
	case 2:
		if ((hero->pPad->bitsOn & buttons) && GuiMain_TakesInput(player, 3) &&
			!(hero->hitPoints <= 0.0f) && hero->state != 57 && hero->state != 104 &&
			hero->state != 106 && hero->state != 118 && hero->state != 122 &&
			hero->state != 123 && hero->state != 126 && hero->state != 127 &&
			hero->state != 148 && hero->state != 153 && !GB_VehicleIsHeroInDeadVehicle(hero)) {
			if (((hero->pPad->bitsOn & 0x100) && (buttons & 0x100)) ||
				(__builtin_fabsf(hero->pPad->hudAnalog[1]) <= 0.0f && __builtin_fabsf(hero->pPad->hudAnalog[0]) <= 0.0f)) {
				HudState_SetState(players[player].hsState, 3);
				if (g_gameType == 1 && radarProfileFor(hero->slot)->mapButton == 1)
					HelpDataMessages[0x24c8 / 4] |= radarHelpMask();
			}
		}
		break;
	case 3:
		GuiMain_PlaySound(5);
		GuiMain_SetModeBits(player, 8);
		if (players[player].iSelectType != -1)
			GuiMain_SetModeBits(player, 0x10);
		HudState_SetState(players[player].hsState, 4);
		// Fall through.
	case 4:
		players[player].iUpdate |= 1;
		if (GuiMain_TransTo(players[player].fOpenLerp, true) == 0.0f) {
			if (g_gameType != 1) {
				MissionDef *mission = GetCurrentMissionDef();
				if (mission && mission->obj_tag)
					SetText(0x70011, msg_string(mission->obj_tag));
				else
					SetText(0x70011, 0);
				players[player].fObjectiveTextLerp = 0.0f;
				SetAlpha(0x70011, players[player].fObjectiveTextLerp);
			}
			if (players[player].iSelectType != -1)
				HudState_SetState(players[player].hsState, 6);
			else
				HudState_SetState(players[player].hsState, 5);
		}
		break;
	case 6:
		hero->timers.noInput = 30;
		GuiMain_NoInput(player, 30, 3);
		players[player].iUpdate |= 0x10;
		if (!HudRadar_ValidSelection(players[player].iCursor) &&
			!HudRadar_MoveCursor(0x2000) && !HudRadar_MoveCursor(0x4000) &&
			!HudRadar_MoveCursor(0x8000) && !HudRadar_MoveCursor(0x1000))
			players[player].iCursor = -1;
		if (GuiMain_TakesInput(player, 3)) {
			if (hero->pPad->digitalBitsOn & 0x10) {
				if (players[player].iSelectFlags & 1)
					break;
				HudRadar_StopSelect(player);
			} else if (hero->pPad->digitalBitsOn & 0x20) {
				if (!(players[player].iSelectFlags & 2))
					HudRadar_SelectResponse(-1);
			} else if (hero->pPad->digitalBitsOn & 0x40) {
				if (players[player].iCursor >= 0)
					HudRadar_SelectResponse(players[player].iCursor);
			} else if ((hero->pPad->bitsOn & 0xf000) && HudRadar_MoveCursor(hero->pPad->bitsOn & 0xf000)) {
				GuiMain_PlaySound(0);
			}
		}
		break;
	case 5:
		if (g_gameType != 1) {
			Help_QueueMessageOnce(0x30ad, 0x6e7, 2);
			if (players[player].fObjectiveTextLerp < 1.0f) {
				players[player].fObjectiveTextLerp = (players[player].fObjectiveTextLerp + 0.15f) <? 1.0f;
				SetAlpha(0x70011, players[player].fObjectiveTextLerp);
			}
		}
		if ((hero->pPad->bitsOn & buttons) && GuiMain_TakesInput(player, 3)) {
			if (((hero->pPad->bitsOn & 0x100) && (buttons & 0x100)) ||
				(__builtin_fabsf(hero->pPad->hudAnalog[1]) <= 0.0f && __builtin_fabsf(hero->pPad->hudAnalog[0]) <= 0.0f))
				HudState_SetState(players[player].hsState, 7);
		}
		break;
	case 7:
		GuiMain_PlaySound(6);
		GuiMain_ClearModeBits(player, 0x18);
		HudState_SetState(players[player].hsState, 8);
		// Fall through.
	case 8:
		players[player].iUpdate |= 1;
		if (g_gameType != 1 && players[player].fObjectiveTextLerp > 0.0f) {
			players[player].fObjectiveTextLerp = (players[player].fObjectiveTextLerp - 0.15f) >? 0.0f;
			SetAlpha(0x70011, players[player].fObjectiveTextLerp);
		}
		{
			register int index __asm__("$4") = player;
			if (GuiMain_TransTo(players[index].fOpenLerp, false) == 0.0f)
				HudState_SetState(players[player].hsState, 2);
		}
		break;
	}
	if (players[player].iUpdate & 0x20)
		HudRadar_UpdateNearest();
	if (players[player].iUpdate & 1)
		HudRadar_UpdateTransition();
	if (players[player].iUpdate & 2)
		HudRadar_UpdateMap(false);
	if (players[player].iUpdate & 4)
		HudRadar_UpdateImage();
	if (players[player].iUpdate & 8)
		HudRadar_UpdateBlips();
	if (players[player].iUpdate & 0x10)
		HudRadar_UpdateCursor();
	players[player].iUpdate = 0;
}

extern "C" GAME_SECTION(HudRadar_UpdateOpen) void HudRadar_UpdateOpen()
{
	radarPlayer_t *data = &players[GetCurrentCanvas()];
	SetAlpha(0x70000, data->fOpen);
	SetPosition(0x70000, 0.5f, (1.0f - data->fOpen) * 0.2f + 0.5f);
}

extern "C" GAME_SECTION(HudRadar_ProjectMapPoint) void HudRadar_ProjectMapPoint(radarPoint_t &point, float x, float y)
{
	int player = GetCurrentCanvas();
	x -= players[player].vMapCenter.x;
	y -= players[player].vMapCenter.y;
	x /= players[player].fZoom;
	y /= players[player].fZoom;
	float sine = FastSin(-players[player].fMapRot);
	float cosine = FastCos(-players[player].fMapRot);
	point.x = x * cosine + y * sine;
	point.y = (y * cosine - x * sine) * -1.33333f;
	if (mirrored)
		point.x = -point.x;
	point.x += players[player].vScreenCenter.x;
	point.y += players[player].vScreenCenter.y;
}

extern "C" GAME_SECTION(HudRadar_ClipPointRectangular) int HudRadar_ClipPointRectangular(radarPoint_t &point, float left, float top, float right, float bottom, bool project)
{
	if (left <= point.x && point.x <= right && top <= point.y && point.y <= bottom)
		return 2;
	if (project) {
		float slope = (bottom - top) / (right - left);
		float cx = (right + left) * 0.5f;
		float cy = (bottom + top) * 0.5f;
		point.x -= cx;
		point.y -= cy;
		float f = point.y / point.x;
		if (fastAbs(f) > slope) {
			point.y = (point.y <? (bottom - cy)) >? (top - cy);
			point.x = point.y / f;
		} else {
			point.x = (point.x <? (right - cx)) >? (left - cx);
			point.y = f * point.x;
		}
		point.x += cx;
		point.y += cy;
		return 1;
	}
	return 0;
}

extern "C" GAME_SECTION(HudRadar_ClipPointOctagonal) int HudRadar_ClipPointOctagonal(radarPoint_t &point,
	float left, float top, float right, float bottom, float corner, bool project)
{
	int result = HudRadar_ClipPointRectangular(point, left, top, right, bottom, project);
	if (result) {
		radarPoint_t tmp;
		float cx = (left + right) * 0.5f;
		float cy = (top + bottom) * 0.5f;
		const float scale = 0.707107f;
		float width = ((right - left + (bottom - top) / 1.33333f) * scale - 2.0f * corner) * 0.5f;
		tmp.x = (point.x - cx) * scale;
		tmp.y = (point.y - cy) / 1.33333f * scale;
		point.x = tmp.x + tmp.y;
		point.y = tmp.y - tmp.x;
		result = result <? HudRadar_ClipPointRectangular(point, -width, -width, width, width, project);
		if (result) {
			tmp.x = point.x * scale;
			tmp.y = point.y * scale;
			point.x = tmp.x - tmp.y + cx;
			point.y = (tmp.y + tmp.x) * 1.33333f + cy;
		}
	}
	return result;
}

extern "C" GAME_SECTION(HudRadar_SetSelectInstructions) void HudRadar_SetSelectInstructions(int player, char *text)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(player);
	int mode = GUI_GetPlayerScreenMode(player);
	SetVisibility(0x7000c, true);
	SetText(0x7000c, 0);
	SetText(0x7000c, text);
	float width, height;
	GetTextSizes(0x7000c, width, height);
	SetScale(0x7000c, promptWidths[GuiMain_GetScreenMode(player)], height);
	SetPosition(0x7000c, promptOffsets[mode].x, promptOffsets[mode].y - height * 0.5f);
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudRadar_SetSelectPrompt) void HudRadar_SetSelectPrompt(int player, char *text)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(player);
	SetVisibility(0x7000b, true);
	SetText(0x7000b, 0);
	SetText(0x7000b, text);
	float width, height;
	GetTextSizes(0x7000b, width, height);
	SetScale(0x7000b, promptWidths[GuiMain_GetScreenMode(player)], height);
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudRadar_StartSelect) void HudRadar_StartSelect(int player, int type, radarResponse_t select,
	radarValidate_t validate, int flags, void *args)
{
	players[player].iSelectType = type;
	players[player].fcSelectCB = select;
	players[player].fcValidateCB = validate;
	players[player].iSelectFlags = flags;
	players[player].pSelectArgs = args;
	HudState_SetState(players[player].hsState, 3);
}

extern "C" GAME_SECTION(HudRadar_StopSelect) void HudRadar_StopSelect(int player)
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(player);
	players[player].iSelectType = -1;
	players[player].fcSelectCB = 0;
	players[player].fcValidateCB = 0;
	players[player].pSelectArgs = 0;
	SetVisibility(0x7000b, false);
	SetVisibility(0x7000c, false);
	SetVisibility(0x70009, false);
	SetVisibility(0x7000a, false);
	HudState_SetState(players[player].hsState, 7);
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudRadar_IsActive) bool HudRadar_IsActive(int player)
{
	register u8 active __asm__("$2") = players[player].iSelectType != -1 && players[player].hsState.state != 7 && players[player].hsState.state != 8;
	return active;
}

extern "C" GAME_SECTION(HudRadar_IsNodeSelected) bool HudRadar_IsNodeSelected(int player)
{
	int selected = players[player].iCursor >= 0;
	return selected;
}

extern "C" GAME_SECTION(HudRadar_ValidSelection) bool HudRadar_ValidSelection(int blip)
{
	int player = GetCurrentCanvas();
	if (blip < 0 || HudRadar_Blips[blip].iType != players[player].iSelectType)
		return false;
	radarValidate_t validate = players[player].fcValidateCB;
	if (validate)
		return validate(player, HudRadar_Blips[blip].pMoby, players[player].pSelectArgs);
	return true;
}

extern "C" GAME_SECTION(HudRadar_UpdateCursor) void HudRadar_UpdateCursor()
{
	int player = GetCurrentCanvas();
	if (players[player].hsState.state == 6 && players[player].iCursor >= 0 && players[player].iSelectType != -1) {
		SetVisibility(0x70009, true);
		SetVisibility(0x7000a, true);
		float x, y;
		GetPosition(0x70010 + players[player].vSlots[players[player].iCursor] * 8, x, y);
		SetPosition(0x70009, x, y);
		SetPosition(0x7000a, x, y);
		SetRotation(0x70009, FastWrapRot(radar.fAnimTime * 1.2f));
		SetRotation(0x7000a, FastWrapRot(-(radar.fAnimTime * 2.0f)));
		u32 color = GuiMain_GetPlayerColor(player, 0);
		u32 pulse = GuiMain_UpdatePulse(players[player].fCursorPulse, 0.02f, GuiMain_GetPlayerColor(player, 1), GuiMain_GetPlayerColor(player, 3));
		SetColor(0x70009, pulse);
		SetColor(0x7000a, color);
	} else {
		SetVisibility(0x70009, false);
		SetVisibility(0x7000a, false);
	}
}

static inline s128 radarZero2()
{
	s128 zero;
	VU0_OP("vsub.xy %0, vf0, vf0" : "=j"(zero));
	return zero;
}

// D29: 232/235 words (98.72%). At +0x294 beqzl skips an unused load of
// the zero vector on the nonzero path. The independent heading and offset
// vector loads exchange places at +0x2b8 and +0x2bc.
/* Not byte-exact yet: 3 instruction words differ (branch and vector load scheduling). */
extern "C" GAME_SECTION(HudRadar_MoveCursor) bool HudRadar_MoveCursor(int bits)
{
	s128 saved[2];
	int player = GetCurrentCanvas();
	s128 zero = wordsZeroPair();
	s128 dpad = wordsJoinXyZw(zero, zero);
	if (bits & 0x8000)
		dpad = vecSetXFree(dpad, WORDS_CONST_X(0xbf800000));
	else if (bits & 0x2000)
		dpad = vecSetXFree(dpad, WORDS_CONST_X(0x3f800000));
	if (bits & 0x1000)
		dpad = vecSetYFree(dpad, WORDS_CONST_X(0xbf800000));
	else if (bits & 0x4000)
		dpad = vecSetYFree(dpad, WORDS_CONST_X(0x3f800000));
	// Normalize the pad direction in the map plane.
	s128 pad;
	s128 *dst = &pad;
	pad = dpad;
	s128 sum = vecSum2Free(vecSquareFree(dpad));
	int len = vecBitsFree(sum);
	saved[0] = sum;
	qInvSqrt(sum);
	if (len) {
		qWait();
		*dst = qScale2(*dst);
	} else {
		s128 z = radarZero2();
		saved[1] = z;
		pad = z;
	}
	s128 heading = pad;
	float cx, cy;
	int center = 0;
	if (players[player].iCursor < 0) {
		center = 1;
		cx = players[player].vScreenCenter.x;
		cy = players[player].vScreenCenter.y;
	} else {
		GetPosition(0x70010 + players[player].vSlots[players[player].iCursor] * 8, cx, cy);
	}
	s128 origin = wordsJoinXyZw(FLOATS_LOAD_PAIR(cx, cy), wordsZeroPair());

	float bestRange = 0.0f;
	int best = -1;
	float unit = 1.0f;
	for (int i = 0; i < 64; ++i) {
		s128 one = vecOneFree();
		if (!HudRadar_ValidSelection(i))
			continue;
		float x, y;
		register int base __asm__("$4") = 0x70010;
		GetPosition(base + players[player].vSlots[i] * 8, x, y);
		s128 dir = wordsJoinXyZw(FLOATS_LOAD_PAIR(x, y), wordsZeroPair());
		dir = vecSub3Free(dir, origin);
		s128 sum = vecSum2Free(vecSquareFree(dir));
		qSqrt(sum);
		saved[0] = sum;
		qWait();
		s128 root = qRead();
		register float limit __asm__("$f0") = 0.0f;
		float distance = vecXFloat(vecToGpr(root));
		saved[1] = root;
		float range = distance;
		if (range <= limit && !center)
			continue;
		if (!center) {
			// Prefer points in the requested direction when moving from an existing blip.
			s128 offset;
			s128 *target = &offset;
			offset = dir;
			s128 length = vecSum2Free(vecSquareFree(dir));
			int len = vecBitsFree(length);
			saved[0] = length;
			qInvSqrt(length);
			if (len) {
				qWait();
				*target = qScale2(*target);
			} else {
				s128 z = radarZero2();
				saved[1] = z;
				offset = z;
			}
			s128 product = vecProduct(offset, heading);
			register float angle __asm__("$f12") = 1.4835298f;
			accSum2(product);
			s128 dot = accAddZSelf(product, one);

			float alignment = vecXFloat(vecToGpr(dot));
			saved[0] = dot;
			int outside = alignment < FastCos(angle);
			if ((u8)outside)
				continue;
			register float weight __asm__("$f1") = 0.25f;
			range = distance + (unit - alignment) * weight;
		}
		if (best < 0 || range < bestRange) {
			bestRange = range;
			best = i;
		}
	}
	if (best >= 0) {
		players[player].iCursor = best;
		return true;
	}
	return false;
}

extern "C" GAME_SECTION(HudRadar_SelectResponse) void HudRadar_SelectResponse(int blip)
{
	int player = GetCurrentCanvas();
	radarResponse_t response = players[player].fcSelectCB;
	if (response) {
		if (blip < 0)
			response(player, 0, players[player].pSelectArgs);
		else
			response(player, HudRadar_Blips[blip].pMoby, players[player].pSelectArgs);
	}
	players[player].iSelectType = -1;
	players[player].fcSelectCB = 0;
	players[player].fcValidateCB = 0;
	players[player].pSelectArgs = 0;
	SetVisibility(0x7000b, false);
	SetVisibility(0x7000c, false);
	HudState_SetState(players[player].hsState, 7);
}

extern "C" GAME_SECTION(HudRadar_SlideTo) float HudRadar_SlideTo(float &value, float target)
{
	return SlideDelt(value, target, 0.2f, 0.03f);
}

extern "C" {
	extern GAMECAMERA GameCamera[];
	float FastSubRots(float, float);
	float FastAddRots(float, float);
	float FastArcTan(float, float);
	bool GetScale(u32, float &, float &);
	float OrganicDelt(float &, float, float &, float, float, float);
}

// D29: 331/337 words (98.22%). At +0x198..+0x1b4 the compiler shares the
// camera index multiply and adds the Y offset separately. Both camera
// coordinates are read from the same addresses before FastArcTan.
/* Not byte-exact yet: 6 instruction words differ (camera address calculation). */
extern "C" GAME_SECTION(HudRadar_UpdateMap) void HudRadar_UpdateMap(bool force)
{
	int player = GetCurrentCanvas();
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	int mode = GuiMain_GetScreenMode(player);
	register float zoom __asm__("$f20");
	float x, y;
	register float angle __asm__("$f26");
	if (players[player].iSelectType == -1) {
		if (players[player].hsState.state == 2 && Level != 41 && Level != 61) {
			vec4 work[2];
			register float speed __asm__("$f14");
			if (hero->pVehicle) {
				register s128 sum __asm__("vf1") = vecSum2(vecSquareSelf(hero->pVehicle->vel.v));
				qSqrt(sum);
				work[0].v = sum;
				sum = qWaitRead();
				speed = vecLowFloatOrdered(vecToGprFree(sum));
				work[1].v = sum;
			} else {
				register s128 sum __asm__("vf1") = vecSum2(vecSquareSelf(hero->move.actual.v));
				qSqrt(sum);
				work[0].v = sum;
				sum = qWaitRead();
				work[1].v = sum;
				speed = vecXFloat(vecToGpr(sum));
			}
			float t = speed / 0.12083334f;
			zoom = Lerp___dupe2(zoomSettings[mode].x, zoomSettings[mode].y, (t <? 1.0f) >? 0.0f);
		} else {
			zoom = zoomSettings[mode].x;
		}

		// The camera forward vector occupies the first row of uMtx.
		int offset = player * (int)sizeof(GAMECAMERA);
		u32 base = (u32)&GameCamera[0].uMtx;
		register volatile float *px __asm__("$4") = (volatile float *)(offset + base);
		volatile float *py = (volatile float *)(base + sizeof(float) + offset);
		float cy = *py;
		angle = FastSubRots(1.57079637f, FastArcTan(*px, cy));
		x = vecXFloat(hero->pos.v);
		y = vecYFloat(hero->pos.v);
	} else {
		float l = radar.rcMap[0] + radar.rcMap[2];
		float t = radar.rcMap[1] + radar.rcMap[3];
		float r = radar.rcMap[0] - radar.rcMap[2];
		float b = radar.rcMap[1] - radar.rcMap[3];
		angle = 0.0f;
		for (int i = 0; i < 64; ++i) {
			if (HudRadar_ValidSelection(i) || i == players[player].iMe) {
				r >?= HudRadar_Blips[i].fX;
				l <?= HudRadar_Blips[i].fX;
				b >?= HudRadar_Blips[i].fY;
				t <?= HudRadar_Blips[i].fY;
			}
		}
		register float width __asm__("$f25") = r - l;
		width += 100.0f;
		register float height __asm__("$f24") = (b - t + 100.0f) * 1.33333f;
		x = (l + r) * 0.5f;
		y = (t + b) * 0.5f;
		float sx, sy;
		GetScale(0x70001, sx, sy);

		float ratio = width / height;
		int narrow = ratio < 1.0f;
		// Keep the ratio calculation together for SN assembler divide scheduling.
		float screenX = sx; register float screenY __asm__("$f12") = sy; float screenRatio = screenX / screenY; int tall = screenRatio < 1.0f;
		int flip = narrow ^ tall;
		if ((u8)flip) {
			angle = 1.57079637f;
			register float tmp __asm__("$f0") = width;
			width = height;
			height = tmp;
		}
		if (width / height > screenX / screenY)
			zoom = width / screenX;
		else
			zoom = height / screenY;
		zoom >?= zoomSettings[mode].x;
	}
	if (force) {
		players[player].fZoom = zoom;
		players[player].vMapCenter.x = x;
		players[player].vMapCenter.y = y;
		players[player].fMapRot = angle;
	} else {
		if (players[player].fZoom < zoom)
			OrganicDelt(players[player].fZoom, zoom, players[player].fZoomSpeed, 0.5f, 0.5f, 5.0f);
		else if (players[player].fZoom > zoom)
			OrganicDelt(players[player].fZoom, zoom, players[player].fZoomSpeed, 1.5f, 1.5f, 15.0f);
		HudRadar_SlideTo(players[player].vMapCenter.x, x);
		HudRadar_SlideTo(players[player].vMapCenter.y, y);
		float diff = FastSubRots(angle, players[player].fMapRot);
		float delta = 0.0f;
		HudRadar_SlideTo(delta, diff);
		players[player].fMapRot = FastAddRots(players[player].fMapRot, delta);
	}
	GetScale(0x70001, players[player].vScreenCenter.x, players[player].vScreenCenter.y);
	players[player].vScreenCenter.x *= 0.5f;
	players[player].vScreenCenter.y *= 0.5f;
}

extern "C" GAME_SECTION(HudRadar_UpdateImage) void HudRadar_UpdateImage()
{
	int player = GetCurrentCanvas();
	radarPoint_t point;
	HudRadar_ProjectMapPoint(point, radar.rcMap[0], radar.rcMap[1]);
	SetPosition(0x70008, point.x, point.y);
	float x = radar.rcMap[2] / players[player].fZoom;
	float y = radar.rcMap[3] / players[player].fZoom * 1.33333f;
	float rotation = players[player].fMapRot;
	if (mirrored) {
		x = -x;
		rotation = -rotation;
	}
	SetScale(0x70008, x, y);
	SetRotation(0x70008, rotation);
	players[player].iUpdate |= 8;
}

extern "C" GAME_SECTION(HudRadar_UpdateBlips) void HudRadar_UpdateBlips()
{
	radarPlayer_t &player = players[GetCurrentCanvas()];
	int count = 63;
	int types = 0;
	SetVisibility(0x7000e, false);
	while (count > 0 && HudRadar_Blips[count - 1].iType == -1)
		--count;
	for (int i = 0; i < count; ++i) {
		if (HudRadar_Blips[i].iType != -1)
			types |= 1 << HudRadar_Blips[i].iType;
	}
	int slot = 0;
	for (int type = 19; type >= 0; --type) {
		if ((types >> type) & 1) {
			bool target = false;
			for (int j = 0; j < count; ++j) {
				if (HudRadar_Blips[j].iType == type) {
					if (j == player.iTargetBlip)
						target = true;
					else {
						HudRadar_UpdateBlip(j, slot);
						++slot;
					}
				}
			}
			if (target)
				HudRadar_UpdateBlip(player.iTargetBlip, slot++);
		}
	}
	for (; slot < 64; ++slot)
		SetVisibility(0x70010 + slot * 8, false);
}

extern "C" {
	extern float blipScale[] __asm__("D_3D19E8");
	extern u8 *g_NW_GameOptions;
}

extern "C" GAME_SECTION(HudRadar_UpdateBlip) void HudRadar_UpdateBlip(int index, int slot)
{
	int player = GetCurrentCanvas();
	float alpha = HudRadar_Blips[index].iLife / 30.0f;
	float scale = blipScale[GuiMain_GetScreenMode(player)] * (2.0f - alpha);
	LocalHero *hero = GB_GetLocalHeroFromSlot(player);
	radarPoint_t point;
	vec4 work[3];
	radarPoint_t size;
	HudRadar_ProjectMapPoint(point, HudRadar_Blips[index].fX, HudRadar_Blips[index].fY);
	GetScale(0x70001, size.x, size.y);
	float corner = mapEdgeScale[GUI_GetPlayerScreenMode(player)] * 0.5f;
	int clip = HudRadar_ClipPointOctagonal(point, 0.0f, 0.0f, size.x, size.y, corner, blipParams[HudRadar_Blips[index].iType].iFlags & 1);
	if (g_gameType == 1 && HudRadar_Blips[index].iType == 0) {
		LocalHero *local = GB_GetLocalHeroFromSlot(player);
		if (g_NW_GameOptions[0x31] != 1 && GetJuggSafeTeam(local) != HudRadar_Blips[index].iTeam && HudRadar_Blips[index].iTeam != 10) {
			if (g_NW_GameOptions[0x31] == 0)
				clip = 0;
			else if (g_NW_GameOptions[0x31] == 2) {
				s128 zero = WORDS_CONST_X(0);
				// Keep the local position in vf2 so the zero lane can reuse it.
				register s128 localPos __asm__("vf2") = local->pMoby->pos.v;
				s128 d = HudRadar_Blips[index].pMoby->pos.v;
				VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(localPos));
				float rangeSq = 400.0f;
				d = vecSetZ(d, vecFromBitsFree(zero));
				d = vecSum2(vecSquareSelf(d));
				float distanceSq = vecXFloat(vecToGpr(d));
				work[0].v = d;
				if (distanceSq > rangeSq)
					clip = 0;
			}
		}
	}
	if (clip) {
		players[player].vSlots[index] = slot;
		SetVisibility(0x70010 + slot * 8, true);
		u32 color = HudRadar_GetBlipColor(index);
		int icon = blipParams[HudRadar_Blips[index].iType].iIcon;
		u8 flags = blipParams[HudRadar_Blips[index].iType].iFlags;
		if (HudRadar_Blips[index].iType == 0 && HudRadar_Blips[index].pMoby != hero->pMoby) {
			if (g_gameType != 1) {
				flags &= ~8;
				icon = 0x7580;
			} else {
				scale *= 0.75f;
			}
		}
		SetPosition(0x70010 + slot * 8, point.x + players[player].fL, point.y + players[player].fT);
		SetScale(0x70010 + slot * 8, scale, scale * 1.33333f);
		SetAlpha(0x70010 + slot * 8, alpha);
		SetColor(0x70010 + slot * 8, color);
		SetTexture2(0x70010 + slot * 8, icon);
		if (flags & 8) {
			float angle = HudRadar_Blips[index].fRot;
			if (mirrored)
				angle = -FastSubRots(players[player].fMapRot, angle);
			else
				angle = FastAddRots(players[player].fMapRot, angle);
			SetRotation(0x70010 + slot * 8, angle);
		} else {
			SetRotation(0x70010 + slot * 8, 0.0f);
		}
		if (index == players[player].iTargetBlip && gameMode != 4) {
			u32 pulse = GuiMain_UpdatePulse(players[player].fPulse, 0.07f, color, 0x80ffffff);
			SetColor(0x70010 + slot * 8, pulse);
			if (clip == 1) {
				vec4 direction;
				vec4 *dst = &direction;
				float x = point.x - players[player].vScreenCenter.x;
				float y = point.y - players[player].vScreenCenter.y;
				s128 xy;
				// Like floatsJoinXy, with X loaded before Y for this marker.
				int xBits, yBits;
				MMI_OP("pextlw %2, %4, %3" : "=r"(xBits), "=r"(yBits), "=r"(xy) : "r"(x), "r"(y));
				s128 v = wordsClearHighFree(xy);
				register s128 d __asm__("vf2") = vecSquareNew(v);
				vecStore(direction.v, v);
				d = vecSum2(d);

				int bits = vecBits(d);
				work[1].v = d;
				qInvSqrt(d);
				if (bits) {
					qWait();
					dst->v = qScale2(dst->v);
				} else {
					v = vecZero2();
					work[2].v = v;
					direction.v = v;
				}
				s128 raw = vecLoadGprFree(direction.v);
				float rot = FastSubRots(-FastArcTan(vecXFloat(raw), vecYFloat(raw)), 1.57079637f);
				s128 factor = WORDS_CONST_FLOAT_X(0.03f);
				s128 scaled = direction.v;
				s128 unit = vecFromBitsFree(factor);
				direction.v = vecScale3Free(scaled, unit);
				SetVisibility(0x7000e, true);
				SetRotation(0x7000e, rot);
				raw = direction.v;
				float dx = vecXFloat(raw);
				float dy = vecYFloat(raw);
				float xx = point.x + players[player].fL;
				float yy = point.y + players[player].fT;
				SetPosition(0x7000e, xx + dx, yy + dy);
			}
		}
	} else {
		players[player].vSlots[index] = -1;
		SetVisibility(0x70010 + slot * 8, false);
	}
}

extern "C" GAME_SECTION(HudRadar_ValidObjective) bool HudRadar_ValidObjective(int index)
{
	if (HudRadar_Blips[index].iType == -1 || !(blipParams[HudRadar_Blips[index].iType].iFlags & 0x10))
		return false;
	if (g_gameType == 1) {
		int mode = g_NW_GameSettings[0x1a9];
		LocalHero *hero = GB_GetLocalHeroFromSlot(GetCurrentCanvas());
		if (mode == 1) {
			if (hero->flagMoby) {
				register u8 valid __asm__("$2") = HudRadar_Blips[index].iTeam == GetJuggSafeTeam(hero) && HudRadar_Blips[index].iType == 19;
				return valid;
			}
			register u8 valid __asm__("$2") = HudRadar_Blips[index].iTeam != GetJuggSafeTeam(hero) && HudRadar_Blips[index].iType == 2;
			return valid;
		}
	}
	return true;
}

// HudRadar_UpdateNearest loads X before Y, unlike FLOATS_LOAD_PAIR.
static inline s128 radarLoadCenter(const float &x, const float &y)
{
	s128 pair;
	int lo, hi;
	__asm__("lw %1, %3\n\tlw %2, %4\n\tpextlw %0, %2, %1"
		: "=r"(pair), "=&r"(lo), "=&r"(hi) : "m"(x), "m#X"(y));
	return pair;
}

static inline float radarMagnitudeSquared(s128 vector)
{
	s128 work[1];
	s128 square = vecSquareFree(vector);
	s128 sum = vecSum3SelfFree(square, vecOneFree());
	work[0] = sum;
	return vecXFloatVu(work[0]);
}

extern "C" GAME_SECTION(HudRadar_UpdateNearest) void HudRadar_UpdateNearest()
{
	float best = 1.0e10f;
	radarPlayer_t *data = &players[GetCurrentCanvas()];
	data->iTargetBlip = -1;
	s128 xy = radarLoadCenter(data->vMapCenter.x, data->vMapCenter.y);
	s128 center = wordsJoinXyZwOrZero(xy, 0);
	for (int i = 0; i < 64; ++i) {
		if (HudRadar_ValidObjective(i)) {
			s128 delta = vecSub3Free(HudRadar_Blips[i].pMoby->pos.v, center);
			float distance = radarMagnitudeSquared(delta);
			if (distance < best) {
				data->iTargetBlip = i;
				best = distance;
			}
		}
	}
}

extern "C" GAME_SECTION(HudRadar_UpdateTransition) void HudRadar_UpdateTransition()
{
	int player = GetCurrentCanvas();
	SetFrame(&HudRadar_Screen, 2.0f * players[player].fOpenLerp, -1);
	GetBoundingRectangle(Element(&HudRadar_Screen, 1), players[player].fL, players[player].fT,
		players[player].fR, players[player].fB);
	SetRectLTRB(0x70001, players[player].fL, players[player].fT, players[player].fR, players[player].fB);
	SetPosition(0x70003, 0.0f, 0.0f);
	SetPosition(0x70004, players[player].fR - players[player].fL, 0.0f);
	SetPosition(0x70005, 0.0f, players[player].fB - players[player].fT);
	SetPosition(0x70006, players[player].fR - players[player].fL, players[player].fB - players[player].fT);
	SetAlpha(0x70008, Lerp___dupe2(0.85f, 0.375f, players[player].fOpenLerp));
}

extern "C" GAME_SECTION(HudRadar_CreateWidgets) void HudRadar_CreateWidgets()
{
	int player = GetCurrentCanvas();
	int mode = GUI_GetPlayerScreenMode(player);
	CreateFrameContainer(0x70000);
	CreateFrameContainer(0x70001);
	SetFrameContainerClipping(0x70001, true);
	SetFrameContainerControlFlags(0x70001, 8, true);
	CreateFrameContainer(0x70002);
	SetFrameContainerControlFlags(0x70002, 2, true);
	Create_WidgetRectangle_(0x70003);
	SetScale(0x70003, mapEdgeScale[mode], 0.25f);
	SetRotation(0x70003, -0.785398f);
	AddFrameToContainer(0x70002, 0x70003);
	Create_WidgetRectangle_(0x70004);
	SetScale(0x70004, mapEdgeScale[mode], 0.25f);
	SetRotation(0x70004, 0.785398f);
	AddFrameToContainer(0x70002, 0x70004);
	Create_WidgetRectangle_(0x70005);
	SetScale(0x70005, mapEdgeScale[mode], 0.25f);
	SetRotation(0x70005, 0.785398f);
	AddFrameToContainer(0x70002, 0x70005);
	Create_WidgetRectangle_(0x70006);
	SetScale(0x70006, mapEdgeScale[mode], 0.25f);
	SetRotation(0x70006, -0.785398f);
	AddFrameToContainer(0x70002, 0x70006);
	AddFrameToContainer(0x70001, 0x70002);
	Create_WidgetRectangle_(0x70008);
	SetColor(0x70008, 0x80808080);
	SetTexture2(0x70008, 1);
	SetRectangleDataSource(0x70008, GetPreLoadedImageBufferSource(0));
	AddFrameToContainer(0x70001, 0x70008);
	AddFrameToContainer(0x70000, 0x70001);

	switch (mode) {
	case 0:
	case 2:
		Create___dupe3(&HudRadar_Screen, 3, -1);
		break;
	case 1:
	case 3:
		Create___dupe3(&HudRadar_Screen, 4, -1);
		break;
	case 4:
		Create___dupe3(&HudRadar_Screen, 5, -1);
		break;
	}
	u32 color = GuiMain_GetPlayerColor(player, 0);
	SetColor(Element(&HudRadar_Screen, 3), color);
	SetColor(Element(&HudRadar_Screen, 2), ((int)((color >> 24) * 0.1f) << 24) | (color & 0xffffff));
	AddFrameToContainer(0x70000, HudRadar_Screen);
	SetVisibility(Element(&HudRadar_Screen, 2), false);
	CreateFrameContainer(0x7000f);
	Create_WidgetRectangle_(0x7000e);
	SetScale(0x7000e, 0.04f, 0.0533332f);
	SetColor(0x7000e, 0x80d0d0d0);
	SetTexture2(0x7000e, 0x757b);
	AddFrameToContainer(0x7000f, 0x7000e);
	for (int i = 0; i < 64; ++i) {
		Create_WidgetRectangle_(0x70010 + i * 8);
		AddFrameToContainer(0x7000f, 0x70010 + i * 8);
	}
	AddFrameToContainer(0x70000, 0x7000f);
	Create_WidgetRectangle_(0x70009);
	SetVisibility(0x70009, false);
	SetScale(0x70009, 0.08f, 0.1066664f);
	SetTexture2(0x70009, 0x75bd);
	AddFrameToContainer(0x70000, 0x70009);
	Create_WidgetRectangle_(0x7000a);
	SetVisibility(0x7000a, false);
	SetScale(0x7000a, 0.08f, 0.1066664f);
	SetTexture2(0x7000a, 0x75be);
	AddFrameToContainer(0x70000, 0x7000a);
	Create_WidgetTextArea_(0x7000b);
	SetPosition(0x7000b, objectiveOffsets[mode].x, objectiveOffsets[mode].y);
	SetTextScale(0x7000b, objectiveScale[mode]);
	SetScale(0x7000b, promptWidths[mode], 1.0f);
	SetColor(0x7000b, 0x80d0d0d0);
	SetDropShadow(0x7000b, true);
	SetWidgetTextAreaAlignment(0x7000b, 1, 1);
	SetVisibility(0x7000b, false);
	AddFrameToContainer(0x70000, 0x7000b);
	Create_WidgetTextArea_(0x7000c);
	SetPosition(0x7000c, promptOffsets[mode].x, promptOffsets[mode].y);
	SetTextScale(0x7000c, promptScale[mode]);
	SetScale(0x7000c, promptWidths[mode], 1.0f);
	SetColor(0x7000c, 0x80d0d0d0);
	SetDropShadow(0x7000c, true);
	SetWidgetTextAreaAlignment(0x7000c, 1, 1);
	SetVisibility(0x7000c, false);
	AddFrameToContainer(0x70000, 0x7000c);
	Create_WidgetText_(0x70011);
	SetPosition(0x70011, labelOffsets[mode].x, labelOffsets[mode].y);
	SetScale(0x70011, objectiveScale[mode], objectiveScale[mode]);
	SetColor(0x70011, 0x80d0d0d0);
	SetDropShadow(0x70011, true);
	SetAlpha(0x70011, 0.0f);
	SetAlignmentFlags(0x70011, 3, 3);
	AddFrameToContainer(0x70000, 0x70011);
	SetCanvasLayer(7, 0x70000);
}

extern "C" GAME_SECTION(HudRadar_ClearWidgets) void HudRadar_ClearWidgets()
{
	ClearCanvasLayer(7);
}

extern "C" GAME_SECTION(HudRadar_Init) void HudRadar_Init()
{
	FastMemSet(&radar, 0, sizeof(radar));
	FastMemSet(players, 0, sizeof(players));
	for (int i = 0; i < 64; ++i) {
		HudRadar_Blips[i].iType = -1;
		HudRadar_Blips[i].pMoby = 0;
	}
	for (int i = 0; i < *gNumLocalHeroes; ++i)
		players[i].iSelectType = -1;
	SetDataParams(&GetPreLoadedImageBufferSource(0), 0, 0);
	FastMemSet(GetMultiplayerMap(), 0, 0x20);
}

extern "C" GAME_SECTION(HudRadar_Show) void HudRadar_Show()
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(4);
	ResetState(GetHudRadarState());
	StartThread___dupe3(GetHudRadarState());
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudRadar_Hide) void HudRadar_Hide()
{
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(4);
	ExitState(GetHudRadarState());
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudRadar_Show___dupe2) void HudRadar_Show___dupe2(int player)
{
	if (!radar.iShown)
		HudRadar_Show();
	radar.iShown |= 1 << player;
	int previous = GetCurrentCanvas();
	SetCurrentCanvas___dupe2(player);
	ResetState(GetRadarHudState(player));
	StartThread___dupe3(GetRadarHudState(player));
	SetCurrentCanvas___dupe2(previous);
}

extern "C" GAME_SECTION(HudRadar_Hide___dupe2) void HudRadar_Hide___dupe2(int player)
{
	radar.iShown &= ~(1 << player);
	if (!radar.iShown)
		HudRadar_Hide();
	players[player].hsState.state = 1;
}

extern "C" GAME_SECTION(HudRadar_SetMap) void HudRadar_SetMap(int level, int chunk)
{
	level %= 20;
	int map;
	if (level == 5 && chunk == 1)
		map = 9;
	else if (level == 1 && !g_gameType && g_gameRules == 1)
		map = 12;
	else if ((level == 14) & (chunk == 1))
		map = 3;
	else
		map = level;
	if (map == radar.iMap)
		return;
	int index = (map - 1) % 20;
	radar.iMap = map;
	if (map > 0 && radarWad.hud.radar_maps[index].length * 2048 <= 0x20800) {
		if (g_gameType != 1) {
			Fs::Sync(1);
			Fs::Load(0, (u32)GetMultiplayerMap(), radarWad.hud.radar_maps[index].offset + radarWad.hud.sector,
				radarWad.hud.radar_maps[index].length, 0, 0, 0);
		} else {
			Fs::Sync(1);
			Fs::Load(0, (u32)GetMultiplayerMap(), radarWad.hud.mp_maps[index].offset + radarWad.hud.sector,
				radarWad.hud.mp_maps[index].length, 0, 0, 0);
		}
		__builtin_memcpy(radar.rcMap, HudRadar_MapRects[index], sizeof(radar.rcMap));
		SetDataParams(&GetPreLoadedImageBufferSource(0), GetMultiplayerMap(), 0);
	} else {
		SetDataParams(&GetPreLoadedImageBufferSource(0), 0, 0);
		__builtin_memcpy(radar.rcMap, HudRadar_MapRects[0], sizeof(radar.rcMap));
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004AD688,
	"\taddu $2, $2, $5\n"
	"\tnop\n");
