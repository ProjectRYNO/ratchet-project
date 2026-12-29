// GAME_EXTRA_FLAGS: -G16 -mvu0-use-vf0-vf5
/* retail freeze was built with -G16 and VU0 allocation limited to vf0-vf5 (matching retail flags); DrawDialogText needs both to match */
#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "camera.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"
#include "fonts.h"
#include "gameglobals.h"
#include "pad.h"
#include "memcard.h"
#include "mobyutil.h"

int lastFreezeDialogType __asm__("D_21ED20") GAME_GP_DATA = 0;
int GetLastFreezeDialogType() __asm__("GetLastFreezeDialogType");

struct freeze_t { // 0xb0
	/* 0x00 */ vec4 oldCamPos;
	/* 0x10 */ vec4f oldCamRot;
	/* 0x20 */ vec4 interpCamPos;
	/* 0x30 */ vec4f interpCamRot;
	/* 0x40 */ int mode;
	/* 0x44 */ int countdown;
	/* 0x48 */ char *query;
	/* 0x4c */ char *ans1;
	/* 0x50 */ char *ans2;
	/* 0x54 */ int restorePage;
	/* 0x58 */ int state;
	/* 0x5c */ int updTimers[4];
	/* 0x6c */ float updFloats[4];
	/* 0x7c */ short nodraw;
	/* 0x7e */ short noOverlay;
	/* 0x80 */ int data0;
	/* 0x84 */ short userResponse;
	/* 0x88 */ int freezeDrawMode;
	/* 0x8c */ int dialogConfirmAction;
	/* 0x90 */ int dialogCancelAction;
	/* 0x94 */ int occlusionMode;
	/* 0x98 */ int messageId;
	/* 0x9c */ int messageType;
	/* 0xa0 */ void (*messageCallBack)(void *);
};
extern freeze_t Freeze __asm__("Freeze");
extern "C" {
	int snd_ContinueAllSoundsInGroup(int);
	int snd_FlushSoundCommands();
}
struct PAD;
void Freeze_ClearLastUserResponse() __asm__("Freeze_ClearLastUserResponse");
void Freeze_SetFreezeOcclusion(int) __asm__("Freeze_SetFreezeOcclusion");
void VU1_syncChain(int) __asm__("VU1_syncChain");
void SetVideoMode() __asm__("SetVideoMode");
void SetupFS_AA_buffer(int, int, int, int, int, int) __asm__("SetupFS_AA_buffer");
void PostEffects_Init() __asm__("PostEffects_Init");
void UpdateProgressiveScan() __asm__("UpdateProgressiveScan");
struct CameraTrainingInterface {
	/* 0x00 */ void (*func0)();
	/* 0x04 */ void (*func)();
};
bool IsThisGameModePending(int) __asm__("IsThisGameModePending");
void music_Unpause() __asm__("music_Unpause");
void InitPadRing(PAD *) __asm__("InitPadRing");
CameraTrainingInterface *MobyGetInterface(int, int, int) __asm__("MobyGetInterface___dupe2");
void mode_freezeUnInit() __asm__("mode_freezeUnInit");
extern int gameMode __asm__("gameMode");
extern int pendingGameMode __asm__("pendingGameMode");
void mode_requestChange(int, int, int, int, char *) __asm__("mode_requestChange");
void Freeze_MessageCallback(void *) __asm__("Freeze_MessageCallback");
void Freeze_DisplayMessage(int, int, void (*)(void *)) __asm__("Freeze_DisplayMessage");
void Freeze_KillMessage() __asm__("Freeze_KillMessage");
void GuiSupport_AbortDialog(int) __asm__("GuiSupport_AbortDialog");
void mode_pop(int, int) __asm__("mode_pop");


/* unknown-size declarations: these settings bytes are not small data (split lui/load) */
extern int memcardAutosave[] __asm__("D_171B2C");
extern unsigned char settingsAspect[] __asm__("D_171DF5");
extern "C" void snd_PauseAllSoundsInGroup(int);
int mode_peek() __asm__("mode_peek");
void music_Pause(int) __asm__("music_Pause");
void sound_CorePlay(int, int, int) __asm__("sound_CorePlay");
char *msg_string(int) __asm__("msg_string");
void Dialog_Start(int, char *, void *, int, float, int, int, int) __asm__("FUN_0049e790");
void mode_freezeInit(int, int) __asm__("mode_freezeInit");

GAME_SECTION(GetLastFreezeDialogType) int GetLastFreezeDialogType()
{
	return lastFreezeDialogType;
}

GAME_SECTION(UpdateProgressiveScan) void UpdateProgressiveScan()
{
	VU1_syncChain(1);
	SetVideoMode();
	if (progressiveScan != 0) {
		SetupFS_AA_buffer(0x200, 0x1a0, 0x280, 0x1c0, 0, 0);
	} else {
		SetupFS_AA_buffer(0x200, 0x1a0, 0x200, 0x1c0, 0, 0);
	}
	PostEffects_Init();
}

JUNK_ASM(func_00459960,
	"\tsb $7, -0x4000($28)\n"
	"\tnop\n"
	"\tlw $2, 0x40($3)\n"
	"\tnop\n"
	"\tlw $2, 0x88($3)\n"
	"\tnop\n");

GAME_SECTION(mode_freezeUnInit) void mode_freezeUnInit()
{
	CameraTrainingInterface *pInterface;
	if (!IsThisGameModePending(3)) {
		snd_ContinueAllSoundsInGroup(1);
		music_Unpause();
		snd_FlushSoundCommands();
	}
	InitPadRing(0);
	pInterface = MobyGetInterface(0x2120, 0, 0xc);
	if (pInterface && pInterface->func) {
		pInterface->func();
	}
}

GAME_SECTION(Freeze_SetFreezeOcclusion) void Freeze_SetFreezeOcclusion(int occlusion)
{
	Freeze.occlusionMode = occlusion;
}

GAME_SECTION(mode_freezeInit) void mode_freezeInit(int dialog, int restorePage)
{
	CameraTrainingInterface *pInterface;
	int i;
	float forcedHeight;
	if (dialog == 0) dialog = Freeze.mode;
	lastFreezeDialogType = dialog;
	if (dialog == 5) Freeze.data0 = memcardAutosave[0];
	else Freeze.data0 = 0;
	Freeze.restorePage = restorePage;
	Freeze.noOverlay = dialog == 0xb;
	Freeze.mode = dialog;
	Freeze.nodraw = 0;
	Freeze.state = 0;
	Freeze.freezeDrawMode = (mode_peek() == 3 || mode_peek() == 0x10) ? 0 : 1;
	if (gameMode != 3) {
		snd_PauseAllSoundsInGroup(1);
		if (dialog != 0xb) music_Pause(0);
	}
	for (i = 0; i < 4; i++) {
		Freeze.updTimers[i] = 0;
		Freeze.updFloats[i] = 0;
	}
	pInterface = MobyGetInterface(0x2120, 0, 0xc);
	if (pInterface && pInterface->func0) pInterface->func0();
	if (dialog == 9) {
		sound_CorePlay(0x12, 0, 0);
	} else if (dialog == 0x10) {
		Dialog_Start(4, msg_string(Freeze.messageId), (void *)Freeze.messageCallBack, Freeze.messageType, -1.0f, 0, 0, 0);
	} else if (dialog == 2) {
		forcedHeight = 0.35f;
		if (settingsAspect[0] == 4) forcedHeight = 0.4f;
		Dialog_Start(4, msg_string(0x3464), 0, 1, forcedHeight, 0, 0, 0);
	}
}

