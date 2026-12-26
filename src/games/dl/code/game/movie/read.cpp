#include "common.h"
#include "game_section.h"
#include "movie.h"

extern VideoDec *videoDec;
extern AudioDec *audioDec;
extern char D_3D31D0[] __asm__("D_3D31D0");

extern "C" void *memcpy(void *, const void *, unsigned int);

int copy2area(unsigned char *, int, unsigned char *, int, unsigned char *, int, unsigned char *, int) __asm__("copy2area");
void videoDecBeginPut(VideoDec *, unsigned char **, int *, unsigned char **, int *) __asm__("videoDecBeginPut");
int videoDecPutTs(VideoDec *, long, long, unsigned char *, int) __asm__("videoDecPutTs");
void videoDecEndPut(VideoDec *, int) __asm__("videoDecEndPut");
void ErrMessage(char *) __asm__("ErrMessage");
void audioDecBeginPut(AudioDec *, unsigned char **, int *, unsigned char **, int *) __asm__("audioDecBeginPut");
void audioDecEndPut(AudioDec *, int) __asm__("audioDecEndPut");

GAME_SECTION(videoCallback) int videoCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
	unsigned char *ps0;
	int s0;
	int s1;
	unsigned char *pd0;
	unsigned char *pd1;
	int d0;
	int d1;
	int len;
	int iVar2;

	ps0 = str->data;
	s0 = (int)data + ((ReadBuf *)data)->size - (int)ps0;
	if ((int)str->len < s0) {
		s0 = str->len;
	}
	s1 = str->len - s0;
	videoDecBeginPut(videoDec, &pd0, &d0, &pd1, &d1);
	len = copy2area((unsigned char *)(((unsigned int)pd0 & 0xfffffff) | 0x20000000), d0,
	                (unsigned char *)(((unsigned int)pd1 & 0xfffffff) | 0x20000000), d1,
	                ps0, s0, (unsigned char *)data, s1);
	if ((0 < len) && (iVar2 = videoDecPutTs(videoDec, str->pts, str->dts, pd0, len), iVar2 == 0)) {
		ErrMessage(D_3D31D0);
	}
	videoDecEndPut(videoDec, len);
	return 0 < len;
}

GAME_SECTION(pcmCallback) int pcmCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
	ReadBuf *rb;
	unsigned char *ps0;
	int s0;
	int s1;
	unsigned char *pd0;
	unsigned char *pd1;
	int d0;
	int d1;
	int len;
	int ret;

	rb = (ReadBuf *)data;
	ps0 = str->data + 4;
	if ((unsigned char *)rb + rb->size <= ps0) {
		ps0 = ps0 - rb->size;
	}
	len = str->len - 4;
	s0 = (int)((unsigned char *)rb + rb->size) - (int)ps0;
	if (len < s0) {
		s0 = len;
	}
	s1 = len - s0;
	audioDecBeginPut(audioDec, &pd0, &d0, &pd1, &d1);
	ret = copy2area(pd0, d0, pd1, d1, ps0, s0, (unsigned char *)data, s1);
	audioDecEndPut(audioDec, ret);
	return 0 < ret;
}

GAME_SECTION(copy2area) int copy2area(unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1)
{
	if (s0 + s1 > d0 + d1) return 0;
	if (s0 >= d0) {
		memcpy(pd0, ps0, d0);
		memcpy(pd1, ps0 + d0, s0 - d0);
		memcpy(pd1 + s0 - d0, ps1, s1);
	} else if (s1 >= d0 - s0) {
		memcpy(pd0, ps0, s0);
		memcpy(pd0 + s0, ps1, d0 - s0);
		memcpy(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
	} else {
		memcpy(pd0, ps0, s0);
		memcpy(pd0 + s0, ps1, s1);
	}
	return s0 + s1;
}
