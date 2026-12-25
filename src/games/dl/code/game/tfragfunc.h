#ifndef TFRAGFUNC_H
#define TFRAGFUNC_H

#include "vector.h"

struct TfragPatch { // 0x8
	/* 0x00 */ int *ptr;
	/* 0x04 */ int count;
};

struct Tfrag { // 0x40
	/* 0x00 */ BSphere bsphere;
	/* 0x10 */ void *data;
	/* 0x14 */ unsigned short lod_2_ofs;
	/* 0x16 */ unsigned short shared_ofs;
	/* 0x18 */ unsigned short lod_1_ofs;
	/* 0x1a */ unsigned short lod_0_ofs;
	/* 0x1c */ unsigned short tex_ofs;
	/* 0x1e */ unsigned short rgba_ofs;
	/* 0x20 */ char common_size;
	/* 0x21 */ char lod_2_size;
	/* 0x22 */ char lod_1_size;
	/* 0x23 */ char lod_0_size;
	/* 0x24 */ char lod_2_rgba_cnt;
	/* 0x25 */ char lod_1_rgba_cnt;
	/* 0x26 */ char lod_0_rgba_cnt;
	/* 0x27 */ char base_only;
	/* 0x28 */ char tex_cnt;
	/* 0x29 */ char rgba_size;
	/* 0x2a */ char rgba_verts_loc;
	/* 0x2b */ char occl_index_stash;
	/* 0x2c */ u8 msphere_cnt;
	/* 0x2d */ u8 flags;
	/* 0x2e */ short msphere_ofs;
	/* 0x30 */ short light_ofs;
	/* 0x32 */ short light_vert_start_off;
	/* 0x34 */ char dir_lights_one;
	/* 0x35 */ char dir_lights_upd;
	/* 0x36 */ unsigned short point_lights;
	/* 0x38 */ short cube_ofs;
	/* 0x3a */ short occl_index;
	/* 0x3c */ u8 vert_cnt;
	/* 0x3d */ char tri_cnt;
	/* 0x3e */ short mip_dist;
};

extern Tfrag *Tfrags __asm__("Tfrags");
extern int TfragCnt __asm__("TfragCnt");
extern float TfragRadius __asm__("TfragRadius");
extern float TfragDists[3] __asm__("TfragDists");
void SetTfragDists() __asm__("SetTfragDists");

#endif
