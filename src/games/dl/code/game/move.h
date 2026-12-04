#ifndef MOVE_H
#define MOVE_H

#include "vector.h"
#include "mobyutil.h"
#include "path.h"

struct MoveVarsAnimCache;

typedef vec4 navg_waypoint;
typedef unsigned long AnimCacheBitField;

struct MoveVars_V2 { // 0x1b0
	/* 0x000 */ unsigned int flags;
	/* 0x004 */ unsigned int internalFlags;
	/* 0x008 */ int effectorFlags;
	/* 0x00c */ int dirty;
	/* 0x010 */ float maxStepUp;
	/* 0x014 */ float maxStepDown;
	/* 0x018 */ int avoidHotspots;
	/* 0x01c */ int passThruHotspots;
	/* 0x020 */ short arrestedTimer;
	/* 0x022 */ short lostTimer;
	/* 0x024 */ float gravity;
	/* 0x028 */ float slopeLimit;
	/* 0x02c */ float maxFlightAngle;
	/* 0x030 */ unsigned char elv_state;
	/* 0x031 */ unsigned char alert_state;
	/* 0x032 */ unsigned char reaction_state;
	/* 0x033 */ unsigned char action_state;
	/* 0x034 */ unsigned char blend;
	/* 0x035 */ unsigned char lockAnim;
	/* 0x036 */ short numColl;
	/* 0x038 */ MoveVarsAnimCache *pAnimCache;
	/* 0x03c */ MoveVarsAnimCache *pAttachAnimCache;
	/* 0x040 */ moby **effectorOverrideList;
	/* 0x044 */ int effectorOverrideCount;
	/* 0x048 */ arealink boundArea;
	/* 0x04c */ moby *pIgnoreCollMoby;
	/* 0x050 */ moby *pBumpMoby;
	/* 0x054 */ moby *pGroundMoby;
	/* 0x058 */ moby *pIgnoreEffector;
	/* 0x05c */ moby *pAttach;
	/* 0x060 */ int attachJoint;
	/* 0x064 */ float attachMaxRot;
	/* 0x068 */ float actionStartFrame;
	/* 0x06c */ void (*pActionCallback)(moby *, int);
	/* 0x070 */ int lastUpdateFrame;
	/* 0x074 */ int animGroups;
	/* 0x078 */ float collRadius;
	/* 0x07c */ float gravityVel;
	/* 0x080 */ float swarmOfsAmp;
	/* 0x084 */ int swarmOfsTimer;
	/* 0x088 */ int swarmOfsMinTime;
	/* 0x08c */ int swarmOfsMaxTime;
	/* 0x090 */ float stopDist;
	/* 0x094 */ float walkDist;
	/* 0x098 */ float runDist;
	/* 0x09c */ float walkSpeed;
	/* 0x0a0 */ float runSpeed;
	/* 0x0a4 */ float strafeSpeed;
	/* 0x0a8 */ float backSpeed;
	/* 0x0ac */ float flySpeed;
	/* 0x0b0 */ float linearAccel;
	/* 0x0b4 */ float linearDecel;
	/* 0x0b8 */ float linearLimit;
	/* 0x0bc */ float linearSpeed;
	/* 0x0c0 */ float angularAccel;
	/* 0x0c4 */ float angularDecel;
	/* 0x0c8 */ float angularLimit;
	/* 0x0cc */ float hitGroundSpeed;
	/* 0x0d0 */ float legFacing;
	/* 0x0d4 */ float bodyFacing;
	/* 0x0d8 */ float legAngularSpeed;
	/* 0x0dc */ float bodyAngularSpeed;
	/* 0x0e0 */ float groundSlope;
	/* 0x0e4 */ float groundZ;
	/* 0x0e8 */ int groundHotspot;
	/* 0x0ec */ int groundCheckFrame;
	/* 0x0f0 */ int onGround;
	/* 0x0f4 */ int offGround;
	/* 0x0f8 */ float passThruSurface;
	/* 0x0fc */ int passThruSurfaceType;
	/* 0x100 */ float projectedLandingZ;
	/* 0x104 */ float moveDamper;
	/* 0x108 */ short moveDamperTimer;
	/* 0x10a */ char curNode;
	/* 0x10b */ char destNode;
	/* 0x10c */ Path *pLastFollowPath;
	/* 0x110 */ float walkTurnFactor;
	/* 0x114 */ float desiredFacing;
	/* 0x120 */ vec4 vel;
	/* 0x130 */ vec4 arrestedPos;
	/* 0x140 */ vec4 groundNormal;
	/* 0x150 */ vec4 jumpVel;
	/* 0x160 */ vec4 target;
	/* 0x170 */ vec4 passThruPoint;
	/* 0x180 */ vec4 passThruNormal;
	/* 0x190 */ navg_waypoint waypoint;
	/* 0x1a0 */ AnimCacheBitField groupCache;
	/* 0x1a8 */ AnimCacheBitField attachGroupCache;
};

#endif
