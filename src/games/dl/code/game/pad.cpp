#include "common.h"
#include "game_section.h"
#include "gameglobals.h"
#include "pad.h"
#include "mathfunc_inline.h"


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
void ProcessPadInput(PAD &pad, unsigned char *rdata, int len) __asm__("ProcessPadInput");
extern int gameMode __asm__("gameMode");
/* proto gameglobals.h: char CheatsActivated[14]; at 8 bytes GCC keeps retail's small-data macro lbu out of a delay slot */
extern unsigned char CheatsActivated[8] __asm__("CheatsActivated");
/* proto globals.h: int gDoFullSplitUpdate; as an array its loads stay behind the PAD stores, as in retail */
extern int gDoFullSplitUpdate[1] __asm__("gDoFullSplitUpdate");
float FastArcTan(float, float) __asm__("FastArcTan");
float FastDiffRots(float, float) __asm__("FastDiffRots");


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


static inline int padLesser(int value, int limit)
{
	return value > limit ? limit : value;
}

static inline s128 padMul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}

static inline s128 padSumXy(s128 v)
{
	s128 sum;
	__asm__("vaddy.x %0, %1, %1y" : "=j"(sum) : "j"(v));
	return sum;
}

/* the square root of v.x by Q; the sum and the root are both stored, as retail does */
static inline s128 padSqrtX(s128 sum, s128 *saved)
{
	s128 root;
	int q;
	saved[0] = sum; __asm__("vsqrt Q, %1x" : "=h"(q) : "j"(sum)); __asm__("vwaitq" : : "h"(q)); __asm__("vaddq.x %0, $vf0, Q" : "=j"(root) : "h"(q)); saved[1] = root;
	return root;
}

static inline float padReadX(s128 v)
{
	float x;
	s128 bits;
	__asm__("qmfc2 %1, %2\n\tmtc1 %1, %0" : "=f"(x), "=&r"(bits) : "j"(v));
	return x;
}

static inline float padStickSize(s128 v)
{
	s128 saved[2];
	return padReadX(padSqrtX(padSumXy(padMul(v, v)), saved));
}

static inline s128 padSetX(s128 v, s128 x)
{
	__asm__("vaddx.x %0, $vf0, %1x" : "+j"(v) : "j"(x));
	return v;
}

static inline s128 padSetY(s128 v, s128 y)
{
	__asm__("vaddx.y %0, $vf0, %1x" : "+j"(v) : "j"(y));
	return v;
}

static inline s128 padSetXy(s128 v, s128 x, s128 y)
{
	v = padSetX(v, x);
	v = padSetY(v, y);
	return v;
}

#define PAD_LOAD_X(value) __extension__({ s128 x_; __asm__("lw %0, %1" : "=r"(x_) : "m"(value)); x_; })
/* a float field as the x lane of a quadword, by lw into the register that qmtc2 reads */

