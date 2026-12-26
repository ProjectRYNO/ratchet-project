// GAME_EXTRA_FLAGS: -G16 -mvu0-use-vf0-vf5
/* retail freeze was built with -G16 and VU0 allocation limited to vf0-vf5 (OpenRAC cflags); DrawDialogText needs both to match */
#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "camera.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"
#include "fonts.h"
#include "gameglobals.h"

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/freeze", UpdateModeFreeze);

void OrganicDeltSpeed(float target, float &speed, float accel, float deccel, float limit) __asm__("OrganicDeltSpeed");
void Freeze_SphereMap_OrientDown(float &speed, int snap) __asm__("Freeze_SphereMap_OrientDown");
extern vec4 SphericalCenter __asm__("SphericalCenter");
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
void Freeze_SphereMap_Spin(float *input) __asm__("Freeze_SphereMap_Spin");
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

int SPHERE_MAP_HEIGHT __asm__("SPHERE_MAP_HEIGHT") GAME_GP_DATA = 0;
extern vec4 SphericalCenter __asm__("SphericalCenter");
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
void Freeze_SphereMap_Strafe(vec4 *pDelta) __asm__("Freeze_SphereMap_Strafe");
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
