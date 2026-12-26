#ifndef MOVIE_H
#define MOVIE_H

#include "../wad.h"

typedef unsigned int u_long128 __attribute__((mode(TI)));

struct ThreadParam { // 0x30
	/* 0x00 */ int status;
	/* 0x04 */ void (*entry)();
	/* 0x08 */ void *stack;
	/* 0x0c */ int stackSize;
	/* 0x10 */ void *gpReg;
	/* 0x14 */ int initPriority;
	/* 0x18 */ int currentPriority;
	/* 0x1c */ unsigned int attr;
	/* 0x20 */ unsigned int option;
	/* 0x24 */ int waitType;
	/* 0x28 */ int waitId;
	/* 0x2c */ int wakeupCount;
};

struct _sceDmaTag { // 0x10
	/* 0x0 */ unsigned short qwc;
	/* 0x2 */ unsigned char mark;
	/* 0x3 */ unsigned char id;
	/* 0x4 */ struct _sceDmaTag *next;
	/* 0x8 */ unsigned int p[2];
};

typedef struct _sceDmaTag sceDmaTag;

typedef struct { // 0x4
	/* 0x0:0 */ unsigned int DIR : 1;
	/* 0x0:1 */ unsigned int p0 : 1;
	/* 0x0:2 */ unsigned int MOD : 2;
	/* 0x0:4 */ unsigned int ASP : 2;
	/* 0x0:6 */ unsigned int TTE : 1;
	/* 0x0:7 */ unsigned int TIE : 1;
	/* 0x1:0 */ unsigned int STR : 1;
	/* 0x1:1 */ unsigned int p1 : 7;
	/* 0x2:0 */ unsigned int TAG : 16;
} tD_CHCR;

typedef struct { // 0x90
	/* 0x00 */ tD_CHCR chcr;
	/* 0x04 */ unsigned int p0[3];
	/* 0x10 */ void *madr;
	/* 0x14 */ unsigned int p1[3];
	/* 0x20 */ unsigned int qwc;
	/* 0x24 */ unsigned int p2[3];
	/* 0x30 */ sceDmaTag *tadr;
	/* 0x34 */ unsigned int p3[3];
	/* 0x40 */ void *as0;
	/* 0x44 */ unsigned int p4[3];
	/* 0x50 */ void *as1;
	/* 0x54 */ unsigned int p5[3];
	/* 0x60 */ unsigned int p6[4];
	/* 0x70 */ unsigned int p7[4];
	/* 0x80 */ void *sadr;
	/* 0x84 */ unsigned int p8[3];
} sceDmaChan;

typedef struct { // 0x10
	/* 0x0 */ unsigned int data;
	/* 0x4 */ unsigned int addr;
	/* 0x8 */ unsigned int size;
	/* 0xc */ unsigned int mode;
} sceSifDmaData;

typedef enum {
	sceMpegStrM2V = 0,
	sceMpegStrIPU = 1,
	sceMpegStrPCM = 2,
	sceMpegStrADPCM = 3,
	sceMpegStrDATA = 4
} sceMpegStrType;

typedef enum {
	sceMpegCbError = 0,
	sceMpegCbNodata = 1,
	sceMpegCbStopDMA = 2,
	sceMpegCbRestartDMA = 3,
	sceMpegCbBackground = 4,
	sceMpegCbTimeStamp = 5,
	sceMpegCbStr = 6
} sceMpegCbType;

typedef struct { // 0x20
	/* 0x00 */ sceMpegCbType type;
	/* 0x04 */ unsigned char *header;
	/* 0x08 */ unsigned char *data;
	/* 0x0c */ unsigned int len;
	/* 0x10 */ long pts;
	/* 0x18 */ long dts;
} sceMpegCbDataStr;

typedef struct { // 0x48
	/* 0x00 */ int width;
	/* 0x04 */ int height;
	/* 0x08 */ int frameCount;
	/* 0x10 */ long pts;
	/* 0x18 */ long dts;
	/* 0x20 */ unsigned long flags;
	/* 0x28 */ long pts2nd;
	/* 0x30 */ long dts2nd;
	/* 0x38 */ unsigned long flags2nd;
	/* 0x40 */ void *sys;
} sceMpeg;

typedef struct { // 0x18
	/* 0x00 */ long pts;
	/* 0x08 */ long dts;
	/* 0x10 */ int pos;
	/* 0x14 */ int len;
} TimeStamp;

typedef struct { // 0x24
	/* 0x00 */ unsigned int d4madr;
	/* 0x04 */ unsigned int d4tadr;
	/* 0x08 */ unsigned int d4qwc;
	/* 0x0c */ unsigned int d4chcr;
	/* 0x10 */ unsigned int d3madr;
	/* 0x14 */ unsigned int d3qwc;
	/* 0x18 */ unsigned int d3chcr;
	/* 0x1c */ unsigned int ipubp;
	/* 0x20 */ unsigned int ipuctrl;
} sceIpuDmaEnv;