void DrawScreenOverlay(int r, int g, int b, int a) __asm__("DrawScreenOverlay");
void SetupGifPaging(int) __asm__("SetupGifPaging");
void VU1_addGSregister(unsigned int, u64, int) __asm__("VU1_addGSregister");
char *msg_string_mtap(int) __asm__("msg_string_mtap");
void FontSet(int) __asm__("FontSet");
void Boot_ResetTimeOutCounter() __asm__("Boot_ResetTimeOutCounter");
void DrawTextShadow(int, int, int, int, int, int) __asm__("DrawTextShadow");
int FastTweenColor(int, int, float) __asm__("FastTweenColor");
int FontPrintCenter(int, int, unsigned long, char *, int) __asm__("FontPrintCenter");
void SetFontWindow(FontWindow *window, int win_top, int win_bot, int win_left, int win_right, int text_x, int text_y, int line_spacing, int flags) __asm__("SetFontWindow");
void Gui_DrawDecoratedWindow(FontWindow &, int, char *, int, bool, int, bool, char *, char *, int) __asm__("Gui_DrawDecoratedWindow");
void DoGifPaging() __asm__("DoGifPaging");
int MCSTATE_GetState() __asm__("MCSTATE_GetState");
extern "C" char *strncpy(char *, const char *, unsigned int);
extern "C" void *memset(void *, int, unsigned int);
extern "C" int sprintf(char *, const char *, ...);
extern int screenMode __asm__("screenMode");
extern SCRN Scrn __asm__("Scrn");
extern int g_gameType __asm__("g_gameType");
extern unsigned char InFrontEnd __asm__("InFrontEnd");
extern unsigned char InEndgame __asm__("InEndgame");
extern unsigned char MCSTATE_lastOpLoad __asm__("MCSTATE_lastOpLoad");
extern unsigned char mp_memcard_control_deleting_profile __asm__("mp_memcard_control_deleting_profile");
/* the progress box's own two prompts and message text (0 for the defaults) and its flag */
char *freezeFirstPrompt __asm__("D_21ED10") GAME_GP_DATA = 0;
char *freezeSecondPrompt __asm__("D_21ED14") GAME_GP_DATA = 0;
char *freezeMessageText __asm__("D_21ED18") GAME_GP_DATA = 0;
unsigned char freezeNoAnswers __asm__("D_21ED1C") GAME_GP_DATA = 0;
/* the save progress fraction and its mode, kept behind WPN_UpdateCountDown */
extern int freezeProgressMode __asm__("D_221E9C");
extern float freezeProgress __asm__("D_221EA0");
/* the function's string literals: "", "%s%c%c%s" and "%s %s %d %s" */
extern char freezeEmptyText[] __asm__("D_21ED40");
extern char freezeTwoLineFormat[] __asm__("D_21ED48");
extern char freezeCountdownFormat[] __asm__("D_21ED58");
void DrawDialogText() __asm__("DrawDialogText");

GAME_SECTION(DrawDialogText) void DrawDialogText()
{
	char text_buffer[0x200];
	FontWindow box;
	FontWindow message_box;
	FontWindow choice_box;
	char progress_text[0x100];
	FontWindow *box_ptr;

	if (Freeze.noOverlay == 0 && screenMode == 0) {
		DrawScreenOverlay(0, 0, 0, 0x30);
	}
	if (Freeze.nodraw != 0) {
		return;
	}
	SetupGifPaging(0);
	VU1_addGSregister(0x42, 0x8000000044UL, 0);
	VU1_addGSregister(0x47, 0x5360b, 0);
	switch (Freeze.mode) {
	case 4: {
		unsigned char *s = (unsigned char *)0x70000000;
		unsigned char *p;
		int id;
		char *prompt;
		if (Freeze.updTimers[0] <= 0) break;
		strncpy((char *)s, msg_string_mtap(0x194), 0x400);
		p = s;
		while (*p >= 2) p++;
		while (*p == 1) { *p = 0; p++; }
		id = Freeze.countdown ? 0 : 0x2f12;
		memset(&message_box, 0, 0x1c);
		message_box.win_bot = Scrn.size_y;
		message_box.win_left = 0x4c;
		message_box.win_right = 0x1b4;
		message_box.text_x = 0x100;
		message_box.text_y = 0x68;
		message_box.line_spacing = 0x10;
		message_box.flags = 1;
		box = message_box;
		prompt = id ? msg_string_mtap(id) : 0;
		FontSet(0);
		Gui_DrawDecoratedWindow(box, 0x80d6cbbe, (char *)p, 1, 1, -1, 0, prompt, 0, 0);
		break;
	}
	case 5: {
		char *t;
		int id;
		char *prompt;
		if (Freeze.updTimers[0] <= 0) break;
		t = msg_string_mtap(Freeze.data0 ? 0x1b3 : 0x1b2);
		id = Freeze.countdown ? 0 : 0x2f12;
		memset(&choice_box, 0, 0x1c);
		choice_box.win_bot = Scrn.size_y;
		choice_box.win_left = 0x4c;
		choice_box.win_right = 0x1b4;
		choice_box.text_x = 0x100;
		choice_box.text_y = 0x68;
		choice_box.line_spacing = 0x10;
		choice_box.flags = 1;
		box = choice_box;
		prompt = id ? msg_string_mtap(id) : 0;
		FontSet(0);
		Gui_DrawDecoratedWindow(box, 0x80d6cbbe, t, 1, 1, -1, 0, prompt, 0, 0);
		break;
	}
	case 1: {
		int ok, prompt_id, second_prompt_id;
		char *text;
		char *first_prompt;
		char *second_prompt;
		ok = 1;
		if (Freeze.updTimers[0] <= 0) break;
		prompt_id = 0;
		second_prompt_id = 0;
		text = freezeEmptyText;
		Boot_ResetTimeOutCounter();
		switch (MCSTATE_GetState()) {
		case 8:
			prompt_id = 0x8e3;
			second_prompt_id = 0x8df;
			text = msg_string_mtap(0x1a3);
			break;
		case 14:
			if (MCSTATE_lastOpLoad) {
				if (g_gameType == 0) {
					text = msg_string_mtap(0x195);
				}
				prompt_id = g_gameType == 1 ? 0x11e8 : 0x197;
				break;
			}
		case 15:
			prompt_id = 0x8e3;
			second_prompt_id = 0x8df;
			text = msg_string_mtap(0x19f);
			break;
		case 31:
			prompt_id = 0x8e3;
			second_prompt_id = 0x8df;
			if (g_gameType == 1) {
				text = msg_string_mtap(0x11e9);
			} else {
				text = msg_string_mtap(0x1a8);
			}
			break;
		case 12:
			text = msg_string_mtap(0x1af);
			break;
		case 9: case 10:
			text = msg_string_mtap(0x1ad);
			break;
		case 16: case 17:
			text = msg_string_mtap(0x1ae);
			break;
		case 25: case 29:
			if (g_gameType == 0) {
				text = msg_string_mtap(0x1ab);
			}
			if (mp_memcard_control_deleting_profile) {
				text = msg_string(0x1ebb);
			} else {
				text = msg_string_mtap(0x1ab);
			}
			break;
		case 23: case 30:
			text = msg_string_mtap(0x1ac);
			break;
		case 19:
			prompt_id = 0x2f12;
			text = msg_string_mtap(0x1b0);
			break;
		case 20:
			prompt_id = 0x2f12;
			text = msg_string_mtap(0x1b2);
			break;
		case 3:
			text = msg_string_mtap(0x194);
			prompt_id = Freeze.countdown ? 0 : 0x2f12;
			break;
		case 21:
			if (MCSTATE_lastOpLoad) {
				text = msg_string_mtap(0x195);
				prompt_id = 0x11e8;
				if (g_gameType == 0) prompt_id = 0x197;
				break;
			}
			if (InFrontEnd) {
				char *fmt = freezeTwoLineFormat;
				text = msg_string_mtap(0x198);
				prompt_id = 0x8e2;
				second_prompt_id = 0x8df;
				sprintf(text_buffer, fmt, text, 1, 1, msg_string_mtap(0x19a));
				text = text_buffer;
				break;
			} else if (g_gameType == 0) {
				char *fmt = freezeTwoLineFormat;
				text = msg_string_mtap(0x198);
				prompt_id = 0x8e2;
				sprintf(text_buffer, fmt, text, 1, 1, msg_string_mtap(0x19a));
				text = text_buffer;
				break;
			} else {
				text = msg_string_mtap(0x198);
				prompt_id = 0x11e8;
				break;
			}
		case 24:
			if (g_gameType == 0) {
				text = msg_string_mtap(0x1b3);
			} else if (mp_memcard_control_deleting_profile) {
				text = msg_string_mtap(0x2ee4);
			} else {
				text = msg_string_mtap(0x1b2);
			}
			prompt_id = 0x2f12;
			break;
		case 22:
			prompt_id = 0x2f12;
			text = msg_string_mtap(0x1b1);
			break;
		case 27: {
			char *fmt = freezeTwoLineFormat;
			text = msg_string_mtap(0x1a1);
			prompt_id = 0x8e2;
			second_prompt_id = 0x8df;
			sprintf(text_buffer, fmt, text, 1, 1, msg_string_mtap(0x11e8));
			text = text_buffer;
			break;
		}
		case 26:
			prompt_id = 0x8e2;
			second_prompt_id = 0x8df;
			text = msg_string_mtap(0x1a5);
			break;
		case 4: case 5: case 6:
			if (InFrontEnd && !MCSTATE_lastOpLoad) {
				prompt_id = 0x8e2;
				second_prompt_id = 0x8df;
				text = msg_string_mtap(0x19b);
				break;
			}
			if (InEndgame) {
				prompt_id = 0x8e2;
				text = msg_string_mtap(0x19b);
				break;
			}
			if (MCSTATE_lastOpLoad) {
				text = msg_string_mtap(0x195);
				prompt_id = 0x11e8;
				if (g_gameType == 0) prompt_id = 0x197;
				break;
			}
			prompt_id = 0x197;
			text = msg_string_mtap(0x19d);
			if (g_gameType) {
				prompt_id = 0x254;
				second_prompt_id = 0x194a;
			}
			break;
		case 7:
			text = msg_string_mtap(0x195);
			prompt_id = 0x11e8;
			if (g_gameType == 0) prompt_id = 0x197;
			break;
		default:
			ok = 0;
			break;
		}
		if (!ok) break;
		memset(&message_box, 0, 0x1c);
		message_box.win_bot = Scrn.size_y;
		message_box.win_left = 0x4c;
		message_box.win_right = 0x1b4;
		message_box.text_x = 0x100;
		message_box.text_y = 0x68;
		message_box.line_spacing = 0x10;
		message_box.flags = 1;
		box = message_box;
		first_prompt = prompt_id ? msg_string_mtap(prompt_id) : 0;
		second_prompt = second_prompt_id ? msg_string_mtap(second_prompt_id) : 0;
		FontSet(0);
		Gui_DrawDecoratedWindow(box, 0x80d6cbbe, text, 1, 1, -1, 0, first_prompt, second_prompt, 0);
		break;
	}
	case 3: {
		float t;
		int col;
		int color;
		t = 1.0f - (float)Freeze.countdown / 30.0f;
		DrawTextShadow(0x64, 0x12c, 0x60, 0x1a0, (int)(t * 80.0f), 0x40404);
		color = FastTweenColor(0x20ffff, 0x8020ffff, t);
		switch (Freeze.state) {
		case 0:
		case 1:
			col = color;
			FontPrintCenter(0xca, 0x118, col, msg_string_mtap(0x8e2), -1);
			FontPrintCenter(0x135, 0x118, col, msg_string_mtap(0x8df), -1);
			break;
		case 2:
			col = color;
			FontPrintCenter(0xca, 0x118, col, msg_string_mtap(0x8e2), -1);
			FontPrintCenter(0x135, 0x118, col, msg_string_mtap(0x8df), -1);
			break;
		case 3:
			col = color;
			FontPrintCenter(0x100, 0x118, col, msg_string_mtap(0x2f12), -1);
			break;
		}
		break;
	}
	case 8: {
		int v;
		FontWindow *screen_box;
		char *a, *b, *c;
		{ float z0 = 0.0f, z1 = 0.0f; v = (int)(freezeProgress * 100.0f + 0.5f + (freezeProgressMode == 1 ? z0 : z1)); }
		screen_box = &box;
		SetFontWindow(screen_box, 0xf0, 0x1e0, 0x4c, 0x1b4, 0x100, v, 0x10, 3);
		if ((a = freezeFirstPrompt) == 0) a = msg_string_mtap(0x8e2);
		if ((b = freezeSecondPrompt) == 0) b = msg_string_mtap(0x8df);
		if ((c = freezeMessageText) == 0) c = msg_string_mtap(0x17c);
		FontSet(0);
		Gui_DrawDecoratedWindow(*screen_box, 0x80f0f0f0, c, 1, 1, -1, 0, a, b, freezeNoAnswers);
		break;
	}
	case 9: {
		int v;
		char *a, *c;
		{ float z0 = 0.0f, z1 = 0.0f; v = (int)(freezeProgress * 100.0f + 0.5f + (freezeProgressMode == 1 ? z0 : z1)); }
		box_ptr = &box;
		SetFontWindow(box_ptr, 0xf0, 0x1e0, 0x4c, 0x1b4, 0x100, v, 0x10, 3);
		if ((a = freezeFirstPrompt) == 0) a = msg_string_mtap(0x8e2);
		if ((c = freezeMessageText) == 0) c = msg_string_mtap(0x17c);
		FontSet(0);
		Gui_DrawDecoratedWindow(*box_ptr, 0x80f0f0f0, c, 1, 1, -1, 0, a, 0, freezeNoAnswers);
		break;
	}
	case 10: {
		int v;
		char *left, *right;
		{ float z0 = 0.0f, z1 = 0.0f; v = (int)(freezeProgress * 100.0f + 0.5f + (freezeProgressMode == 1 ? z0 : z1)); }
		SetFontWindow(&box, 0xf0, 0x1e0, 0x4c, 0x1b4, 0x100, v, 0x10, 3);
		switch (Freeze.state) {
		case 0:
			break;
		case 1: {
			left = msg_string_mtap(0x2f12);
			right = msg_string_mtap(0x8c1);
			sprintf(progress_text, msg_string_mtap(0x50a), 0xf);
			FontSet(0);
			Gui_DrawDecoratedWindow(box, 0x80d6cbbe, progress_text, 1, 1, -1, 0, left, right, 0);
			break;
		}
		case 2:
			break;
		case 3: {
			char *t1, *first_prompt, *second_prompt;
			char *fmt = freezeCountdownFormat;
			char *text = progress_text;
			Freeze.updTimers[1] = Freeze.updTimers[0] / 60 + 1;
			t1 = msg_string_mtap(0x511);
			first_prompt = msg_string_mtap(0x512);
			second_prompt = msg_string_mtap(0x513);
			sprintf(text, fmt, t1, first_prompt, Freeze.updTimers[1], second_prompt);
			left = msg_string_mtap(0x8e3);
			right = msg_string_mtap(0x8df);
			FontSet(0);
			Gui_DrawDecoratedWindow(box, 0x80d6cbbe, text, 1, 1, -1, 0, left, right, 0);
			break;
		}
		}
		break;
	}
	case 2: case 6: case 7:
		break;
	}
	DoGifPaging();
}

