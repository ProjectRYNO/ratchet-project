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

#endif