typedef struct { // 0x60
	/* 0x00 */ u_long128 *data;
	/* 0x04 */ u_long128 *tag;
	/* 0x08 */ int n;
	/* 0x0c */ int dmaStart;
	/* 0x10 */ int dmaN;
	/* 0x14 */ int readBytes;
	/* 0x18 */ int buffSize;
	/* 0x1c */ sceIpuDmaEnv env;
	/* 0x40 */ int sema;
	/* 0x44 */ int isActive;
	/* 0x48 */ long totalBytes;
	/* 0x50 */ TimeStamp *ts;
	/* 0x54 */ int n_ts;
	/* 0x58 */ int count_ts;
	/* 0x5c */ int wt_ts;
} ViBuf;

typedef struct { // 0xb8
	/* 0x00 */ sceMpeg mpeg;
	/* 0x48 */ ViBuf vibuf;
	/* 0xa8 */ unsigned int state;
	/* 0xac */ int sema;
	/* 0xb0 */ int hid_endimage;
	/* 0xb4 */ int hid_vblank;
} VideoDec;

typedef struct { // 0x5000c
	/* 0x00000 */ unsigned char data[327680];
	/* 0x50000 */ int put;
	/* 0x50004 */ int count;
	/* 0x50008 */ int size;
} ReadBuf;

typedef struct { // 0xd0000
	/* 0x00000 */ unsigned char v[851968];
} VoData;

typedef struct { // 0x27e40
	/* 0x00000 */ int status;
	/* 0x00004 */ int buffer;
	/* 0x00008 */ int dummy[14];
	/* 0x00040 */ unsigned int v[2][20416];
} VoTag;

typedef struct { // 0x14
	/* 0x00 */ VoData *data;
	/* 0x04 */ VoTag *tag;
	/* 0x08 */ int write;
	/* 0x0c */ int count;
	/* 0x10 */ int size;
} VoBuf;

typedef struct { // 0x20
	/* 0x00 */ char id[4];
	/* 0x04 */ int size;
	/* 0x08 */ int type;
	/* 0x0c */ int rate;
	/* 0x10 */ int ch;
	/* 0x14 */ int interSize;
	/* 0x18 */ int loopStart;
	/* 0x1c */ int loopEnd;
} SpuStreamHeader;

typedef struct { // 0x8
	/* 0x0 */ char id[4];
	/* 0x4 */ int size;
} SpuStreamBody;

typedef struct _AudioDec { // 0x68
	/* 0x00 */ int state;
	/* 0x04 */ sceMpegStrType type;
	/* 0x08 */ SpuStreamHeader sshd;
	/* 0x28 */ SpuStreamBody ssbd;
	/* 0x30 */ int hdrCount;
	/* 0x34 */ unsigned char *data;
	/* 0x38 */ int put;
	/* 0x3c */ int count;
	/* 0x40 */ int size;
	/* 0x44 */ int totalBytes;
	/* 0x48 */ int iopBuff;
	/* 0x4c */ int iopBuffSize;
	/* 0x50 */ int totalBytesSent;
	/* 0x54 */ int iopZero;
	/* 0x58 */ int iopLastPos;
	/* 0x5c */ int iopPausePos;
	/* 0x60 */ int spuLastPos;
	/* 0x64 */ int spuPausePos;
} AudioDec;

typedef struct { // 0xc
	/* 0x0 */ int size;
	/* 0x4 */ unsigned char *iopBuf;
	/* 0x8 */ int pos;
} StrFile;

struct SemaParam { // 0x18
	/* 0x00 */ int currentCount;
	/* 0x04 */ int maxCount;
	/* 0x08 */ int initCount;
	/* 0x0c */ int numWaitThreads;
	/* 0x10 */ unsigned int attr;
	/* 0x14 */ unsigned int option;
};

typedef union { // 0x10
	/* 0x0 */ unsigned long q[2];
	/* 0x0 */ unsigned int i[4];
	/* 0x0 */ unsigned short s[8];
	/* 0x0 */ unsigned char c[16];
} QWORD;

typedef struct { // 0x8
	/* 0x0 */ sceMpegCbType type;
	/* 0x4 */ char *errMessage;
} sceMpegCbDataError;

typedef struct { // 0x18
	/* 0x00 */ sceMpegCbType type;
	/* 0x08 */ long pts;
	/* 0x10 */ long dts;
} sceMpegCbDataTimeStamp;

typedef union { // 0x20
	/* 0x00 */ sceMpegCbType type;
	/* 0x00 */ sceMpegCbDataError error;
	/* 0x00 */ sceMpegCbDataTimeStamp ts;
	/* 0x00 */ sceMpegCbDataStr str;
} sceMpegCbData;

typedef int (*sceMpegCallback)(sceMpeg *, sceMpegCbData *, void *);

#endif
