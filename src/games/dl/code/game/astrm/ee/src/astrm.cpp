#include "common.h"
#include "game_section.h"
#include "astrm.h"

u32 snd_DoExternCall(u32, int, int, int, int, int, int) __asm__("snd_DoExternCall");
void snd_DoExternCall_A(u32, int, int, int, int, int, int) __asm__("snd_DoExternCall_A");
int snd_FlushSoundCommands() __asm__("snd_FlushSoundCommands");
int sceGsSyncV(int) __asm__("sceGsSyncV");
void snd_DoExternCall_CB(u32, int, int, int, int, int, int, astrmSoundCompleteProc_t, u64) __asm__("snd_DoExternCall_CB");

GAME_SECTION(astrmFreeCallback) void astrmFreeCallback(astrmCallback_t *p_callback)
{
	p_callback->b_used = 0;
}

GAME_SECTION(astrmCompleteProc_GetSpu2CoreStatus) void astrmCompleteProc_GetSpu2CoreStatus(u32 core_status, u64 data)
{
	*(u32 *)(s32)data = core_status;
}

JUNK_ASM(func_004393F8, "\taddiu $29,$29,0x10\n\tnop\n\taddiu $29,$29,0x10\n\tnop\n\taddiu $29,$29,0x10\n\tnop\n");

GAME_SECTION(Process) void astrmProcess()
{
	snd_DoExternCall_CB(0xbfe87362, 9, 0, 0, 0, 0, 0, astrmCompleteProc_GetSpu2CoreStatus, (u64)(s32)&g_astrmmgr.core_status[0]);
	snd_DoExternCall_CB(0xbfe87362, 9, 1, 0, 0, 0, 0, astrmCompleteProc_GetSpu2CoreStatus, (u64)(s32)&g_astrmmgr.core_status[1]);
}

JUNK_ASM(func_004394A0, "\taddiu $29,$29,0x20\n\tnop\n");

GAME_SECTION(StopAll) void astrmStopAll(int b_wait)
{
	u32 timeout;
	snd_DoExternCall_A(0xbfe87362, 7, 0, 0, 0, 0, 0);
	snd_FlushSoundCommands();
	timeout = 300;
	if (b_wait) {
		while (g_astrmmgr.streams_used && timeout) {
			--timeout;
			sceGsSyncV(0);
			g_astrmmgr.streams_used = snd_DoExternCall(0xbfe87362, 5, 0, 0, 0, 0, 0);
		}
	}
	for (u32 i = 0; i < 16; ++i) {
		astrmFreeCallback(&g_s_astrm_callbacks[i]);
	}
}

GAME_SECTION(BankLoadFromEE_SpuLoc_CB) void astrmBankLoadFromEE_SpuLoc_CB(u32 ee_loc, u32 spu_mem_loc, u32 spu_mem_size, astrmSoundCompleteProc_t cb_complete, u64 user_data)
{
	snd_DoExternCall_CB(0xbfe87362, 8, ee_loc, spu_mem_loc, spu_mem_size, 0, 0, cb_complete, user_data);
}