void Freeze_SphereMap_OrientDown(float &speed, int snap) __asm__("Freeze_SphereMap_OrientDown");
void Freeze_SphereMap_Spin(float *input) __asm__("Freeze_SphereMap_Spin");
void Freeze_SphereMap_Strafe(vec4 *pDelta) __asm__("Freeze_SphereMap_Strafe");
extern vec4 SphericalCenter __asm__("SphericalCenter");
int SPHERE_MAP_HEIGHT __asm__("SPHERE_MAP_HEIGHT") GAME_GP_DATA = 0;
void sound_Update() __asm__("sound_Update");
int GuiSupport_DialogIgnoringInput(int) __asm__("GuiSupport_DialogIgnoringInput");
int SetCurrentCanvas(int) __asm__("SetCurrentCanvas___dupe2");
void Ige_Update() __asm__("Ige_Update");
void Ige_UpdateCanvas(int) __asm__("Ige_UpdateCanvas");
void RestartGame() __asm__("RestartGame");
void FadeToBlack(int, unsigned int) __asm__("FadeToBlack");
void MCSTATE_SetResponse(int) __asm__("MCSTATE_SetResponse");
bool InBootUpTopPage() __asm__("InBootUpTopPage");
void MCSTATE_ClearCommand(int) __asm__("MCSTATE_ClearCommand");
int MCSTATE_CommandIsSet(int) __asm__("MCSTATE_CommandIsSet");
void MCSTATE_TransToState(int) __asm__("MCSTATE_TransToState");
void memcard_ResetGame() __asm__("memcard_ResetGame");
float OrganicDelt(float &val, float target, float &speed, float accel, float deccel, float limit) __asm__("OrganicDelt");
s128 VecLimitLen3(s128 v, float len) __asm__("VecLimitLen3");
s128 QuatSlerp(s128 a, s128 b, float t) __asm__("QuatSlerp");
void DecomposeMtx4ToAng(mtx3 &, vec4f &) __asm__("DecomposeMtx4ToAng");
void SetModeChangeRequestDelay(int numberOfFrames) __asm__("SetModeChangeRequestDelay");
void Help_Update() __asm__("Help_Update");
struct LocalHero;
void UpdateCommand(LocalHero *) __asm__("UpdateCommand");
void UpdateCamera() __asm__("UpdateCamera");
extern int OcclMode __asm__("OcclMode");
extern int OcclUpdate __asm__("OcclUpdate");
extern memcard_globals g_memcard __asm__("D_171948");
extern PAD *pPad0 __asm__("pPad0");
extern unsigned char PausePal __asm__("PausePal");
extern unsigned char g_bSkipFreezeModePop __asm__("g_bSkipFreezeModePop");
extern int nwLobbyInitIntoScreen __asm__("nwLobbyInitIntoScreen");
extern int Level __asm__("Level");
extern MobyInstance *MobyInstances __asm__("MobyInstances");
extern MobyInstance *MobyInstancePermEnd __asm__("MobyInstancePermEnd");
extern int *gNumLocalHeroes __asm__("gNumLocalHeroes");
extern int g_gameRules __asm__("g_gameRules");
extern LocalHero *MyHero __asm__("MyHero");
extern unsigned char Update_ShowFreezePulled __asm__("Update_ShowFreezePulled");
float SPHERE_MAP_ROTSPEED __asm__("SPHERE_MAP_ROTSPEED") GAME_GP_DATA = 40.0f;

