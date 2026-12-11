#include "common.h"
#include "game_section.h"
#include "gadgetcache.h"
#include "../../../sound.h"
#include "../../../mobyfunc.h"
#include "../../../wad.h"
#include "../../../fs.h"

extern SoundGlobals Sound;
extern MobyClass *MobyClasses[] __asm__("MobyClassPtrs");
extern u8 MobyClassLookup[];
extern wadinfo g_wad __asm__("D_001C2040");
typedef void (*soundCompleteProc_t)(u32, u64);
void snd_UnloadBank_CB(u32, soundCompleteProc_t, u64) __asm__("snd_UnloadBank_CB");
u32 snd_DoExternCall(u32, int, int, int, int, int, int) __asm__("snd_DoExternCall");
void snd_DoExternCall_CB(u32, int, int, int, int, int, int, soundCompleteProc_t, u64) __asm__("snd_DoExternCall_CB");
s32 snd_DoExternCallWithData(u32, s32, s32, void *) __asm__("snd_DoExternCallWithData");
void sound_KillByChannel(SoundData *) __asm__("sound_KillByChannel");
void FastSitAndSpin(int) __asm__("FastSitAndSpin");
void InvalidDCache(void *, void *) __asm__("InvalidDCache");

GAME_SECTION(gadgetCacheUpdateSlot) void gadgetCacheUpdateSlot(gadgetCacheSlot_t *p_slot)
{
	if (p_slot->state == 1) {
		u32 b_in_use = 0;
		SoundData *channel = Sound.channels;
		s32 c = 0;
		do {
			if (channel->status && channel->def->bank_index == p_slot->index) {
				b_in_use = 1;
				if (!p_slot->unload_timer || !--p_slot->unload_timer) {
					sound_KillByChannel(channel);
				}
				break;
			}
			++c;
			++channel;
		} while (c < 52);
		if (!b_in_use) {
			snd_UnloadBank_CB(Sound.handles[p_slot->index], gadgetCacheCallback_Unload, (u64)(s32)p_slot);
			p_slot->state = 3;
		}
	}
	if (p_slot->state == 2) {
		snd_UnloadBank_CB(Sound.handles[p_slot->index], gadgetCacheCallback_Unload, (u64)(s32)p_slot);
		p_slot->state = 3;
	}
}

GAME_SECTION(gadgetCacheCallback_Load) void gadgetCacheCallback_Load(u32 ret_val, u64 data)
{
	gadgetCacheSlot_t *p_slot = (gadgetCacheSlot_t *)(s32)data;
	if (ret_val) {
		MobyClass *p_class = MobyClasses[MobyClassLookup[p_slot->moby_class]];
		for (s32 i = 0; i < p_class->sound_cnt; ++i) {
			p_class->sound_defs[i].bank_index = p_slot->index;
			p_class->sound_defs[i].index = i;
		}
		Sound.handles[p_slot->index] = ret_val;
		p_slot->state = 5;
	} else {
		if (g_s_gc_mgr.load_requests[p_slot->player] == -1) {
			g_s_gc_mgr.load_requests[p_slot->player] = p_slot->moby_class;
		}
		p_slot->state = 0;
	}
}

GAME_SECTION(gadgetCacheCallback_Unload) void gadgetCacheCallback_Unload(u32 ret_val, u64 data)
{
	gadgetCacheSlot_t *p_slot = (gadgetCacheSlot_t *)(s32)data;
	p_slot->moby_class = -1;
	p_slot->player = -1;
	p_slot->state = 0;
}

GAME_SECTION(Initialize___dupe2) u32 gadgetCacheInitialize()
{
	gadgetCacheInitParams_t ip;
	FastMemSet(&g_s_gc_mgr, 0, sizeof(g_s_gc_mgr));
	g_s_gc_mgr.load_requests[0] = -1;
	g_s_gc_mgr.load_requests[1] = -1;
	for (s32 i = 0; i < 3; ++i) {
		g_s_gc_mgr.cache_slots[i].index = i;
	}
	ip.buffer_handle = (u32)Fs::GetBuffer();
	char *wad_start = (char *)&g_s_gc_wad;
	ip.file_length = g_wad.misc.gadget.length << 11;
	ip.file_desc.CdDvd.lsn = g_wad.misc.gadget.offset + g_wad.misc.sector;
	ip.gadget_reserved_size = 0xc000;
	ip.num_slots = 3;
	ip.file_desc.device = DEVICE_CDDVD;
	ip.gadget_wad_address = (u32)wad_start;
	FlushCache(0);
	if (snd_DoExternCallWithData(0xbfe87362, 10, sizeof(ip), &ip) == 1) {
		InvalidDCache(wad_start, wad_start + sizeof(g_s_gc_wad) - 1);
		g_s_gc_mgr.b_is_initialized = 1;
		return 1;
	}
	return 0;
}

GAME_SECTION(UnInitialize) u32 gadgetCacheUnInitialize()
{
	if (g_s_gc_mgr.b_is_initialized) {
		snd_DoExternCall(0xbfe87362, 11, 0, 0, 0, 0, 0);
		g_s_gc_mgr.b_is_initialized = 0;
		return 1;
	}
	return 0;
}

GAME_SECTION(Reset___dupe2) void gadgetCacheReset()
{
	if (g_s_gc_mgr.b_is_initialized) {
		s32 i;
		for (i = 0; i < 3; ++i) {
			gadgetCacheSlot_t *p_slot = &g_s_gc_mgr.cache_slots[i];
			if (p_slot->state) p_slot->state = 1;
		}
		g_s_gc_mgr.load_requests[0] = -1;
		g_s_gc_mgr.load_requests[1] = -1;
		s32 timeout = 120;
		u32 b_continue;
		do {
			b_continue = 0;
			gadgetCacheProcess();
			FastSitAndSpin(10000);
			for (i = 0; i < 3; ++i) {
				gadgetCacheSlot_t *p_slot = &g_s_gc_mgr.cache_slots[i];
				if (p_slot->state) b_continue = 1;
			}
		} while (b_continue && --timeout != -1);
		if (!timeout) {
			for (i = 0; i < 3; ++i) {
				gadgetCacheSlot_t *p_slot = &g_s_gc_mgr.cache_slots[i];
				if (p_slot->state) {
					snd_UnloadBank_CB(Sound.handles[p_slot->index], gadgetCacheCallback_Unload, (u64)(s32)p_slot);
				}
			}
			gadgetCacheProcess();
			FastSitAndSpin(10000);
			gadgetCacheProcess();
		}
	}
}

GAME_SECTION(Load___dupe2) void gadgetCacheLoad(s32 moby_class, u32 player)
{
	if (g_s_gc_mgr.b_is_initialized) {
		g_s_gc_mgr.load_requests[player] = moby_class;
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/astrm/ee/src/gadgetcache", Process___dupe2);

GAME_SECTION(IsLoaded) u32 gadgetCacheIsLoaded(s32 moby_class)
{
	if (!g_s_gc_mgr.b_is_initialized) return 1;
	s32 i;
	for (i = 0; i < 48; ++i) {
		if (moby_class == g_s_gc_wad.gadgets[i].moby_class) break;
	}
	if (i == 48) return 1;
	for (i = 0; i < 3; ++i) {
		gadgetCacheSlot_t *slot = &g_s_gc_mgr.cache_slots[i];
		if (moby_class == slot->moby_class && slot->state != 3 && slot->state != 1 && slot->state != 0) return 1;
	}
	return 0;
}
