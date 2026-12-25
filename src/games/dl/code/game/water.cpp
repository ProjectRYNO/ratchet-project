#include "common.h"
#include "game_section.h"
#include "fastfunc.h"
#include "water.h"
#include "mathfunc_inline.h"


int WaterTile_LookupTile(float x, float y, float z) __asm__("WaterTile_LookupTile");
int Water_CT[1] __asm__("Water_CT") GAME_GP_DATA = {0};
int Water_DP[1] __asm__("Water_DP") GAME_GP_DATA = {0};
void WaterTile_PutDrop(WaterTile *tile, int tiles, float x, float y, float radius, float height, int mode) __asm__("WaterTile_PutDrop");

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

GAME_SECTION(WaterTile_PutDrop) void WaterTile_PutDrop(WaterTile *tile, int tiles, float x, float y, float radius, float height, int mode)
{
	int i;
	int j;
	int k;
	float h;
	float tx;
	float ty;
	int minx;
	int minz;
	int maxx;
	int maxz;
	WaterTile *tileroot = tile;

	for (k = 0; k < tiles; k++, tile++) {
		ty = tile->TilePosY;
		ty += WaterTileConsts.TileOffsetY;
		float gridX = (x - (tile->TilePosX + WaterTileConsts.TileOffsetX)) / WaterTileConsts.TileGridSizeX;
		float gridY = (y - ty) / WaterTileConsts.TileGridSizeY;
		minx = (int)(gridX - radius);
		maxx = (int)(gridX + radius);
		minz = (int)(gridY - radius);
		maxz = (int)(gridY + radius);
		if (minx < 0) minx = 0;
		if (minz < 0) minz = 0;
		if (maxx > 15) maxx = 15;
		if (maxz > 15) maxz = 15;
		ty += WaterTileConsts.TileGridSizeY * (float)minz;
		for (i = minz; i <= maxz; i++) {
			tx = tile->TilePosX + WaterTileConsts.TileOffsetX + WaterTileConsts.TileGridSizeX * (float)minx;
			for (j = minx; j <= maxx; j++) {
				float dist = (x - tx) * (x - tx) + (y - ty) * (y - ty);
				if (dist < 1.0f) h = height;
				else h = height / fastSqrt(dist);
				if (mode == 0) {
					if (fastAbs(h) < fastAbs(tile->buf[Water_CT[0]].Height[i][j])) h = tile->buf[Water_CT[0]].Height[i][j];
				} else {
					h += tile->buf[Water_DP[0]].Height[i][j];
				}
				tile->buf[Water_CT[0]].Height[i][j] = h;
				if (i < 2 && tile->TileLinkTop != 0xff) {
					if (i == 0) tileroot[tile->TileLinkTop].buf[Water_CT[0]].HeightBottom[j] = tile->buf[Water_CT[0]].Height[i][j];
					else tileroot[tile->TileLinkTop].buf[Water_CT[0]].HeightBottom2[j] = tile->buf[Water_CT[0]].Height[i][j];
				}
				if (j < 2 && tile->TileLinkLeft != 0xff) {
					if (j == 0) tileroot[tile->TileLinkLeft].buf[Water_CT[0]].HeightRight[i] = tile->buf[Water_CT[0]].Height[i][j];
					else tileroot[tile->TileLinkLeft].buf[Water_CT[0]].HeightRight2[i] = tile->buf[Water_CT[0]].Height[i][j];
				}
				if (i == 15 && tile->TileLinkBottom != 0xff) tileroot[tile->TileLinkBottom].buf[Water_CT[0]].HeightTop[j] = tile->buf[Water_CT[0]].Height[i][j];
				if (j == 15 && tile->TileLinkRight != 0xff) tileroot[tile->TileLinkRight].buf[Water_CT[0]].HeightLeft[i] = tile->buf[Water_CT[0]].Height[i][j];
				if (tile->TileLinkTopLeft != 0xff) {
					if (j == 0 && i == 0) tileroot[tile->TileLinkTopLeft].buf[Water_CT[0]].HeightCorner[3] = tile->buf[Water_CT[0]].Height[0][0];
					if (j == 1 && i == 0) tileroot[tile->TileLinkTopLeft].buf[Water_CT[0]].HeightCorner[4] = tile->buf[Water_CT[0]].Height[0][1];
					if (j == 0 && i == 1) tileroot[tile->TileLinkTopLeft].buf[Water_CT[0]].HeightCorner[5] = tile->buf[Water_CT[0]].Height[1][0];
				}
				if (tile->TileLinkTopRight != 0xff && j == 15 && i == 0) tileroot[tile->TileLinkTopRight].buf[Water_CT[0]].HeightCorner[2] = tile->buf[Water_CT[0]].Height[0][15];
				if (tile->TileLinkBottomLeft != 0xff && j == 0 && i == 15) tileroot[tile->TileLinkBottomLeft].buf[Water_CT[0]].HeightCorner[1] = tile->buf[Water_CT[0]].Height[15][0];
				if (tile->TileLinkBottomRight != 0xff && j == 15 && i == 15) tileroot[tile->TileLinkBottomRight].buf[Water_CT[0]].HeightCorner[0] = tile->buf[Water_CT[0]].Height[15][15];
				tx += WaterTileConsts.TileGridSizeX;
			}
			ty += WaterTileConsts.TileGridSizeY;
		}
	}
}