/* the camera's position and angles, copied as one block */
typedef struct freezeCamPair {
	/* 0x00 */ s128 a;
	/* 0x10 */ s128 b;
} freezeCamPair_t;

/* four matrix rows */
typedef struct freezeMat {
	/* 0x00 */ s128 r[4];
} freezeMat_t;

static inline float fzVecX(s128 v) { float r; __asm__("mtc1 %1, %0" : "=f"(r) : "r"(v)); return r; }
static inline float fzVecY(s128 v) { float r; s128 t; __asm__("prot3w %1, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v)); return r; }
static inline float fzVecZ(s128 v) { float r; s128 t; __asm__("pextuw %1, $0, %2\n\tmtc1 %1, %0" : "=f"(r), "=&r"(t) : "r"(v)); return r; }
static inline float fzReadX(s128 v) { float x; s128 bits; __asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v)); return x; }
static inline float fzLaneX(s128 v) { float r; __asm__("lwc1 %0, %1" : "=f"(r) : "m*r"(v)); return r; }
static inline s128 fzFromQuad(s128 raw) { s128 v; __asm__("qmtc2 %1, %0" : "=j"(v) : "r"(raw)); return v; }
static inline s128 fzOnes() { s128 v; __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v)); return v; }
static inline s128 fzMul(s128 a, s128 b) { s128 p; __asm__("vmul.xyzw %0, %1, %2" : "=j"(p) : "j"(a), "j"(b)); return p; }
static inline s128 fzSquare(s128 v) { s128 p; __asm__("vmul.xyzw %0, %1, %1" : "=j"(p) : "j"(v)); return p; }
static inline s128 fzAxisW() { s128 v; __asm__("qmfc2 %0, $vf0" : "=r"(v)); return v; }
static inline s128 fzSetX(s128 v, s128 x) { __asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x)); return v; }
static inline s128 fzSetY(s128 v, s128 y) { __asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y)); return v; }
static inline s128 fzAddXyz(s128 a, s128 b) { __asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b)); return a; }
static inline s128 fzSubXyz(s128 a, s128 b) { __asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b)); return a; }
static inline s128 fzScaleXyz(s128 v, s128 s) { __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(s)); return v; }
static inline s128 fzFloatX(float value) { s128 x; __asm__("move %0, %1" : "=r"(x) : "r"(value)); return x; }
#define fzConstX(word) __extension__({ s128 x_; __asm__("li %0, %1" : "=r"(x_) : "i"(word)); x_; })

/* v turned by the three rows of m */
static inline s128 fzTurn(s128 v, const s128 *m)
{
	s128 r;
	int acc;
	__asm__("vmulax.xyzw ACC, %1, %2x" : "=l"(acc) : "j"(m[0]), "j"(v));
	__asm__("vmadday.xyzw ACC, %2, %3y" : "=l"(acc) : "0"(acc), "j"(m[1]), "j"(v));
	__asm__("vmaddaz.xyzw ACC, %2, %3z" : "=l"(acc) : "0"(acc), "j"(m[2]), "j"(v));
	__asm__("vmaddw.xyzw %0, $vf0, %2w" : "=&j"(r) : "l"(acc), "j"(v));
	return r;
}

#define fzSumAcc(v, weight, acc) __extension__({ s128 sum_, v_ = (v), weight_ = (weight); __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v_)); __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum_) : "j"(weight_), "j"(v_), "l"(acc)); sum_; }) /* x + y + z of v in the x lane */

static inline s128 fzSqrt(s128 sum, s128 *saved)
{
	s128 root;
	int q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

/* the length of v in the x lane */
static inline s128 fzLengthOf(s128 v)
{
	s128 saved[2];
	int acc;
	return fzSqrt(fzSumAcc(fzSquare(v), fzOnes(), acc), saved);
}

static inline void fzStoreXStar(float *dst, s128 v) { s128 a; __asm__("sw %2, %0" : "=m"(*dst), "=r"(a) : "*r"(v)); }

/* v scaled to a length, or zero when v is zero */
static inline s128 fzResizeOwn(s128 v, float length)
{
	s128 out, product, weight, sum, scale;
	register s128 r __asm__("vf5"); /* retail keeps the copy of v in vf5 */
	s128 saved[2];
	int bits, word, acc, q;

	weight = fzOnes();
	product = fzMul(v, v);
	__asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
	__asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); __asm__("" : "=j"(r) : "0"(v)); __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : );
		__asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
	}
	return out;
}

static inline void fzLanesXy(s128 lanes, float *pair) { s128 y; pair[0] = fzVecX(lanes); __asm__("prot3w %0, %1" : "=r"(y) : "r"(lanes)); pair[1] = fzVecX(y); }
static inline s128 fzQuadFloats(float lo, float hi) { s128 pair; int a, b; __asm__("pextlw %2, %3, %4" : "=r"(a), "=r"(b), "=r"(pair) : "r"(hi), "r"(lo)); return pair; }
#define fzJoin(xy, zw) __extension__({ s128 v_; __asm__("pcpyld %0, %1, %2" : "=r"(v_) : "r"(zw), "r"(xy)); v_; })
#define fzLoadPair(lo, hi) __extension__({ s128 pair_; int hi_, lo_; __asm__("lw %1, %4\n\tlw %2, %3\n\tpextlw %0, %1, %2" : "=r"(pair_), "=&r"(hi_), "=&r"(lo_) : "m"(lo), "m#X"(hi)); pair_; })
static inline s128 fzZeroAndY(float y) { s128 pair; int a, b; __asm__("pextlw %2, %3, %4" : "=&r,&r"(a), "=&r,&r"(b), "=r,r"(pair) : "r,r"(y), "r,!F"(0.0f)); return pair; }

