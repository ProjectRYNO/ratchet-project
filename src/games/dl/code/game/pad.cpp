#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "pad.h"


extern PAD Pad[8] __asm__("Pad");
void InitPadRing(PAD *pIn) __asm__("InitPadRing");
float PadRingAng(int frames, PAD *pIn) __asm__("PadRingAng");
int Pad_NonLaggedBits(PAD *pIn) __asm__("Pad_NonLaggedBits");
void UpdatePad(PAD *) __asm__("UpdatePad");
void UpdatePads() __asm__("UpdatePad___dupe2");
void Update_HudBitsRepeat() __asm__("Update_HudBitsRepeat");

extern int g_gameType __asm__("g_gameType");
int PadRingBitsOn(int bits, int frames, int *pFrame, PAD *pIn) __asm__("PadRingBitsOn");
int Pad_MappedPad(int bits, int index) __asm__("Pad_MappedPad");
void ClearPadInput(PAD &pad) __asm__("ClearPadInput");


GAME_SECTION(InitPadRing) void InitPadRing(PAD *pIn)
{
	PAD *pPad = pIn ? pIn : Pad;
	pPad->ringIndex = 0;
	pPad->ringValidSize = 0;
}

JUNK_ASM(func_0048F800,
	"\tlwc1 $f0, 0x38c($4)\n"
	"\tnop\n");

GAME_SECTION(Pad_NonLaggedBits) int Pad_NonLaggedBits(PAD *pIn)
{
	if (pIn) return pIn->bits_Lagged[(pIn->lagIndex + 6) % 7];
	return Pad[0].bits_Lagged[(Pad[0].lagIndex + 6) % 7];
}

JUNK_ASM(func_0048F868,
	"\tand $2, $4, $2\n"
	"\tnop\n"
	"\tand $2, $2, $5\n"
	"\tnop\n");

GAME_SECTION(PadRingBitsOn) int PadRingBitsOn(int bits, int frames, int *pFrame, PAD *pIn)
{
	int i;
	if (!pIn) pIn = Pad;
	if (pIn->ringValidSize < frames) frames = pIn->ringValidSize;
	for (i = 1; i < frames + 1; i++) {
		int idx = (pIn->ringIndex - i + 30) % 30;
		if (pIn->bitsOnRing[idx] & bits) {
			if (pFrame) *pFrame = i - 1;
			return pIn->bitsOnRing[idx] & bits;
		}
	}
	return 0;
}

JUNK_ASM(func_0048F908,
	"\tlwc1 $f0, 0x2d0($2)\n"
	"\tnop\n");

GAME_SECTION(PadRingAng) float PadRingAng(int frames, PAD *pIn)
{
	PAD *pPad;
	if (pIn) pPad = pIn;
	else pPad = Pad;
	if (pPad->ringValidSize < frames) frames = pPad->ringValidSize;
	return pPad->analogAngRing[(pPad->ringIndex - frames + 30) % 30];
}

extern PAD *pPad0 __asm__("pPad0");
extern PAD *pPad1 __asm__("pPad1");
extern PAD *pDebugPad __asm__("D_21DDD4");
extern "C" {
	int sceMtapInit();
	int scePadInit(int mode);
	int sceMtapPortOpen(int port);
	int sceMtapGetConnection(int port);
	int scePadPortOpen(int port, int slot, void *addr);
}
int GB_IsCoopLevel() __asm__("GB_IsCoopLevel");
void pad_Init() __asm__("pad_Init");
GAME_SECTION(pad_Init) void pad_Init()
{
	int i;
	int mtapconnected[2];
	sceMtapInit();
	scePadInit(0);
	sceMtapPortOpen(0);
	mtapconnected[0] = sceMtapGetConnection(0);
	sceMtapPortOpen(1);
	mtapconnected[1] = sceMtapGetConnection(1);
	for (i = 0; i < 8; i++) {
		PAD *pad = &Pad[i];
		int port = i >= 4;
		int slot = i % 4;
		ClearPadInput(*pad);
		scePadPortOpen(port, slot, pad);
		pad->slot = slot;
		pad->port = port;
		pad->phase = 0;
		pad->multi_tap_connected = mtapconnected[port];
		pad->RawPadInputCallback = 0;
		pad->pCallbackData = 0;
	}
	pPad0 = Pad;
	if (GB_IsCoopLevel()) {
		pPad1 = &Pad[1];
		pDebugPad = &Pad[1];
	} else {
		pPad1 = &Pad[4];
		pDebugPad = &Pad[4];
	}
}

GAME_SECTION(ClearPadInput) void ClearPadInput(PAD &pad)
{
	int i, j;
	for (i = 0; i < pad.lagValidSize; i++) {
		int idx = (pad.lagIndex - i + 7) % 7;
		pad.bits_Lagged[idx] = 0;
		pad.digitalBits_Lagged[idx] = 0;
		for (j = 15; j >= 0; j--) {
			pad.analog_Lagged[idx][j] = 0.0f;
		}
	}
	pad.digitalBits = 0;
	pad.bits = 0;
	pad.bitsOn = 0;
	pad.bitsOff = 0;
	pad.handsOff = 1;
	pad.handsOffStick = 1;
	pad.digitalBitsOn = 0;
	pad.digitalBitsOff = 0;
	pad.hudBits = 0;
	pad.hudBitsOn = 0;
	pad.hudBitsOff = 0;
	pad.useAnalog = 0;
	for (j = 0; j < 16; j++) {
		pad.analog[j] = 0.0f;
		pad.hudAnalog[j] = 0.0f;
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/pad", ProcessPadInput);

JUNK_ASM(func_004903F8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/pad", UpdatePad);

GAME_SECTION(UpdatePad___dupe2) void UpdatePads()
{
	PAD *p = Pad;
	PAD *end = &Pad[8];
	do {
		UpdatePad(p);
		p++;
	} while ((int)p < (int)end);
	Update_HudBitsRepeat();
}

GAME_SECTION(Pad_MappedPad) int Pad_MappedPad(int bits, int index)
{
	if (g_gameType != 1 && bits == 1) return 3;
	if (bootSettings.FirstPersonModeOn[index]) {
		switch (bits) {
		case 0x40:
			return 0x44;
		case 4:
		case 8:
			return 1;
		case 0x10:
			return 0x12;
		}
	}
	return bits;
}
