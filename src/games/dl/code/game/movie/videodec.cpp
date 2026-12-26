#include "common.h"
#include "game_section.h"
#include "movie.h"

JUNK_ASM(func_004F1BE8, "\taddiu $29,$29,0x10\n\tnop\n");
JUNK_ASM(func_004F1D18, "\taddiu $29,$29,0x20\n\tnop\n");

extern VideoDec *videoDec;
extern VoBuf *voBuf;
extern char D_220920[] __asm__("D_220920");
extern char D_220918[] __asm__("D_220918");
extern char D_3D3230[] __asm__("D_3D3230");
extern char D_3D3248[] __asm__("D_3D3248");

extern "C" {
	int printf(const char *, ...);
	int sceMpegCreate(void *, void *, int);
	int sceMpegAddCallback(void *, int, void *, void *);
	int sceMpegAddStrCallback(void *, int, int, sceMpegCallback, void *);
	int sceMpegDelete(void *);
	int sceMpegIsRefBuffEmpty(void *);
	int sceMpegReset(void *);
	int sceMpegIsEnd(void *);
	int sceMpegGetPicture(void *, void *, int);
}

void viBufCreate(ViBuf *, void *, void *, int, TimeStamp *, int) __asm__("viBufCreate");
void viBufReset(ViBuf *) __asm__("viBufReset");
void viBufBeginPut(ViBuf *, unsigned char **, int *, unsigned char **, int *) __asm__("viBufBeginPut");
void viBufEndPut(ViBuf *, int) __asm__("viBufEndPut");
int viBufAddDMA(ViBuf *) __asm__("viBufAddDMA");
void viBufStopDMA(ViBuf *) __asm__("viBufStopDMA");
void viBufRestartDMA(ViBuf *) __asm__("viBufRestartDMA");
void viBufDelete(ViBuf *) __asm__("viBufDelete");
int viBufCount(ViBuf *) __asm__("viBufCount");
void viBufFlush(ViBuf *) __asm__("viBufFlush");
int viBufPutTs(ViBuf *, TimeStamp *) __asm__("viBufPutTs");
int viBufGetTs(ViBuf *, TimeStamp *) __asm__("viBufGetTs");

void voBufReset(VoBuf *) __asm__("voBufReset");
VoData *voBufGetData(VoBuf *) __asm__("voBufGetData");
void voBufIncCount(VoBuf *) __asm__("voBufIncCount");
void switchThread() __asm__("switchThread");
void ErrMessage(char *) __asm__("ErrMessage");
void setImageTag(unsigned int *, void *, int, int, int) __asm__("setImageTag");

int mpegError(sceMpeg *, sceMpegCbDataError *, void *);
int mpegNodata(sceMpeg *, sceMpegCbData *, void *);
int mpegStopDMA(sceMpeg *, sceMpegCbData *, void *);
int mpegRestartDMA(sceMpeg *, sceMpegCbData *, void *);
int mpegTS(sceMpeg *, sceMpegCbDataTimeStamp *, void *);
void videoDecReset(VideoDec *);
int videoDecBeginPut___dupe2(VideoDec *);
int decBs0(void *) __asm__("decBs0");
int cpy2area(unsigned char *, int, unsigned char *, int, unsigned char *, int, unsigned char *, int) __asm__("cpy2area");
extern "C" void *memcpy(void *, const void *, unsigned int);

GAME_SECTION(videoDecCreate) int videoDecCreate(VideoDec *vd, unsigned char *mpegWork, int mpegWorkSize, unsigned short *data, unsigned short *tag, int tagSize, TimeStamp *pts, int n_pts)
{
	sceMpegCreate(vd, mpegWork, mpegWorkSize);
	sceMpegAddCallback(vd, 0, (void *)mpegError, 0);
	sceMpegAddCallback(vd, 1, (void *)mpegNodata, 0);
	sceMpegAddCallback(vd, 2, (void *)mpegStopDMA, 0);
	sceMpegAddCallback(vd, 3, (void *)mpegRestartDMA, 0);
	sceMpegAddCallback(vd, 5, (void *)mpegTS, 0);
	videoDecReset(vd);
	viBufCreate(&vd->vibuf, data, tag, tagSize, pts, n_pts);
	return 1;
}