static inline s128 fzLowPair(s128 hi, s128 lo) { s128 r; __asm__("pextlw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi)); return r; }
static inline s128 fzHighPair(s128 hi, s128 lo) { s128 r; __asm__("pextuw %0, %z2, %1" : "=r"(r) : "r"(lo), "rJ"(hi)); return r; }
static inline s128 fzUpperPair(s128 hi, s128 lo) { s128 r; __asm__("pcpyud %0, %2, %1" : "=r"(r) : "r"(hi), "r"(lo)); return r; }
static inline s128 fzLowerPair(s128 hi, s128 lo) { s128 r; __asm__("pcpyld %0, %2, %1" : "=r"(r) : "r"(lo), "r"(hi)); return r; }

static inline void fzTranspose(s128 *out, const s128 *in)
{
	s128 a = in[0], b = in[1], c = in[2], d = in[3];
	s128 ab, cd, ab2, cd2;

	cd = fzLowPair(d, c);
	ab = fzLowPair(b, a);
	cd2 = fzHighPair(d, c);
	ab2 = fzHighPair(b, a);
	out[0] = fzLowerPair(cd, ab);
	out[1] = fzUpperPair(cd, ab);
	out[2] = fzLowerPair(cd2, ab2);
	out[3] = fzUpperPair(cd2, ab2);
}

/* the inverse of a rotation: the three rows of m as columns */
static inline void fzTransposeRows(freezeMat_t *d, const s128 *m)
{
	d->r[0] = m[0];
	d->r[1] = m[1];
	d->r[2] = m[2];
	d->r[3] = fzAxisW();
	fzTranspose(d->r, d->r);
}

static inline int fzIsZeroYz(s128 v) { int zero = fzVecY(v) == 0.0f && fzVecZ(v) == 0.0f; return (unsigned char)zero; }
static inline int fzBelow(float a, float b) { int r = a < b; return (unsigned char)r; }
static inline void fzToLength(s128 *v, float length) { *v = fzFromQuad(VecLimitLen3(*v, length)); }
static inline void fzScaleBy(s128 *v, s128 s) { *v = fzScaleXyz(*v, s); }
static inline s128 fzPack(s128 xy, s128 zw) { return fzJoin(xy, zw); }
static inline s128 fzMake(float x, float y, float z, float w) { return fzJoin(fzQuadFloats(x, y), fzQuadFloats(z, w)); }

/* the quaternion of three turns from the sine and cosine of each half angle */
static inline s128 fzQuatOf(s128 a, s128 b, s128 c, float *sc)
{
	float sx, cx, sy, cy, sz, cz;
	float sxcz, cxsz, cxcz, sxsz;

	fzLanesXy(a, sc);
	sx = sc[0];
	cx = sc[1];
	fzLanesXy(b, sc);
	sy = sc[0];
	cy = sc[1];
	fzLanesXy(c, sc);
	sz = sc[0];
	cz = sc[1];
	sxcz = sx * cz;
	cxcz = cx * cz;
	cxsz = cx * sz;
	sxsz = sx * sz;
	return fzMake(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

#define fzLerpAcc(a, b, t, acc) __extension__({ s128 a_ = (a), b_ = (b), t_ = (t); __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a_)); __asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a_), "j"(t_)); __asm__("vmaddx.xyz %0, %2, %3x" : "+j"(a_) : "l"(acc), "j"(b_), "j"(t_)); a_; })
#define fzSinCosAcc(angle, vf15, acc) __extension__({ s128 lanes_; __asm__("mfc1 %0, %1" : "=r"(lanes_) : "f"(angle)); __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(lanes_) : "vf15"); __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_), "=h"(vf15), "=l"(acc) : "h"(vf15) : "vf15"); lanes_; }) /* the sine and cosine of an angle from the VU0 microprogram at 0xc60 */
#define fzEulerQuat(angle) __extension__({ const float *angle_ = (angle); float x_ = angle_[0], y_ = angle_[1], z_ = angle_[2]; s128 a_ = fzSinCosAcc(x_ * 0.5f, vf15, acc); s128 b_ = fzSinCosAcc(y_ * 0.5f, vf15, acc); s128 c_ = fzSinCosAcc(z_ * 0.5f, vf15, acc); fzQuatOf(a_, b_, c_, pair); }) /* the quaternion of three angles; a macro, as its two uses share vf15, acc and pair */
#define fzQuatRows(rows, q, acc) { register s128 x_ __asm__("vf27"); register s128 y_ __asm__("vf28"); register s128 z_ __asm__("vf29"); int in_; __asm__("vmove.xyzw $vf15, %1" : "=h"(in_) : "j"(q) : "vf15"); __asm__("vcallms 0xD28\n\tvnop" : "=l"(acc), "=j"(x_), "=j"(y_), "=j"(z_) : "h"(in_)); (rows)[0] = x_; (rows)[1] = y_; (rows)[2] = z_; } /* the rows of a quaternion's matrix from the VU0 microprogram at 0xd28, which leaves them in vf27-vf29 */

static inline void fzMatrixFromQuat(s128 *m, s128 q)
{
	int acc;

	fzQuatRows(m, q, acc);
}

void UpdateModeFreeze() __asm__("UpdateModeFreeze");

/* Not byte-exact yet: 16 instruction words differ from retail (register choice only: the Freeze address temporary at entry, one $3/$2 store and vf1/vf2 in the second resize). */
GAME_SECTION(UpdateModeFreeze) void UpdateModeFreeze()
{
	float distance;
	s128 offset;
	s128 sub;
	s128 pos;
	s128 dir;
	float volume;
	int i;
	int mode;
	MobyInstance *moby;

	sound_Update();
	OcclMode = Freeze.occlusionMode;
	if (Freeze.countdown != 0) {
		Freeze.countdown--;
	}
	if (Freeze.nodraw != 0) {
		Freeze.nodraw--;
	}
	switch (Freeze.mode) {
	case 2:
		if ((unsigned int)(g_memcard.stage - 0xf) >= 2 && g_memcard.nextstage != 0xf && GuiSupport_DialogIgnoringInput(4) != 0) {
			volume = 0.35f;
			if (settingsAspect[0] == 4) {
				volume = 0.4f;
			}
			Dialog_Start(4, msg_string(0x3464), (void *)Freeze_MessageCallback, 2, volume, 0, 0, 1);
		}
		SetCurrentCanvas(4);
		Ige_Update();
		Ige_UpdateCanvas(4);
		break;
	case 4:
		Freeze.updTimers[0]++;
		if (Freeze.updTimers[0] >= 0x1f && Freeze.updTimers[1] != 0) {
			Freeze.updTimers[1]--;
		}
		if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x40)) {
			memcardAutosave[0] = 0;
			RestartGame();
		}
		break;
	case 3:
		switch (Freeze.state) {
		case 0:
			if (Freeze.countdown == 0) {
				Freeze.state = 1;
			}
			break;
		case 1:
			if (pPad0->bitsOn & 0x10) {
				mode_pop(0, 0);
			} else if (pPad0->bitsOn & 0x40) {
				FadeToBlack(4, 0);
				Freeze.state = 2;
				Freeze.updTimers[0] = 0x258;
				PausePal = 0;
			}
			break;
		case 2:
			if (Freeze.updTimers[0] == 0 || --Freeze.updTimers[0] == 0) {
				PausePal = 1;
				Freeze.state = 3;
			} else if (pPad0->bitsOn & 0x10) {
				FadeToBlack(4, 0);
				PausePal = 1;
				mode_pop(0, 0);
			} else if (pPad0->bitsOn & 0x40) {
				PausePal = 0;
				mode_pop(0, 0);
			}
			break;
		case 3:
			if (pPad0->bitsOn & 0x40) {
				mode_pop(0, 0);
			}
			break;
		default:
			mode_pop(0, 0);
			break;
		}
		break;
	case 1:
		Freeze.updTimers[0]++;
		if (Freeze.updTimers[0] >= 0x1f && Freeze.updTimers[1] != 0) {
			Freeze.updTimers[1]--;
		}
		switch (MCSTATE_GetState()) {
		case 3:
			if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x40)) {
				Freeze.userResponse = 2;
				mode_pop(0, 0);
			}
			break;
		case 8:
			if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x20)) {
				MCSTATE_SetResponse(1);
				Freeze.userResponse = 2;
			} else if (Freeze.countdown == 0 && (pPad0->bitsOn & 0x10)) {
				if (InEndgame == 0) {
					MCSTATE_SetResponse(2);
					if (InBootUpTopPage() == 0) {
						MCSTATE_ClearCommand(1);
					}
					MCSTATE_ClearCommand(3);
					Freeze.userResponse = 1;
					if (InFrontEnd == 0) {
						if (g_gameType == 1) {
							mode_pop(6, 0);
						} else {
							mode_pop(0, 0);
						}
					}
				} else {
					Freeze.userResponse = 2;
					RestartGame();
				}
			}
			break;
		case 15:
			if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x20)) {
				MCSTATE_SetResponse(1);
				Freeze.userResponse = 2;
			} else if (Freeze.countdown == 0 && (pPad0->bitsOn & 0x10)) {
				if (InEndgame == 0) {
					MCSTATE_SetResponse(2);
					MCSTATE_ClearCommand(0);
					Freeze.userResponse = 1;
					if (InFrontEnd == 0) {
						mode_pop(0, 0);
					}
				} else {
					Freeze.userResponse = 2;
					RestartGame();
				}
			}
			break;
		case 31:
			if (pPad0->bitsOn & 0x20) {
				MCSTATE_SetResponse(1);
			} else if (pPad0->bitsOn & 0x10) {
				MCSTATE_SetResponse(2);
				MCSTATE_ClearCommand(0);
			}
			break;
		case 22:
			if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x40)) {
				MCSTATE_ClearCommand(0);
				MCSTATE_SetResponse(3);
				Freeze.userResponse = 2;
				{
					unsigned char frontEnd = InFrontEnd;
					if (frontEnd != 0) {
						mode_pop(0, 0);
					} else {
						mode_pop(frontEnd, 0);
					}
				}
			}
			break;
		case 19:
		case 20:
		case 24:
			if (Freeze.updTimers[3] > 0) {
				if (--Freeze.updTimers[3] <= 0) {
					if (g_memcard.memcards[0].type == 2) {
						{
							int v = g_memcard.memcards[0].changed;
							if (v == 0) {
								MCSTATE_TransToState(0xb);
							} else if (v == -1) {
								g_memcard.memcards[0].changed = 0;
								MCSTATE_TransToState(0xb);
							} else if (v == -2) {
								MCSTATE_TransToState(7);
							} else {
								MCSTATE_TransToState(0xe);
							}
						}
						mode_pop(0, 0);
					} else {
						Freeze.userResponse = 2;
						RestartGame();
					}
				}
			} else if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x40)) {
				if (InEndgame != 0) {
					Freeze.updTimers[3] = 0xf;
				} else {
					MCSTATE_ClearCommand(0);
					MCSTATE_SetResponse(3);
					Freeze.userResponse = 2;
					mode_pop(0, 0);
				}
			}
			break;
		case 1:
		case 18:
			if (MCSTATE_CommandIsSet(1) == 0 && MCSTATE_CommandIsSet(3) == 0) {
				mode_pop(0, 0);
			}
			break;
		case 14:
			if (g_gameType == 1) {
				if (g_bSkipFreezeModePop == 0) {
					mode_pop(0, 0);
				}
			} else if (MCSTATE_lastOpLoad == 0) {
				break;
			}
		case 4:
		case 5:
		case 7:
			if (Freeze.updTimers[1] == 0) {
				int buttons = pPad0->bitsOn;
				if (g_gameType == 0 ? buttons & 0x10 : buttons & 0x40) {
					MCSTATE_ClearCommand(0);
					Freeze.userResponse = 1;
					mode_pop(0, 0);
				}
			}
			break;
		case 21:
			if (InFrontEnd != 0 && MCSTATE_lastOpLoad == 0) {
				if (Freeze.updTimers[1] == 0) {
					int pad = pPad0->bitsOn;
					if (pad & 0x40) {
						memcard_ResetGame();
						MCSTATE_ClearCommand(0);
						Freeze.userResponse = 2;
						RestartGame();
					} else if (g_gameType == 0 && (pad & 0x10)) {
						MCSTATE_ClearCommand(0);
						Freeze.userResponse = 1;
						mode_pop(0, 0);
					}
				}
			} else if (InEndgame != 0) {
				if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x40)) {
					Freeze.userResponse = 2;
					RestartGame();
				}
			} else if (Freeze.updTimers[1] == 0) {
				int buttons = pPad0->bitsOn;
				mode = g_gameType;
				if (mode == 0 ? buttons & 0x10 : buttons & 0x40) {
					if (mode == 1) {
						MCSTATE_ClearCommand(0);
						Freeze.userResponse = 2;
						mode_pop(0, 0);
					} else {
						MCSTATE_ClearCommand(0);
						Freeze.userResponse = 1;
						mode_pop(0, 0);
					}
				}
			}
			break;
		case 26:
		case 27:
			if (Freeze.updTimers[1] == 0) {
				int pad = pPad0->bitsOn;
				if (pad & 0x40) {
					memcard_ResetGame();
					MCSTATE_ClearCommand(0);
					MCSTATE_SetResponse(3);
					Freeze.userResponse = 2;
					RestartGame();
				} else if (pad & 0x10) {
					MCSTATE_SetResponse(3);
					Freeze.userResponse = 1;
					mode_pop(0, 0);
				}
			}
			break;
		case 6:
			if (InFrontEnd != 0) {
				if (MCSTATE_lastOpLoad == 0) {
					if (Freeze.updTimers[1] == 0) {
						if (pPad0->bitsOn & 0x40) {
							memcard_ResetGame();
							Freeze.userResponse = 2;
							MCSTATE_ClearCommand(0);
							RestartGame();
						}
						if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x10)) {
							MCSTATE_ClearCommand(0);
							Freeze.userResponse = 1;
							mode_pop(0, 0);
						}
					}
				} else if (Freeze.updTimers[1] == 0) {
					int buttons = pPad0->bitsOn;
					if (g_gameType == 1 ? buttons & 0x10 : buttons & 0x40) {
						MCSTATE_ClearCommand(0);
						Freeze.userResponse = 1;
						mode_pop(0, 0);
					}
				}
			} else if (InEndgame != 0) {
				if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x20)) {
					Freeze.userResponse = 2;
					RestartGame();
				}
			} else {
				mode = g_gameType;
				if (Freeze.updTimers[1] == 0 && (pPad0->bitsOn & (mode == 0 ? 0x10 : 0x20))) {
					MCSTATE_ClearCommand(0);
					Freeze.userResponse = 1;
					mode_pop(0, 0);
				} else if (mode == 1 && Freeze.updTimers[1] == 0 && (pPad0->bitsOn & 0x10)) {
					MCSTATE_ClearCommand(0);
					Freeze.userResponse = mode;
					mode_pop(0, 0);
					nwLobbyInitIntoScreen = 7;
				}
			}
			break;
		case 11:
			if (MCSTATE_CommandIsSet(1) == 0 && MCSTATE_CommandIsSet(3) == 0) {
				mode_pop(0, 0);
			}
			break;
		}
		break;
	case 6:
		switch (Freeze.state) {
		case 0:
			*(freezeCamPair_t *)&Freeze = *(freezeCamPair_t *)&Camera;
			Freeze.state = 1;
			if (Level == 0xb) {
				if (fzLaneX(SphericalCenter.v) == 200.0f) {
					SPHERE_MAP_HEIGHT = 0xaf;
				} else {
					SPHERE_MAP_HEIGHT = 0x7d;
				}
			}
			break;
		case 1: {
			if (Level != 0xb) {
				OcclMode = 3;
			}
			sub = Camera.pos.v;
			sub = fzSubXyz(sub, SphericalCenter.v);
			fzStoreXStar(&distance, fzLengthOf(sub));
			OrganicDelt(distance, (float)SPHERE_MAP_HEIGHT, Freeze.updFloats[0], 0.041666668f, 0.041666668f, 5.0000005f);
			pos = fzResizeOwn(sub, distance);
			pos = fzAddXyz(pos, SphericalCenter.v);
			Camera.pos.v = pos;
			Freeze_SphereMap_OrientDown(Freeze.updFloats[1], 0);
			if ((float)SPHERE_MAP_HEIGHT <= distance) {
				Freeze.state = 2;
			}
			break;
		}
		case 2:
			if (Level != 0xb) {
				OcclMode = 3;
			}
			if (pPad0->hudAnalog[2] != 0.0f || pPad0->hudAnalog[3] != 0.0f) {
				offset = fzPack(fzZeroAndY(pPad0->hudAnalog[2]), fzLoadPair(pPad0->hudAnalog[3], 0.0f));
				offset = fzTurn(offset, (s128 *)&Camera.uMtx);
				fzToLength(&offset, 1.0f);
				fzScaleBy(&offset, fzFloatX((float)-SPHERE_MAP_HEIGHT * (SPHERE_MAP_ROTSPEED * 0.0174532924f * 0.016666668f)));
				Freeze_SphereMap_Strafe((vec4 *)&offset);
			}
			Freeze_SphereMap_OrientDown(Freeze.updFloats[1], 1);
			Freeze_SphereMap_Spin(pPad0->analog);
			break;
		case 3: {
			freezeMat_t basis;
			float turnStep;
			float a;
			float length;
			if (Level != 0xb) {
				OcclMode = 3;
			}
			a = (float)SPHERE_MAP_HEIGHT;
			turnStep = a * (SPHERE_MAP_ROTSPEED * 0.0174532924f * 0.016666668f);
			sub = Freeze.oldCamPos.v;
			sub = fzSubXyz(sub, SphericalCenter.v);
			pos = fzResizeOwn(sub, a);
			pos = fzAddXyz(pos, SphericalCenter.v);
			pos = fzSubXyz(pos, Camera.pos.v);
			dir = pos;
			fzTransposeRows(&basis, (s128 *)&Camera.uMtx);
			dir = fzTurn(pos, basis.r);
			dir = fzSetX(dir, fzConstX(0));
			if (fzIsZeroYz(dir)) {
				dir = fzSetY(dir, fzConstX(0x3f800000));
			}
			dir = fzFromQuad(VecLimitLen3(dir, turnStep));
			dir = fzTurn(dir, (s128 *)&Camera.uMtx);
			Freeze_SphereMap_Strafe((vec4 *)&dir);
			Freeze_SphereMap_OrientDown(Freeze.updFloats[1], 1);
			length = fzReadX(fzLengthOf(dir));
			if (fzBelow(length, turnStep - 0.01f)) {
				s128 *start;
				OcclUpdate = 2;
				start = &Freeze.interpCamPos.v;
				*start = Camera.pos.v;
				DecomposeMtx4ToAng(Camera.uMtx, Freeze.interpCamRot);
				Freeze.state = 4;
			}
			break;
		}
		case 4:
			if (Level != 0xb) {
				OcclMode = 3;
			}
			OrganicDelt(Freeze.updFloats[0], 1.0f, Freeze.updFloats[1], 0.00055555557f, 0.00055555557f, 0.025000002f);
			{
				int acc, vf15;
				float pair[2];

				Camera.pos.v = fzLerpAcc(Freeze.interpCamPos.v, Freeze.oldCamPos.v, fzFloatX(Freeze.updFloats[0]), acc);
				fzMatrixFromQuat((s128 *)&Camera.uMtx, QuatSlerp(fzEulerQuat((float *)&Freeze.interpCamRot), fzEulerQuat((float *)&Freeze.oldCamRot), Freeze.updFloats[0]));
			}
			if (1.0f <= Freeze.updFloats[0]) {
				mode_pop(0, 0);
			}
			break;
		}
		Freeze.noOverlay = 1;
		if (pPad0->bitsOn & 0x500) {
			if (Freeze.state == 2) {
				Freeze.updFloats[1] = 0;
				Freeze.updFloats[0] = 0;
				Freeze.state = 3;
			}
		}
		if ((unsigned int)(Level - 0x16) < 2) {
			for (moby = MobyInstances; moby < MobyInstancePermEnd; moby++) {
				if (moby->oClass == 0xd3d && moby->pUpdate != 0) {
					((void (*)(MobyInstance *))moby->pUpdate)(moby);
				}
			}
		}
		break;
	case 7:
		if (Freeze.state != 2) {
			if (Freeze.state < 3) {
				if (Freeze.state >= 0) {
					Freeze.state++;
				}
			}
		} else {
			mode_requestChange(3, 2, Freeze.restorePage, 0, 0);
			SetModeChangeRequestDelay(3);
			Freeze.state++;
		}
		break;
	case 8:
		switch (Freeze.state) {
		case 0:
			Freeze_ClearLastUserResponse();
			Freeze.state++;
			break;
		case 1:
			if (pPad0->hudBitsOn & Freeze.dialogConfirmAction) {
				Freeze.userResponse = 2;
				mode_pop(0, 0);
			} else if (pPad0->hudBitsOn & Freeze.dialogCancelAction) {
				Freeze.userResponse = 1;
				mode_pop(0, 0);
			}
			break;
		}
		break;
	case 9:
		switch (Freeze.state) {
		case 0:
			Freeze_ClearLastUserResponse();
			Freeze.state++;
			break;
		case 1:
			if (pPad0->hudBitsOn & Freeze.dialogConfirmAction) {
				Freeze.userResponse = 2;
				sound_CorePlay(0x12, 0, 0);
				mode_pop(0, 0);
			}
			break;
		}
		break;
	case 10:
		switch (Freeze.state) {
		case 0:
			Freeze_ClearLastUserResponse();
			Freeze.state++;
			if (progressiveScan != 0) {
				progressiveScan = progressiveScan == 0;
				UpdateProgressiveScan();
				mode_pop(Freeze.restorePage, 0);
			}
			break;
		case 1:
			if (pPad0->hudBitsOn & 0x40) {
				Freeze.userResponse = 2;
				Freeze.state++;
			} else if (pPad0->hudBits & 0x10) {
				Freeze.userResponse = 1;
				mode_pop(Freeze.restorePage, 0);
			}
			break;
		case 2:
			Freeze.updTimers[0] = 0x384;
			Freeze.state++;
			Freeze.updTimers[1] = 0;
			Freeze.userResponse = 0;
			progressiveScan = progressiveScan == 0;
			UpdateProgressiveScan();
			break;
		case 3:
			if (pPad0->hudBitsOn & 0x20) {
				Freeze.userResponse = 2;
			} else if (pPad0->hudBitsOn & 0x10) {
				Freeze.userResponse = 1;
			}
			if (--Freeze.updTimers[0] > 0) {
				if (Freeze.userResponse == 0) {
					break;
				}
			}
			Freeze.state++;
			break;
		case 4:
			if (Freeze.userResponse >= 0) {
				if (Freeze.userResponse < 2) {
					progressiveScan = progressiveScan == 0;
					UpdateProgressiveScan();
				}
			}
			Freeze.state++;
			break;
		case 5:
			mode_pop(Freeze.restorePage, 0);
			break;
		}
		break;
	case 13:
		Freeze.noOverlay = 1;
		Help_Update();
		for (i = 0; i < gNumLocalHeroes[0]; i++) {
			Ige_UpdateCanvas(i);
		}
		Ige_UpdateCanvas(4);
		break;
	case 15:
		if (g_gameType != 0 || g_gameRules != 0) {
			break;
		}
		UpdateCommand(MyHero);
	case 11:
		UpdateCamera();
		break;
	case 16:
		for (i = 0; i < gNumLocalHeroes[0]; i++) {
			Ige_UpdateCanvas(i);
		}
		Ige_UpdateCanvas(4);
		if (Freeze.messageId == 0x582 && Update_ShowFreezePulled != 0) {
			Freeze_KillMessage();
		}
		break;
	}
}

