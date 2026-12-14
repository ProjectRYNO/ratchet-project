#include "common.h"
#include "game_section.h"
#include "water.h"


int WaterTile_LookupTile(float x, float y, float z) __asm__("WaterTile_LookupTile");
GAME_SECTION(WaterTile_LookupTile) int WaterTile_LookupTile(float x, float y, float z)
{
	int ix = (int)(x * 1024.0f);
	int iy = (int)(y * 1024.0f);
	int iz = (int)(z * 1024.0f);
	WaterTileBox *box = WaterTileBoxes;
	int i;
	for (i = 0; i < WaterTileCnt; i++, box++) {
		int tx;
		int ty;
		int mask_bit;
		WaterTile *tile;
		if (ix < box->min_x) continue;
		if (iy < box->min_y) continue;
		if (iz < box->min_z) continue;
		if (ix >= box->min_x + box->size_x) continue;
		if (iy >= box->min_y + box->size_y) continue;
		if (iz >= box->min_z + 0x800) continue;
		tile = &WaterTiles[i];
		tx = (int)((x - (tile->TilePosX + WaterTileConsts.TileOffsetX)) / WaterTileConsts.TileGridSizeX);
		ty = (int)((y - (tile->TilePosY + WaterTileConsts.TileOffsetY)) / WaterTileConsts.TileGridSizeY);
		mask_bit = 1 << (((tx >> 2) & 3) | (ty & 0xc));
		if (tile->mask & mask_bit) return i;
	}
	return -1;
}

JUNK_ASM(func_004E8438,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/water", WaterTile_PutDrop);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/water", WaterTile_GetHeight);

JUNK_ASM(func_004E8D38,
	"\taddiu $29, $29, 0x120\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x80\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xb0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tnop\n"
	"\tnop\n"
	"\tsw $0, 0x10($2)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x120\n"
	"\tnop\n");
