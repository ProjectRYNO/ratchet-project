#ifndef DEAD_RECKON_H
#define DEAD_RECKON_H

#include "guber/LocalHero.h"

// Complete PS2 layouts from prototype dltypes.txt, verified by SN EE compilation.
struct tDR_PositionHistory { // 0x30
	/* 0x00 */ vec4 pos[2];
	/* 0x20 */ s32 time[2];
	/* 0x28 */ s32 count;
	/* 0x2c */ s32 pad;
};

struct tDR_Vars { // 0x190
	/* 0x000 */ tDR_PositionHistory Pos_History;
	/* 0x030 */ vec4 Velocity_Tracking;
	/* 0x040 */ vec4 Accel_Tracking;
	/* 0x050 */ vec4 Velocity_Converge;
	/* 0x060 */ vec4 Accel_Converge;
	/* 0x070 */ vec4 Pos_Start;
	/* 0x080 */ vec4 Pos_Converge;
	/* 0x090 */ vec4 Pos_Current;
	/* 0x0a0 */ vec4 Velocity_Current;
	/* 0x0b0 */ vec4 Accel_Current;
	/* 0x0c0 */ vec4 Pos_Start_Minus_One;
	/* 0x0d0 */ vec4 Pos_Converge_Plus_One;
	/* 0x0e0 */ s32 Time_Start_Minus_One;
	/* 0x0e4 */ s32 Time_Converge_Plus_One;
	/* 0x0e8 */ s32 Time_StartStopping;
	/* 0x0ec */ float Dist_Converge;
	/* 0x0f0 */ tDR_Profile *pProfile;
	/* 0x0f4 */ s32 Time_Start;
	/* 0x0f8 */ s32 Time_Converge;
	/* 0x0fc */ s32 Time_Current;
	/* 0x100 */ vec4 Pos_Actual;
	/* 0x110 */ tDR_PositionHistory Pos_PendingUpdates;
	/* 0x140 */ s32 Time_ProcessPendingUpdate;
	/* 0x144 */ s32 Interval_Latency_Offset;
	/* 0x148 */ u32 flags;
	/* 0x14c */ s32 pad;
	/* 0x150 */ s32 prevKnownSyncedTime;
	/* 0x154 */ s32 KnownSyncedTime;
	/* 0x158 */ s32 PreviousUpdateTime;
	/* 0x15c */ s32 PendingSyncTime;
	/* 0x160 */ vec4 PendingSyncedPos;
	/* 0x170 */ vec4 KnownSyncedPos;
	/* 0x180 */ vec4 prevKnownSyncedPos;
};

#endif
