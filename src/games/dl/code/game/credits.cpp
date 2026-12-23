#include "common.h"
#include "game_section.h"
#include "ubersound.h"
#include "stream.h"
#include "globals.h"
#include "gameglobals.h"
#include "pad.h"
#include "fs.h"
#include "wad.h"



struct CreditMessage {
	/* 0x00 */ int text;
	/* 0x04 */ int unk04[3];
};
struct LetterSub {
	/* 0x00 */ float cutoffs[2];
	/* 0x08 */ float increments[3];
	/* 0x14 */ int chooseMode;
	/* 0x18 */ float lastSub;
	/* 0x1c */ int pad[1];
};
struct CreditDef {
	/* 0x000 */ void *pHeap[2];
	/* 0x008 */ unsigned int *pool;
	/* 0x00c */ CreditMessage *messages;
	/* 0x010 */ unsigned int message_count;
	/* 0x014 */ int heapSize;
	/* 0x018 */ int oldGSbase;
	/* 0x01c */ short currentBuff;
	/* 0x01e */ short currentPicture;
	/* 0x020 */ short pictureCounter;
	/* 0x022 */ short page;
	/* 0x024 */ short line;
	/* 0x026 */ short drawState;
	/* 0x028 */ short state;
	/* 0x02c */ int timer;
	/* 0x030 */ int timerMax;
	/* 0x034 */ int currentPage;
	/* 0x038 */ LetterSub letters[26];
	/* 0x378 */ int ts1_LineTimeGap;
	/* 0x37c */ int ts1_OneLineTime;
	/* 0x380 */ float ts1_InitialVel;
	/* 0x384 */ float ts1_SlideTimeFrac;
	/* 0x388 */ int ts1_NumShadows;
	/* 0x38c */ float ts1_ShadowTrail;
	/* 0x390 */ int returnYIncrement;
};
extern CreditDef Credit __asm__("Credit");
int FastDecTimer(int &) __asm__("FastDecTimer");
int Credit_SequenceTrigger() __asm__("Credit_SequenceTrigger");
void setArrayContents(int *theArray, int n1, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10) __asm__("setArrayContents");
void Credit_InitializeMessagePool() __asm__("Credit_InitializeMessagePool");
struct CreditSequence { // 0x4c
	/* 0x00 */ int title;
	/* 0x04 */ int startSequence;
	/* 0x08 */ int endSequence;
	/* 0x0c */ int pictureID;
	/* 0x10 */ int titleYCenter;
	/* 0x14 */ int nonTitleTop;
	/* 0x18 */ int textScrollMode;
	/* 0x1c */ int numLinesOnScreen;
	/* 0x20 */ int lineYIncrement[10];
	/* 0x48 */ int timeOnScreen;
};
struct CreditSequenceContainer { // 0x1310
	/* 0x0000 */ CreditSequence sequences[64];
	/* 0x1300 */ int numSequences;
	/* 0x1304 */ int padding[3];
};
extern CreditSequenceContainer g_CreditPages __asm__("g_CreditPages");
bool Credit_PageForLine(int line, int *pPage, int *pLine) __asm__("Credit_PageForLine");


extern MEMSLOTS MemSlots __asm__("D_0023AB00");
extern int gsFrame __asm__("gsFrame");
extern int vu1_bufSize __asm__("vu1_bufSize");
extern int EngScratchPadSize __asm__("EngScratchPadSize");
extern int GSbase __asm__("GSbase");
extern float ScreenFade0 __asm__("ScreenFade");
unsigned int g_credits_stream_handle __asm__("D_21EB28") GAME_GP_DATA = 0;
extern StreamInterface StreamSys __asm__("StreamSys");
extern "C" int sceGsSyncV(int);
void VU1_syncChain(int) __asm__("VU1_syncChain");
void VU1_setBufSizeByLevel() __asm__("VU1_setBufSizeByLevel");
void VU1_initChain() __asm__("VU1_initChain");
void FadeToBlack(int, unsigned int) __asm__("FadeToBlack");
bool Credit_SeekNextLines() __asm__("Credit_SeekNextLines");
void _mode_creditsInit() __asm__("_mode_creditsInit");
void _mode_creditsUnInit() __asm__("_mode_creditsUnInit");
void Credit_AdvancePage() __asm__("Credit_AdvancePage");







GAME_SECTION(_mode_creditsInit) void _mode_creditsInit()
{
	VU1_syncChain(1);
	sceGsSyncV(0);
	gsFrame++;
	Credit.heapSize = vu1_bufSize - 0x60000;
	Credit.pHeap[0] = (char *)MemSlots.vu1_chain[0] + 0x60000;
	Credit.pHeap[1] = (char *)MemSlots.vu1_chain[1] + 0x60000;
	Credit.pool = (unsigned int *)((char *)Credit.pHeap[0] + 0xd0800);
	EngScratchPadSize = 0x2000;
	vu1_bufSize = 0x60000;
	VU1_initChain();
	UberSound::Stop(1);
	Credit.oldGSbase = GSbase;
	ScreenFade0 = 1.0f;
}