int WaterTile_GetHeight(float x, float y, float z, float *height, vec4 *normal) __asm__("WaterTile_GetHeight");
/* 0.0f, read as word bits for the normal's zero component */
extern int WaterZeroBits __asm__("D_2207DC");

/* Not byte-exact yet: 190 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(WaterTile_GetHeight) int WaterTile_GetHeight(float x, float y, float z, float *height, vec4 *normal)
{
	int id;
	WaterTile *tile;
	WaterTileBuf *b;
	float dx;
	float dy;
	int tx;
	int ty;
	float rx;
	float ry;
	float h00;
	float h01;
	float h10;
	float h11;
	id = WaterTile_LookupTile(x, y, z);
	if (id < 0) return 0;
	tile = &WaterTiles[id];
	dx = x - (tile->TilePosX + WaterTileConsts.TileOffsetX);
	dy = y - (tile->TilePosY + WaterTileConsts.TileOffsetY);
	tx = (int)(dx / WaterTileConsts.TileGridSizeX);
	ty = (int)(dy / WaterTileConsts.TileGridSizeY);
	rx = (dx - (float)tx * WaterTileConsts.TileGridSizeX) / WaterTileConsts.TileGridSizeX;
	ry = (dy - (float)ty * WaterTileConsts.TileGridSizeY) / WaterTileConsts.TileGridSizeY;
	b = &tile->buf[Water_DP[0]];
	h00 = b->Height[ty][tx];
	if (tx == 15) h01 = b->HeightRight[ty];
	else h01 = b->Height[ty][tx + 1];
	if (ty == 15) h10 = b->HeightBottom[tx];
	else h10 = b->Height[ty + 1][tx];
	if (tx == 15) {
		if (ty == 15) h11 = b->HeightCorner[3];
		else h11 = b->HeightRight[ty + 1];
	} else if (ty == 15) {
		h11 = b->HeightBottom[tx + 1];
	} else {
		h11 = b->Height[ty + 1][tx + 1];
	}
	if (height) {
		float hx1 = h00 + (h01 - h00) * rx;
		float hx2 = h10 + (h11 - h10) * rx;
		*height = hx1 + (hx2 - hx1) * ry + tile->TilePosZ;
	}
	if (normal) {
		vec4 n;
		s128 tmp[2];
		register s128 one __asm__("vf2") = vecOne();
		register s128 a __asm__("vf4");
		register s128 c __asm__("vf1");
		s128 acc;
		s128 prod;
		register s64 len __asm__("$2");
		int dh;
		s128 hi;
		float d = h01 - h00;
		FLOAT_BITS_REG(dh, d);
		hi = wordsMergeLowFree(0x3f800000, dh);
		a = vecFromBitsFree(wordsJoinLowFree(hi, wordsMergeLowFree(*(int *)&WaterTileConsts.TileGridSizeY, WaterZeroBits)));
		c = vecFromBitsFree(wordsJoinLowFree(hi, wordsMergeLowFree(WaterZeroBits, *(int *)&WaterTileConsts.TileGridSizeX)));
		VU0_ASM("vopmula.xyz ACC, %1, %2" : "=j"(acc) : "j"(a), "j"(c));
		VU0_ASM("vopmsub.xyz %0, %0, %1" : "+j"(c) : "j"(a), "j"(acc));
		VU0_ASM("vmul.xyzw %0, %1, %1" : "=j"(prod) : "j"(c));
		normal->v = c;
		accSum2(prod);
		n.v = c;
		VU0_ASM("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(prod));
		len = vecBits(one);
		tmp[0] = one;
		qInvSqrt(one);
		if (len) {
			qWait();
			c = n.v;
			c = qScale3Free(c);
			n.v = c;
		} else {
			c = vecZero3Free();
			n.v = c;
			tmp[1] = c;
		}
		*normal = n;
	}
	return 1;
}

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
