#include "common.h"
#include "game_section.h"
#include "network/nw.h"

typedef struct pendingRocket {
	/* 0x00 */ int index;
	/* 0x04 */ int time;
} pendingRocket_t;

extern pendingRocket_t pendingRockets[] __asm__("D_3CEDD0");
extern u8 rocketData[] __asm__("D_00222D7F");

int GetFreeRocketMobyIndex() __asm__("GetFreeRocketMobyIndex");
GAME_SECTION(GetFreeRocketMobyIndex)
int GetFreeRocketMobyIndex()
{
	int *rockets = ((int (*)[6])(rocketData + 0x51))[g_nwInfo.MyClientIndex];
	for (int i = 0; i < 6; ++i) {
		if (rockets[i])
			continue;
		int j;
		for (j = 0; j < 8; ++j) {
			if (pendingRockets[j].index == i) {
				if ((s32)((u32)g_nwInfo.NetFrameTime - 2000) < pendingRockets[j].time)
					break;
				pendingRockets[j].index = -1;
			}
		}
		if (j < 8)
			continue;
		for (j = 0; j < 8; ++j) {
			if (pendingRockets[j].index == -1) {
				pendingRockets[j].index = i;
				pendingRockets[j].time = g_nwInfo.NetFrameTime;
				break;
			}
		}
		return i;
	}
	return -1;
}

// D21: stranded delay-slot instructions and padding after a return. No incoming references.
JUNK_ASM(func_004273A8,
	"\taddiu $29, $29, 0x110\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xB0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xE0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xC0\n"
	"\tnop\n"
	"\tsqc2 $vf1, 0x0($5)\n"
	"\tnop\n"
	"\taddiu $2, $0, 0x3\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xE0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