void OrganicDeltSpeed(float target, float &speed, float accel, float deccel, float limit) __asm__("OrganicDeltSpeed");
extern vec3 *D_21ED80 __asm__("D_21ED80");

/* (x, y, z, 0) built in GPRs. */
static inline s128 orientRow(float x, float y, float z)
{
	s128 xy = wordsMergeLowNew(floatBits(y), floatBits(x));
	s128 zw = wordsMergeLowNew(0, floatBits(z));
	return wordsJoinLow(zw, xy);
}

/* m0 * v.x + m1 * v.y + m2 * v.z. */
static inline s128 orientMul(s128 m0, s128 m1, s128 m2, s128 v)
{
	accMulX(m0, v);
	accMaddY(m1, v);
	return accMaddZEnd(m2, v);
}

/* Tilts the camera so the sphere map's rotated forward axis lines up with the view from the sphere centre;
   snap applies it at once, otherwise speed eases toward it. */
/* Not byte-exact yet: 250 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Freeze_SphereMap_OrientDown) void Freeze_SphereMap_OrientDown(float &speed, int snap)
{
	s128 one = vecOneFree();
	s128 dir = vecSub3(Camera.pos.v, SphericalCenter.v);
	s128 sq;
	s128 sc;
	s128 axis;
	s128 q;
	s128 r0;
	float sx, cx, sy, cy, sz, cz;
	float half;
	float sa;
	register s128 q15 __asm__("vf15");
	register s128 m0 __asm__("vf27");
	register s128 m1 __asm__("vf28");
	register s128 m2 __asm__("vf29");
	s128 row;

	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(dir), "j"(one));
	qInvSqrt(sq);
	if (vecBits(sq)) {
		qWait();
		dir = qScale3Free(dir);
	} else {
		dir = vecZero3Free();
	}
	sc = vecSinCos(vecFromBits(floatBits(D_21ED80->x)));
	sx = vecXFloat(sc);
	cx = vecYFloat(sc);
	sc = vecSinCos(vecFromBits(floatBits(D_21ED80->y)));
	sy = vecXFloat(sc);
	cy = vecYFloat(sc);
	sc = vecSinCos(vecFromBits(floatBits(D_21ED80->z)));
	sz = vecXFloat(sc);
	cz = vecYFloat(sc);
	r0 = orientRow(cy * cz, cy * sz, -sy);
	axis = orientMul(Camera.uMtx.m_v0.v, Camera.uMtx.m_v1.v, Camera.uMtx.m_v2.v, r0);
	VU0_OP("vopmula.xyz ACC, %1, %2\n\tvopmsub.xyz %0, %2, %1" : "=j"(axis) : "j"(dir), "0"(axis));
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddaz.x ACC, %2, %0z\n\tvmaddw.x %0, %2, %0w" : "=&j"(sq) : "j"(axis), "j"(one));
	half = fastSqrt(vecXFloat(vecToGprFree(sq))) * 0.5f;
	if (snap) {
		sa = -half;
	} else {
		OrganicDeltSpeed(half, speed, 0.000581776432f, 0.000581776432f, 0.0523598827f);
		sa = -speed;
	}
	qRsqrt(vecFromBits(floatBits(sa)), sq);
	q = vecFromBits(0);
	if (vecBits(sq)) {
		qWait();
		VU0_OP("vmulq.xyzw %0, %1, Q" : "=j"(q) : "j"(axis));
	}
	VU0_OP("vmulx.w %0, vf0, %1x" : "+j"(q) : "j"(vecFromBits(floatBits(fastSqrt(1.0f - sa * sa)))));
	q15 = q;
	VU0_OP("vcallms %3\n\tvnop" : "=j"(m0), "=j"(m1), "=j"(m2) : "i"(VU0_QUAT_TO_MATRIX), "j"(q15));
	row = Camera.uMtx.m_v0.v;
	Camera.uMtx.m_v0.v = orientMul(m0, m1, m2, row);
	row = Camera.uMtx.m_v1.v;
	Camera.uMtx.m_v1.v = orientMul(m0, m1, m2, row);
	row = Camera.uMtx.m_v2.v;
	Camera.uMtx.m_v2.v = orientMul(m0, m1, m2, row);
}

float SPHERE_MAP_TILTSPEED __asm__("SPHERE_MAP_TILTSPEED") GAME_GP_DATA = 40.0f;
/* Not byte-exact yet: 61 instruction words differ from retail (scheduling of the zero-quaternion qmtc2 and uMtx address; 2 words shorter). */
GAME_SECTION(Freeze_SphereMap_Spin) void Freeze_SphereMap_Spin(float *input)
{
	mtx3 rotMat;
	vec4 *pm = &Camera.uMtx.m_v0;
	s128 lenSq[2];
	float k = SPHERE_MAP_TILTSPEED * 0.017453292f * 0.016666668f;
	s128 up = pm[0].v;
	register s128 one __asm__("vf2");
	VU0_OP("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
	register s128 axis __asm__("vf4");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(axis) : "r"(up));
	register s128 sq __asm__("vf1") = vecSquareNewFree(axis);
	s128 acc = accSum2Free(sq);
	float ang = *input * k;
	VU0_OP("vmaddaz.x ACC, %1, %2z" : "+j"(acc) : "j"(one), "j"(sq));
	VU0_OP("vmaddw.x %0, %0, %1w" : "+j"(one) : "j"(sq), "j"(acc));
	register s128 a __asm__("vf3") = vecFromBitsFree(floatBits(ang));
	int bits = vecBits(one);
	qRsqrt(a, one);
	lenSq[0] = one;
	float w = fastSqrt(1.0f - ang * ang);
	s128 _w1;
	s128 wq;
	MMI_OP("dsll32 %0, %1, 0" : "=r"(_w1) : "r"(w));
	MMI_OP("pcpyld %0, %1, $0" : "=r"(wq) : "r"(_w1));
	register s128 q __asm__("vf2");
	VU0_OP("qmtc2.ni $0, %0" : "=j"(q));
	if (bits) {
		qWait();
		VU0_OP("vmulq.xyzw %0, %1, Q" : "=j"(q) : "j"(axis));
	}
	s128 hi;
	s128 rot;
	MMI_OP("pcpyud %0, %1, %1" : "=r"(hi) : "r"(wq));
	MMI_OP("prot3w %0, %1" : "=r"(rot) : "r"(hi));
	s128 _w2;
	s128 wq2;
	MMI_OP("dsll32 %0, %1, 0" : "=r"(_w2) : "r"(rot));
	MMI_OP("pcpyld %0, %1, $0" : "=r"(wq2) : "r"(_w2));
	register s128 m0 __asm__("vf1") = pm[0].v;
	register s128 m1 __asm__("vf3") = pm[1].v;
	register s128 wv __asm__("vf4");
	VU0_OP("qmtc2.ni %1, %0" : "=j"(wv) : "r"(wq2));
	q = vecCopyWFree(q, wv);
	register s128 qin __asm__("vf15");
	VU0_OP("vmove.xyzw %0, %1" : "=j"(qin) : "j"(q));
	register s128 m2 __asm__("vf4") = pm[2].v;
	register s128 r0 __asm__("vf27");
	register s128 r1 __asm__("vf28");
	register s128 r2 __asm__("vf29");
	VU0_ASM("vcallms %3\n\tvnop" : "=j"(r0), "=j"(r1), "=j"(r2) : "i"(VU0_QUAT_TO_MATRIX), "j"(qin));
	s128 acc2;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(r0), "j"(m0) : "memory");
	rotMat.m_v0.v = r0;
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(r1), "j"(m0) : "memory");
	rotMat.m_v1.v = r1;
	register s128 n0 __asm__("vf2");
	VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n0) : "j"(r2), "j"(m0), "j"(acc2) : "memory");
	rotMat.m_v2.v = r2;
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(r0), "j"(m1) : "memory");
	pm[0].v = n0;
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(r1), "j"(m1) : "memory");
	register s128 n1 __asm__("vf1");
	VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n1) : "j"(r2), "j"(m1), "j"(acc2) : "memory");
	VU0_OP("vmulax.xyzw ACC, %1, %2x" : "=j"(acc2) : "j"(r0), "j"(m2) : "memory");
	pm[1].v = n1;
	VU0_OP("vmadday.xyzw ACC, %1, %2y" : "+j"(acc2) : "j"(r1), "j"(m2) : "memory");
	register s128 n2 __asm__("vf1");
	VU0_OP("vmaddz.xyzw %0, %1, %2z" : "=j"(n2) : "j"(r2), "j"(m2), "j"(acc2) : "memory");
	pm[2].v = n2;
}

