#ifndef LOADERS_H
#define LOADERS_H

#include "vector.h"

typedef struct { // 0x20
	/* 0x00 */ int pifID;
	/* 0x04 */ int fileSize;
	/* 0x08 */ int uSize;
	/* 0x0c */ int vSize;
	/* 0x10 */ int texFormat;
	/* 0x14 */ int clutFormat;
	/* 0x18 */ int clutOrder;
	/* 0x1c */ int mipLevels;
} PifHeader;

struct PifParser { // 0x54
	/* 0x00 */ void *pClut;
	/* 0x04 */ void *pTex[4];
	/* 0x14 */ int cSize;
	/* 0x18 */ int tSize[4];
	/* 0x28 */ int cPos;
	/* 0x2c */ int tPos[4];
	/* 0x3c */ int tbw[4];
	/* 0x4c */ int uLog;
	/* 0x50 */ int vLog;
};

unsigned long QueuePifLoad(PifHeader *pPif) __asm__("QueuePifLoad");

struct LevelChunkDef { // 0x60
	/* 0x00 */ int active_id;
	/* 0x04 */ void *coll_data;
	/* 0x08 */ void *tfrag_data;
	/* 0x0c */ int valid_cnt;
	/* 0x10 */ short *tfrag_tex_ofs;
	/* 0x14 */ short *tfrag_clusters;
	/* 0x18 */ int tfrag_total_cnt;
	/* 0x1c */ int tfrag_occl_valid;
	/* 0x20 */ vec4 plane_pos[2];
	/* 0x40 */ vec4 plane_nrm[2];
};

#endif
