#ifndef CHUNK_STATE_H
#define CHUNK_STATE_H

#include "types.h"

/* C views of the fields used by the chunk passes. The renderer treats each row as a quadword. */
typedef struct chunkAngles {
	/* 0x00 */ f32 x;
	/* 0x04 */ f32 y;
	/* 0x08 */ f32 z;
	/* 0x0c */ f32 w;
} chunkAngles_t;

typedef struct chunkRow {
	/* 0x00 */ s128 q;
} chunkRow_t;

typedef union chunkVector {
	/* 0x00 */ s128 q;
	/* 0x00 */ chunkAngles_t a;
	/* 0x00 */ f32 lanes[4];
} chunkVector_t;

typedef struct chunkClass {
	/* 0x00 */ u8 pad0[8];
	/* 0x08 */ u8 jointCount;
	/* 0x09 */ u8 pad9[0x1b];
	/* 0x24 */ f32 scale;
	/* 0x28 */ u8 pad28[0x20];
	/* 0x48 */ s32 anims[0];
} chunkClass_t;

typedef struct chunkMoby chunkMoby_t;

typedef struct chunkVars {
	/* 0x00 */ chunkVector_t velocity;
	/* 0x10 */ chunkVector_t spin;
	/* 0x20 */ chunkVector_t center;
	/* 0x30 */ s128 *points;
	/* 0x34 */ s16 timer;
	/* 0x36 */ s16 bangle;
	/* 0x38 */ f32 bounceDamp;
	/* 0x3c */ f32 bounceDrag;
	/* 0x40 */ f32 spinDamp;
	/* 0x44 */ f32 spinDrag;
	/* 0x48 */ f32 gravity;
	/* 0x4c */ f32 rotGravity;
	/* 0x50 */ s32 rgb;
	/* 0x54 */ chunkMoby_t *owner;
	/* 0x58 */ u8 pointCount;
	/* 0x59 */ u8 indices[3];
	/* 0x5c */ u8 count;
	/* 0x5d */ u8 kind;
	/* 0x5e */ u8 sound;
	/* 0x5f */ u8 jointCount;
	/* 0x60 */ s32 flags;
	/* 0x64 */ u8 pad64[0x0c];
} chunkVars_t;

struct chunkMoby {
	/* 0x00 */ chunkVector_t bounds;
	/* 0x10 */ s128 position;
	/* 0x20 */ u8 state;
	/* 0x21 */ u8 pad21[3];
	/* 0x24 */ chunkClass_t *cls;
	/* 0x28 */ u8 pad28[8];
	/* 0x30 */ u8 updateDist;
	/* 0x31 */ u8 pad31[3];
	/* 0x34 */ u16 flags;
	/* 0x36 */ u16 mode;
	/* 0x38 */ u8 pad38[8];
	/* 0x40 */ s32 anim;
	/* 0x44 */ f32 animTime;
	/* 0x48 */ f32 animSpeed;
	/* 0x4c */ s16 animScale;
	/* 0x4e */ u8 pad4e[6];
	/* 0x54 */ u8 animId;
	/* 0x55 */ u8 pad55[0x1b];
	/* 0x70 */ f32 scale;
	/* 0x74 */ u16 bangles;
	/* 0x76 */ u8 pad76[0x22];
	/* 0x98 */ s32 collision;
	/* 0x9c */ u8 pad9c[0x0c];
	/* 0xa8 */ void (*update)(void);
	/* 0xac */ chunkVars_t *vars;
	/* 0xb0 */ u8 padb0[0x10];
	/* 0xc0 */ s128 rows[3];
	/* 0xf0 */ chunkVector_t rot;
};

#endif
