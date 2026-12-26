#ifndef WATER_H
#define WATER_H

#include "vector.h"

struct WaterTileBuf { // 0x5c0
	/* 0x000 */ float Height[16][16];
	/* 0x400 */ float HeightTop[16];
	/* 0x440 */ float HeightLeft[16];
	/* 0x480 */ float HeightBottom[16];
	/* 0x4c0 */ float HeightRight[16];
	/* 0x500 */ float HeightBottom2[16];
	/* 0x540 */ float HeightRight2[16];
	/* 0x580 */ float HeightCorner[6];
	/* 0x598 */ float pad2[10];
};

struct WaterTile { // 0x1190
	/* 0x0000 */ float TilePosX;
	/* 0x0004 */ float TilePosY;
	/* 0x0008 */ float TilePosZ;
	/* 0x000c */ u8 TileLinkTop;
	/* 0x000d */ u8 TileLinkLeft;
	/* 0x000e */ u8 TileLinkBottom;
	/* 0x000f */ u8 TileLinkRight;
	/* 0x0010 */ u8 TileLinkTopLeft;
	/* 0x0011 */ u8 TileLinkTopRight;
	/* 0x0012 */ u8 TileLinkBottomLeft;
	/* 0x0013 */ u8 TileLinkBottomRight;
	/* 0x0014 */ u32 tex0;
	/* 0x0018 */ u32 tex1;
	/* 0x001c */ u8 alpha0;
	/* 0x001d */ u8 alpha1;
	/* 0x001e */ u16 mask;
	/* 0x0020 */ float s;
	/* 0x0024 */ float t;
	/* 0x0028 */ float ds;
	/* 0x002c */ float dt;
	/* 0x0030 */ float rot_a;
	/* 0x0034 */ float rot_b;
	/* 0x0038 */ float rot_da;
	/* 0x003c */ float rot_db;
	/* 0x0040 */ float wig_size;
	/* 0x0044 */ int flatedgemask;
	/* 0x0048 */ int frozen;
	/* 0x004c */ float fadeFactor;
	/* 0x0050 */ WaterTileBuf buf[3];
};

struct WaterTileBox { // 0x10
	/* 0x00 */ int min_x;
	/* 0x04 */ int min_y;
	/* 0x08 */ int min_z;
	/* 0x0c */ u16 size_x;
	/* 0x0e */ u16 size_y;
};

struct WaterTileConst { // 0x40
	/* 0x00 */ float TileSizeX;
	/* 0x04 */ float TileSizeY;
	/* 0x08 */ float TileOffsetX;
	/* 0x0c */ float TileOffsetY;
	/* 0x10 */ float TileGridSizeX;
	/* 0x14 */ float TileGridSizeY;
	/* 0x18 */ float texScale;
	/* 0x1c */ float MinHeight;
	/* 0x20 */ float waveInc;
	/* 0x24 */ float pad0;
	/* 0x28 */ u32 tex0;
	/* 0x2c */ u32 tex1;
	/* 0x30 */ float lightdir[3];
	/* 0x3c */ u8 alpha0;
	/* 0x3d */ u8 alpha1;
	/* 0x3e */ u8 pad[2];
};

extern WaterTile *WaterTiles __asm__("WaterTiles");
extern WaterTileBox *WaterTileBoxes __asm__("WaterTileBoxes");
extern int WaterTileCnt __asm__("WaterTileCnt");
extern WaterTileConst WaterTileConsts __asm__("D_3DB380");
extern unsigned int watertile_blockvif_head[20] __asm__("D_3DB460");

int WaterTile_LookupTile(float x, float y, float z) __asm__("WaterTile_LookupTile");

#endif /* WATER_H */
