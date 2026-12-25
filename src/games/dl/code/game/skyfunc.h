#ifndef SKYFUNC_H
#define SKYFUNC_H

#include "vector.h"

typedef struct skySprite { // 0x20
	/* 0x00 */ unsigned char type;
	/* 0x01 */ char drawn;
	/* 0x02 */ char tex;
	/* 0x03 */ char gs_alpha;
	/* 0x04 */ int rgba;
	/* 0x08 */ float rot;
	/* 0x0c */ int user;
	/* 0x10 */ vec4 pos;
} skySprite_t;

typedef struct skyClusterDef { // 0x20
	/* 0x00 */ vec4 bsphere;
	/* 0x10 */ void *data;
	/* 0x14 */ short vert_cnt;
	/* 0x16 */ short tri_cnt;
	/* 0x18 */ short vert_ofs;
	/* 0x1a */ short st_ofs;
	/* 0x1c */ short tri_ofs;
	/* 0x1e */ short data_size;
} skyClusterDef_t;

typedef struct skyShellDef { // 0x10 + clusters
	/* 0x00 */ short cluster_cnt;
	/* 0x02 */ short flags;
	/* 0x04 */ short rotx;
	/* 0x06 */ short roty;
	/* 0x08 */ short rotz;
	/* 0x0a */ short rotdeltax;
	/* 0x0c */ short rotdeltay;
	/* 0x0e */ short rotdeltaz;
	/* 0x10 */ skyClusterDef_t clusters[1];
} skyShellDef_t;

typedef struct skyTexDef { // 0x10
	/* 0x00 */ u64 tex0;
	/* 0x08 */ u16 tex_ofs;
	/* 0x0a */ u16 pal_ofs;
	/* 0x0c */ short u_log;
	/* 0x0e */ short v_log;
} skyTexDef_t;

typedef struct skyDef { // 0x40
	/* 0x00 */ int pad;
	/* 0x04 */ short clear_screen;
	/* 0x06 */ short shell_cnt;
	/* 0x08 */ short sprite_cnt;
	/* 0x0a */ short sprite_max;
	/* 0x0c */ short tex_cnt;
	/* 0x0e */ short fx_cnt;
	/* 0x10 */ skyTexDef_t *tex_defs;
	/* 0x14 */ void *tex_data;
	/* 0x18 */ char *fx_list;
	/* 0x1c */ struct skySprite *sprites;
	/* 0x20 */ skyShellDef_t *shells[8];
} skyDef_t;

#endif /* SKYFUNC_H */