GAME_SECTION(videoDecSetStream) int videoDecSetStream(VideoDec *vd, int strType, int ch, sceMpegCallback cb, void *data)
{
	sceMpegAddStrCallback(vd, strType, ch, cb, data);
	return 1;
}

GAME_SECTION(videoDecBeginPut) void videoDecBeginPut(VideoDec *vd, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1)
{
	viBufBeginPut(&vd->vibuf, ptr0, len0, ptr1, len1);
}

GAME_SECTION(videoDecEndPut) void videoDecEndPut(VideoDec *vd, int size)
{
	viBufEndPut(&vd->vibuf, size);
}

GAME_SECTION(videoDecReset) void videoDecReset(VideoDec *vd)
{
	vd->state = 0;
}

GAME_SECTION(videoDecDelete) int videoDecDelete(VideoDec *vd)
{
	viBufDelete(&vd->vibuf);
	sceMpegDelete(vd);
	return 1;
}

GAME_SECTION(videoDecAbort) void videoDecAbort(VideoDec *vd)
{
	vd->state = 1;
}

GAME_SECTION(videoDecGetState) unsigned int videoDecGetState(VideoDec *vd)
{
	return vd->state;
}

GAME_SECTION(videoDecSetState) unsigned int videoDecSetState(VideoDec *vd, unsigned int state)
{
	unsigned int old = vd->state;
	vd->state = state;
	return old;
}

GAME_SECTION(videoDecPutTs) int videoDecPutTs(VideoDec *vd, long pts_val, long dts_val, unsigned char *start, int len)
{
	TimeStamp ts;

	ts.pts = pts_val;
	ts.dts = dts_val;
	ts.pos = (int)start - (int)vd->vibuf.data;
	ts.len = len;
	return viBufPutTs(&videoDec->vibuf, &ts);
}

GAME_SECTION(videoDecBeginPut___dupe2) int videoDecBeginPut___dupe2(VideoDec *vd)
{
	return viBufCount(&vd->vibuf);
}

GAME_SECTION(videoDecFlush) int videoDecFlush(VideoDec *vd)
{
	unsigned char seq_end_code[4];
	unsigned char *pd0;
	unsigned char *pd1;
	int d0;
	int d1;

	memcpy(seq_end_code, D_220918, 4);
	videoDecBeginPut(vd, &pd0, &d0, &pd1, &d1);
	if (d0 + d1 < 4) return 0;
	int len = cpy2area((unsigned char *)(((unsigned int)pd0 & 0x0fffffff) | 0x20000000), d0,
	                   (unsigned char *)(((unsigned int)pd1 & 0x0fffffff) | 0x20000000), d1,
	                   seq_end_code, 4, 0, 0);
	videoDecEndPut(videoDec, len);
	viBufFlush(&vd->vibuf);
	if (vd->state == 0) vd->state = 2;
	return 1;
}

GAME_SECTION(videoDecIsFlushed) int videoDecIsFlushed(VideoDec *vd)
{
	int ret = 0;
	if (videoDecBeginPut___dupe2(vd) == 0) {
		ret = sceMpegIsRefBuffEmpty(vd) != 0;
	}
	return ret;
}

GAME_SECTION(videoDecMain) void videoDecMain(void *pvd)
{
	viBufReset((ViBuf *)((int)pvd + 0x48));
	voBufReset(voBuf);
	decBs0(pvd);
	while (*(volatile int *)&voBuf->count != 0) {
	}
	videoDecSetState((VideoDec *)pvd, 3);
}

