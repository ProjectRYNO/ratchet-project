#include "common.h"
#include "game_section.h"
#include "movie.h"

extern AudioDec *audioDec;
extern VideoDec *videoDec;
extern VoBuf *voBuf;
extern VoData *voBufData;
extern VoTag *voBufTag;
extern u_long128 *viBufTag;
extern u_long128 *viBufData;
extern ReadBuf *readBuf;
extern unsigned char *mpegWork;
extern unsigned char *audioBuff;
extern char *videoDecStack;
struct MovieStampGlobals {
	TimeStamp *timeStamp;
	StrFile *infile;
};
extern MovieStampGlobals movieStampGlobals __asm__("timeStamp");
extern StrFile *infile;
extern int videoDecTh;
extern char _gp[] __asm__("_gp");
extern unsigned int textBuf[2];
extern volatile int displayFrame;
extern int g_easyAbort;

struct MoviePad {
	char pad[0x1a0];
	int bits;
	int bitsOn;
};

struct MovieHero {
	char pad[0x2f00];
	MoviePad *pPad;
};

extern MovieHero *g_Hero[];
extern MoviePad *pPad0;

int audioDecIsPreset(AudioDec *) __asm__("audioDecIsPreset");
void audioDecSend(AudioDec *) __asm__("audioDecSend");
void audioDecStart(AudioDec *) __asm__("audioDecStart");
void audioDecReset(AudioDec *) __asm__("audioDecReset");
int readBufCreate(ReadBuf *) __asm__("readBufCreate");
void readBufDelete(ReadBuf *) __asm__("readBufDelete");
int readBufBeginPut(ReadBuf *, unsigned char **) __asm__("readBufBeginPut");
int readBufEndPut(ReadBuf *, int) __asm__("readBufEndPut");
int readBufBeginGet(ReadBuf *, unsigned char **) __asm__("readBufBeginGet");
int readBufEndGet(ReadBuf *, int) __asm__("readBufEndGet");
void voBufCreate(VoBuf *, VoData *, VoTag *, int) __asm__("voBufCreate");
void voBufDelete(VoBuf *) __asm__("voBufDelete");
int voBufIsFull(VoBuf *) __asm__("voBufIsFull");
int videoDecCreate(VideoDec *, void *, int, void *, void *, int, TimeStamp *, int) __asm__("videoDecCreate");
int audioDecCreate(AudioDec *, unsigned char *, int, sceMpegStrType) __asm__("audioDecCreate");
int videoDecSetStream(VideoDec *, int, int, sceMpegCallback, void *) __asm__("videoDecSetStream");
int videoDecDelete(VideoDec *) __asm__("videoDecDelete");
int audioDecDelete(AudioDec *) __asm__("audioDecDelete");
unsigned int videoDecGetState(VideoDec *) __asm__("videoDecGetState");
void videoDecAbort(VideoDec *) __asm__("videoDecAbort");
int videoDecFlush(VideoDec *) __asm__("videoDecFlush");
int videoDecIsFlushed(VideoDec *) __asm__("videoDecIsFlushed");
int strFileOpen(StrFile *, int, int) __asm__("strFileOpen");
int strFileClose(StrFile *) __asm__("strFileClose");
int strFileRead(StrFile *, void *, int) __asm__("strFileRead");
void videoDecMain(void *) __asm__("videoDecMain");
int videoCallback(sceMpeg *, sceMpegCbDataStr *, void *) __asm__("videoCallback");
int pcmCallback(sceMpeg *, sceMpegCbDataStr *, void *) __asm__("pcmCallback");
void vblankHandler(int) __asm__("vblankHandler");
int handler_endimage(int) __asm__("handler_endimage");
void vsync_callback() __asm__("vsync_callback");
void UpdatePads() __asm__("UpdatePad___dupe2");
void startDisplay(int) __asm__("startDisplay");
void endDisplay() __asm__("endDisplay");
void SetMovieDrawSmallVIFChain(bool, bool) __asm__("SetMovieDrawSmallVIFChain");
void switchThread() __asm__("switchThread");
int isAudioOK() __asm__("isAudioOK");
void proceedAudio() __asm__("proceedAudio");
void initAll(int, int, int) __asm__("initAll");
void termAll() __asm__("termAll");
int readMpeg(VideoDec *, ReadBuf *, StrFile *) __asm__("readMpeg");

