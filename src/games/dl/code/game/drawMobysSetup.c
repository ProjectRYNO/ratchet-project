// GAME_EXTRA_FLAGS: -O2 -G8 -Wa,-G0
// SPDX-License-Identifier: GPL-3.0-only
/* Adapted for ProjectRYNO on 2027-01-02 from OpenRAC rac4-decomp contributors,
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/render/moby_draw_begin.c.
 * Local types, symbols and sections.
 * See drawCamera.LICENSE for license terms. */
#include "common.h"
#include "types.h"
#include "game_section.h"

extern u16 D_110920[];
extern u8 D_110930[];
extern u8 vutext_VRAM[];
extern u8 FXReg[2];
extern u8 MobyTeamTexList[];
extern s32 active_vu1_mpg;
extern s32 vu1_bufPtr;
extern s32 MobyVu1Marker[2];
extern s32 vu1_DmaBuffers[];
extern s32 vu1_bufId;
extern s32 vu1_maxUseBeforeMobys;
extern s32 SkinVertexCache;
extern s32 GSbase;
extern s32 EngScratchPad;
extern s32 GSloc;
extern u8 *MobyTeamTexPtr;
extern s32 vu1_bufLimit;
extern s32 MobyAnimPtr;
extern s32 MobyShadowMarker;
extern s32 vu1_useBeforeMobys;

extern void VU1_addDataRef(u8 *, s32);
extern void VU0_loadMicroProgram(u8 *);
extern void ZAddGSRegister(void *, s32, u64, s32);

/* Sets up moby drawing: loads the VU1 program and GS TEST register and resets the frame's drawing pointers. */

GAME_SECTION(DrawMobysSetup) void DrawMobysSetup(void)
{
	s32 dma;
	s32 used;
	s32 limit;
	s32 early;
	s32 slot;

	VU1_addDataRef(D_110930, D_110920[0]);
	active_vu1_mpg = 6;
	VU0_loadMicroProgram(vutext_VRAM);
	ZAddGSRegister(FXReg, 0x47, 0x5360b, 0);
	dma = vu1_bufPtr;
	MobyVu1Marker[0] = dma;
	dma += 0x10;
	MobyShadowMarker = 0;
	used = dma - vu1_DmaBuffers[vu1_bufId];
	vu1_useBeforeMobys = used;
	early = GSbase;
	slot = EngScratchPad;
	limit = vu1_maxUseBeforeMobys;
	if (limit < used) {
		limit = used;
	}
	GSloc = early;
	MobyTeamTexPtr = MobyTeamTexList;
	vu1_bufLimit = SkinVertexCache - 0x8000;
	MobyAnimPtr = slot;
	vu1_maxUseBeforeMobys = limit;
	vu1_bufPtr = dma;
}
