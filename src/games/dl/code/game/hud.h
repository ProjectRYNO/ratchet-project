#ifndef HUD_H
#define HUD_H

struct hud_header_t { // 0xb4
	/* 0x00 */ short icon_count;
	/* 0x02 */ short frame_count;
	/* 0x04 */ int icon_list_ofs;
	/* 0x08 */ int frame_list_ofs;
	/* 0x0c */ int pal_list_ofs;
	/* 0x10 */ int tex_list_ofs;
	/* 0x14 */ int pal_count[8];
	/* 0x34 */ int tex_count[8];
	/* 0x54 */ int bank_size[8];
	/* 0x74 */ char *bank_load[8];
	/* 0x94 */ int bank_handle[8];
};

struct icon_t { // 0x8
	/* 0x0 */ unsigned short id;
	/* 0x2 */ unsigned short len;
	/* 0x4 */ unsigned short start;
	/* 0x6 */ unsigned char animType;
	/* 0x7 */ unsigned char speed;
};

struct frame_t { // 0x4
	/* 0x0 */ short hPal;
	/* 0x2 */ short hTex;
};

struct frameTex_t { // 0x8
	/* 0x0 */ char *ram;
	/* 0x4 */ unsigned short gsram;
	/* 0x6 */ unsigned char uLog;
	/* 0x7 */ unsigned char vLog;
};

struct framePal_t { // 0x8
	/* 0x0 */ char *ram;
	/* 0x4 */ unsigned short gsram;
	/* 0x6 */ unsigned short pad;
};

struct hudGlobals { // 0x24
	/* 0x00 */ int zDraw;
	/* 0x04 */ char *heap;
	/* 0x08 */ char *heap_end;
	/* 0x0c */ hud_header_t *header;
	/* 0x10 */ icon_t *iconTable;
	/* 0x14 */ frame_t *frames;
	/* 0x18 */ frameTex_t *texs;
	/* 0x1c */ framePal_t *pals;
	/* 0x20 */ int noDraw;
};

#endif