#define REG_DMAC_CTRL (*(volatile unsigned int *)0x1000E000)
#define REG_DMAC_STAT (*(volatile unsigned int *)0x1000E010)

extern "C" {
	int GetCurrentThreadPriority();
	void RotateThreadReadyQueue(int);
	int sceMpegInit();
	void sceGsSyncVCallback(void *);
	int AddDmacHandler(int, int (*)(int), int);
	int RemoveDmacHandler(int, int);
	int EnableDmac(int);
	int DisableDmac(int);
	int CreateThread(ThreadParam *);
	void StartThread(int, void *);
	void TerminateThread(int);
	void DeleteThread(int);
	int sceMpegDemuxPssRing(VideoDec *, unsigned char *, int, ReadBuf *, int);
}

GAME_SECTION(movie) unsigned int movie(int lsn, int size, void *(*allocator)(int, int), int language, int fullscreen)
{
	unsigned int *p;
	int i;
	unsigned int ret;

	mpegWork = (unsigned char *)allocator(0xec800, 0x40);
	infile = (StrFile *)allocator(0xc, 0x40);
	voBuf = (VoBuf *)allocator(0x14, 0x40);
	audioDec = (AudioDec *)allocator(0x68, 0x40);
	videoDec = (VideoDec *)allocator(0xb8, 0x40);
	viBufTag = (u_long128 *)allocator(0x1010, 0x40);
	movieStampGlobals.timeStamp = (TimeStamp *)allocator(0x3000, 0x40);
	p = textBuf;
	i = 1;
	do {
		*p++ = (unsigned int)allocator(0x4000, 0x80);
	} while (--i >= 0);
	videoDecStack = (char *)allocator(0x4000, 0x40);
	audioBuff = (unsigned char *)allocator(0xc000, 0x40);
	readBuf = (ReadBuf *)allocator(0x5000c, 0x40);
	voBufTag = (VoTag *)allocator(0x4fc80, 0x40);
	viBufData = (u_long128 *)allocator(0x80000, 0x40);
	voBufData = (VoData *)allocator(0x1a0000, 0x40);
	SetMovieDrawSmallVIFChain(fullscreen != 0, fullscreen != 0);
	initAll(lsn, size, language);
	ret = readMpeg(videoDec, readBuf, infile);
	termAll();
	g_easyAbort = g_easyAbort & ~0x80;
	return ret;
}

GAME_SECTION(readMpeg) int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file)
{
	unsigned char *put_ptr;
	unsigned char *get_ptr;
	int putsize;
	int getsize;
	int readrest;
	int writerest;
	int count;
	int isStarted;
	int isAudioStarted;
	int aborted;
	int canabort;
	register int abort asm("$18");
	long bits;
	long bitsOn;
	MovieHero *pHero;
	register MovieHero **ppHero asm("$4");
	int i;
	int *piStack_60;

	isAudioStarted = 0;
	canabort = 0;
	isStarted = 0;
	aborted = 0;
	readrest = file->size;
	writerest = file->size;
	displayFrame = 0;
	piStack_60 = &rb->put;
	while (readrest >= 5 && videoDecGetState(vd) != 3) {
		abort = 0;
		UpdatePads();
		bits = 0;
		bitsOn = 0;
		ppHero = g_Hero;
		i = 9;
		pHero = *ppHero;
		do {
			if (pHero && pHero->pPad) {
				bits |= pHero->pPad->bits;
				bitsOn |= pHero->pPad->bitsOn;
			}
			i--;
			pHero = *++ppHero;
		} while (i >= 0);
		bits |= pPad0->bits;
		bitsOn |= pPad0->bitsOn;
		if (bits == 0) {
			int bVar5 = 1;
			if (isStarted == 0) {
				bVar5 = canabort;
			}
			if (isAudioStarted) {
				canabort = bVar5;
			}
		}
		if (canabort) {
			abort = 0;
			if ((g_easyAbort & 0x80) == 0 && (g_easyAbort & ~0xC0) != 2) {
				if (bitsOn & 0x800) {
					abort = 1;
				}
			}
		}
		if (!isAudioStarted && displayFrame > 9) {
			isAudioStarted = 1;
			audioDecStart(audioDec);
		}
		if (abort != 0 && aborted == 0) {
			aborted = 1;
			videoDecAbort(videoDec);
		}
		if (!isAudioStarted && displayFrame > 9) {
			isAudioStarted = 1;
			audioDecStart(audioDec);
		}
		putsize = readBufBeginPut(rb, &put_ptr);
		if (writerest > 0 && putsize > 0xffff) {
			getsize = strFileRead(file, put_ptr, 0x10000);
			writerest -= getsize;
			readBufEndPut(rb, getsize);
		}
		switchThread();
		if (!isAudioStarted && displayFrame > 9) {
			isAudioStarted = 1;
			audioDecStart(audioDec);
		}
		getsize = readBufBeginGet(rb, &get_ptr);
		if (getsize > 0) {
			getsize = sceMpegDemuxPssRing(vd, get_ptr, getsize, rb, piStack_60[2]);
			readrest -= getsize;
			readBufEndGet(rb, getsize);
		}
		proceedAudio();
		if (!isAudioStarted && displayFrame > 9) {
			isAudioStarted = 1;
			audioDecStart(audioDec);
		}
		if (isStarted == 0) {
			count = voBufIsFull(voBuf);
			if (count != 0) {
				count = isAudioOK();
				if (count != 0) {
					startDisplay(1);
					isStarted = 1;
				}
			}
		}
	}
	while (videoDecFlush(vd) == 0) {
		proceedAudio();
		switchThread();
	}
	while (videoDecIsFlushed(vd) == 0 && videoDecGetState(vd) != 3) {
		proceedAudio();
		switchThread();
	}
	endDisplay();
	audioDecReset(audioDec);
	return aborted;
}