GAME_SECTION(_mode_creditsUnInit) void _mode_creditsUnInit()
{
	VU1_syncChain(1);
	VU1_setBufSizeByLevel();
	VU1_initChain();
	ScreenFade0 = 0.0f;
	GSbase = Credit.oldGSbase;
	FadeToBlack(0x1e, 0);
}

GAME_SECTION(setArrayContents) void setArrayContents(int *theArray, int n1, int n2, int n3, int n4, int n5, int n6, int n7, int n8, int n9, int n10)
{
	theArray[0] = n1;
	theArray[1] = n2;
	theArray[2] = n3;
	theArray[3] = n4;
	theArray[4] = n5;
	theArray[5] = n6;
	theArray[6] = n7;
	theArray[7] = n8;
	theArray[8] = n9;
	theArray[9] = n10;
}

extern music_Globals Music __asm__("Music");
extern PAD *pPad0 __asm__("pPad0");
extern SCRN Scrn __asm__("Scrn");
extern MovieQueue gMovieQueue __asm__("gMovieQueue");
extern wadinfo g_wad __asm__("D_001C2040");
/* D23 view: bootSettings.Language as an unsized array, so it is not small data (retail loads it with a separate %hi register) */
extern unsigned char SettingsLanguage[] __asm__("D_171DF5");
int PlayNextQueuedMovie(MovieQueue *) __asm__("PlayNextQueuedMovie");
void Credit_AddSequence(int title, int cStart, int cEnd, int pictureID, int titleY, int yTop, int tsMode, int numLines, int *lYInc, int time, int index) __asm__("Credit_AddSequence") GAME_SAVE_GPR128;
float Delt(float &, float, float) __asm__("Delt");
int mode_pop(int, int) __asm__("mode_pop");
extern "C" {
	void sound_Update() __asm__("sound_Update");
}
void _credits_update() __asm__("_credits_update");
GAME_SECTION(_credits_update) void _credits_update()
{
	int cs;
	int yIncrements[10];
	if (Credit.state >= 1 && Credit.state <= 6) {
		/* D23 view: retail tests pPad0->bits and bitsOn with one 64-bit load */
		if (*(unsigned long *)&pPad0->bits & 0xf000000000) Credit.state = 7;
	}
	switch (Credit.state) {
	case 0:
		Credit.state = 2;
		Credit.drawState = 0;
		break;
	case 1:
		if (!PlayNextQueuedMovie(&gMovieQueue)) Credit.state = 2;
		break;
	case 2:
		if (Music.loading == 0) {
			cs = 0;
			setArrayContents(yIncrements, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x3788, 0x3788, 1, 0, 160, 0, 1, yIncrements, 4, cs++);
			setArrayContents(yIncrements, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32);
			Credit_AddSequence(0x3788, 0x3789, 0x381e, 2, 40, 80, 1, 10, yIncrements, 2, cs++);
			setArrayContents(yIncrements, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3788, 0, 0, 3, 40, 80, 0, 0, yIncrements, 0, cs++);
			setArrayContents(yIncrements, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32);
			Credit_AddSequence(0x3788, 0x381f, 0x3822, 4, 40, 80, 1, 10, yIncrements, 2, cs++);
			setArrayContents(yIncrements, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x3823, 0x3823, 5, 0, 160, 0, 1, yIncrements, 1, cs++);
			setArrayContents(yIncrements, 50, 65, 50, 50, 50, 50, 0, 0, 0, 0);
			Credit_AddSequence(0x3824, 0x3825, 0x382a, 6, 40, 80, 1, 6, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x382b, 0x382c, 0x382f, 7, 40, 80, 1, 4, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 200, 100, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x382b, 0x3830, 0x3831, 8, 40, 80, 1, 2, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 95, 95, 110, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x38ab, 0x3832, 0x3834, 9, 40, 80, 1, 3, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 100, 215, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x38ab, 0x3835, 0x3836, 10, 40, 80, 1, 2, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 0x12c, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x38ab, 0x3837, 0x3837, 11, 40, 80, 1, 1, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 0x12c, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x38ab, 0x3838, 0x3838, 12, 40, 80, 1, 1, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 0x12c, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x38ab, 0x3839, 0x3839, 13, 40, 80, 1, 1, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 100, 100, 100, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x38ab, 0x383a, 0x383c, 14, 40, 80, 1, 3, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 77, 77, 77, 86, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x383d, 0x383e, 0x3841, 15, 40, 80, 1, 4, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 165, 75, 65, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x383d, 0x3842, 0x3844, 16, 40, 80, 1, 3, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 65, 130, 65, 65, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x383d, 0x3845, 0x3848, 17, 40, 80, 1, 4, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 65, 130, 65, 65, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x383d, 0x3849, 0x384c, 18, 40, 80, 1, 4, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 65, 120, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x383d, 0x384d, 0x384e, 19, 40, 80, 1, 4, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 65, 65, 65, 65, 65, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3881, 0x3882, 0x3886, 20, 40, 80, 1, 5, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 120, 120, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x387e, 0x387f, 0x3880, 21, 40, 80, 1, 2, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 100, 100, 110, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3887, 0x3888, 0x388a, 22, 40, 80, 1, 3, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 100, 110, 100, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3887, 0x388b, 0x388d, 23, 40, 80, 1, 3, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 80, 100, 140, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3887, 0x388e, 0x3890, 24, 40, 80, 1, 3, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 90, 100, 115, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3887, 0x3891, 0x3893, 25, 40, 80, 1, 3, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 100, 100, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3887, 0x3894, 0x3895, 26, 40, 80, 1, 2, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 140, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x38a9, 0x38a9, 27, 0, 140, 0, 1, yIncrements, 3, cs++);
			setArrayContents(yIncrements, 140, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x3896, 0x3896, 28, 0, 140, 0, 1, yIncrements, 3, cs++);
			setArrayContents(yIncrements, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x384f, 0x384f, 29, 0, 170, 0, 1, yIncrements, 3, cs++);
			setArrayContents(yIncrements, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x3850, 0x3850, 30, 0, 170, 0, 1, yIncrements, 3, cs++);
			setArrayContents(yIncrements, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x3898, 0x3898, 31, 0, 110, 0, 1, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 60, 60, 60, 60, 60, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3899, 0x389a, 0x389e, 32, 40, 80, 1, 5, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3899, 0x389f, 0x38a2, 33, 40, 80, 1, 4, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3899, 0x38a3, 0x38a6, 34, 40, 80, 1, 4, yIncrements, 5, cs++);
			setArrayContents(yIncrements, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0x3899, 0x38a7, 0x38a8, 35, 40, 80, 0, 1, yIncrements, 10, cs++);
			setArrayContents(yIncrements, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
			Credit_AddSequence(0, 0x38aa, 0x38aa, 36, 0, 110, 0, 1, yIncrements, 6, cs++);
			Credit.ts1_InitialVel = (float)Scrn.size_x;
			g_CreditPages.numSequences = cs;
			Credit.ts1_SlideTimeFrac = 0.108695649f;
			Credit.page = -1;
			Credit.line = -1;
			Credit.currentPage = -1;
			Credit.ts1_OneLineTime = 0x1cc;
			Credit.ts1_NumShadows = 8;
			Credit.returnYIncrement = 0x12;
			Credit.ts1_ShadowTrail = 0.03f;
			Credit.ts1_LineTimeGap = 10;
			Credit.currentPicture = 0;
			Credit.currentBuff = 0;
			Credit.timer = 0;
			Credit.timerMax = 0;
			Fs::Sync(1);
			Fs::Load(0, (unsigned int)Credit.pool, g_wad.bonus.credits_text[SettingsLanguage[0]].offset + g_wad.bonus.sector, g_wad.bonus.credits_text[SettingsLanguage[0]].length, 0, 0, 0);
			Credit.state = 3;
			g_credits_stream_handle = StreamSys.Play(10, 6, 0, 4);
		}
		break;
	case 3:
		if (Music.loading == 0) {
			Credit_InitializeMessagePool();
			Credit.state = 4;
		}
		break;
	case 4:
		Fs::Sync(1);
		Fs::Load(0, (unsigned int)Credit.pHeap[Credit.currentBuff], g_wad.bonus.credits_images[Credit.currentPicture].offset + g_wad.bonus.sector, g_wad.bonus.credits_images[Credit.currentPicture].length, 0, 0, 0);
		Credit.state = 5;
		break;
	case 5:
		if (Music.loading == 0 && FastDecTimer(Credit.timer)) {
			Credit.drawState = 1;
			Credit.currentBuff ^= 1;
			Credit.currentPicture++;
			if (Credit.currentPicture > 8) Credit.currentPicture -= 9;
			Fs::Sync(1);
			Fs::Load(0, (unsigned int)Credit.pHeap[Credit.currentBuff], g_wad.bonus.credits_images[Credit.currentPicture].offset + g_wad.bonus.sector, g_wad.bonus.credits_images[Credit.currentPicture].length, 0, 0, 0);
			Credit.state = 6;
		}
		break;
	case 6:
		Delt(ScreenFade0, 0.0f, 0.0666666701f);
		if (Credit_SequenceTrigger()) {
			Credit_AdvancePage();
			if (Credit.state != 7 && Credit.currentPage % 3 == 2) Credit.state = 5;
		}
		break;
	case 7:
		if (StreamSys.GetState(g_credits_stream_handle, 0)) StreamSys.Stop(g_credits_stream_handle, 1.0f);
		while (StreamSys.GetState(g_credits_stream_handle, 0)) sound_Update();
		mode_pop(0, 0);
		Credit.state = 0;
		break;
	}
	sound_Update();
}

GAME_SAVE_GPR128_PRIMER(credits_SaveGpr128Primer);

GAME_SECTION(Credit_AddSequence) void Credit_AddSequence(int title, int cStart, int cEnd, int pictureID, int titleY, int yTop, int tsMode, int numLines, int *lYInc, int time, int index)
{
	int i;

	if (index >= 0 && index < 0x40) {
		g_CreditPages.sequences[index].title = title;
		g_CreditPages.sequences[index].startSequence = cStart;
		g_CreditPages.sequences[index].endSequence = cEnd;
		g_CreditPages.sequences[index].pictureID = pictureID;
		g_CreditPages.sequences[index].titleYCenter = titleY;
		g_CreditPages.sequences[index].nonTitleTop = yTop;
		g_CreditPages.sequences[index].textScrollMode = tsMode;
		g_CreditPages.sequences[index].numLinesOnScreen = numLines;
		for (i = 0; i < 10; i++) {
			g_CreditPages.sequences[index].lineYIncrement[i] = lYInc[i];
		}
		g_CreditPages.sequences[index].timeOnScreen = time * 45 + 0xf0;
		if (cStart == 0 && cEnd == 0) {
			g_CreditPages.sequences[index].timeOnScreen = time * 45 + 1;
		}
	}
}

JUNK_ASM(func_00446968,
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\tadd.s $f0, $f12, $f0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xa0\n"
	"\tnop\n");

GAME_SECTION(Credit_InitializeMessagePool) void Credit_InitializeMessagePool()
{
	int i;
	Credit.messages = (CreditMessage *)Credit.pool;
	Credit.message_count = *Credit.pool >> 4;
	for (i = 0; i < (int)Credit.message_count; i++) {
		Credit.messages[i].text += (int)Credit.messages;
	}
}

GAME_SECTION(Credit_PageForLine) bool Credit_PageForLine(int line, int *pPage, int *pLine)
{
	*pPage = Credit.page;
	*pLine = Credit.line + line;
	if (*pPage >= 0 && *pPage < g_CreditPages.numSequences) {
		return g_CreditPages.sequences[*pPage].startSequence + *pLine <= g_CreditPages.sequences[*pPage].endSequence;
	}
	return false;
}

GAME_SECTION(Credit_SequenceTrigger) int Credit_SequenceTrigger()
{
	return FastDecTimer(Credit.timer);
}

GAME_SECTION(Credit_AdvancePage) void Credit_AdvancePage()
{
	int seq;
	if (Credit_SeekNextLines()) {
		seq = Credit.page;
		switch (g_CreditPages.sequences[seq].textScrollMode) {
		case 0:
			Credit.timer = g_CreditPages.sequences[seq].timeOnScreen;
			break;
		case 1:
		case 2:
			Credit.timer = Credit.ts1_OneLineTime + Credit.ts1_LineTimeGap * (g_CreditPages.sequences[seq].numLinesOnScreen - 1);
			break;
		}
		Credit.timerMax = Credit.timer;
		if (Credit.page >= g_CreditPages.numSequences - 1) {
			StreamSys.Stop(g_credits_stream_handle, 8.5f);
		}
	} else {
		Credit.state = 7;
	}
	Credit.currentPage++;
}

GAME_SECTION(Credit_SeekNextLines) bool Credit_SeekNextLines()
{
	int newCurrentSequence;
	int newCurrentTopLine;

	if (Credit.page == -1) {
		Credit.page = 0;
		Credit.line = 0;
		return true;
	}
	if (Credit_PageForLine(g_CreditPages.sequences[Credit.page].numLinesOnScreen, &newCurrentSequence, &newCurrentTopLine) &&
		g_CreditPages.sequences[Credit.page].numLinesOnScreen != 0) {
		Credit.page = newCurrentSequence;
		Credit.line = newCurrentTopLine;
		return true;
	}
	Credit.page = Credit.page + 1;
	Credit.line = 0;
	return Credit.page < g_CreditPages.numSequences;
}
