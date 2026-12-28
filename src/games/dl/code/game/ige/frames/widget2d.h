#ifndef IGE_WIDGET2D_H
#define IGE_WIDGET2D_H

struct Widget2D { // 0x20
	/* 0x00 */ short *positions;
	/* 0x04 */ short *uvs;
	/* 0x08 */ int *rgbas;
	/* 0x0c */ char *polys;
	/* 0x10 */ short vert_cnt;
	/* 0x12 */ short prim_cnt;
	/* 0x14 */ unsigned char prim_type;
	/* 0x15 */ char flags;
	/* 0x16 */ short frame_cnt;
	/* 0x18 */ int ipad[2];
};

#endif /* IGE_WIDGET2D_H */