GAME_SECTION(switchThread) void switchThread()
{
	int priority = GetCurrentThreadPriority();
	RotateThreadReadyQueue(priority);
}

GAME_SECTION(isAudioOK) int isAudioOK()
{
	return audioDecIsPreset(audioDec);
}

GAME_SECTION(initAll) void initAll(int lsn, int size, int language)
{
	ThreadParam th_param;

	REG_DMAC_CTRL = REG_DMAC_CTRL | 3;
	REG_DMAC_STAT = 4;
	readBufCreate(readBuf);
	sceMpegInit();
	videoDecCreate(videoDec, ((void **)&viBufTag)[1], 0xec800, viBufData, viBufTag, 0x100, movieStampGlobals.timeStamp, 0x200);
	audioDecCreate(audioDec, (unsigned char *)((void **)&readBuf)[1], 0xc000, sceMpegStrADPCM);
	videoDecSetStream(videoDec, 0, 0, (sceMpegCallback)videoCallback, readBuf);
	videoDecSetStream(videoDec, 3, language, (sceMpegCallback)pcmCallback, readBuf);
	voBufCreate(voBuf, (VoData *)(((unsigned int)voBufData & 0xfffffff) | 0x20000000), (VoTag *)((void **)&voBufData)[1], 2);
	th_param.stack = ((void **)&viBufData)[1];
	th_param.stackSize = 0x4000;
	th_param.entry = (void (*)())videoDecMain;
	int priority = GetCurrentThreadPriority();
	void *gp = _gp;
	ThreadParam *p;
	__asm__("move %0,$29" : "=r"(p) : "r"(gp) : "memory");
	th_param.gpReg = gp;
	th_param.initPriority = priority;
	th_param.option = 0;
	videoDecTh = CreateThread(p);
	StartThread(videoDecTh, videoDec);
	strFileOpen(movieStampGlobals.infile, lsn, size);
	sceGsSyncVCallback((void *)vblankHandler);
	videoDec->hid_endimage = AddDmacHandler(2, handler_endimage, 0);
	EnableDmac(2);
}

GAME_SECTION(termAll) void termAll()
{
	readBufDelete(readBuf);
	voBufDelete(voBuf);
	TerminateThread(videoDecTh);
	DeleteThread(videoDecTh);
	DisableDmac(2);
	RemoveDmacHandler(2, videoDec->hid_endimage);
	sceGsSyncVCallback((void *)vsync_callback);
	videoDecDelete(videoDec);
	audioDecDelete(audioDec);
	strFileClose(infile);
	REG_DMAC_CTRL = REG_DMAC_CTRL & 0xfffffffd;
}

GAME_SECTION(ErrMessage) void ErrMessage(char *message)
{
}

GAME_SECTION(proceedAudio) void proceedAudio()
{
	audioDecSend(audioDec);
}
