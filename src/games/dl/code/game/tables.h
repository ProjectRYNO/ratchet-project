#ifndef TABLES_H
#define TABLES_H

typedef struct { // 0x18
	/* 0x00 */ short int oClasses[4];
	/* 0x08 */ short int localizationTag;
	/* 0x0a */ short int localizationDescTag;
	/* 0x0c */ short int localizationSizeTag;
	/* 0x0e */ short int localizationWorldTag;
	/* 0x10 */ short int barWidths[4];
} EnemyTypeTag;

struct vec4a { // 0x10
	/* 0x0 */ float x;
	/* 0x4 */ float y;
	/* 0x8 */ float z;
	/* 0xc */ float w;
} __attribute__((aligned(16)));

extern int tfrag_setup_consts[68] __asm__("tfrag_setup_consts");
extern int shrub_setup_consts[20] __asm__("shrub_setup_consts");
extern int shrub_near_setup_consts[32] __asm__("D_3DA2E0");
extern float part_constants[4] __asm__("part_constants");
extern unsigned int stripvif_head[20] __asm__("stripvif_head");

#endif
