#ifndef GLOBALS_H
#define GLOBALS_H

#include "vector.h"

struct QueueNode { // 0x8
	/* 0x00 */ int movieId;
	/* 0x04 */ int movieType;
};

struct MovieQueue { // 0x70
	/* 0x00 */ int intro;
	/* 0x04 */ short *pIntro;
	/* 0x08 */ QueueNode mItemsToPlay[10];
	/* 0x58 */ int mHead;
	/* 0x5c */ int mTail;
	/* 0x60 */ int mItemCount;
	/* 0x64 */ unsigned char mAborted;
	/* 0x68 */ int mTypeOfRequest;
	/* 0x6c */ unsigned char mLocked;
};

struct tTriMode { // 0x1c
	/* 0x00 */ int mode;
	/* 0x04 */ int tag;
	/* 0x08 */ int activeTimer;
	/* 0x0c */ int inactiveTimer;
	/* 0x10 */ short locked;
	/* 0x12 */ short screen;
	/* 0x14 */ void *funcPtr;
	/* 0x18 */ void *funcData;
};

struct MEMSLOTS { // 0xe4
	/* 0x00 */ void *os;
	/* 0x04 */ void *code;
	/* 0x08 */ void *base;
	/* 0x0c */ void *vu1_chain[2];
	/* 0x14 */ void *tie_cache;
	/* 0x18 */ void *moby_joint_cache;
	/* 0x1c */ void *joint_cache_entry_list;
	/* 0x20 */ void *level_base;
	/* 0x24 */ void *level_nav;
	/* 0x28 */ void *level_tfrag;
	/* 0x2c */ void *level_occl;
	/* 0x30 */ void *level_sky;
	/* 0x34 */ void *level_coll;
	/* 0x38 */ void *level_vram;
	/* 0x3c */ void *level_part_vram;
	/* 0x40 */ void *level_fx_vram;
	/* 0x44 */ void *level_mobys;
	/* 0x48 */ void *level_ties;
	/* 0x4c */ void *level_shrubs;
	/* 0x50 */ void *level_ratchet;
	/* 0x54 */ void *level_gameplay;
	/* 0x58 */ void *level_global_nav_data;
	/* 0x5c */ void *level_mission_load_buffer;
	/* 0x60 */ void *level_mission_pvar_buffer;
	/* 0x64 */ void *level_mission_class_buffer_1;
	/* 0x68 */ void *level_mission_class_buffer_2;
	/* 0x6c */ void *level_mission_moby_insts;
	/* 0x70 */ void *level_mission_moby_pvars;
	/* 0x74 */ void *level_mission_moby_groups;
	/* 0x78 */ void *level_mission_moby_shared;
	/* 0x7c */ void *level_art;
	/* 0x80 */ void *level_help;
	/* 0x84 */ void *level_tie_insts;
	/* 0x88 */ void *level_shrub_insts;
	/* 0x8c */ void *level_moby_insts;
	/* 0x90 */ void *level_moby_insts_backup;
	/* 0x94 */ void *level_moby_pvars;
	/* 0x98 */ void *level_moby_pvars_backup;
	/* 0x9c */ void *level_misc_insts;
	/* 0xa0 */ void *level_part_insts;
	/* 0xa4 */ void *level_moby_sound_remap;
	/* 0xa8 */ void *level_end;
	/* 0xac */ void *perm_base;
	/* 0xb0 */ void *perm_armor;
	/* 0xb4 */ void *perm_armor2;
	/* 0xb8 */ void *perm_skin;
	/* 0xbc */ void *perm_patch;
	/* 0xc0 */ void *hud;
	/* 0xc4 */ void *gui;
	/* 0xc8 */ void *net_overlay;
	/* 0xcc */ void *heap;
	/* 0xd0 */ void *stack;
	/* 0xd4 */ void *occl_points;
	/* 0xd8 */ void *occl_grids;
	/* 0xdc */ void *profile;
	/* 0xe0 */ void *debug;
};

/* retail code reaches MemSlots from vu1_chain[1] onward, and GeneralScratchBuffer after it, through the D_0023AB10 label (MemSlots + 0x10) */
struct MemSlotsUpper { // 0x40f0
	/* 0x00 */ void *vu1_chain1;
	/* 0x04 */ void *tie_cache;
	/* 0x08 */ void *moby_joint_cache;
	/* 0x0c */ void *joint_cache_entry_list;
	/* 0x10 */ void *level_base;
	/* 0x14 */ void *level_nav;
	/* 0x18 */ void *level_tfrag;
	/* 0x1c */ void *level_occl;
	/* 0x20 */ void *level_sky;
	/* 0x24 */ void *level_coll;
	/* 0x28 */ void *level_vram;
	/* 0x2c */ void *level_part_vram;
	/* 0x30 */ void *level_fx_vram;
	/* 0x34 */ void *level_mobys;
	/* 0x38 */ void *level_ties;
	/* 0x3c */ void *level_shrubs;
	/* 0x40 */ void *level_ratchet;
	/* 0x44 */ void *level_gameplay;
	/* 0x48 */ void *level_global_nav_data;
	/* 0x4c */ void *level_mission_load_buffer;
	/* 0x50 */ void *level_mission_pvar_buffer;
	/* 0x54 */ void *level_mission_class_buffer_1;
	/* 0x58 */ void *level_mission_class_buffer_2;
	/* 0x5c */ void *level_mission_moby_insts;
	/* 0x60 */ void *level_mission_moby_pvars;
	/* 0x64 */ void *level_mission_moby_groups;
	/* 0x68 */ void *level_mission_moby_shared;
	/* 0x6c */ void *level_art;
	/* 0x70 */ void *level_help;
	/* 0x74 */ void *level_tie_insts;
	/* 0x78 */ void *level_shrub_insts;
	/* 0x7c */ void *level_moby_insts;
	/* 0x80 */ void *level_moby_insts_backup;
	/* 0x84 */ void *level_moby_pvars;
	/* 0x88 */ void *level_moby_pvars_backup;
	/* 0x8c */ void *level_misc_insts;
	/* 0x90 */ void *level_part_insts;
	/* 0x94 */ void *level_moby_sound_remap;
	/* 0x98 */ void *level_end;
	/* 0x9c */ void *perm_base;
	/* 0xa0 */ void *perm_armor;
	/* 0xa4 */ void *perm_armor2;
	/* 0xa8 */ void *perm_skin;
	/* 0xac */ void *perm_patch;
	/* 0xb0 */ void *hud;
	/* 0xb4 */ void *gui;
	/* 0xb8 */ void *net_overlay;
	/* 0xbc */ void *heap;
	/* 0xc0 */ void *stack;
	/* 0xc4 */ void *occl_points;
	/* 0xc8 */ void *occl_grids;
	/* 0xcc */ void *profile;
	/* 0xd0 */ void *debug;
	/* 0xd4 */ unsigned char alignGap[0x1c];
	/* 0xf0 */ char GeneralScratchBuffer[16384];
};

struct MobyInstance;

struct COLLOUTPUT { // 0x80
	/* 0x00 */ void *grid;
	/* 0x04 */ int pad[3];
	/* 0x10 */ int call_cnt;
	/* 0x14 */ int damage_next;
	/* 0x18 */ MobyInstance *pMoby;
	/* 0x1c */ int poly;
	/* 0x20 */ vec4 ip;
	/* 0x30 */ vec4 push;
	/* 0x40 */ vec4 normal;
	/* 0x50 */ vec4 v0;
	/* 0x60 */ vec4 v1;
	/* 0x70 */ vec4 v2;
};

#endif