GAME_SECTION(ProcessPadInput) void ProcessPadInput(PAD &pad, unsigned char *rdata, int len)
{
	vec4 v;
	int i, n, j, ival, b;
	float mag, angle;
	unsigned char c, r;
	int q;
	int b2;

	pad.bits_Lagged[pad.lagIndex] = ((rdata[2] << 8) | rdata[3]) ^ 0xffff;
	pad.digitalBits_Lagged[pad.lagIndex] = pad.bits_Lagged[pad.lagIndex];
	for (i = 0; i < 16; i++) {
		pad.analog_Lagged[pad.lagIndex][i] = 0.0f;
	}
	if (len >= 8) {
		float range = 76.0f;

		for (i = 0; i < 4; i++) {
			ival = rdata[i + 4] - 0x7f;
			if (ival < 0) {
				ival = -ival;
			}
			if (ival >= 0x30) {
				pad.analog_Lagged[pad.lagIndex][i] = (ival - 0x30) / range;
				pad.analog_Lagged[pad.lagIndex][i] = pad.analog_Lagged[pad.lagIndex][i] <? 1.0f;
				if (rdata[i + 4] < 0x7f) {
					pad.analog_Lagged[pad.lagIndex][i] = -pad.analog_Lagged[pad.lagIndex][i];
				}
			}
		}
	}
	if (len >= 0x14) {
		for (i = 4; i < 16; i++) {
			pad.analog_Lagged[pad.lagIndex][i] = rdata[i + 4] * 0.003921569f;
		}
	}
	if (CheatsActivated[1]) {
		pad.analog_Lagged[pad.lagIndex][2] = -pad.analog_Lagged[pad.lagIndex][2];
		pad.analog_Lagged[pad.lagIndex][0] = -pad.analog_Lagged[pad.lagIndex][0];
	}
	if (gameMode == 7) {
		if (pad.analog_Lagged[pad.lagIndex][2] < 0.0f) {
			pad.bits_Lagged[pad.lagIndex] |= 0x8000;
		}
		if (pad.analog_Lagged[pad.lagIndex][2] > 0.0f) {
			pad.bits_Lagged[pad.lagIndex] |= 0x2000;
		}
		if (pad.analog_Lagged[pad.lagIndex][3] < 0.0f) {
			pad.bits_Lagged[pad.lagIndex] |= 0x1000;
		}
		if (pad.analog_Lagged[pad.lagIndex][3] > 0.0f) {
			pad.bits_Lagged[pad.lagIndex] |= 0x4000;
		}
	}
	if (pad.lagValidSize >= pad.lagFrames) {
		j = (pad.lagIndex - pad.lagFrames + 7) % 7;
		pad.bits = pad.bits_Lagged[j];
		pad.digitalBits = pad.digitalBits_Lagged[j];
		for (i = 0; i < 16; i++) {
			pad.analog[i] = pad.analog_Lagged[(pad.lagIndex - pad.lagFrames + 7) % 7][i];
		}
	} else {
		pad.bits = pad.bitsPrev;
		pad.digitalBits = pad.digitalBitsPrev;
	}
	pad.lagIndex = (pad.lagIndex + 1) % 7;
	pad.lagValidSize = padLesser(pad.lagValidSize + 1, pad.lagFrames);
	for (i = 0; i < 16; i++) {
		pad.hudAnalog[i] = pad.analog[i];
	}
	if (pad.analog[2] != 0.0f || pad.analog[3] != 0.0f) {
		pad.useAnalog = 1;
	} else {
		pad.useAnalog = 0;
	}
	if (pad.analog[2] < 0.0f) {
		pad.bits |= 0x8000;
	}
	if (pad.analog[2] > 0.0f) {
		pad.bits |= 0x2000;
	}
	if (pad.analog[3] < 0.0f) {
		pad.bits |= 0x1000;
	}
	if (pad.analog[3] > 0.0f) {
		pad.bits |= 0x4000;
	}
	b = pad.bits;
	pad.bitsOn = ~pad.bitsPrev & b;
	pad.handsOffStick = (b & 0xf000) == 0;
	pad.handsOff = b == 0;
	pad.bitsOff = ~b & pad.bitsPrev;
	pad.digitalBitsOn = ~pad.bitsPrev & pad.digitalBits;
	pad.digitalBitsOff = ~b & pad.digitalBitsPrev;
	pad.hudBitsOn = ~pad.bitsPrev & b;
	pad.hudBitsOff = ~b & pad.bitsPrev;
	pad.hudBits = b;
	pad.unmaskedBits = b;
	if (CheatsActivated[1]) {
		pad.hudAnalog[2] = -pad.hudAnalog[2];
		pad.hudAnalog[0] = -pad.hudAnalog[0];
	}
	if (pad.hudDivert == 1) {
		pad.bits &= ~0x5030;
		pad.bitsOn &= ~0x5030;
		pad.bitsOff &= ~0x5030;
		pad.analog[0] = 0.0f;
		pad.analog[1] = 0.0f;
		if (gDoFullSplitUpdate[0] != 0) {
			pad.hudDivert = 0;
		}
	}
	if (pad.hudDivert == 2) {
		pad.bits &= 0x900;
		pad.bitsOn &= 0x900;
		pad.bitsOff &= 0x900;
		pad.digitalBits &= 0x900;
		pad.handsOffStick = 1;
		pad.analog[2] = 0.0f;
		pad.analog[3] = 0.0f;
		if (gDoFullSplitUpdate[0] != 0) {
			pad.hudDivert = 0;
		}
	}
	v.v = padSetXy(v.v, PAD_LOAD_X(pad.analog[2]), PAD_LOAD_X(pad.analog[3]));
	mag = padStickSize(v.v);
	angle = FastArcTan(vecXFloat(v.v), vecYFloat(v.v));
	pad.analogMagRing[pad.ringIndex] = mag;
	pad.analogAngRing[pad.ringIndex] = angle;
	if (mag > 0.9f) {
		for (q = 1; q < 4; q++) {
			j = (pad.ringIndex - q + 30) % 30;
			if (pad.analogMagRing[j] > 0.9f) {
				break;
			}
			if (pad.analogMagRing[j] < 0.25f) {
				pad.bitsOn |= 0x10000;
				break;
			}
		}
		if (!(pad.bitsOn & 0x10000)) {
			for (n = 1; n < 5; n++) {
				if (FastDiffRots(pad.analogAngRing[(pad.ringIndex - n + 30) % 30], angle) > 0.959931076f) {
					pad.bitsOn |= 0x10000;
					break;
				}
			}
		}
	}
	if (gameMode != -1) {
		pad.bitsOnRing[pad.ringIndex] = pad.bitsOn;
		pad.ringIndex = (pad.ringIndex + 1) % 30;
		pad.ringValidSize = pad.ringValidSize + 1 > 30 ? 30 : pad.ringValidSize + 1;
	}
	r = pad.repeatSpeed;
	if (r) {
		b2 = pad.bits;
		if (b2 != 0 && b2 == pad.bitsPrev) {
			c = --pad.repeatCounter;
			if (c == 0 || c == 0xff) {
				pad.repeatCounter = r;
				pad.bitsOn = b2;
			}
		} else {
			pad.repeatCounter = pad.repeatDelay;
		}
	}
}

