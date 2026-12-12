#include "common.h"
#include "game_section.h"
#include "mobyutil.h"


#include "dead_reckon.h"

void DR_InitVars(tDR_Vars *, vec4 *, int) __asm__("DR_InitVars");


GAME_SECTION(DR_InitVars) void DR_InitVars(tDR_Vars *drVars, vec4 *posInit, int timeInit)
{
	/* The prototype debug data lists this register variable; retail stores $0 as a quadword. */
	register s128 zero __asm__("$0");
	drVars->Pos_PendingUpdates.count = 0;
	drVars->Interval_Latency_Offset = 0x1e;
	drVars->Pos_PendingUpdates.time[0] = 0;
	drVars->Pos_PendingUpdates.time[1] = 0;
	drVars->Pos_History.pos[0] = *posInit;
	drVars->Pos_History.pos[1] = *posInit;
	drVars->Pos_History.time[0] = timeInit - 0x20;
	drVars->Pos_History.time[1] = timeInit - 0x1f;
	drVars->Pos_History.count = 0;
	drVars->Velocity_Tracking.v = zero;
	drVars->Accel_Tracking.v = zero;
	drVars->Velocity_Converge.v = zero;
	drVars->Accel_Converge.v = zero;
	drVars->Velocity_Current.v = zero;
	drVars->Accel_Current.v = zero;
	drVars->Pos_Start = *posInit;
	drVars->Pos_Converge = *posInit;
	drVars->Pos_Current = *posInit;
	drVars->Time_Start = timeInit - 0x1e;
	drVars->Time_Converge = timeInit - 0x1e;
	drVars->Time_Current = timeInit - 0x1e;
	drVars->PendingSyncTime = -1;
	drVars->PreviousUpdateTime = -1;
	drVars->flags = 1;
}

JUNK_ASM(func_0054B0A0,
	"\tsw $0, 0x130($4)\n"
	"\tnop\n"
	"\tsq $2, 0x90($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsqc2 $vf2, 0x0($4)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsqc2 $vf1, 0x0($4)\n"
	"\tnop\n");