namespace ns_decBs0 {
typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Video {
	u8 *pixels;
	u8 *packets;
	u8 p8[8];
	s32 count;
} Video;
extern Video *movie_frame_queue __asm__("voBuf");
extern char str_sce_mpeg_get_picture_decode_error[] __asm__("D_3D3248");
extern char str_decode_thread_aborted[] __asm__("D_3D3230");
extern void movie_thread_yield(void) __asm__("switchThread");
extern void *vo_buf_get_data(Video *) __asm__("voBufGetData");
extern int mpeg_get_picture(void *, const void *, unsigned int) __asm__("sceMpegGetPicture");
extern void movie_report_error(char *) __asm__("ErrMessage");
extern void movie_build_frame_upload(void *, u32, s32, s32, s32) __asm__("setImageTag");
extern void vo_buf_inc_count(Video *) __asm__("voBufIncCount");
extern int mpeg_is_end(void *) __asm__("sceMpegIsEnd");
extern unsigned int video_dec_get_state(void *) __asm__("videoDecGetState");
extern int libc_printf(const char *, ...) __asm__("printf");
extern int mpeg_reset(void *) __asm__("sceMpegReset");

int decBs0(void *decoder) __asm__("decBs0");
GAME_SECTION(decBs0) int decBs0(void *decoder)
{
	s32 result = 1;
	void *frame_pixels;
	s32 i;
	s32 width, height;
	Video *vo_buf;
	while (!mpeg_is_end(decoder)) {
		if (video_dec_get_state(decoder) == 1) {
			result = -1;
			libc_printf(str_decode_thread_aborted);
			break;
		}
		while ((frame_pixels = vo_buf_get_data(movie_frame_queue)) == (void *)0) {
			movie_thread_yield();
		}
		if (mpeg_get_picture(decoder, frame_pixels, 0x340) < 0)
			movie_report_error(str_sce_mpeg_get_picture_decode_error);
		if (*(s32 *)((u32)decoder + 8) == 0) {
			width = *(s32 *)decoder;
			height = *(s32 *)((u32)decoder + 4);
			i = 0;
			vo_buf = movie_frame_queue;
			if (i < vo_buf->count) {
				do {
					movie_build_frame_upload(vo_buf->packets + (u32)i * 0x27E40 + 0x40,
								  (u32)vo_buf->pixels + (u32)i * 0xD0000, 0, width, height);
					movie_build_frame_upload(movie_frame_queue->packets + (u32)i * 0x27E40 + 0x13F40,
								  (u32)movie_frame_queue->pixels + (u32)i * 0xD0000, 1, width, height);
					++i;
					vo_buf = movie_frame_queue;
				} while (i < vo_buf->count);
			}
		}
		vo_buf_inc_count(movie_frame_queue);
		movie_thread_yield();
	}
	mpeg_reset(decoder);
	return result;
}
} // ns_decBs0

GAME_SECTION(mpegError) int mpegError(sceMpeg *mp, sceMpegCbDataError *cberror, void *anyData)
{
	printf(D_220920, cberror->errMessage);
	return 1;
}

GAME_SECTION(mpegNodata) int mpegNodata(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
	switchThread();
	viBufAddDMA(&videoDec->vibuf);
	return 1;
}

GAME_SECTION(mpegStopDMA) int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
	viBufStopDMA(&videoDec->vibuf);
	return 1;
}

GAME_SECTION(mpegRestartDMA) int mpegRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData)
{
	viBufRestartDMA(&videoDec->vibuf);
	return 1;
}

GAME_SECTION(mpegTS) int mpegTS(sceMpeg *mp, sceMpegCbDataTimeStamp *cbts, void *anyData)
{
	TimeStamp ts;

	viBufGetTs(&videoDec->vibuf, &ts);
	cbts->pts = ts.pts;
	cbts->dts = ts.dts;
	return 1;
}

GAME_SECTION(cpy2area) int cpy2area(unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1)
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