JUNK_ASM(func_004903F8,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern int g_gameType __asm__("g_gameType");
extern int g_gameRules __asm__("g_gameRules");
extern bool g_PadOut __asm__("g_PadOut");
extern unsigned char clearPad[32] __asm__("D_3D8C90");
extern "C" {
	int scePadGetState(int port, int slot);
	int scePadInfoMode(int port, int slot, int term, int offs);
	int scePadSetMainMode(int port, int slot, int offs, int lock);
	int scePadGetReqState(int port, int slot);
	int scePadInfoAct(int port, int slot, int actno, int term);
	int scePadSetActAlign(int port, int slot, const unsigned char *data);
	int scePadInfoPressMode(int port, int slot);
	int scePadEnterPressMode(int port, int slot);
	int scePadRead(int port, int slot, unsigned char *rdata);
	int scePadSetActDirect(int port, int slot, const unsigned char *data);
}
void UpdatePad(PAD &pad) __asm__("UpdatePad");
typedef void (*rawPadInput_t)(PAD *pad, unsigned char *rdata, int len, void *pData);

/* Not byte-exact yet: 220 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(UpdatePad) void UpdatePad(PAD &pad)
{
	int port;
	int slot;
	int i;
	int rdata_len;
	int prev;

	pad.bits = 0;
	prev = pad.digitalBits;
	port = pad.port;
	slot = pad.slot;
	pad.digitalBits = 0;
	pad.bitsPrev = pad.unmaskedBits;
	pad.digitalBitsPrev = prev;
	pad.state = scePadGetState(port, slot);
	if (!pad.state) {
		pad.phase = 0;
		pad.disconnected = 1;
	}
	if (!g_gameType && !g_gameRules && &pad == pPad0)
		g_PadOut = 0;
	switch (pad.phase) {
	case 0:
		if (!g_gameType && !g_gameRules && &pad == pPad0)
			g_PadOut = 1;
		if (pad.state == 6 || pad.state == 2) {
			pad.id = scePadInfoMode(port, slot, 1, 0);
			if (pad.id) {
				pad.exid = scePadInfoMode(port, slot, 2, 0);
				if (pad.exid > 0)
					pad.id = pad.exid;
				pad.rterm_id = 0;
				if (pad.id == 4)
					pad.phase = 0x28;
				else if (pad.id == 7)
					pad.phase = 0x46;
				else
					pad.phase = 99;
			}
		} else {
			if (pad.RawPadInputCallback)
				((rawPadInput_t)pad.RawPadInputCallback)(&pad, clearPad, 0x20, pad.pCallbackData);
			ProcessPadInput(pad, clearPad, 0x20);
			pad.initialized = 0;
		}
		break;
	case 0x28:
		if (!scePadInfoMode(port, slot, 2, 0)) {
			pad.phase = 99;
			break;
		}
		pad.phase++;
	case 0x29:
		if (scePadSetMainMode(port, slot, 1, 3) != 1)
			return;
		pad.phase++;
		break;
	case 0x2a:
		if (scePadGetReqState(port, slot) == 1)
			pad.phase--;
		if (!scePadGetReqState(port, slot))
			pad.phase = 0;
		break;
	case 0x46:
		if (!scePadInfoAct(port, slot, -1, 0))
			pad.phase = 99;
		pad.act_align[1] = 1;
		pad.act_align[0] = 0;
		for (i = 2; i < 6; i++)
			pad.act_align[i] = 0xff;
		if (!scePadSetActAlign(port, slot, pad.act_align))
			return;
		pad.phase++;
		break;
	case 0x47:
	case 0x4d:
		if (scePadGetReqState(port, slot) == 1)
			pad.phase--;
		if (scePadGetReqState(port, slot))
			return;
		pad.phase++;
		break;
	case 0x48:
		if (!scePadInfoPressMode(port, slot)) {
			pad.rterm_id = 0;
			pad.phase = 99;
		} else {
			pad.phase = 0x4c;
		}
		break;
	case 0x4c:
		if (!scePadEnterPressMode(port, slot)) {
			pad.phase = 0x48;
			return;
		}
		pad.phase++;
		break;
	case 0x4e:
		pad.phase = 99;
		break;
	default:
		if (!pad.initialized)
			pad.multi_tap_connected = sceMtapGetConnection(pad.port);
		pad.initialized = 1;
		if (pad.state == 6 || pad.state == 2) {
			if (scePadRead(port, slot, pad.rdata)) {
				pad.disconnected = 0;
				if (!pad.rdata[0]) {
					rdata_len = (pad.rdata[1] & 0xf) * 2 + 2;
					if (rdata_len > 0x14)
						rdata_len = 0x14;
					if (pad.RawPadInputCallback)
						((rawPadInput_t)pad.RawPadInputCallback)(&pad, pad.rdata, rdata_len, pad.pCallbackData);
					ProcessPadInput(pad, pad.rdata, rdata_len);
					pad.term_id = pad.rdata[1];
				}
				if (pad.term_id > 0) {
					if (pad.rterm_id && pad.term_id != pad.rterm_id) {
						pad.rterm_id = 0;
						pad.phase = 0;
					} else if (pad.term_id > 0) {
						pad.rterm_id = pad.term_id;
					}
				}
				scePadSetActDirect(port, slot, pad.act_direct);
				pad.act_direct[1] = 0;
				pad.act_direct[0] = 0;
			}
		}
		break;
	}
}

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
