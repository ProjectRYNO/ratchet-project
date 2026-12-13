#include "common.h"
#include "game_section.h"

#include "gameglobals.h"

extern profileStruct_t mpProfiles[8] __asm__("D_001DFD70");
extern "C" void *memset(void *, int, unsigned int);
void InitMultiplayerProfiles() __asm__("InitMultiplayerProfiles");
extern int frontEndState __asm__("D_0021DE0C");
void SetFrontEndState(int state) __asm__("SetFrontEndState");
extern unsigned long GetTimerSystemTime() __asm__("GetTimerSystemTime");
unsigned long nwKbdTimerFunc() __asm__("nwKbdTimerFunc");


typedef struct cameraOption {
	/* 0x00 */ char unk00[2];
	/* 0x04 */ int unk;
} cameraOption_t;

GAME_SECTION(SetFrontEndState) void SetFrontEndState(int state)
{
	frontEndState = state;
}

GAME_SECTION(nwKbdTimerFunc) unsigned long nwKbdTimerFunc()
{
	return GetTimerSystemTime() / 0x24000;
}

GAME_SECTION(InitMultiplayerProfiles) void InitMultiplayerProfiles()
{
	profileStruct_t *p = mpProfiles;
	do {
		memset(p, 0, 0x1e0);
		p->camerOptions[0].normalLeftRightMode = 1;
		p->camerOptions[0].normalUpDownMode = 1;
		p->camerOptions[0].cameraSpeed = 0x32;
		p->camerOptions[1].normalLeftRightMode = 1;
		p->camerOptions[1].normalUpDownMode = 1;
		p->camerOptions[1].cameraSpeed = 0x32;
		p->camerOptions[2].normalLeftRightMode = 1;
		p->camerOptions[2].normalUpDownMode = 1;
		p->camerOptions[2].cameraSpeed = 0x32;
		p->FirstPersonModeOn = 1;
		p->savePassword = 1;
		p++;
	} while ((int)p < (int)&mpProfiles[8]);
}
