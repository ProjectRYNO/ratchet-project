#ifndef LEVELS_LOADERS_H
#define LEVELS_LOADERS_H

/*
 * Level data parsing that the mp image keeps in its game/loaders piece
 * (code/game/levels/mp/game/loaders.cpp): ParseLevel (func_004EA128) and the level header
 * types it walks. Types are from dltypes.txt; boot's own loaders.h is included by path, since
 * this header has the same file name.
 */

#include "types.h"
#include "globals.h"
#include "gameglobals.h"
#include "wad.h"
#include "mobyutil.h"
#include "mobyfunc.h"
#include "sound.h"
#include "../../loaders.h"

typedef struct datablock { // 0x8
	/* 0x0 */ s32 offset;
	/* 0x4 */ s32 length;
} datablock_t;

/* The level wad's data file header; LevelLoad.level_header_backup keeps a copy. */
struct leveldatawad { // 0x70
	/* 0x00 */ datablock moby8355_pvars;
	/* 0x08 */ datablock bin;
	/* 0x10 */ datablock lwad0;
	/* 0x18 */ datablock lwad1;
	/* 0x20 */ datablock hudwad_c[6];
	/* 0x50 */ datablock lwad2;
	/* 0x58 */ datablock art_instances;
	/* 0x60 */ datablock gameplay_core;
	/* 0x68 */ datablock global_nav_data;
};

/* A mission's data file header (LevelLoad.level_gameplay_mission). */
struct missiondatawad { // 0x10
	/* 0x0 */ datablock gameplay_mission_instances;
	/* 0x8 */ datablock gameplay_mission_classes;
};

/* The level header (lwad0), copied to MemSlots.vu1_chain[0]; offsets are from its start. */
struct LevelHeader { // 0xc0
	/* 0x00 */ s32 gs_ram_cnt;
	/* 0x04 */ s32 gs_ram_ofs;
	/* 0x08 */ s32 tfrag_ofs;
	/* 0x0c */ s32 occl_ofs;
	/* 0x10 */ s32 sky_main_ofs;
	/* 0x14 */ s32 coll_ofs;
	/* 0x18 */ s32 moby_class_cnt;
	/* 0x1c */ s32 moby_class_ofs;
	/* 0x20 */ s32 tie_class_cnt;
	/* 0x24 */ s32 tie_class_ofs;
	/* 0x28 */ s32 shrub_class_cnt;
	/* 0x2c */ s32 shrub_class_ofs;
	/* 0x30 */ s32 tfrag_tex_cnt;
	/* 0x34 */ s32 tfrag_tex_ofs;
	/* 0x38 */ s32 moby_tex_cnt;
	/* 0x3c */ s32 moby_tex_ofs;
	/* 0x40 */ s32 tie_tex_cnt;
	/* 0x44 */ s32 tie_tex_ofs;
	/* 0x48 */ s32 shrub_tex_cnt;
	/* 0x4c */ s32 shrub_tex_ofs;
	/* 0x50 */ s32 part_tex_cnt;
	/* 0x54 */ s32 part_tex_ofs;
	/* 0x58 */ s32 fx_tex_cnt;
	/* 0x5c */ s32 fx_tex_ofs;
	/* 0x60 */ s32 shared_tex_ofs;
	/* 0x64 */ s32 part_bank_ofs;
	/* 0x68 */ s32 fx_bank_ofs;
	/* 0x6c */ s32 part_defs_ofs;
	/* 0x70 */ s32 sound_remap_ofs;
	/* 0x74 */ s32 decomp_loc;
	/* 0x78 */ s32 light_cuboids_ofs;
	/* 0x7c */ s32 scene_view_size;
	/* 0x80 */ s32 unused_2;
	/* 0x84 */ s32 moby_gs_stash_cnt;
	/* 0x88 */ s32 comp_size;
	/* 0x8c */ s32 decomp_size;
	/* 0x90 */ s32 chrome_map_tex;
	/* 0x94 */ s32 chrome_map_pal;
	/* 0x98 */ s32 glass_map_tex;
	/* 0x9c */ s32 glass_map_pal;
	/* 0xa0 */ s32 unused_3;
	/* 0xa4 */ s32 heightmap_ofs;
	/* 0xa8 */ s32 occl_oct_ofs;
	/* 0xac */ s32 moby_gs_stash_list;
	/* 0xb0 */ s32 occl_rad_ofs;
	/* 0xb4 */ s32 moby_sound_remap_ofs;
	/* 0xb8 */ s32 occl_rad2_ofs;
	/* 0xbc */ s32 pads_c[1];
};

struct MobySoundRemapHeader { // 0x220
	/* 0x000 */ s32 remap_size;
	/* 0x004 */ s32 core_classes_ofs;
	/* 0x008 */ s32 mission_classes_ofs;
	/* 0x00c */ s32 remap_data_ofs;
	/* 0x010 */ s32 num_core_classes;
	/* 0x014 */ s32 pad32_0[3];
	/* 0x020 */ s32 num_mission_classes[128];
};

#endif /* LEVELS_LOADERS_H */