static inline s128 vecCopyFreeT(s128 v)
{
	s128 res;
	VU0_OP("vmove.xyzw %0, %1" : "=j"(res) : "j"(v));
	return res;
}
static inline void qRsqrtT(s128 num, s128 v)
{
	int tok;
	VU0_ASM("vrsqrt Q, %1x, %2x" : "=r"(tok) : "j"(num), "j"(v));
}
static inline void qWaitT()
{
	int tok;
	VU0_ASM("vwaitq" : "=r"(tok));
}
static inline void vecSetLengthT(vec4 *self, float len)
{
	s128 lenSq[1];
	vec4 lenRet[1];
	register s128 v __asm__("vf5") = vecCopyFreeT(self->v);
	register s128 h __asm__("vf4") = vecFromBitsFree(floatBits(len));
	register s128 one __asm__("vf3") = vecOneFree();
	register s128 ret __asm__("vf2") = vecCopyFreeT(v);
	s128 sq = vecSquareFree(ret);
	s128 acc = accSum2Free(sq);
	one = accAddZ(one, sq, acc);
	qRsqrtT(h, one);
	int bits = vecBits(one);
	lenSq[0] = one;
	if (bits) {
		qWaitT();
		ret = vecCopyFreeT(v);
		ret = qScale3Free(ret);
	} else {
		ret = vecClear3Free(ret);
	}
	self->v = ret;
}
/* Not byte-exact yet: 41 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(Freeze_SphereMap_Strafe) void Freeze_SphereMap_Strafe(vec4 *pDelta)
{
	Camera.pos.v = vecSub3Free(Camera.pos.v, SphericalCenter.v);
	Camera.pos.v = vecAdd3Free(Camera.pos.v, pDelta->v);
	vecSetLengthT(&Camera.pos, (float)SPHERE_MAP_HEIGHT);
	Camera.pos.v = vecAdd3Free(Camera.pos.v, SphericalCenter.v);
}

JUNK_ASM(func_0045C578,
	"\tlh $2, 0x84($3)\n"
	"\tnop\n");

GAME_SECTION(Freeze_ClearLastUserResponse) void Freeze_ClearLastUserResponse()
{
	Freeze.userResponse = 0;
}

JUNK_ASM(func_0045C590,
	"\tlw $2, 0x40($3)\n"
	"\tnop\n");

GAME_SECTION(Freeze_DisplayMessage) void Freeze_DisplayMessage(int messageId, int type, void (*messageCallBack)(void *))
{
	Freeze.messageId = messageId;
	Freeze.messageType = type;
	if (messageCallBack) Freeze.messageCallBack = messageCallBack;
	else Freeze.messageCallBack = Freeze_MessageCallback;
	if (gameMode == 0 && pendingGameMode == -2) {
		mode_requestChange(4, 1, 0x10, 0, 0);
	}
}

GAME_SECTION(Freeze_MessageCallback) void Freeze_MessageCallback(void *pArg)
{
	Freeze_KillMessage();
}

GAME_SECTION(Freeze_KillMessage) void Freeze_KillMessage()
{
	GuiSupport_AbortDialog(4);
	if (gameMode == 4) {
		mode_pop(0, 0);
	}
}
