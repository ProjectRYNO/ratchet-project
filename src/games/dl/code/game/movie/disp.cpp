#include "common.h"
#include "game_section.h"
#include "movie.h"
#include "gameglobals.h"

extern GSMEM GSmem __asm__("GSmem");
extern unsigned int textBuf[2];
extern volatile int isCountVblank;
extern volatile int vblankCount;
extern volatile int isFrameEnd;
extern volatile int oddeven;
extern volatile int handler_error;
extern volatile int displayFrame;
extern VoBuf *voBuf;

extern "C" {
	int sceGsSyncV(int);
	int sceGsSyncPath(int, int);
	volatile unsigned int *sceDmaGetChan(unsigned int);
	void sceDmaSend(volatile unsigned int *, void *);
}
void voBufDecCount(VoBuf *) __asm__("voBufDecCount");
VoTag *voBufGetTag(VoBuf *) __asm__("voBufGetTag");
void UpdateMovieOverlay(unsigned long *, bool) __asm__("UpdateMovieOverlay");

#define REG_GS_CSR (*(volatile unsigned long *)0x12001000)

static inline void Sync0()
{
	__asm__ volatile("sync");
}

static inline void EnableInterrupts()
{
	__asm__ volatile("ei");
}

namespace ns_setImageTag {
typedef unsigned char u8;
typedef unsigned int u32;

// Hardware GIF packet layout written by setImageTag: a 0x40-byte header
// followed by 0x60-byte per-tile packets and a 0x10-byte terminator.
struct GifTag {
	unsigned long tag;
	unsigned long reg;
};

struct GifImageHeader {
	GifTag tags[4];
};

struct GifImageCell {
	GifTag tags[5];
	u32 image_tag;
	u32 image_size;
	unsigned long next;
};

struct GifImageEnd {
	u32 tag;
	u32 size;
	u32 next;
	u32 addr;
};

extern u32 movie_frame_upload_packets[2] __asm__("textBuf");
extern int vram_frame_buffer_address[] __asm__("GSmem");
extern void dma_build_setup_chain(int, int) __asm__("UpdateMovieOverlay");

void setImageTag(void *packet, int pixels, int buffer_index, int width, int height) __asm__("setImageTag");
GAME_SECTION(setImageTag) void setImageTag(void *packet, int pixels, int buffer_index, int width, int height)
{
	u8 *p = (u8 *)packet;
	int rows = width >> 4;
	int cols = height >> 4;
	int i, j;
	u32 *q;
	int off;
	unsigned long c00, c10, c18, c28, c38, c40;
	((GifImageHeader *)p)->tags[0].tag = 0x10000003;
	((GifImageHeader *)p)->tags[0].reg = 0;
	((GifImageHeader *)p)->tags[1].tag = 0x1000000000000002UL;
	((GifImageHeader *)p)->tags[1].reg = 0xE;
	((GifImageHeader *)p)->tags[2].tag = ((unsigned long)((long)vram_frame_buffer_address[1] >> 8) << 32) | 0x8000000000000UL;
	((GifImageHeader *)p)->tags[2].reg = 0x50;
	((GifImageHeader *)p)->tags[3].tag = 0x1000000010UL;
	((GifImageHeader *)p)->tags[3].reg = 0x52;
	p += 0x40;
	for (i = 0; i < rows; i++) {
		for (j = 0; j < cols; j++) {
			c00 = 0x10000004;
			c10 = 0x1000000000000002UL;
			c18 = 0xE;
			c28 = 0x51;
			c38 = 0x53;
			c40 = 0x0800000000000040UL;
			((GifImageCell *)p)->tags[0].tag = c00;
			((GifImageCell *)p)->tags[0].reg = 0;
			((GifImageCell *)p)->tags[1].tag = c10;
			((GifImageCell *)p)->tags[1].reg = c18;
			((GifImageCell *)p)->tags[2].tag = (((unsigned long)(i << 4)) << 32) | (((unsigned long)(j << 4)) << 48);
			((GifImageCell *)p)->tags[2].reg = c28;
			((GifImageCell *)p)->tags[3].tag = 0;
			((GifImageCell *)p)->tags[3].reg = c38;
			((GifImageCell *)p)->tags[4].tag = c40;
			((GifImageCell *)p)->tags[4].reg = 0;
			((GifImageCell *)p)->image_tag = 0x30000040;
			((GifImageCell *)p)->image_size = pixels & 0x0FFFFFFF;
			((GifImageCell *)p)->next = 0;
			pixels += 0x400;
			p += 0x60;
		}
	}
	off = buffer_index << 2;
	((GifImageEnd *)p)->tag = 0x20000000;
	q = (u32 *)((u8 *)movie_frame_upload_packets + off);
	((GifImageEnd *)p)->size = *q;
	((GifImageEnd *)p)->next = 0;
	((GifImageEnd *)p)->addr = 0;
	dma_build_setup_chain((*q & 0x0FFFFFFF) | 0x20000000, 1);
}
} // ns_setImageTag

GAME_SECTION(vblankHandler) int vblankHandler(int val)
{
	volatile unsigned int *dmaGif_loadimage;
	VoTag *tag;

	dmaGif_loadimage = sceDmaGetChan(2);
	oddeven = (progressiveScan != 0) ? (oddeven ^ 1) : ((int)((REG_GS_CSR >> 0xd) & 1));
	if (isCountVblank != 0) {
		vblankCount = vblankCount + 1;
		handler_error = sceGsSyncPath(1, 0);
		if (handler_error == 0) {
			tag = voBufGetTag(voBuf);
			if (tag == 0) {
				Sync0();
				EnableInterrupts();
				return 0;
			}
			if (oddeven == 0 && tag->status == 2) {
				sceGsSyncPath(0, 0);
				UpdateMovieOverlay((unsigned long *)((textBuf[0] & 0xfffffff) | 0x20000000), false);
				sceDmaSend(dmaGif_loadimage, tag->v[0]);
				*(volatile int *)&tag->status = 1;
				displayFrame++;
			} else if (oddeven == 1 && tag->status == 1) {
				sceGsSyncPath(0, 0);
				UpdateMovieOverlay((unsigned long *)((textBuf[1] & 0xfffffff) | 0x20000000), false);
				sceDmaSend(dmaGif_loadimage, tag->v[1]);
				*(volatile int *)&tag->status = 0;
				displayFrame++;
				isFrameEnd = 1;
			}
		}
	}
	Sync0();
	EnableInterrupts();
	return 0;
}

GAME_SECTION(handler_endimage) int handler_endimage(int val)
{
	if (isFrameEnd != 0) {
		voBufDecCount(voBuf);
		isFrameEnd = 0;
	}
	Sync0();
	EnableInterrupts();
	return 0;
}

GAME_SECTION(startDisplay) void startDisplay(int waitEven)
{
	do {
		if (sceGsSyncV(0) != waitEven) break;
	} while (progressiveScan == 0);
	*(volatile int *)&isCountVblank = 1;
	*(volatile int *)&vblankCount = 0;
}

GAME_SECTION(endDisplay) void endDisplay()
{
	*(volatile int *)&isCountVblank = 0;
}
