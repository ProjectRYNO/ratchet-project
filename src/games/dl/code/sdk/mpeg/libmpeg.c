#include "common.h"
#include "libmpeg.h"

/* Recovered directly from the retail boot instructions; no vendor source. */
#define MPEG_SECTION(name) __attribute__((section(".mpeg_" #name)))

/* Functions not yet recovered, and original padding words, stay in their own slots. */
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
	__asm__(".section .mpeg_" #NAME ",\"ax\",@progbits\n" \
		".set noat\n.set noreorder\n" \
		".include \"" FOLDER "/" #NAME ".s\"\n" \
		".set reorder\n.set at\n.text\n")
#endif

extern int _getpic(mpeg_t *);
extern void _clearEach(mpegInternal_t *);
extern int DIntr(void);
extern int EIntr(void);
void setD3_CHCR(unsigned int value);
void setD4_CHCR(unsigned int value);
extern void sceIpuInit(void);
extern const char sdkMpegErrFormat[];
extern const char sdkMpegErrSpatialScalable[];
extern const char sdkMpegErrSequenceScalable[];
extern const char sdkMpegErrAlloc[];
extern const char sdkMpegErrFlush[];
extern const char sdkMpegErrUnknownBuffType[];
extern const char sdkMpegErrPictureData[];
extern const char sdkMpegErrPictureStructure[];
extern void scePrintf(const char *, ...);
extern int sceSnprintf(char *, int, const char *, ...);
extern void sceIpuRestartDMA(mpegIpuDmaEnv_t *);
extern void sceIpuStopDMA(mpegIpuDmaEnv_t *);
extern int sceIpuSync(int, int);
extern void _sceMpegWaitIpuIdle(mpegInternal_t *);
extern long _sceMpegWaitIpuIdle64(mpegInternal_t *);
extern int _decodeOrSkipField(mpeg_t *, void *, int);
extern int _decodeOrSkipFrame(mpeg_t *, void *, int);
extern int _sceMpegDispatchMpegCallback(mpeg_t *, mpegCbData_t *);
extern void _dispRefImage(mpegInternal_t *, mpegPicture_t *, int);
extern void _dispRefImageField(mpegInternal_t *, mpegPicture_t *, mpegPicture_t *, int);
extern int _sceMpegPictureData0(mpegInternal_t *);
void _sceMpegError(mpegInternal_t *sys, const char *message);
void _waitIpuIdle(mpegInternal_t *sys);
void _sceMpegFlushBuf(mpegInternal_t *sys, int bits);
void _flushBuf___dupe2(mpegInternal_t *sys, int bits);
void _waitIpuIdle___dupe2(mpegInternal_t *sys);
extern long _sceMpegWaitIpuIdle64(mpegInternal_t *);
extern void _sequenceHeader(mpegInternal_t *);
extern const mpegExtTable_t sdkMpegExtTable;
extern const char sdkMpegErrTemporalScalable[];
extern const char sdkMpegErrUnknownExtension[];
extern const char sdkMpegErrBdec[];
extern const char sdkMpegErrQuantIntra[];
extern const char sdkMpegErrQuantNonIntra[];
extern const char sdkMpegErrChroma[];
extern const char sdkMpegErrProfile[];
void flushByteBoundary(mpegInternal_t *sys);
void flushBuf32(mpegInternal_t *sys);
unsigned int _sceMpegPeepBit(mpegInternal_t *sys, int bits);
unsigned int _sceMpegNextBit(mpegInternal_t *sys, int bits);
void _extensionAndUserData(mpegInternal_t *sys);
void _pictureHeader(mpegInternal_t *sys);
void _groupOfPicturesHeader(mpegInternal_t *sys);
#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CTRL (*(volatile int *)0x10002010)
#define IPU_IN_FIFO (*(volatile mpegQword *)0x10007010)
extern volatile mpegQword sdkIpuVlcTable[5];
extern volatile mpegQword sdkIpuCscTable[2];
void setD4_CHCR___dupe2(unsigned int value);
extern void *memset(void *, int, unsigned int);
extern const char sdkMpegErrWorkSize[];
extern const char sdkMpegErrBstagAlign[];
extern const char sdkMpegErrIdctAlign[];
extern void _clearOnce(mpegInternal_t *);
int sceMpegReset(mpeg_t *mp);
int sceMpegClearRefBuff(mpeg_t *mp);
void _sceMpegError1(mpegInternal_t *sys, const char *format, int value);
void _sceMpegAlalcInit(mpegAlalc_t *a, unsigned int base, int size);
void _sceMpegAlalcSetDynamic(mpegAlalc_t *a);
unsigned int _sceMpegAlalcAlloc(mpegInternal_t *sys, mpegAlalc_t *a, unsigned int size, unsigned int align);
int _sceMpegDefaultStopDMA(mpeg_t *mp);
int _sceMpegDefaultRestartDMA(mpeg_t *mp);
extern int _sceMpegDispatchMpegCbNodata(mpeg_t *);
extern void _motionVector(mpegInternal_t *, int *, int *, int, int, int, int, int);
/* D15: retail reads $gp through a volatile move that also orders the surrounding stores. */
#define GET_GP(x) __asm__ volatile("move %0, $28" : "=r"(x))
#define GET_GP_MEM(x) __asm__ volatile("move %0, $28" : "=r"(x) : : "memory")
/* D16: retail swaps $gp as one move pair around the callback. */
static inline int changeGp(int gp)
{
	int old;
	__asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
	return old;
}
extern mpegStrId_t sdkMpegStrIds[10];
/* EXTERNS */

void MPEG_SECTION(_dualPrimeVector) _dualPrimeVector(mpegInternal_t *sys, int dmv[][2], int *dmvector, int mvx, int mvy)
{
	if (sys->pictureStructure == 3) {
		if (sys->topFieldFirst) {
			dmv[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
			dmv[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
			dmv[1][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
			dmv[1][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
		} else {
			dmv[0][0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
			dmv[0][1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
			dmv[1][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
			dmv[1][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
		}
	} else {
		dmv[0][0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
		dmv[0][1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
		if (sys->pictureStructure == 1) dmv[0][1]--;
		else dmv[0][1]++;
	}
}

extern int DIntr(void);
extern int EIntr(void);

extern void _sceMpegError(mpegInternal_t *sys, const char *message);
extern void _sceMpegError1(mpegInternal_t *sys, const char *format, int value);
extern void _dualPrimeVector(mpegInternal_t *sys, int dmv[][2], int *dmvector, int mvx, int mvy);
extern unsigned int _sceMpegNextBit(mpegInternal_t *sys, int bits);
extern void _waitIpuIdle(mpegInternal_t *sys);
extern long _sceMpegWaitIpuIdle64(mpegInternal_t *sys);
extern void _copyRefImage(unsigned char *dst, unsigned char *src);
extern void _copyAddRefImage(unsigned char *dst, unsigned char *prediction, unsigned char *differences);

extern const char sdkMpegErrMotionTypeA[];
extern const char sdkMpegErrMotionTypeB[];
extern const char sdkMpegErrMotionTypeC[];
extern const char sdkMpegErrInvalidMotionTypeIgnored[];
extern const char sdkMpegErrIntraSkipMb[];
extern const char sdkMpegErrSkippedMacroblockInI[];

extern mpegMcOpFunc sdkMpegLumaMotionTable[8];
extern mpegMcOpFunc sdkMpegChromaMotionTable[8];
extern unsigned long sdkMpegReferenceDmaChain[64];

void _getAllRefs(mpegInternal_t *d, int bx, int by, int mb_type, int motion_type,
		int pmv[2][2][2], int mvfs[2][2], int *dmvector);
void _getRef0(mpegInternal_t *decoder, mpegPicture_t *reference, int source_field,
		int dest_field, int y_offset, int height, int base_x, int base_y,
		int mv_x, int mv_y, int field_shift, int average);
void dmaRefImage(mpegInternal_t *dec);

/* Predictor view used by _skipMB0: the first and second forward vectors inside
 * the motion-vector predictor array (pmv[2][2][2]). */
typedef struct mpegMotionPredictors {
	/* 0x00 */ int firstForwardX;
	/* 0x04 */ int firstForwardY;
	/* 0x08 */ int pad08[2];
	/* 0x10 */ int secondForwardX;
	/* 0x14 */ int secondForwardY;
} mpegMotionPredictors_t;

/* All valid reference pictures for one macroblock: sets up the luma/chroma
 * prediction operations for forward, backward and dual-prime prediction. */
void MPEG_SECTION(_getAllRefs) _getAllRefs(mpegInternal_t *d, int bx, int by, int mb_type, int motion_type,
		int pmv[2][2][2], int mvfs[2][2], int *dmvector)
{
	int dmv[2][2];
	mpegPicture_t *refs[2][2];
	int one = 1;
	int avg;
	int currentfield;
	int same = one;

	avg = 0;
	d->mcBlocks[d->currentBuffer].count = 0;
	if ((mb_type & 8) || d->pictureCodingType == 2) {
		if (d->pictureStructure == 3) {
			if (motion_type == 2 || !(mb_type & 8)) {
				_getRef0(d, d->refs.pastFrame, 0, 0, 0, 16, bx, by, pmv[0][0][0],
					pmv[0][0][1], 0, 0);
			} else if (motion_type == same) {
				_getRef0(d, d->refs.pastFrame, mvfs[0][0], 0, 0, 8, bx, by,
					pmv[0][0][0], pmv[0][0][1] >> 1, same, 0);
				_getRef0(d, d->refs.pastFrame, mvfs[1][0], 1, 0, 8, bx, by,
					pmv[1][0][0], pmv[1][0][1] >> 1, same, 0);
			} else if (motion_type == 3) {
				_dualPrimeVector(d, dmv, dmvector, pmv[0][0][0], pmv[0][0][1] >> 1);
				_getRef0(d, d->refs.pastFrame, 0, 0, 0, 8, bx, by, pmv[0][0][0],
					pmv[0][0][1] >> 1, same, 0);
				_getRef0(d, d->refs.pastFrame, 1, 0, 0, 8, bx, by, dmv[0][0],
					dmv[0][1], same, one);
				_getRef0(d, d->refs.pastFrame, 1, 1, 0, 8, bx, by, pmv[0][0][0],
					pmv[0][0][1] >> 1, same, 0);
				_getRef0(d, d->refs.pastFrame, 0, 1, 0, 8, bx, by, dmv[1][0],
					dmv[1][1], same, one);
			} else {
				_sceMpegError1(d, sdkMpegErrMotionTypeA, motion_type);
			}
		} else {
			currentfield = d->pictureStructure == 2;
			refs[0][0] = d->refs.pastTop;
			refs[0][1] = d->refs.pastBottom;
			refs[1][0] = d->refs.futureTop;
			refs[1][1] = d->refs.futureBottom;
			one = 2;
			same = 0;
			if (d->pictureCodingType == one && d->secondField) {
				same = currentfield != mvfs[0][0];
			}
			if (motion_type == 1 || !(mb_type & 8)) {
				_getRef0(d, refs[same][mvfs[0][0]], 0, 0, 0, 16, bx, by,
					pmv[0][0][0], pmv[0][0][1], 0, 0);
			} else if (motion_type == 2) {
				_getRef0(d, refs[same][mvfs[0][0]], 0, 0, 0, 8, bx, by,
					pmv[0][0][0], pmv[0][0][1], 0, 0);
				same = d->pictureCodingType == motion_type && d->secondField &&
				       currentfield != mvfs[1][0];
				_getRef0(d, refs[same][mvfs[1][0]], 0, 0, 8, 8, bx, by,
					pmv[1][0][0], pmv[1][0][1], 0, 0);
			} else if (motion_type == 3) {
				same = d->secondField ? motion_type - 2 : 0;
				_dualPrimeVector(d, dmv, dmvector, pmv[0][0][0], pmv[0][0][1]);
				_getRef0(d, refs[0][currentfield], 0, 0, 0, 16, bx, by,
					pmv[0][0][0], pmv[0][0][1], 0, 0);
				_getRef0(d, refs[same][!currentfield], 0, 0, 0, 16, bx, by,
					dmv[0][0], dmv[0][1], 0, 1);
			} else {
				_sceMpegError1(d, sdkMpegErrMotionTypeB, motion_type);
			}
		}
		avg = 1;
	}
	if (mb_type & 4) {
		if (d->pictureStructure == 3) {
			same = 1;
			if (motion_type == 2) {
				_getRef0(d, d->refs.futureFrame, 0, 0, 0, 16, bx, by, pmv[0][1][0],
					pmv[0][1][1], 0, avg);
			} else {
				_getRef0(d, d->refs.futureFrame, mvfs[0][1], 0, 0, 8, bx, by,
					pmv[0][1][0], pmv[0][1][1] >> 1, same, avg);
				_getRef0(d, d->refs.futureFrame, mvfs[1][1], 1, 0, 8, bx, by,
					pmv[1][1][0], pmv[1][1][1] >> 1, same, avg);
			}
		} else if (motion_type == 1) {
			_getRef0(d, mvfs[0][1] ? d->refs.futureBottom : d->refs.futureTop, 0, 0, 0,
				16, bx, by, pmv[0][1][0], pmv[0][1][1], 0, avg);
		} else if (motion_type == 2) {
			_getRef0(d, mvfs[0][1] ? d->refs.futureBottom : d->refs.futureTop, 0, 0, 0,
				8, bx, by, pmv[0][1][0], pmv[0][1][1], 0, avg);
			_getRef0(d, mvfs[1][1] ? d->refs.futureBottom : d->refs.futureTop, 0, 0, 8,
				8, bx, by, pmv[1][1][0], pmv[1][1][1], 0, avg);
		} else {
			_sceMpegError1(d, sdkMpegErrMotionTypeC, motion_type);
		}
	}
}

/* Starts reconstruction of one macroblock: for a predicted block sets up the
 * prediction and starts the reference fetch; for an intra block only waits for
 * the pending DMA, then records the destination and flags. Returns 0 on an
 * invalid motion type. */
int MPEG_SECTION(_motionComp0) _motionComp0(mpegInternal_t *decoder, int mb_address, int arg1,
		int mb_type, int motion_type, int *motion_vectors, int *fs, int *a7)
{
	int var1;
	int mb_x;
	int mb_y;
	mpegPicture_t *p;
	int px;
	int py;

	var1 = mb_type & 1;
	mb_y = mb_address / decoder->mbWidth;
	mb_x = mb_address % decoder->mbWidth;
	px = mb_x << 4;
	py = mb_y << 4;
	if (var1) {
		while ((*(volatile unsigned int *)0x1000D400 >> 8) & 1) {
		}
		decoder->mcBlocks[decoder->currentBuffer].predicted = 0;
	} else {
		if ((unsigned int)(motion_type - 1) >= 3) {
			_sceMpegError1(decoder, sdkMpegErrInvalidMotionTypeIgnored, motion_type);
			decoder->error = 1;
			return 0;
		}
		_getAllRefs(decoder, px, py, mb_type, motion_type, (int (*)[2][2])motion_vectors,
			(int (*)[2])fs, a7);
		while ((*(volatile unsigned int *)0x1000D400 >> 8) & 1) {
		}
		dmaRefImage(decoder);
		decoder->mcBlocks[decoder->currentBuffer].predicted = 1;
	}
	if (arg1 == 1 && (mb_type & 2)) {
		decoder->mcBlocks[decoder->currentBuffer].fieldMotion = arg1;
	} else {
		decoder->mcBlocks[decoder->currentBuffer].fieldMotion = 0;
	}
	decoder->mcBlocks[decoder->currentBuffer].intra = var1;
	if (decoder->pictureStructure == 3) {
		decoder->mcBlocks[decoder->currentBuffer].destination =
			decoder->refs.currentFrame->data +
			(mb_x * decoder->refs.currentFrame->mbHeight + mb_y) * 0x180;
	} else {
		if (decoder->pictureStructure == 2) {
			p = decoder->refs.currentBottom;
		} else {
			p = decoder->refs.currentTop;
		}
		decoder->mcBlocks[decoder->currentBuffer].destination =
			p->data + (mb_x * p->mbHeight + mb_y) * 0x180;
	}
	return 1;
}

/* Sets up the luma and chroma copy operations of one motion vector: source and
 * destination addresses, row counts split at macroblock boundaries, stride and
 * the half-pel/average routine from the two motion tables. */
void MPEG_SECTION(_getRef0) _getRef0(mpegInternal_t *decoder, mpegPicture_t *reference,
		int source_field, int dest_field, int y_offset, int height, int base_x,
		int base_y, int mv_x, int mv_y, int field_shift, int average)
{
	int n;
	mpegMcCopy_t *e;
	mpegMcCopy_t *c;
	unsigned char *dst;
	void *mb0;
	void *mb1;
	unsigned char *p;
	unsigned char *q;
	int x, y, mbx, mby, cmbx, cmby, t, off;
	int xh, yh, lmode, cmode;
	int cdy, cdx, h2, yo, o;

	dst = decoder->pictureBuffer;
	n = decoder->mcBlocks[decoder->currentBuffer].count;
	e = &decoder->mcBlocks[decoder->currentBuffer].luma[n];
	c = &decoder->mcBlocks[decoder->currentBuffer].chroma[n];

	x = (mv_x >> 1) + base_x;
	if (field_shift) {
		y = ((mv_y >> 1) << 1) + y_offset + (base_y + source_field);
	} else {
		y = (mv_y >> 1) + y_offset + (base_y + source_field);
	}
	mbx = x >> 4;
	mby = y >> 4;
	t = mbx * reference->mbHeight + mby;
	mb0 = reference->data + t * 0x180;
	mb1 = reference->data + (t + reference->mbHeight) * 0x180;
	y = y - (mby << 4);
	decoder->mcBlocks[decoder->currentBuffer].refMb0[n] = mb0;
	decoder->mcBlocks[decoder->currentBuffer].refMb1[n] = mb1;
	e->dst = dst + ((dest_field + y_offset) << 5);
	e->x = x - (mbx << 4);
	xh = mv_x & 1;
	yh = mv_y & 1;
	if (yh) {
		if (y + (height << field_shift) < 16) {
			e->firstRows = height;
			e->secondRows = 0;
		} else {
			e->firstRows = (16 >> field_shift) - (y >> field_shift) - 1;
			e->secondRows = height - e->firstRows;
		}
	} else {
		if (y + (height << field_shift) > 16) {
			e->firstRows = (16 >> field_shift) - (y >> field_shift);
			e->secondRows = height - e->firstRows;
		} else {
			e->firstRows = height;
			e->secondRows = 0;
		}
	}
	if (decoder->bufferType == 0) {
		p = decoder->mcBlocks[decoder->currentBuffer].refBuffer + n * 0x600;
		e->src0 = p + y * 16;
		e->src1 = p + (y * 16 + 0x300);
	} else {
		p = mb0;
		e->src0 = p + y * 16;
		e->src1 = mb1 + y * 16;
	}
	e->stride = 16 << field_shift;
	lmode = (average << 2) | (xh << 1) | yh;

	cdx = mv_x / 2;
	cdy = mv_y / 2;
	h2 = height >> 1;
	yo = y_offset >> 1;
	x = (cdx >> 1) + (base_x >> 1);
	if (field_shift) {
		y = ((cdy >> 1) << 1) + yo + ((base_y >> 1) + source_field);
	} else {
		y = (cdy >> 1) + yo + ((base_y >> 1) + source_field);
	}
	cmbx = x >> 3;
	cmby = y >> 3;
	y = y - (cmby << 3);
	xh = cdx & 1;
	yh = cdy & 1;
	c->x = x - (cmbx << 3);
	c->dst = dst + (((dest_field + yo) << 4) + 0x200);
	if (yh) {
		if (y + (h2 << field_shift) < 8) {
			c->firstRows = h2;
			c->secondRows = 0;
		} else {
			c->firstRows = (8 >> field_shift) - (y >> field_shift) - 1;
			c->secondRows = h2 - c->firstRows;
		}
	} else {
		if (y + (h2 << field_shift) > 8) {
			c->firstRows = (8 >> field_shift) - (y >> field_shift);
			c->secondRows = h2 - c->firstRows;
		} else {
			c->firstRows = h2;
			c->secondRows = 0;
		}
	}
	off = ((cmbx - mbx) * 2 + (cmby - mby)) * 0x180;
	q = p + off;
	if (decoder->bufferType == 0) {
		c->src0 = q + ((y << 3) + 0x100);
		c->src1 = q + ((y << 3) + 0x400);
	} else {
		o = (y << 3) + 0x100;
		if ((unsigned int)(off + o) <= 0x300) {
			c->src0 = mb0 + off + o;
		} else {
			c->src0 = mb1 + off + o - 0x300;
		}
		c->src1 = mb1 + off + ((y << 3) + 0x100);
	}
	c->stride = 8 << field_shift;
	cmode = (average << 2) | (xh << 1) | yh;
	decoder->mcBlocks[decoder->currentBuffer].lumaOp[n] = sdkMpegLumaMotionTable[lmode];
	decoder->mcBlocks[decoder->currentBuffer].chromaOp[n] = sdkMpegChromaMotionTable[cmode];
	decoder->mcBlocks[decoder->currentBuffer].count++;
}

/* Runs the queued motion-compensation copies of one work block and writes the
 * resulting macroblock: intra copy, skipped copy, or prediction plus residual. */
void MPEG_SECTION(_doMC) _doMC(mpegInternal_t *p, int idx)
{
	int i;

	if (p->mcBlocks[idx].predicted != 0) {
		for (i = 0; i < p->mcBlocks[idx].count; i++) {
			p->mcBlocks[idx].lumaOp[i](&p->mcBlocks[idx].luma[i]);
			p->mcBlocks[idx].chromaOp[i](&p->mcBlocks[idx].chroma[i]);
		}
	}
	if (p->mcBlocks[idx].intra != 0 && p->mcBlocks[idx].notCoded != 0) {
		_sceMpegError(p, sdkMpegErrIntraSkipMb);
	}
	if (p->mcBlocks[idx].intra != 0) {
		_copyRefImage(p->mcBlocks[idx].destination, p->mcBlocks[idx].blockBuffer);
	} else if (p->mcBlocks[idx].notCoded != 0) {
		_copyRefImage(p->mcBlocks[idx].destination, p->pictureBuffer);
	} else {
		_copyAddRefImage(p->mcBlocks[idx].destination, p->pictureBuffer,
			p->mcBlocks[idx].blockBuffer);
	}
}

#define MPEG_IPU_CMD ((volatile unsigned int *)0x10002000)
#define MPEG_IPU_BP ((volatile unsigned int *)0x10002020)
#define MPEG_IPU_TOP ((volatile long *)0x10002030)

/* Sends one IPU command and records the command class and refill state. */
static inline void _motionSendCommand(mpegInternal_t *p, unsigned int cmd)
{
	*MPEG_IPU_CMD = cmd;
	p->ipuCmd = cmd & 0xf0000000;
	if (p->ipuCmd == 0x20000000 || p->ipuCmd == 0x30000000 || p->ipuCmd == 0x40000000) {
		p->bitsInvalid = 0;
	} else {
		p->bitsInvalid = 1;
	}
}

/* Sends one IPU command, waits for its result and refreshes the bit state. */
static inline short _motionWaitResult(mpegInternal_t *p, unsigned int cmd)
{
	long r;
	unsigned int bp;
	long top;

	_motionSendCommand(p, cmd);
	r = _sceMpegWaitIpuIdle64(p);
	bp = *MPEG_IPU_BP;
	top = *MPEG_IPU_TOP;
	p->bitBuffer = top;
	if (top < 0) {
		p->bitCount = -(bp & 0x1f) & 0x1f;
	} else {
		p->bitCount = 0x20;
	}
	p->error = (int)r == 0;
	return r;
}

/* Reads one VLC table entry through the IPU. */
static inline short _motionReadVlcTable(mpegInternal_t *p, int tbl)
{
	return _motionWaitResult(p, 0x30000000 | (tbl << 26));
}

/* Adds a motion-vector differential to one predictor component and wraps it to
 * the f_code range. */
static inline void _motionAddVector(int *predictor, int shift, int motion_code, int residual, int full_pel)
{
	int lim, vec;

	lim = 16 << shift;
	vec = full_pel ? (*predictor >> 1) : (*predictor);
	if (motion_code > 0) {
		vec += ((motion_code - 1) << shift) + residual + 1;
		if (vec >= lim) vec -= lim + lim;
	} else if (motion_code < 0) {
		vec -= ((-motion_code - 1) << shift) + residual + 1;
		if (vec < -lim) vec += lim + lim;
	}
	*predictor = full_pel ? (vec << 1) : vec;
}

/* Reads one motion vector (both components, with optional dual-prime
 * differentials) from the IPU and adds it to the predictor, wrapping to the
 * f_code range. */
void MPEG_SECTION(_motionVector) _motionVector(mpegInternal_t *decoder, int *predictor,
		int *dmvector, int x_r_size, int y_r_size, int dmv, int halve_vertical,
		int full_pel)
{
	int motion_code, residual;

	_waitIpuIdle(decoder);
	motion_code = _motionReadVlcTable(decoder, 2);
	residual = (x_r_size != 0 && motion_code != 0) ? _sceMpegNextBit(decoder, x_r_size) : 0;
	_motionAddVector(&predictor[0], x_r_size, motion_code, residual, full_pel);
	if (dmv) {
		_waitIpuIdle(decoder);
		dmvector[0] = _motionReadVlcTable(decoder, 3);
	}
	_waitIpuIdle(decoder);
	motion_code = _motionReadVlcTable(decoder, 2);
	residual = (y_r_size != 0 && motion_code != 0) ? _sceMpegNextBit(decoder, y_r_size) : 0;
	if (halve_vertical) predictor[1] >>= 1;
	_motionAddVector(&predictor[1], y_r_size, motion_code, residual, full_pel);
	if (halve_vertical) predictor[1] <<= 1;
	if (dmv) {
		_waitIpuIdle(decoder);
		dmvector[1] = _motionReadVlcTable(decoder, 3);
	}
}

/* Sets up a skipped macroblock: marks it as having no coded data, resets the
 * predictors for a P picture, chooses the prediction type and clears the intra
 * flag. Returns 0 if the picture type is I. */
int MPEG_SECTION(_skipMB0) _skipMB0(mpegInternal_t *decoder, mpegMotionPredictors_t *predictors,
		int *motion_type, int *field_selects, int *mb_type)
{
	int ret;
	int t;

	ret = 1;
	decoder->mcBlocks[decoder->currentBuffer].notCoded = 1;
	decoder->resetDc = 1;
	if (decoder->pictureCodingType == 2) {
		predictors->secondForwardY = 0;
		predictors->secondForwardX = 0;
		predictors->firstForwardY = 0;
		predictors->firstForwardX = 0;
	}
	if (decoder->pictureStructure == 3) {
		*motion_type = 2;
	} else {
		*motion_type = 1;
		t = decoder->pictureStructure == 2;
		field_selects[1] = t;
		field_selects[0] = t;
	}
	if (decoder->pictureCodingType == 1) {
		_sceMpegError(decoder, sdkMpegErrSkippedMacroblockInI);
		ret = 0;
	}
	*mb_type &= ~1;
	return ret;
}

/* Builds a DMA chain tag from an address, a tag id and a quadword count. */
static inline unsigned long mpegMakeDmaTag(unsigned int address, int id, int qwc)
{
	return ((unsigned long)address << 32) | ((unsigned long)id << 28) | (unsigned long)qwc;
}

/* Builds a DMA chain that copies each queued pair of reference macroblocks into
 * the scratchpad buffer and starts it on the to-scratchpad channel. Does
 * nothing unless the work buffers are in scratchpad. */
void MPEG_SECTION(dmaRefImage) dmaRefImage(mpegInternal_t *dec)
{
	unsigned long *tag;
	int i;
	int job_count;
	int cur;
	int interrupts_were_on;

	if (dec->bufferType == 0) {
		cur = dec->currentBuffer;
		job_count = dec->mcBlocks[cur].count;
		tag = (unsigned long *)(((unsigned int)sdkMpegReferenceDmaChain & 0x0FFFFFFF) | 0x20000000);
		for (i = 0; i < job_count; i++) {
			tag[0] = mpegMakeDmaTag((unsigned int)dec->mcBlocks[cur].refMb0[i] & 0x0FFFFFFF, 3, 0x30);
			tag[2] = mpegMakeDmaTag((unsigned int)dec->mcBlocks[cur].refMb1[i] & 0x0FFFFFFF,
				i == job_count - 1 ? 0 : 3, 0x30);
			tag += 4;
		}
		interrupts_were_on = DIntr();
		__asm__ volatile("sync");
		*(volatile unsigned int *)0x1000D480 = (unsigned int)dec->mcBlocks[dec->currentBuffer].refBuffer;
		*(volatile unsigned int *)0x1000D430 = (unsigned int)sdkMpegReferenceDmaChain;
		*(volatile unsigned int *)0x1000D420 = 0;
		*(volatile unsigned int *)0x1000D400 = 0x105;
		if (interrupts_were_on) {
			EIntr();
		}
	}
}





/* Functions in the other MPEG recovery files / already compiled in libmpeg.c. */
extern int _slice0(mpegInternal_t *decoder, int mb_count);
extern int _decMB0(mpegInternal_t *decoder, int *mb_type, int *motion_type,
		   int *dct_type, int *motion_vectors, int *field_selects,
		   int dmvector);
extern int _sceMpegMbAddressIncrement(mpegInternal_t *decoder);
extern int _sceMpegSliceA0(mpegInternal_t *decoder, int mb_count,
			   int *mb_address, int *mb_increment, int *predictors);
extern int _skipMB0(mpegInternal_t *decoder, mpegMotionPredictors_t *predictors, int *motion_type,
		    int *field_selects, int *mb_type);
extern int _motionComp0(mpegInternal_t *decoder, int mb_address, int arg1,
			int mb_type, int motion_type, int *motion_vectors,
			int *field_selects, int *a7);
extern void _doMC(mpegInternal_t *decoder, int idx);
extern void _motionVector(mpegInternal_t *sys, int *pmv, int *dmvector,
			  int x_r_size, int y_r_size, int dmv, int mv_scale,
			  int full_pel);
extern void _motionVectors(mpegInternal_t *sys, int pmv[2][2][2],
			   int *dmvector, int mvfs[2][2], int s, int count,
			   int mvFormat, int hSize, int vSize, int dmv,
			   int mvScale);
extern void _waitIpuIdle(mpegInternal_t *sys);
extern long _sceMpegWaitIpuIdle64(mpegInternal_t *sys);
extern unsigned int _sceMpegNextBit(mpegInternal_t *sys, int bits);
extern unsigned int _sceMpegPeepBit(mpegInternal_t *sys, int bits);
extern void _flushBuf(mpegInternal_t *sys, int bits);
extern void _flushBuf___dupe2(mpegInternal_t *sys, int bits);
extern void flushByteBoundary(mpegInternal_t *sys);
extern void flushBuf32(mpegInternal_t *sys);
extern void _sceMpegStopIpuDma(void);
extern void _sceMpegErrorBdec(mpegInternal_t *sys);
extern int _sceMpegDispatchMpegCbNodata(mpeg_t *mp);
extern void receiveDataFromIPU(unsigned int addr, int size);
extern void _sceMpegError(mpegInternal_t *sys, const char *message);
extern void _sceMpegError1(mpegInternal_t *sys, const char *format, int value);
extern void _sceMpegAlalcFree(mpegAlalc_t *a);
extern unsigned int _sceMpegAlalcAlloc(mpegInternal_t *sys, mpegAlalc_t *a,
				       unsigned int size, unsigned int align);
extern void scePrintf(const char *, ...);
extern int _sceMpegNextHeader(mpegInternal_t *sys);
extern int _sceMpegFlush(mpeg_t *mp);
extern int _decodeOrSkip(mpeg_t *mp, void *data, int count);

extern const char sdkMpegErrSkipToNextPicture[];
extern const char sdkMpegErrTooManyMacroblocks[];
extern const char sdkMpegErrInvalidMacroblockType[];
extern const char sdkMpegErrInvalidMbAddressIncrement[];
extern const char sdkMpegErrSliceStartCode[];
extern const char sdkMpegErrSliceA0[];
extern const char sdkMpegErrImageBufferAlign[];
extern const char sdkMpegErrLibipuReinit[];
extern const char sdkMpegErrGetPictureAborted[];

/* _decMB0's view of mpegInternal_t. The reference C declares these fields
 * through an `s32` typedef; GCC 2.9's alias analysis and scheduling of the
 * IPU block-decode command only reproduce retail's instruction order when
 * the fields are declared that way, so this view keeps the typedef spelling.
 * Offsets and types are identical to mpegInternal_t; it is used only by
 * _decMB0. */
typedef int s32;
typedef struct mpegDecodeMacroblockState {
	unsigned char pad000[0x12c];
	s32 error;
	unsigned char pad130[0x160 - 0x130];
	s32 pictureCodingType;
	s32 fullPelForward;
	s32 forwardFCode;
	s32 fullPelBackward;
	s32 backwardFCode;
	s32 forwardHorizontalFCode;
	s32 forwardVerticalFCode;
	s32 backwardHorizontalFCode;
	s32 backwardVerticalFCode;
	s32 pictureStructure;
	s32 topFieldFirst;
	s32 framePredFrameDct;
	s32 concealmentVectors;
	unsigned char pad194[0x1c0 - 0x194];
	s32 resetDc;
	s32 quantizerScaleCode;
	unsigned char pad1c8[0x5a0 - 0x1c8];
	mpegMcBlock_t mcBlocks[2];
	s32 currentBuffer;
	s32 unk824;
	s32 bitsInvalid;
	unsigned int ipuCmd;
	unsigned char pad830[0x848 - 0x830];
	unsigned int bitBuffer;
	s32 bitCount;
	unsigned char pad850[0x858 - 0x850];
	s32 isMpeg2;
} mpegDecodeMacroblockState_t;

/* Waits until the input FIFO has room, reloads the bit buffer and reports a
 * VDEC error. Returns 0 on a decode error or abort. */
static __inline__ int mpeg_refill_bit_buffer(mpegInternal_t *s)
{
	int ok;
	unsigned int bp;
	long top;
	unsigned int t;
	int k;

	ok = 1;
	_waitIpuIdle(s);
	_waitIpuIdle(s);
	while (*(volatile unsigned int *)0x1000B020 != 0 &&
	       !(*(volatile unsigned int *)0x10002010 & 0x4000)) {
		if (*(volatile unsigned int *)0x1000B420 == 0 &&
		    !(*(volatile unsigned int *)0x1000B400 & 0x100)) {
			_sceMpegDispatchMpegCbNodata(s->mp);
		}
		if (s->aborted) {
			_sceMpegStopIpuDma();
			return 0;
		}
	}
	bp = *(volatile unsigned int *)0x10002020;
	top = *(volatile long *)0x10002030;
	s->bitBuffer = top;
	if (top < 0) {
		t = bp & 0x1F;
		if (t) {
			k = 0x20 - t;
		} else {
			k = 0;
		}
	} else {
		k = 0x20;
	}
	s->bitCount = k;
	if (*(volatile unsigned int *)0x10002010 & 0x4000) {
		_sceMpegErrorBdec(s);
		ok = 0;
	}
	return ok;
}

/* Decodes all macroblocks of the current picture, waits for the IPU and DMA
 * to finish and flushes the last reconstruction. Returns 1 on success, 0 on a
 * decode error and 4 if aborted. */
int MPEG_SECTION(_sceMpegPictureData0) _sceMpegPictureData0(mpegInternal_t *decoder)
{
	int mb_count;
	int status;

	decoder->currentBuffer = 0;
	decoder->unk824 = 0;
	mb_count = decoder->mbWidth * decoder->mbHeight;
	if (decoder->pictureStructure != 3) {
		mb_count >>= 1;
	}
	do {
		status = _slice0(decoder, mb_count);
	} while (status == 1 || status == 3);
	if (!mpeg_refill_bit_buffer(decoder)) {
		if (decoder->aborted) {
			return 4;
		}
		status = 2;
	}
	while ((*(volatile unsigned int *)0x1000D400 >> 8) & 1) {
	}
	if (status == 0) {
		_doMC(decoder, decoder->currentBuffer == 0);
	}
	if ((unsigned int)(status - 1) < 2) {
		_sceMpegError(decoder, sdkMpegErrSkipToNextPicture);
	}
	return status == 0;
}

/* Decodes a run of macroblocks into the two work buffers in turn; returns 0 at
 * the end or the number of what went wrong. */
int MPEG_SECTION(_slice0) _slice0(mpegInternal_t *decoder, int mb_count)
{
	int pmv[8];
	int field_select[4];
	int dmvector[4];
	int mb_address, mba_increment;
	int mb_type, motion_type, dct_type;
	int result;

	mb_address = 0;
	mba_increment = 0;
	result = _sceMpegSliceA0(decoder, mb_count, &mb_address, &mba_increment, pmv);
	if (result != 0) {
		return result;
	}
	decoder->error = 0;
	for (;;) {
		int ok;
		if (!(mb_address < mb_count)) {
			return 0;
		}
		decoder->mcBlocks[decoder->currentBuffer].notCoded = 0;
		ok = 1;
		_waitIpuIdle(decoder);
		while (*(volatile int *)0x1000B020 != 0 &&
		       !(*(volatile int *)0x10002010 & 0x4000)) {
			if (*(volatile int *)0x1000B420 == 0 &&
			    !(*(volatile int *)0x1000B400 & 0x100)) {
				_sceMpegDispatchMpegCbNodata(decoder->mp);
			}
			if (decoder->aborted != 0) {
				_sceMpegStopIpuDma();
				result = 0;
				goto done;
			}
		}
		{
			int bp = *(volatile int *)0x10002020;
			long top = *(volatile long *)0x10002030;
			int v;
			decoder->bitBuffer = top;
			if (top < 0) {
				int b = bp & 0x1F;
				if (b != 0) {
					v = 0x20 - b;
				} else {
					v = 0;
				}
			} else {
				v = 0x20;
			}
			decoder->bitCount = v;
		}
		if (*(volatile int *)0x10002010 & 0x4000) {
			_sceMpegErrorBdec(decoder);
			ok = 0;
		}
		result = ok;
	done:
		if (result == 0) {
			return decoder->aborted == 0 ? 2 : 4;
		}
		if (mba_increment == 0) {

			if (_sceMpegPeepBit(decoder, 0x17) == 0 || decoder->error != 0) {
				decoder->error = 0;
				return 3;
			}
			mba_increment = _sceMpegMbAddressIncrement(decoder);
			if (decoder->error != 0) {
				decoder->error = 0;
				return 1;
			}
		}
		if (!(mb_address < mb_count)) {
			_sceMpegError(decoder, sdkMpegErrTooManyMacroblocks);
			return 2;
		}
		if (mba_increment == 1) {
			if (_decMB0(decoder, &mb_type, &motion_type, &dct_type, pmv, field_select, (int)dmvector) == 0) {
				decoder->error = 0;
				return 1;
			}
		} else {
			if (_skipMB0(decoder, pmv, &motion_type, field_select, &mb_type) == 0) {
				decoder->error = 0;
				return 2;
			}
		}
		if (_motionComp0(decoder, mb_address, mba_increment, mb_type, motion_type, pmv, field_select, dmvector) == 0) {
			decoder->error = 0;
			return 2;
		}
		if (mb_address != 0) {
			_doMC(decoder, decoder->currentBuffer ^ 1);
		}
		mb_address++;
		decoder->currentBuffer ^= 1;
		mba_increment--;
	}
}

/* Writes an IPU command and records how the input FIFO must be refilled. */
static __inline__ void issue_ipu_command(mpegInternal_t *p, unsigned int cmd)
{
	unsigned int m;

	*(volatile unsigned int *)0x10002000 = cmd;
	m = cmd & 0xF0000000;
	p->ipuCmd = m;
	if (m == 0x20000000 || m == 0x30000000 || m == 0x40000000) {
		p->bitsInvalid = 0;
	} else {
		p->bitsInvalid = 1;
	}
}

/* Reads one macroblock header through the IPU (type, motion type, DCT type,
 * quantiser scale and motion vectors), resets predictors as required and
 * issues the block decode command. Returns 0 on a stream error. */
int MPEG_SECTION(_decMB0) _decMB0(mpegInternal_t *decoder_arg, int *mb_type,
				  int *motion_type, int *dct_type,
				  int *motion_vectors, int *field_selects,
				  int dmvector)
{
	mpegDecodeMacroblockState_t *decoder = (mpegDecodeMacroblockState_t *)decoder_arg;
	long r;
	unsigned int bp;
	long top;
	int s;
	int fwd;
	int bwd;
	int var2;
	int var3;
	int v;

	*(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & 0xF8FFFFFF) | (decoder->pictureCodingType << 24);
	_waitIpuIdle(decoder);
	issue_ipu_command(decoder, 0x34000000);
	r = _sceMpegWaitIpuIdle64(decoder);
	bp = *(volatile unsigned int *)0x10002020;
	top = *(volatile long *)0x10002030;
	decoder->bitBuffer = top;
	if (top < 0) {
		decoder->bitCount = -(bp & 0x1F) & 0x1F;
	} else {
		decoder->bitCount = 0x20;
	}
	decoder->error = (int)r == 0;
	s = (short)r;
	*mb_type = s;
	if (s == 0) {
		_sceMpegError(decoder, sdkMpegErrInvalidMacroblockType);
		decoder->error = 1;
		return 0;
	}
	if (s & 0xC) {
		if (decoder->pictureStructure == 3 && decoder->framePredFrameDct != 0) {
			*motion_type = 2;
		} else {
			*motion_type = _sceMpegNextBit(decoder, 2);
		}
	} else if (s & 1) {
		if (decoder->concealmentVectors != 0) {
			*motion_type = (decoder->pictureStructure == 3) ? 2 : 1;
		}
	}
	if (decoder->pictureStructure == 3) {
		fwd = (*motion_type == 1) ? 2 : 1;
		bwd = (*motion_type == 2);
	} else {
		fwd = (*motion_type == 2) ? 2 : 1;
		bwd = 0;
	}
	var2 = (*motion_type == 3);
	var3 = 0;
	if (!bwd) {
		var3 = (decoder->pictureStructure == 3);
	}
	*dct_type = (decoder->pictureStructure == 3 && decoder->framePredFrameDct == 0 && (*mb_type & 3)) ? _sceMpegNextBit(decoder, 1) : 0;
	if (*mb_type & 0x10) {
		decoder->quantizerScaleCode = _sceMpegNextBit(decoder, 5);
	}
	if ((*mb_type & 8) || ((*mb_type & 1) && decoder->concealmentVectors != 0)) {
		if (decoder->isMpeg2 != 0) {
			_motionVectors(decoder, motion_vectors, (int *)dmvector, field_selects, 0, fwd, bwd, decoder->forwardHorizontalFCode - 1, decoder->forwardVerticalFCode - 1, var2, var3);
		} else {
			_motionVector(decoder, motion_vectors, (int *)dmvector, decoder->forwardFCode - 1, decoder->forwardFCode - 1, 0, 0, decoder->fullPelForward);
		}
	}
	if (decoder->error != 0) {
		return 0;
	}
	if (*mb_type & 4) {
		if (decoder->isMpeg2 != 0) {
			_motionVectors(decoder, motion_vectors, (int *)dmvector, field_selects, 1, fwd, bwd, decoder->backwardHorizontalFCode - 1, decoder->backwardVerticalFCode - 1, 0, var3);
		} else {
			_motionVector(decoder, motion_vectors + 2, (int *)dmvector, decoder->backwardFCode - 1, decoder->backwardFCode - 1, 0, 0, decoder->fullPelBackward);
		}
	}
	if (decoder->error != 0) {
		return 0;
	}
	if ((*mb_type & 1) && decoder->concealmentVectors != 0) {
		_flushBuf(decoder, 1);
	}
	if (*mb_type & 3) {
		receiveDataFromIPU((unsigned int)decoder->mcBlocks[decoder->currentBuffer].blockBuffer, 0x300);
		_waitIpuIdle(decoder);
		issue_ipu_command(decoder, ((*mb_type & 1) << 27) | (((*dct_type << 25) | (decoder->resetDc << 26)) | ((decoder->quantizerScaleCode << 16) | 0x20000000)));
	} else {
		decoder->mcBlocks[decoder->currentBuffer].notCoded = 1;
	}
	decoder->resetDc = 0;
	if (decoder->error != 0) {
		return 0;
	}
	if (!(*mb_type & 1)) {
		decoder->resetDc = 1;
	}
	if ((*mb_type & 1) && decoder->concealmentVectors == 0) {
		motion_vectors[5] = 0;
		motion_vectors[4] = 0;
		motion_vectors[1] = 0;
		motion_vectors[0] = 0;
		motion_vectors[7] = 0;
		motion_vectors[6] = 0;
		motion_vectors[3] = 0;
		motion_vectors[2] = 0;
	}
	if (decoder->pictureCodingType == 2 && !(*mb_type & 9)) {
		motion_vectors[5] = 0;
		motion_vectors[4] = 0;
		motion_vectors[1] = 0;
		motion_vectors[0] = 0;
		if (decoder->pictureStructure == 3) {
			*motion_type = 2;
		} else {
			*motion_type = 1;
			*field_selects = (decoder->pictureStructure == 2);
		}
	}
	return 1;
}

/* Reads a macroblock address increment with the IPU, adding 33 for each escape
 * code and skipping MPEG-1 stuffing. Returns 1 and sets the error flag on a bad
 * code. */
int MPEG_SECTION(_sceMpegMbAddressIncrement) _sceMpegMbAddressIncrement(mpegInternal_t *decoder)
{
	int increment = 0;
	int again;

	do {
		long r;
		unsigned int var3;
		int c;
		_waitIpuIdle(decoder);
		{
			unsigned int cmd = 0x30000000;
			*(volatile unsigned int *)0x10002000 = cmd;
			decoder->ipuCmd = cmd;
			decoder->bitsInvalid = 0;
		}
		r = _sceMpegWaitIpuIdle64(decoder);
		{
			int bp = *(volatile int *)0x10002020;
			long top = *(volatile long *)0x10002030;
			decoder->bitBuffer = top;
			if (top < 0) {
				decoder->bitCount = (0x20 - (bp & 0x1F)) & 0x1F;
			} else {
				decoder->bitCount = 0x20;
			}
		}
		decoder->error = (int)r == 0;
		var3 = (short)r;
		switch (var3) {
		case 0x22:
			again = 1;
			break;
		case 0x23:
			again = 1;
			increment += 0x21;
			break;
		case 0:
			c = _sceMpegPeepBit(decoder, 0xB);
			if (decoder->isMpeg2 != 0 && c == 0xF) {
				_flushBuf(decoder, 0xB);
				again = 1;
				break;
			}
			_sceMpegError1(decoder, sdkMpegErrInvalidMbAddressIncrement, var3);
			decoder->error = 1;
			return 1;
		default:
			increment += var3;
			again = 0;
			break;
		}
	} while (again);
	return increment;
}

/* Finds the next slice start code, reads the quantiser scale and first address
 * increment, and resets the motion predictors. Returns 0 on success, 1 on a bad
 * increment and 2 if the start code is not a slice. */
int MPEG_SECTION(_sceMpegSliceA0) _sceMpegSliceA0(mpegInternal_t *decoder, int a1,
						   int *mb_address, int *mb_increment,
						   int *predictors)
{
	int start_code;
	int v;

	decoder->error = 0;
	flushByteBoundary(decoder);
	while (_sceMpegPeepBit(decoder, 0x18) != 1 && decoder->aborted == 0) {
		_flushBuf___dupe2(decoder, 8);
	}
	start_code = _sceMpegPeepBit(decoder, 0x20);
	if ((unsigned int)(start_code - 0x101) >= 0xAF) {
		_sceMpegError1(decoder, sdkMpegErrSliceStartCode, start_code);
		return 2;
	}
	flushBuf32(decoder);
	decoder->quantizerScaleCode = _sceMpegNextBit(decoder, 5);
	if (_sceMpegNextBit(decoder, 1)) {
		_sceMpegNextBit(decoder, 1);
		_flushBuf___dupe2(decoder, 7);
		while (_sceMpegNextBit(decoder, 1)) {
			_flushBuf___dupe2(decoder, 8);
		}
	}
	v = _sceMpegMbAddressIncrement(decoder);
	*mb_increment = v;
	if (decoder->error) {
		_sceMpegError(decoder, sdkMpegErrSliceA0);
		return 1;
	}
	*mb_address = ((start_code & 0xFF) - 1) * decoder->mbWidth + v - 1;
	*mb_increment = 1;
	decoder->resetDc = 1;
	predictors[5] = 0;
	predictors[4] = 0;
	predictors[1] = 0;
	predictors[0] = 0;
	predictors[7] = 0;
	predictors[6] = 0;
	predictors[3] = 0;
	predictors[2] = 0;
	return 0;
}

static __inline__ void mpeg_set_frame_size(mpegPicture_t *f, int w, int h)
{
	f->width = w;
	f->height = h;
	f->mbWidth = w >> 4;
	f->mbHeight = h >> 4;
}

/* Computes the macroblock dimensions of the sequence and, when the picture
 * size changed, allocates the three reference buffers and fills in the frame
 * and field descriptors. */
void MPEG_SECTION(_initSeq) _initSeq(mpeg_t *owner)
{
	mpegInternal_t *decoder;
	int is_mpeg2;
	int w;
	int h;
	unsigned int buffer_bytes;
	unsigned int a;
	unsigned int b;
	unsigned int c;
	int k;
	int v;

	decoder = owner->sys;
	is_mpeg2 = decoder->isMpeg2;
	if (is_mpeg2 == 0) {
		decoder->pictureStructure = 3;
		decoder->progressiveSequence = 1;
		decoder->chromaFormat = 1;
		decoder->progressiveFrame = 1;
		decoder->framePredFrameDct = 1;
		decoder->matrixCoefficients = 5;
	}
	decoder->mbWidth = (decoder->horizontalSize + 15) >> 4;
	if (is_mpeg2 != 0 && decoder->progressiveSequence == 0) {
		v = ((decoder->verticalSize + 31) >> 5) << 1;
	} else {
		v = (decoder->verticalSize + 15) >> 4;
	}
	decoder->mbHeight = v;
	h = v << 4;
	w = decoder->mbWidth << 4;
	if (w == owner->width && h == owner->height) {
		return;
	}
	k = 0x180;
	owner->width = w;
	owner->height = h;
	buffer_bytes = (unsigned int)(w * (h * k)) >> 8;
	_sceMpegAlalcFree(&decoder->alalc);
	decoder->firstFrameMemory = _sceMpegAlalcAlloc(decoder, &decoder->alalc, buffer_bytes, 0x40);
	decoder->secondFrameMemory = _sceMpegAlalcAlloc(decoder, &decoder->alalc, buffer_bytes, 0x40);
	decoder->thirdFrameMemory = _sceMpegAlalcAlloc(decoder, &decoder->alalc, buffer_bytes, 0x40);
	if (decoder->bufferType == 0) {
		int n;
		a = (decoder->firstFrameMemory & 0x0FFFFFFF) | 0x20000000;
		b = (decoder->secondFrameMemory & 0x0FFFFFFF) | 0x20000000;
		c = (decoder->thirdFrameMemory & 0x0FFFFFFF) | 0x20000000;
		n = owner->width * owner->height / 512 * k;
		decoder->refImages[0].data = (unsigned char *)a;
		decoder->refImages[1].data = (unsigned char *)b;
		decoder->refImages[2].data = (unsigned char *)c;
		decoder->refImages[3].data = (unsigned char *)a;
		decoder->refImages[4].data = (unsigned char *)b;
		decoder->refImages[5].data = (unsigned char *)c;
		decoder->refImages[6].data = (unsigned char *)(a + n);
		decoder->refImages[7].data = (unsigned char *)(b + n);
		decoder->refImages[8].data = (unsigned char *)(c + n);
	} else if (decoder->bufferType == 1) {
		int n;
		n = owner->width * owner->height / 512 * k;
		decoder->refImages[0].data = (unsigned char *)decoder->firstFrameMemory;
		decoder->refImages[1].data = (unsigned char *)decoder->secondFrameMemory;
		decoder->refImages[2].data = (unsigned char *)decoder->thirdFrameMemory;
		decoder->refImages[3].data = (unsigned char *)decoder->firstFrameMemory;
		decoder->refImages[4].data = (unsigned char *)decoder->secondFrameMemory;
		decoder->refImages[5].data = (unsigned char *)decoder->thirdFrameMemory;
		decoder->refImages[6].data = (unsigned char *)(decoder->firstFrameMemory + n);
		decoder->refImages[7].data = (unsigned char *)(decoder->secondFrameMemory + n);
		decoder->refImages[8].data = (unsigned char *)(decoder->thirdFrameMemory + n);
	}
	mpeg_set_frame_size(&decoder->refImages[0], w, h);
	mpeg_set_frame_size(&decoder->refImages[1], w, h);
	mpeg_set_frame_size(&decoder->refImages[2], w, h);
	mpeg_set_frame_size(&decoder->refImages[3], w, h / 2);
	mpeg_set_frame_size(&decoder->refImages[4], w, h / 2);
	mpeg_set_frame_size(&decoder->refImages[5], w, h / 2);
	mpeg_set_frame_size(&decoder->refImages[6], w, h / 2);
	mpeg_set_frame_size(&decoder->refImages[7], w, h / 2);
	mpeg_set_frame_size(&decoder->refImages[8], w, h / 2);
}

/* Runs `_sceMpegNextHeader` on o->sys and dispatches each result until done;
 * -1 on error, 1 when finished. */
int MPEG_SECTION(_getpic) _getpic(mpeg_t *o)
{
	mpegInternal_t *x = o->sys;
	int r = 1;
	int res = 0;

	x->isEnd = 0;
	if (x->outputBuffer & 0x3F) {
		_sceMpegError1(x, sdkMpegErrImageBufferAlign, x->outputBuffer);
		return -1;
	}
	if (x->aborted != 0) {
		scePrintf(sdkMpegErrLibipuReinit);
		return -1;
	}
	x->pictureOutput = 0;
	do {
		if (res != -1) {
			do {
				r = _sceMpegNextHeader(x);
				if (r < 0) {
					return -1;
				}
				if (r == 0) {
					break;
				}
				if (x->pictureStructure == x->firstStructure) {
					break;
				}
			} while (x->isMpeg2 != 0);
		}
		switch (r) {
		case 0:
			_sceMpegFlush(o);
			x->isEnd = 1;
			break;
		case 1:
			x->bPictureCount = 0;
			x->pPictureCount = 0;
			x->iPictureCount = 0;
			res = _decodeOrSkip(o, 0, x->iPictureLimit);
			x->iPictureCount++;
			break;
		case 2:
			res = _decodeOrSkip(o, x->pPictureCount, x->pPictureLimit);
			x->pPictureCount++;
			break;
		case 3:
		case 4:
			res = _decodeOrSkip(o, x->bPictureCount, x->bPictureLimit);
			x->bPictureCount++;
			break;
		}
		if (x->aborted != 0) {
			scePrintf(sdkMpegErrGetPictureAborted);
			return -1;
		}
		if (x->pictureOutput != 0) {
			return 1;
		}
	} while (x->isEnd == 0);
	return 1;
}




void MPEG_SECTION(_motionVectors) _motionVectors(mpegInternal_t *sys, int pmv[2][2][2], int *dmvector, int mvfs[2][2], int s, int count, int mvFormat, int hSize, int vSize, int dmv, int mvScale)
{
	if (count == 1) {
		if (mvFormat == 0 && !dmv) {
			mvfs[1][s] = mvfs[0][s] = _sceMpegNextBit(sys, 1);
		}
		_motionVector(sys, pmv[0][s], dmvector, hSize, vSize, dmv, mvScale, 0);
		pmv[1][s][0] = pmv[0][s][0];
		pmv[1][s][1] = pmv[0][s][1];
	} else {
		mvfs[0][s] = _sceMpegNextBit(sys, 1);
		_motionVector(sys, pmv[0][s], dmvector, hSize, vSize, dmv, mvScale, 0);
		mvfs[1][s] = _sceMpegNextBit(sys, 1);
		_motionVector(sys, pmv[1][s], dmvector, hSize, vSize, dmv, mvScale, 0);
	}
}



void MPEG_SECTION(_sceMpegWaitIpuIdle) _sceMpegWaitIpuIdle(mpegInternal_t *sys)
{
	int i = 0;
	while ((*(volatile unsigned int *)0x10002010 & 0x80004000) == 0x80000000) {
		unsigned int bp = *(volatile unsigned int *)0x10002020;
		int cmd = sys->ipuCmd;
		unsigned int avail = ((bp & 0xff00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7f);
		if ((cmd == 0x20000000 || cmd == 0x30000000 || cmd == 0x40000000) && avail < 0x20 && !*(volatile unsigned int *)0x1000b420) {
			_sceMpegDispatchMpegCbNodata(sys->mp);
			if (sys->aborted) {
				_sceMpegStopIpuDma();
				break;
			}
			i = 0;
		}
		if (i++ > 5000) {
			_sceMpegDispatchMpegCbNodata(sys->mp);
			if (sys->aborted) {
				_sceMpegStopIpuDma();
				break;
			}
			i = 0;
		}
	}
	sys->ipuCmd = 0;
}

long MPEG_SECTION(_sceMpegWaitIpuIdle64) _sceMpegWaitIpuIdle64(mpegInternal_t *sys)
{
	long cmd;
	int i = 0;
	while ((cmd = *(volatile long *)0x10002000) < 0 && !(*(volatile unsigned int *)0x10002010 & 0x4000)) {
		unsigned int bp = *(volatile unsigned int *)0x10002020;
		int ipuCmd = sys->ipuCmd;
		unsigned int avail = ((bp & 0xff00) >> 1) + ((bp & 0x30000) >> 9) - (bp & 0x7f);
		if ((ipuCmd == 0x20000000 || ipuCmd == 0x30000000 || ipuCmd == 0x40000000) && avail < 0x20 && !*(volatile unsigned int *)0x1000b420) {
			_sceMpegDispatchMpegCbNodata(sys->mp);
			if (sys->aborted) {
				_sceMpegStopIpuDma();
				break;
			}
			i = 0;
		}
		if (i++ > 500) {
			_sceMpegDispatchMpegCbNodata(sys->mp);
			if (sys->aborted) {
				_sceMpegStopIpuDma();
				break;
			}
			i = 0;
		}
	}
	sys->ipuCmd = 0;
	return cmd;
}

unsigned int MPEG_SECTION(_sceMpegNextBit) _sceMpegNextBit(mpegInternal_t *sys, int bits)
{
	unsigned int result;
	unsigned int cmd;
	unsigned int kind;

	_waitIpuIdle(sys);
	if (sys->bitsInvalid != 0 || sys->bitCount < bits) {
		*(volatile unsigned int *)0x10002000 = 0x40000000;
		sys->bitsInvalid = 0;
		sys->ipuCmd = 0x40000000;
		sys->bitBuffer = _sceMpegWaitIpuIdle64(sys);
	}
	result = sys->bitBuffer >> (0x20 - bits);
	sys->bitCount = 0x20;
	cmd = bits | 0x40000000;
	*(volatile unsigned int *)0x10002000 = cmd;
	kind = cmd & 0xf0000000;
	sys->ipuCmd = kind;
	if (kind == 0x20000000 || kind == 0x30000000 || kind == 0x40000000)
		sys->bitsInvalid = 0;
	else
		sys->bitsInvalid = 1;
	sys->bitBuffer = _sceMpegWaitIpuIdle64(sys);
	return result;
}

unsigned int MPEG_SECTION(_sceMpegPeepBit) _sceMpegPeepBit(mpegInternal_t *sys, int bits)
{
	if (sys->bitsInvalid || sys->bitCount < bits) {
		_waitIpuIdle(sys);
		*(volatile unsigned int *)0x10002000 = 0x40000000;
		sys->bitsInvalid = 0;
		sys->ipuCmd = 0x40000000;
		sys->bitBuffer = _sceMpegWaitIpuIdle64(sys);
		sys->bitCount = 0x20;
	}
	return sys->bitBuffer >> (32 - bits);
}

void MPEG_SECTION(_sceMpegFlushBuf) _sceMpegFlushBuf(mpegInternal_t *sys, int bits)
{
	unsigned int cmd;
	_waitIpuIdle(sys);
	cmd = bits | 0x40000000;
	*(volatile unsigned int *)0x10002000 = cmd;
	cmd &= 0xf0000000;
	sys->ipuCmd = cmd;
	if (cmd == 0x20000000 || cmd == 0x30000000 || cmd == 0x40000000) sys->bitsInvalid = 0;
	else sys->bitsInvalid = 1;
	sys->bitBuffer = _sceMpegWaitIpuIdle64(sys);
	sys->bitCount = 0x20;
}

void MPEG_SECTION(_waitIpuIdle) _waitIpuIdle(mpegInternal_t *sys)
{
	if ((*(volatile unsigned int *)0x10002010 & 0x80004000) == 0x80000000) _sceMpegWaitIpuIdle(sys);
}

void MPEG_SECTION(_flushBuf) _flushBuf(mpegInternal_t *sys, int bits)
{
	_sceMpegFlushBuf(sys, bits);
}


INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _copyAddRefImage);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _copyRefImage);


INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_000);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_000);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_001);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_001);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_010);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_010);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_011);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_011);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_100);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_100);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_101);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_101);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_110);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_110);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _rix_111);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", _ri0_111);

void MPEG_SECTION(receiveDataFromIPU) receiveDataFromIPU(unsigned int addr, int size)
{
	int intr = DIntr();
	if ((addr >> 28) == 7) {
		addr &= 0x0fffffff;
		addr |= 0x80000000;
	} else addr &= 0x0fffffff;
	*(volatile unsigned int *)0x1000b010 = addr;
	*(volatile unsigned int *)0x1000b020 = size >> 4;
	*(volatile unsigned int *)0x1000b000 = 0x100;
	if (intr) EIntr();
}



/* MPEG state helpers (already compiled in libmpeg.c). */
extern unsigned int _sceMpegNextBit(mpegInternal_t *sys, int bits);
extern void _waitIpuIdle___dupe2(mpegInternal_t *sys);
extern void _extensionAndUserData(mpegInternal_t *sys);
extern void _initSeq(mpeg_t *owner);
extern void _sceMpegError(mpegInternal_t *sys, const char *message);
extern int _sceMpegDispatchMpegCallback(mpeg_t *mp, mpegCbData_t *cb);
extern int DIntr(void);
extern int EIntr(void);

extern const char sdkMpegErrVerticalSize[];
extern const char sdkMpegErrUnknownBuffType[];
extern const unsigned char sdkMpegDefaultIntraMatrix[64];
extern const unsigned char sdkMpegDefaultNonIntraMatrix[64];

static __inline__ void mpeg_sequence_send_command(mpegInternal_t *dec, unsigned int cmd)
{
	*(volatile unsigned int *)0x10002000 = cmd;
	dec->ipuCmd = cmd & 0xf0000000;
	if (dec->ipuCmd == 0x20000000 || dec->ipuCmd == 0x30000000 ||
	    dec->ipuCmd == 0x40000000) {
		dec->bitsInvalid = 0;
	} else {
		dec->bitsInvalid = 1;
	}
}

static __inline__ void mpeg_sequence_load_default_matrix(mpegInternal_t *dec,
					   const unsigned char *matrix,
					   unsigned int cmd)
{
	mpegCbTimeStamp_t event;
	int interrupts_were_on;

	event.type = MPEG_CB_STOP_DMA;
	_sceMpegDispatchMpegCallback(dec->mp, (mpegCbData_t *)&event);
	_waitIpuIdle___dupe2(dec);
	*(volatile unsigned int *)0x10002000 = 0;
	_waitIpuIdle___dupe2(dec);
	interrupts_were_on = DIntr();
	*(volatile unsigned int *)0x1000b410 = (unsigned int)matrix & 0x0fffffff;
	*(volatile unsigned int *)0x1000b420 = 4;
	*(volatile unsigned int *)0x1000b400 = 0x101;
	if (interrupts_were_on) {
		EIntr();
	}
	mpeg_sequence_send_command(dec, cmd);
	_waitIpuIdle___dupe2(dec);
	event.type = MPEG_CB_RESTART_DMA;
	_sceMpegDispatchMpegCallback(dec->mp, (mpegCbData_t *)&event);
}

/* Reads a sequence header: picture size, bit rate and the two quantiser
 * matrices, or loads the default ones. */
void MPEG_SECTION(_sequenceHeader) _sequenceHeader(mpegInternal_t *decoder)
{
	unsigned int bits;

	decoder->firstStructure = 0;
	bits = _sceMpegNextBit(decoder, 32);
	decoder->horizontalSize = bits >> 20;
	decoder->verticalSize = (bits >> 8) & 0xfff;
	if (decoder->verticalSize > 2800) {
		_sceMpegError(decoder, sdkMpegErrVerticalSize);
	}
	bits = _sceMpegNextBit(decoder, 30);
	decoder->bitRate = bits >> 12;
	decoder->vbvBufferSize = (bits >> 1) & 0x3ff;
	if ((decoder->loadIntraMatrix = _sceMpegNextBit(decoder, 1)) != 0) {
		_waitIpuIdle___dupe2(decoder);
		mpeg_sequence_send_command(decoder, 0x50000000);
		_waitIpuIdle___dupe2(decoder);
	} else {
		mpeg_sequence_load_default_matrix(decoder, sdkMpegDefaultIntraMatrix, 0x50000000);
	}
	if ((decoder->loadNonIntraMatrix = _sceMpegNextBit(decoder, 1)) != 0) {
		_waitIpuIdle___dupe2(decoder);
		mpeg_sequence_send_command(decoder, 0x58000000);
		_waitIpuIdle___dupe2(decoder);
	} else {
		mpeg_sequence_load_default_matrix(decoder, sdkMpegDefaultNonIntraMatrix, 0x58000000);
	}
	_extensionAndUserData(decoder);
	_initSeq(decoder->mp);
}

/* Reads a picture coding extension and passes its flags on to the video
 * decoder. */
void MPEG_SECTION(_pictureCodingExtension) _pictureCodingExtension(mpegInternal_t *dec)
{
	int bits;
	int composite;
	unsigned char v_axis, field_sequence, sub_carrier, burst_amplitude, sub_carrier_phase;

	dec->forwardHorizontalFCode = _sceMpegNextBit(dec, 4);
	dec->forwardVerticalFCode = _sceMpegNextBit(dec, 4);
	dec->backwardHorizontalFCode = _sceMpegNextBit(dec, 4);
	dec->backwardVerticalFCode = _sceMpegNextBit(dec, 4);
	bits = _sceMpegNextBit(dec, 2);
	*(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & 0xfffcffff) | (bits << 16);
	bits = _sceMpegNextBit(dec, 2);
	dec->pictureStructure = bits;
	if (dec->firstStructure == 0) {
		dec->firstStructure = bits;
	}
	dec->topFieldFirst = _sceMpegNextBit(dec, 1);
	dec->framePredFrameDct = _sceMpegNextBit(dec, 1);
	dec->concealmentVectors = _sceMpegNextBit(dec, 1);
	bits = _sceMpegNextBit(dec, 1);
	*(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & 0xffbfffff) | (bits << 22);
	bits = _sceMpegNextBit(dec, 1);
	*(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & 0xffdfffff) | (bits << 21);
	bits = _sceMpegNextBit(dec, 1);
	*(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & 0xffefffff) | (bits << 20);
	dec->repeatFirstField = _sceMpegNextBit(dec, 1);
	_sceMpegNextBit(dec, 1);
	dec->progressiveFrame = _sceMpegNextBit(dec, 1);
	composite = _sceMpegNextBit(dec, 1);
	if (composite) {
		v_axis = _sceMpegNextBit(dec, 1);
		field_sequence = _sceMpegNextBit(dec, 3);
		sub_carrier = _sceMpegNextBit(dec, 1);
		burst_amplitude = _sceMpegNextBit(dec, 7);
		sub_carrier_phase = _sceMpegNextBit(dec, 8);
	}
}

/* Skips a program stream system header and its per-stream entries. Returns 1. */
static __inline__ void mpeg_system_header_skip_bits(mpegBitReader_t *bs, int n)
{
	bs->buf <<= n;
	bs->validBits -= n;
	while (bs->validBits <= 56) {
		bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->validBits);
		if (bs->ptr >= bs->end) bs->ptr = bs->top;
		bs->validBits += 8;
	}
	bs->pos += n;
}

static __inline__ unsigned int mpeg_system_header_peek_bits(mpegBitReader_t *bs, int n)
{
	return bs->buf >> (64 - n);
}

int MPEG_SECTION(_system_header) _system_header(mpegBitReader_t *stream, mpegPackHeader_t *header)
{
	(void)header;
	mpeg_system_header_skip_bits(stream, 56);
	mpeg_system_header_skip_bits(stream, 40);
	while (mpeg_system_header_peek_bits(stream, 1) == 1) {
		mpeg_system_header_skip_bits(stream, 24);
	}
	return 1;
}

/* Points the two work buffer sets and the picture buffer at the scratchpad or
 * at uncached addresses inside the decoder, depending on the mode, and
 * reports an error for an unknown mode. */
void MPEG_SECTION(_clearOnce) _clearOnce(mpegInternal_t *decoder)
{
	*(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & 0xff7fffff) | 0x800000;
	if (decoder->bufferType == 0) {
		unsigned int first_set = 0x70000000;
		unsigned int picture_buffer = 0x70003600;
		decoder->pictureBuffer = (unsigned char *)picture_buffer;
		decoder->mcBlocks[0].refBuffer = (unsigned char *)first_set;
		decoder->mcBlocks[0].blockBuffer = (unsigned char *)0x70001800;
		decoder->mcBlocks[1].refBuffer = (unsigned char *)0x70001b00;
		decoder->mcBlocks[1].blockBuffer = (unsigned char *)0x70003300;
		decoder->currentBuffer = 0;
	} else if (decoder->bufferType == 1) {
		decoder->pictureBuffer = (unsigned char *)decoder + 0xe80;
		decoder->mcBlocks[0].blockBuffer = (unsigned char *)((((unsigned int)decoder + 0x880) & 0x0fffffff) | 0x30000000);
		decoder->mcBlocks[1].blockBuffer = (unsigned char *)((((unsigned int)decoder + 0xb80) & 0x0fffffff) | 0x30000000);
		decoder->mcBlocks[0].refBuffer = 0;
		decoder->mcBlocks[1].refBuffer = 0;
		decoder->currentBuffer = 0;
	} else {
		_sceMpegError(decoder, sdkMpegErrUnknownBuffType);
	}
}


void MPEG_SECTION(_groupOfPicturesHeader) _groupOfPicturesHeader(mpegInternal_t *sys)
{
	sys->resetReferences = 0;
	sys->newGop = 1;
	sys->gopBaseNumber = sys->maxDisplayNumber + 1;
	_sceMpegNextBit(sys, 1);
	_sceMpegNextBit(sys, 5);
	_sceMpegNextBit(sys, 6);
	_sceMpegNextBit(sys, 1);
	_sceMpegNextBit(sys, 6);
	_sceMpegNextBit(sys, 6);
	sys->closedGop = _sceMpegNextBit(sys, 1);
	sys->brokenLink = _sceMpegNextBit(sys, 1);
	_extensionAndUserData(sys);
}

void MPEG_SECTION(_pictureHeader) _pictureHeader(mpegInternal_t *sys)
{
	int tref, wrap, last;
	tref = _sceMpegNextBit(sys, 10);
	sys->pictureCodingType = _sceMpegNextBit(sys, 3);
	_sceMpegNextBit(sys, 16);
	if (sys->pictureCodingType == 2 || sys->pictureCodingType == 3) {
		sys->fullPelForward = _sceMpegNextBit(sys, 1);
		sys->forwardFCode = _sceMpegNextBit(sys, 3);
	}
	if (sys->pictureCodingType == 3) {
		sys->fullPelBackward = _sceMpegNextBit(sys, 1);
		sys->backwardFCode = _sceMpegNextBit(sys, 3);
	}
	while (_sceMpegNextBit(sys, 1)) _flushBuf___dupe2(sys, 8);
	_extensionAndUserData(sys);
	wrap = 0;
	last = 0;
	if (sys->pictureCodingType != 3 && tref) {
		if (tref < 0) wrap = !sys->newGop;
		sys->newGop = 0;
		last = tref;
	}
	sys->displayNumber = sys->gopBaseNumber + tref;
	if (wrap && !(last < tref)) sys->displayNumber += 0x400;
	sys->maxDisplayNumber = sys->maxDisplayNumber < sys->displayNumber ? sys->displayNumber : sys->maxDisplayNumber;
}

void MPEG_SECTION(_sequenceExtension) _sequenceExtension(mpegInternal_t *sys)
{
	unsigned int value, profile, hsize, vsize, bitrate, vbv;
	sys->isMpeg2 = 1;
	*(volatile unsigned int *)0x10002010 &= ~0x800000;
	value = _sceMpegNextBit(sys, 28);
	bitrate = (value >> 1) & 0xfff;
	vsize = (value >> 13) & 3;
	hsize = (value >> 15) & 3;
	sys->chromaFormat = (value >> 17) & 3;
	if (sys->chromaFormat != 1) _sceMpegError(sys, sdkMpegErrChroma);
	sys->progressiveSequence = (value >> 19) & 1;
	profile = value >> 20;
	vbv = _sceMpegNextBit(sys, 16) >> 8;
	if (profile != 0x48 && profile != 0x58 && profile != 0x44) _sceMpegError(sys, sdkMpegErrProfile);
	sys->horizontalSize = (hsize << 12) | (sys->horizontalSize & 0xfff);
	sys->verticalSize = (vsize << 12) | (sys->verticalSize & 0xfff);
	sys->bitRate += bitrate << 18;
	sys->vbvBufferSize += vbv << 10;
}

void MPEG_SECTION(_quantMatrixExtension) _quantMatrixExtension(mpegInternal_t *sys)
{
	if ((sys->loadIntraMatrix = _sceMpegNextBit(sys, 1))) {
		_waitIpuIdle___dupe2(sys);
		*(volatile unsigned int *)0x10002000 = 0x50000000;
		sys->ipuCmd = 0x50000000;
		sys->bitsInvalid = 1;
		_waitIpuIdle___dupe2(sys);
	}
	if ((sys->loadNonIntraMatrix = _sceMpegNextBit(sys, 1))) {
		_waitIpuIdle___dupe2(sys);
		*(volatile unsigned int *)0x10002000 = 0x58000000;
		sys->ipuCmd = 0x50000000;
		sys->bitsInvalid = 1;
		_waitIpuIdle___dupe2(sys);
	}
	if (_sceMpegNextBit(sys, 1)) _sceMpegError(sys, sdkMpegErrQuantIntra);
	if (_sceMpegNextBit(sys, 1)) _sceMpegError(sys, sdkMpegErrQuantNonIntra);
}

void MPEG_SECTION(_sequenceScalableExtension) _sequenceScalableExtension(mpegInternal_t *sys)
{
	_sceMpegError(sys, sdkMpegErrSequenceScalable);
}

void MPEG_SECTION(_unknown_extension) _unknown_extension(mpegInternal_t *sys)
{
	_sceMpegError(sys, sdkMpegErrUnknownExtension);
}


void MPEG_SECTION(_pictureSpatialScalableExtension) _pictureSpatialScalableExtension(mpegInternal_t *sys)
{
	_sceMpegError(sys, sdkMpegErrSpatialScalable);
}

void MPEG_SECTION(_pictureTemporalScalableExtension) _pictureTemporalScalableExtension(mpegInternal_t *sys)
{
	_sceMpegError(sys, sdkMpegErrTemporalScalable);
}

void MPEG_SECTION(_extensionAndUserData) _extensionAndUserData(mpegInternal_t *sys)
{
	mpegExtTable_t table = sdkMpegExtTable;
	unsigned int code, id;
	flushByteBoundary(sys);
	while (_sceMpegPeepBit(sys, 24) != 1 && !sys->aborted) _flushBuf___dupe2(sys, 8);
	while ((code = _sceMpegPeepBit(sys, 32)) == 0x1b5 || code == 0x1b2) {
		if (code == 0x1b5) {
			flushBuf32(sys);
			id = _sceMpegNextBit(sys, 4);
			id = id > 10 ? 0 : id;
			table.funcs[id](sys);
			flushByteBoundary(sys);
			while (_sceMpegPeepBit(sys, 24) != 1 && !sys->aborted) _flushBuf___dupe2(sys, 8);
		} else {
			flushBuf32(sys);
			flushByteBoundary(sys);
			while (_sceMpegPeepBit(sys, 24) != 1 && !sys->aborted) _flushBuf___dupe2(sys, 8);
		}
	}
}

void MPEG_SECTION(_waitIpuIdle___dupe2) _waitIpuIdle___dupe2(mpegInternal_t *sys)
{
	if ((*(volatile unsigned int *)0x10002010 & 0x80004000) == 0x80000000) _sceMpegWaitIpuIdle(sys);
}

void MPEG_SECTION(_flushBuf___dupe2) _flushBuf___dupe2(mpegInternal_t *sys, int bits)
{
	_sceMpegFlushBuf(sys, bits);
}

int MPEG_SECTION(_sceMpegNextHeader) _sceMpegNextHeader(mpegInternal_t *sys)
{
	struct { int type; int pad; long pts; long dts; } cb;
	while (1) {
		if (sys->aborted) return -1;
		flushByteBoundary(sys);
		while (_sceMpegPeepBit(sys, 24) != 1 && !sys->aborted) _flushBuf___dupe2(sys, 8);
		switch (_sceMpegNextBit(sys, 32)) {
		case 0x1b3:
			_sequenceHeader(sys);
			break;
		case 0x1b8:
			_groupOfPicturesHeader(sys);
			break;
		case 0x100:
			_pictureHeader(sys);
			cb.type = 5;
			cb.pts = -1;
			cb.dts = -1;
			_sceMpegDispatchMpegCallback(sys->mp, (mpegCbData_t *)&cb);
			sys->pts = cb.pts;
			sys->dts = cb.dts;
			return sys->pictureCodingType;
		case 0x1b7:
			return 0;
		}
	}
}

void MPEG_SECTION(flushBuf32) flushBuf32(mpegInternal_t *sys)
{
	_flushBuf___dupe2(sys, 0x20);
}

void MPEG_SECTION(flushByteBoundary) flushByteBoundary(mpegInternal_t *sys)
{
	int bits;
	_waitIpuIdle___dupe2(sys);
	bits = -(*(volatile unsigned int *)0x10002020 & 7) & 7;
	if (bits) _flushBuf___dupe2(sys, bits);
}

void MPEG_SECTION(_sequenceDisplayExtension) _sequenceDisplayExtension(mpegInternal_t *sys)
{
	_sceMpegNextBit(sys, 3);
	if (_sceMpegNextBit(sys, 1)) {
		_sceMpegNextBit(sys, 8);
		_sceMpegNextBit(sys, 8);
		sys->matrixCoefficients = _sceMpegNextBit(sys, 8);
	}
	sys->sequenceDisplayWidth = _sceMpegNextBit(sys, 14);
	_sceMpegNextBit(sys, 1);
	sys->sequenceDisplayHeight = _sceMpegNextBit(sys, 14);
}

int MPEG_SECTION(_copyrightExtension) _copyrightExtension(mpegInternal_t *sys)
{
	int ret;
	_sceMpegNextBit(sys, 1);
	_sceMpegNextBit(sys, 8);
	_sceMpegNextBit(sys, 1);
	_sceMpegNextBit(sys, 7);
	_sceMpegNextBit(sys, 1);
	_sceMpegNextBit(sys, 20);
	_sceMpegNextBit(sys, 1);
	_sceMpegNextBit(sys, 22);
	_sceMpegNextBit(sys, 1);
	ret = _sceMpegNextBit(sys, 22);
	return ret;
}

void MPEG_SECTION(_pictureDisplayExtension) _pictureDisplayExtension(mpegInternal_t *sys)
{
	int count, i;
	if (sys->progressiveSequence) {
		if (sys->repeatFirstField) count = sys->topFieldFirst ? 3 : 2;
		else count = 1;
	} else if (sys->pictureStructure != 3) {
		count = 1;
	} else {
		count = sys->repeatFirstField ? 3 : 2;
	}
	for (i = 0; i < count; i++) {
		sys->frameHOffset[i] = _sceMpegNextBit(sys, 16);
		_sceMpegNextBit(sys, 1);
		sys->frameVOffset[i] = _sceMpegNextBit(sys, 16);
		_sceMpegNextBit(sys, 1);
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00141514);


int MPEG_SECTION(sceMpegCreate) sceMpegCreate(mpeg_t *mp, void *work, int size)
{
	mpegInternal_t *sys;
	int remain;
	int align;
	memset(work, 0, size);
	sys = (mpegInternal_t *)((((unsigned int)work + 3) >> 2) << 2);
	remain = size - ((unsigned int)sys - (unsigned int)work);
	if (remain < 0x19a0) {
		_sceMpegError(sys, sdkMpegErrWorkSize);
		return 0;
	}
	mp->sys = sys;
	_sceMpegAlalcInit(&sys->alalc, (unsigned int)sys + 0x19a0, remain - 0x19a0);
	mp->width = 0;
	mp->height = 0;
	mp->frameCount = 0;
	mp->pts = -1;
	mp->dts = -1;
	mp->flags = 0;
	mp->pts2nd = -1;
	mp->dts2nd = -1;
	mp->flags2nd = 0;
	sys->outputHOffset[0] = 0;
	sys->outputHOffset[1] = 0;
	sys->outputHOffset[2] = 0;
	sys->outputVOffset[0] = 0;
	sys->outputVOffset[1] = 0;
	sys->outputVOffset[2] = 0;
	sys->displayWidth = 0;
	sys->displayHeight = 0;
	sys->firstStructure = 0;
	sys->outputBuffer = 0;
	sys->outputWidth = 0;
	sys->outputHeight = 0;
	sys->outputMaxMacroblocks = 0;
	sys->resetReferences = 0;
	sys->outputStatus = 0;
	sys->callbacks[0].func = 0;
	sys->callbacks[1].func = 0;
	sys->callbacks[4].func = 0;
	sys->callbacks[5].func = 0;
	sys->callbacks[6].func = 0;
	sys->pendingPts = -1;
	sys->callbacks[2].func = _sceMpegDefaultStopDMA;
	sys->callbacks[3].func = _sceMpegDefaultRestartDMA;
	sys->streamHandlers = (mpegStrEntry_t *)_sceMpegAlalcAlloc(sys, &sys->alalc, 0x800, 8);
	sys->streamHandlerCount = 0;
	sys->firstFrameMemory = 0;
	sys->secondFrameMemory = 0;
	sys->thirdFrameMemory = 0;
	sys->interpolateTimeStamps = 0;
	sys->frameDuration = 0;
	sys->lastPts = -1;
	sys->lastFieldCount = 0;
	sys->roundingCount = 0;
	sys->firstOutputIndex = 0;
	sys->iPictureLimit = -1;
	sys->pPictureLimit = -1;
	sys->bPictureLimit = -1;
	sys->mp = mp;
	sys->convertOutput = 1;
	_clearOnce(sys);
	sceMpegReset(mp);
	sceMpegClearRefBuff(mp);
	sys->refs.pastFrame = (mpegPicture_t *)&sys->refImages[0];
	sys->refs.futureFrame = (mpegPicture_t *)&sys->refImages[1];
	sys->refs.bFrame = (mpegPicture_t *)&sys->refImages[2];
	sys->refs.pastTop = (mpegPicture_t *)&sys->refImages[3];
	sys->refs.futureTop = (mpegPicture_t *)&sys->refImages[4];
	sys->refs.bTop = (mpegPicture_t *)&sys->refImages[5];
	sys->refs.pastBottom = (mpegPicture_t *)&sys->refImages[6];
	sys->refs.futureBottom = (mpegPicture_t *)&sys->refImages[7];
	sys->refs.bBottom = (mpegPicture_t *)&sys->refImages[8];
	_sceMpegAlalcSetDynamic(&sys->alalc);
	sys->maxDisplayNumber = -1;
	sys->gopBaseNumber = 0;
	sys->newGop = 0;
	align = (unsigned int)sys->blockBuffers[0] & 0x3f;
	if (align) {
		_sceMpegError1(sys, sdkMpegErrBstagAlign, align);
		return 0;
	}
	align = (unsigned int)sys->blockBuffers[1] & 0x3f;
	if (align) {
		_sceMpegError1(sys, sdkMpegErrIdctAlign, align);
		return 0;
	}
	return 1;
}

void MPEG_SECTION(_clearEach) _clearEach(mpegInternal_t *sys)
{
	int intr;
	sys->bitsInvalid = 1;
	sys->resetDc = 0;
	intr = DIntr();
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 | 0x10000;
	*(volatile unsigned int *)0x1000b000 = 0;
	*(volatile unsigned int *)0x1000b400 = 0;
	*(volatile unsigned int *)0x1000d400 = 0;
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 & ~0x10000;
	if (intr) EIntr();
	*(volatile unsigned int *)0x1000b020 = 0;
	*(volatile unsigned int *)0x1000b420 = 0;
	*(volatile unsigned int *)0x1000d420 = 0;
	*(volatile unsigned int *)0x10002010 = 0x40000000;
	sceIpuSync(0, 0);
}


extern const char sdkMpegErrBufferSize[];
extern const char sdkMpegErrCscHandler[];
extern unsigned int sdkMpegPictureModeTable[16];
extern int _sceMpegNextHeader(mpegInternal_t *);
extern int _sceMpegFlush(mpeg_t *);
extern void _sceMpegOutputFrame(mpegInternal_t *, int, int);
extern int _decPicture(mpegInternal_t *);
extern void _cpr8(mpegInternal_t *, mpegPicture_t *);
extern void _sceMpegCscStoreRefImage(mpegInternal_t *, mpegPicture_t *);
extern void _doCSC2(mpegInternal_t *, unsigned int, int);
extern int _ch3dmaCSC(int, mpegIpuOutputDma_t *);
extern int _ch4dma(int, mpegIpuInputDma_t *);
extern int _sceMpegDispatchMpegCallback(mpeg_t *, mpegCbData_t *);
extern void _sceMpegError(mpegInternal_t *, const char *);
extern int sceSnprintf(char *, int, const char *, ...);
extern int DIntr(void);
extern int EIntr(void);
extern int AddDmacHandler2();
extern int RemoveDmacHandler(int, int);
extern int EnableDmac(int);
extern int DisableDmac(int);
extern void FlushCache(int);

static inline int mpegSwapGp(int gp)
{
	int old;
	__asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
	return old;
}

static inline void mpegSync(void)
{
	__asm__ volatile("sync");
}

static inline void mpegEnableInt(void)
{
	__asm__ volatile("ei");
}

int MPEG_SECTION(_updateRefImage) _updateRefImage(mpegInternal_t *p, int arg1)
{
	mpegPicture_t *rec;
	int ret;
	int n;
	mpegPicture_t *tmp;
	mpegPicture_t *cur;
	int type;
	int mode;

	rec = 0;
	ret = 0;
	type = p->pictureStructure;
	mode = p->pictureCodingType;
	n = (type == 3) ? 2 : 4;
	if (mode == 3) {
		p->refs.currentFrame = p->refs.bFrame;
		p->refs.currentTop = p->refs.bTop;
		p->refs.currentBottom = p->refs.bBottom;
		if (p->iPictureCount + p->pPictureCount >= n) {
			p->resetReferences = 0;
			p->brokenLink = 0;
			p->closedGop = 0;
		}
		if ((p->resetReferences != 0 || p->brokenLink != 0) && p->closedGop == 0) {
			mpegPicture_t *ra = p->refs.pastFrame;
			mpegPicture_t *rb = p->refs.pastTop;
			mpegPicture_t *rc;
			ra->state = 0;
			rc = p->refs.pastBottom;
			rb->state = 0;
			rc->state = 0;
			type = p->pictureStructure;
		}
		p->resetReferences = 0;
		p->brokenLink = 0;
		if (type == 3) {
			if (p->refs.pastFrame->state == 1 || p->closedGop != 0) {
				if (p->refs.futureFrame->state == 1) {
					ret = 1;
				}
			}
		} else {
			if ((p->refs.pastTop->state == 1 && p->refs.pastBottom->state == 1) || p->closedGop != 0) {
				if (p->refs.futureTop->state == 1) {
					if (p->refs.futureBottom->state == 1) {
						ret = 1;
					}
				}
			}
		}
	} else {
		if (arg1 == 0) {
			tmp = p->refs.pastFrame;
			p->refs.pastFrame = p->refs.futureFrame;
			p->refs.futureFrame = tmp;
			tmp = p->refs.pastTop;
			p->refs.pastTop = p->refs.futureTop;
			p->refs.futureTop = tmp;
			tmp = p->refs.pastBottom;
			p->refs.pastBottom = p->refs.futureBottom;
			p->refs.futureBottom = tmp;
		}
		p->refs.currentFrame = p->refs.futureFrame;
		p->refs.currentTop = p->refs.futureTop;
		p->refs.currentBottom = p->refs.futureBottom;
		if (type == 3) {
			if (mode != 2 || p->refs.pastFrame->state == 1) {
				ret = 1;
			}
		} else {
			cur = (type == 1) ? p->refs.currentBottom : p->refs.currentTop;
			if (mode != 2 || (arg1 != 0 && cur->state == 1) ||
			    (p->refs.pastTop->state == 1 && p->refs.pastBottom->state == 1)) {
				ret = 1;
			}
		}
	}
	switch (type) {
	case 3:
		rec = p->refs.currentFrame;
		break;
	case 1:
		rec = p->refs.currentTop;
		break;
	case 2:
		rec = p->refs.currentBottom;
		break;
	}
	rec->state = 0;
	{
		long la = p->pts;
		int sa = p->pictureCodingType;
		rec->pts = la;
		rec->codingType = sa;
	}
	{
		long lb = p->dts;
		int sb = p->pictureStructure;
		rec->dts = lb;
		rec->structure = sb;
	}
	rec->progressiveSequence = p->progressiveSequence;
	rec->progressiveFrame = p->progressiveFrame;
	rec->topFieldFirst = p->topFieldFirst;
	rec->repeatFirstField = p->repeatFirstField;
	rec->firstHorizontalOffset = p->frameHOffset[0];
	rec->secondHorizontalOffset = p->frameHOffset[1];
	rec->thirdHorizontalOffset = p->frameHOffset[2];
	rec->firstVerticalOffset = p->frameVOffset[0];
	rec->secondVerticalOffset = p->frameVOffset[1];
	rec->thirdVerticalOffset = p->frameVOffset[2];
	rec->displayWidth = p->sequenceDisplayWidth;
	rec->displayHeight = p->sequenceDisplayHeight;
	return ret;
}

int MPEG_SECTION(_decodeOrSkipFrame) _decodeOrSkipFrame(mpeg_t *handle, void *data, int limit)
{
	mpegInternal_t *ctx = handle->sys;
	int skipped = 0;
	int result;
	int event[8];
	int index = (int)data;

	if (limit == -1 || index < limit) {
		if (ctx->outputState == 0) {
			handle->frameCount = 0;
			ctx->outputState = 1;
		}
		{
			int decoded;
			int selection = _updateRefImage(ctx, 0);
			decoded = 0;
			if (selection != 0) {
				decoded = _decPicture(ctx) != 0;
			}
			result = decoded;
		}
	} else {
		result = _updateRefImage(ctx, 0);
		event[0] = 1;
		if (handle != 0) {
			mpegInternal_t *selection = handle->sys;
			if (selection != 0) {
				int (*fn)(mpeg_t *, int *, int) = (int (*)(mpeg_t *, int *, int))selection->callbacks[MPEG_CB_NODATA].func;
				if (fn != 0) {
					int savedGp;
					savedGp = mpegSwapGp(selection->callbacks[MPEG_CB_NODATA].gp);
					fn(handle, event, *(int *)((unsigned char *)selection + event[0] * 12 + 0x10));
					mpegSwapGp(savedGp);
				}
			}
		}
		skipped = 1;
	}
	if (ctx->aborted != 0) {
		return 0;
	}
	_sceMpegOutputFrame(ctx, ctx->pictureIndex, ctx->pendingCount);
	if (ctx->pictureStructure != 3 && skipped == 0) {
		ctx->secondField = ctx->secondField == 0;
	}
	handle->frameCount = ctx->pictureIndex - ctx->firstOutputIndex;
	if (ctx->secondField == 0) {
		ctx->pictureIndex += 1;
		ctx->pendingCount += 1;
	}
	return result;
}

int MPEG_SECTION(_decodeOrSkipField) _decodeOrSkipField(mpeg_t *handle, void *data, int limit)
{
	mpegInternal_t *ctx = handle->sys;
	int decode = 0;
	int result;
	int expectedField;
	int event[8];
	int index = (int)data;

	ctx->secondField = 0;
	if (limit == -1 || index < limit) {
		decode = 1;
	}
	if (ctx->outputState == 0) {
		handle->frameCount = 0;
		ctx->outputState = 1;
	}
	if (_updateRefImage(ctx, 0) != 0 && decode != 0) {
		_decPicture(ctx);
	}
	if (ctx->aborted != 0) {
		return 0;
	}
	ctx->secondField = 1;
	if (_sceMpegNextHeader(ctx) == 0) {
		_sceMpegFlush(handle);
		ctx->isEnd = 1;
		return 0;
	}
	expectedField = (ctx->firstStructure ^ 1) != 0 ? 1 : 2;
	if (ctx->pictureStructure != expectedField) {
		return -1;
	}
	{
		int selection = 0;
		if (_updateRefImage(ctx, 1) != 0) {
			selection = 1;
		}
		result = 0;
		if (selection != 0 && decode != 0) {
			if (_decPicture(ctx) != 0) {
				result = 1;
			}
		}
	}
	if (ctx->aborted != 0) {
		return 0;
	}
	_sceMpegOutputFrame(ctx, ctx->pictureIndex, ctx->pendingCount);
	ctx->secondField = 0;
	handle->frameCount = ctx->pictureIndex - ctx->firstOutputIndex;
	ctx->pictureIndex += 1;
	ctx->pendingCount += 1;
	if (decode == 0) {
		event[0] = 1;
		if (handle != 0) {
			mpegInternal_t *selection = handle->sys;
			if (selection != 0) {
				int (*fn)(mpeg_t *, int *, int) = (int (*)(mpeg_t *, int *, int))selection->callbacks[MPEG_CB_NODATA].func;
				if (fn != 0) {
					int savedGp;
					savedGp = mpegSwapGp(selection->callbacks[MPEG_CB_NODATA].gp);
					fn(handle, event, *(int *)((unsigned char *)selection + event[0] * 12 + 0x10));
					mpegSwapGp(savedGp);
				}
			}
		}
	}
	return result;
}

void MPEG_SECTION(_cpr8) _cpr8(mpegInternal_t *decoder, mpegPicture_t *picture)
{
	unsigned int src;
	unsigned int dst;
	int column_bytes;
	int quadwords;
	int var1;
	int cnt;
	unsigned int var2;
	int i;
	int j;
	int di;
	unsigned int a;
	unsigned int b;

	src = (unsigned int)picture->data & 0x0FFFFFFF;
	var2 = decoder->outputBuffer & 0x0FFFFFFF;
	if (decoder->pictureStructure == 3 || decoder->outputHeight == 0) {
		column_bytes = picture->mbHeight * 0x180;
		quadwords = column_bytes >> 4;
		if (decoder->outputHeight) {
			var1 = (decoder->outputHeight >> 4) * 0x180;
		} else {
			var1 = column_bytes;
		}
		cnt = 1;
	} else {
		var1 = (decoder->outputHeight >> 4) * 0xC0;
		column_bytes = (picture->mbHeight >> 1) * 0x180;
		quadwords = column_bytes >> 4;
		cnt = 2;
	}
	for (i = 0; i < cnt; i++) {
		dst = var2;
		for (j = 0; j < picture->mbWidth; j++) {
			di = DIntr();
			*(volatile unsigned int *)0x1000D480 = 0;
			*(volatile unsigned int *)0x1000D410 = src;
			*(volatile unsigned int *)0x1000D420 = quadwords;
			*(volatile unsigned int *)0x1000D400 = 0x101;
			if (di) {
				EIntr();
			}
			a = src + column_bytes;
			b = dst + var1;
			while (*(volatile unsigned int *)0x1000D400 & 0x100) {
			}
			di = DIntr();
			*(volatile unsigned int *)0x1000D080 = 0;
			*(volatile unsigned int *)0x1000D010 = dst;
			*(volatile unsigned int *)0x1000D020 = quadwords;
			*(volatile unsigned int *)0x1000D000 = 0x100;
			if (di) {
				EIntr();
			}
			while (*(volatile unsigned int *)0x1000D000 & 0x100) {
			}
			while (*(volatile unsigned int *)0x1000D020) {
			}
			dst = b;
			src = a;
		}
		var2 += decoder->outputMaxMacroblocks * 0xC0;
	}
}

static inline void mpegFrameTimestamp(mpegInternal_t *s, long *pa, long *pb, long *pc, mpegPicture_t *in)
{
	int n;
	int odd;
	int b;

	if (s->interpolateTimeStamps && in->pts < 0 && s->lastPts >= 0) {
		n = s->lastFieldCount;
		b = n & 1;
		{
			long q = s->frameDuration & 1;
			long r = s->roundingCount & 1;
			odd = b & r & q;
		}
		*pa = s->lastPts + ((int)((s->frameDuration * n) >> 1) + odd);
		if (b & s->frameDuration) {
			s->roundingCount++;
		}
	} else {
		*pa = in->pts;
	}
	if (s->outputStatus == 2 && s->pendingPts >= 0) {
		*pa = s->pendingPts;
		s->outputStatus = 0;
		s->pendingPts = -1;
	}
	*pb = in->dts;
	*pc = (long)in->progressiveSequence << 8 | (long)in->progressiveFrame << 7 | (long)in->topFieldFirst << 6 | (long)in->repeatFirstField << 5 | (long)in->structure << 3 | in->codingType;
}

static inline int mpegOutputBufferFits(mpegInternal_t *s, mpegPicture_t *a1)
{
	char buf[0x100];
	int ok;

	if (s->outputHeight) {
		ok = s->outputWidth >= a1->width && s->outputHeight >= a1->height;
	} else {
		ok = s->outputMaxMacroblocks >= a1->mbWidth * a1->mbHeight;
	}
	if (!ok) {
		sceSnprintf(buf, 0x100, sdkMpegErrBufferSize, a1->width, a1->height);
		_sceMpegError(s, buf);
	}
	return ok;
}

void MPEG_SECTION(_dispRefImage) _dispRefImage(mpegInternal_t *decoder, mpegPicture_t *picture, int index)
{
	mpegFrameTimestamp(decoder, &decoder->mp->pts, &decoder->mp->dts, (long *)&decoder->mp->flags, picture);
	decoder->lastPts = decoder->mp->pts;
	decoder->lastFieldCount = sdkMpegPictureModeTable[(int)((long)decoder->mp->flags >> 5) & 0xF];
	decoder->displayWidth = picture->displayWidth;
	decoder->displayHeight = picture->displayHeight;
	decoder->outputHOffset[0] = picture->firstHorizontalOffset;
	decoder->outputHOffset[1] = picture->secondHorizontalOffset;
	decoder->outputHOffset[2] = picture->thirdHorizontalOffset;
	decoder->outputVOffset[0] = picture->firstVerticalOffset;
	decoder->outputVOffset[1] = picture->secondVerticalOffset;
	decoder->outputVOffset[2] = picture->thirdVerticalOffset;
	if (mpegOutputBufferFits(decoder, picture) && picture->state == 1) {
		if (decoder->convertOutput) {
			_sceMpegCscStoreRefImage(decoder, picture);
		} else {
			_cpr8(decoder, picture);
		}
		if (decoder->outputState != 2) {
			decoder->outputState = 2;
			decoder->firstOutputIndex = decoder->pictureIndex;
		}
		decoder->pictureOutput = 1;
	}
}

void MPEG_SECTION(_dispRefImageField) _dispRefImageField(mpegInternal_t *decoder, mpegPicture_t *first, mpegPicture_t *second, int n)
{
	int var3;
	mpegPicture_t *top_field;
	mpegPicture_t *bottom_field;

	var3 = 0;
	if (decoder->pictureStructure == 2) {
		top_field = first;
		bottom_field = second;
		var3 = 0x40;
	} else {
		top_field = second;
		bottom_field = first;
	}
	mpegFrameTimestamp(decoder, &decoder->mp->pts, &decoder->mp->dts, (long *)&decoder->mp->flags, top_field);
	decoder->lastPts = decoder->mp->pts;
	decoder->lastFieldCount = 1;
	mpegFrameTimestamp(decoder, &decoder->mp->pts2nd, &decoder->mp->dts2nd, (long *)&decoder->mp->flags2nd, bottom_field);
	decoder->lastPts = decoder->mp->pts2nd;
	decoder->lastFieldCount = 1;
	decoder->mp->flags |= var3;
	decoder->mp->flags2nd |= var3;
	decoder->displayWidth = top_field->displayWidth;
	decoder->displayHeight = top_field->displayHeight;
	decoder->outputHOffset[0] = top_field->firstHorizontalOffset;
	decoder->outputHOffset[1] = bottom_field->secondHorizontalOffset;
	decoder->outputVOffset[0] = top_field->firstVerticalOffset;
	decoder->outputVOffset[1] = bottom_field->secondVerticalOffset;
	if (mpegOutputBufferFits(decoder, first) && first->state == 1 && second->state == 1) {
		first->mbHeight <<= 1;
		if (decoder->convertOutput) {
			_sceMpegCscStoreRefImage(decoder, first);
		} else {
			_cpr8(decoder, first);
		}
		first->mbHeight >>= 1;
		if (decoder->outputState != 2) {
			decoder->outputState = 2;
			decoder->firstOutputIndex = decoder->pictureIndex;
		}
		decoder->pictureOutput = 1;
	}
}

void MPEG_SECTION(_doCSC2) _doCSC2(mpegInternal_t *decoder, unsigned int destination, int macroblocks)
{
	int event[8];
	mpegIpuOutputDma_t transfer;
	int handler;
	int restoreInterrupts;

	transfer.chunkCount = macroblocks / 0x3FF + 1;
	transfer.macroblockCount = macroblocks;
	transfer.destination = (destination + 0xFFC00) & 0xFFFFFFF;
	transfer.error = 0;
	transfer.chunksDone = 0;
	while (*(volatile int *)0x10002010 < 0) {
	}
	handler = AddDmacHandler2(3, _ch3dmaCSC, 0, &transfer);
	*(volatile unsigned int *)0x1000E010 = 8;
	EnableDmac(3);
	restoreInterrupts = DIntr();
	{
		volatile unsigned int *madr = (volatile unsigned int *)0x1000B010;
		volatile unsigned int *qwc = (volatile unsigned int *)0x1000B020;
		volatile unsigned int *chcr = (volatile unsigned int *)0x1000B000;
		*madr = destination & 0xFFFFFFF;
		*qwc = 0xFFC0;
		*chcr = 0x100;
	}
	if (restoreInterrupts) {
		EIntr();
	}
	*(volatile unsigned int *)0x10002000 = 0x700003FF;
	event[0] = 4;
	_sceMpegDispatchMpegCallback(decoder->mp, (mpegCbData_t *)event);
	while (transfer.chunksDone < transfer.chunkCount) {
	}
	if (transfer.error) {
		_sceMpegError(decoder, sdkMpegErrCscHandler);
	}
	while (*(volatile int *)0x10002010 < 0) {
	}
	DisableDmac(3);
	RemoveDmacHandler(3, handler);
}

static inline void mpegCscCommand(mpegInternal_t *ctx, unsigned int command)
{
	unsigned int type;

	*(volatile unsigned int *)0x10002000 = command;
	type = command & 0xF0000000;
	ctx->ipuCmd = type;
	if (type == 0x20000000 || type == 0x30000000 || type == 0x40000000) {
		ctx->bitsInvalid = 0;
	} else {
		ctx->bitsInvalid = 1;
	}
}

static inline void mpegCscDma(mpegInternal_t *ctx, unsigned int destination, int macroblocks)
{
	int restoreInterrupts;
	int event[8];
	unsigned int quadwords = (unsigned int)macroblocks << 6;

	while (*(volatile int *)0x10002010 < 0) {
	}
	restoreInterrupts = DIntr();
	*(volatile unsigned int *)0x1000B010 = destination & 0xFFFFFFF;
	*(volatile unsigned int *)0x1000B020 = quadwords;
	*(volatile unsigned int *)0x1000B000 = 0x100;
	if (restoreInterrupts) {
		EIntr();
	}
	mpegCscCommand(ctx, (unsigned int)macroblocks | 0x70000000);
	event[0] = 4;
	_sceMpegDispatchMpegCallback(ctx->mp, (mpegCbData_t *)event);
	while ((*(volatile unsigned int *)0x1000B000 >> 8) & 1) {
	}
	while (*(volatile int *)0x10002010 < 0) {
	}
}

void MPEG_SECTION(_sceMpegCscStoreRefImage) _sceMpegCscStoreRefImage(mpegInternal_t *decoder, mpegPicture_t *picture)
{
	mpegCbTimeStamp_t event;
	mpegIpuInputDma_t transfer;
	int macroblocks;
	int small;
	int handler;
	int restoreInterrupts;
	unsigned int mask;
	unsigned int maxQuadwords;

	event.type = 2;
	macroblocks = picture->mbWidth * picture->mbHeight;
	_sceMpegDispatchMpegCallback(decoder->mp, (mpegCbData_t *)&event);
	if (*(volatile unsigned int *)0x10002010 & 0x4000) {
		*(volatile unsigned int *)0x10002010 = 0x40000000;
	}
	small = macroblocks < 0x400;
	while (*(volatile int *)0x10002010 < 0) {
	}
	*(volatile unsigned int *)0x10002000 = 0;
	decoder->bitsInvalid = 1;
	decoder->ipuCmd = 0;
	while (*(volatile int *)0x10002010 < 0) {
	}
	FlushCache(0);
	mask = 0xFFFFFFF;
	transfer.sourceAddress = (unsigned int)picture->data & mask;
	transfer.leftQuadwords = macroblocks * 0x18;
	maxQuadwords = 0xFFFF;
	if (maxQuadwords < transfer.leftQuadwords) {
		handler = AddDmacHandler2(4, _ch4dma, 0, &transfer);
		*(volatile unsigned int *)0x1000E010 = 0x10;
		EnableDmac(4);
		restoreInterrupts = DIntr();
		*(volatile unsigned int *)0x1000B410 = transfer.sourceAddress;
		*(volatile unsigned int *)0x1000B420 = maxQuadwords;
		*(volatile unsigned int *)0x1000B400 = 0x101;
		if (restoreInterrupts) {
			EIntr();
		}
		transfer.sourceAddress = (transfer.sourceAddress + 0xFFFF0) & mask;
		transfer.leftQuadwords = transfer.leftQuadwords - maxQuadwords;
		if (small) {
			mpegCscDma(decoder, decoder->outputBuffer, macroblocks);
		} else {
			_doCSC2(decoder, decoder->outputBuffer, macroblocks);
		}
		DisableDmac(4);
		RemoveDmacHandler(4, handler);
	} else {
		restoreInterrupts = DIntr();
		*(volatile unsigned int *)0x1000B410 = (unsigned int)picture->data & mask;
		*(volatile unsigned int *)0x1000B420 = transfer.leftQuadwords;
		*(volatile unsigned int *)0x1000B400 = 0x101;
		if (restoreInterrupts) {
			EIntr();
		}
		transfer.leftQuadwords = 0;
		if (small) {
			mpegCscDma(decoder, decoder->outputBuffer, macroblocks);
		} else {
			_doCSC2(decoder, decoder->outputBuffer, macroblocks);
		}
	}
	event.type = 3;
	_sceMpegDispatchMpegCallback(decoder->mp, (mpegCbData_t *)&event);
}

int MPEG_SECTION(_ch3dmaCSC) _ch3dmaCSC(int channel, mpegIpuOutputDma_t *state)
{
	int last;

	*(volatile unsigned int *)0x1000E010 = 8;
	state->chunksDone++;
	if (*(volatile unsigned int *)0x1000B020 != 0 || (*(volatile unsigned int *)0x1000B000 & 0x100)) {
		state->error = 1;
		mpegSync();
		mpegEnableInt();
		return 0;
	}
	last = state->chunkCount - 1;
	if (state->chunksDone < last) {
		*(volatile unsigned int *)0x1000B010 = state->destination;
		*(volatile unsigned int *)0x1000B020 = 0xFFC0;
		*(volatile unsigned int *)0x1000B000 = 0x100;
		*(volatile unsigned int *)0x10002000 = 0x700003FF;
		state->destination = (state->destination + 0xFFC00) & 0xFFFFFFF;
	} else if (state->chunksDone == last) {
		state->macroblockCount -= state->chunksDone * 0x3FF;
		*(volatile unsigned int *)0x1000B010 = state->destination;
		*(volatile unsigned int *)0x1000B020 = state->macroblockCount << 6;
		*(volatile unsigned int *)0x1000B000 = 0x100;
		*(volatile unsigned int *)0x10002000 = state->macroblockCount | 0x70000000;
	}
	mpegSync();
	mpegEnableInt();
	return 0;
}

int MPEG_SECTION(_ch4dma) _ch4dma(int channel, mpegIpuInputDma_t *input)
{
	*(volatile unsigned int *)0x1000E010 = 0x10;
	if (input->leftQuadwords == 0) {
		mpegSync();
		mpegEnableInt();
		return 1;
	}
	if (input->leftQuadwords > 0xFFFF) {
		*(volatile unsigned int *)0x1000B410 = input->sourceAddress;
		*(volatile unsigned int *)0x1000B420 = 0xFFFF;
		*(volatile unsigned int *)0x1000B400 = 0x101;
		input->sourceAddress = (input->sourceAddress + 0xFFFF0) & 0xFFFFFFF;
		input->leftQuadwords -= 0xFFFF;
	} else {
		*(volatile unsigned int *)0x1000B410 = input->sourceAddress;
		*(volatile unsigned int *)0x1000B420 = input->leftQuadwords;
		*(volatile unsigned int *)0x1000B400 = 0x101;
		input->leftQuadwords = 0;
	}
	mpegSync();
	mpegEnableInt();
	return 0;
}




int MPEG_SECTION(sceMpegInit) sceMpegInit(void)
{
	int intr = DIntr();
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 | 0x10000;
	*(volatile unsigned int *)0x1000b000 &= ~0x100;
	*(volatile unsigned int *)0x1000b400 &= ~0x100;
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 & ~0x10000;
	if (intr) EIntr();
	*(volatile unsigned int *)0x1000b020 = 0;
	*(volatile unsigned int *)0x1000b420 = 0;
	sceIpuInit();
	return 1;
}

int MPEG_SECTION(sceMpegDelete) sceMpegDelete(mpeg_t *mp)
{
	return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00142148);

int MPEG_SECTION(sceMpegGetPicture) sceMpegGetPicture(mpeg_t *mp, void *rgb32, int mbCount)
{
	mpegInternal_t *sys;
	rgb32 = (void *)(((unsigned int)rgb32 & 0x0fffffff) | 0x20000000);
	sys = mp->sys;
	sys->convertOutput = 1;
	sys->outputBuffer = (unsigned int)rgb32;
	sys->outputMaxMacroblocks = mbCount;
	sys->outputHeight = 0;
	sys->outputWidth = 0;
	return _getpic(mp);
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00142198);

int MPEG_SECTION(sceMpegReset) sceMpegReset(mpeg_t *mp)
{
	mpegInternal_t *sys = mp->sys;
	sys->aborted = 0;
	sys->isEnd = 0;
	sys->pendingCount = 0;
	sys->outputState = 0;
	mp->frameCount = 0;
	sys->firstOutputIndex = 0;
	sys->lastPts = -1;
	_clearEach(sys);
	sys->pictureIndex = 0;
	sys->isMpeg2 = 0;
	*(volatile unsigned int *)0x10002010 = (*(volatile unsigned int *)0x10002010 & ~0x800000) | 0x800000;
	return 1;
}

int MPEG_SECTION(sceMpegIsEnd) sceMpegIsEnd(mpeg_t *mp)
{
	return mp->sys->isEnd;
}

int MPEG_SECTION(sceMpegIsRefBuffEmpty) sceMpegIsRefBuffEmpty(mpeg_t *mp)
{
	return !mp->sys->pendingCount;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00142240);

void *MPEG_SECTION(sceMpegAddCallback) sceMpegAddCallback(mpeg_t *mp, int type, void *func, void *data)
{
	int gp;
	mpegInternal_t *sys = mp->sys;
	void *old = sys->callbacks[type].func;
	sys->callbacks[type].func = func;
	sys->callbacks[type].data = data;
	GET_GP(gp);
	sys->callbacks[type].gp = gp;
	return old;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00142280);

int MPEG_SECTION(_sceMpegDispatchMpegCallback) _sceMpegDispatchMpegCallback(mpeg_t *mp, mpegCbData_t *cb)
{
	int ret = 0;
	if (mp) {
		mpegInternal_t *sys = mp->sys;
		if (sys) {
			int (*func)(mpeg_t *, mpegCbData_t *, void *) = sys->callbacks[cb->type].func;
			if (func) {
				int old = changeGp(sys->callbacks[cb->type].gp);
				ret = func(mp, cb, sys->callbacks[cb->type].data);
				changeGp(old);
			}
		}
	}
	return ret;
}

int MPEG_SECTION(_sceMpegDispatchMpegCbNodata) _sceMpegDispatchMpegCbNodata(mpeg_t *mp)
{
	mpegCbData_t cb;
	cb.type = 1;
	if (mp) {
		mpegInternal_t *sys = mp->sys;
		if (sys) {
			int (*func)(mpeg_t *, mpegCbData_t *, void *) = sys->callbacks[cb.type].func;
			if (func) {
				int old = changeGp(sys->callbacks[cb.type].gp);
				func(mp, &cb, sys->callbacks[cb.type].data);
				changeGp(old);
			}
		}
	}
	return 1;
}

int MPEG_SECTION(_decodeOrSkip) _decodeOrSkip(mpeg_t *mp, void *data, int count)
{
	int ret;
	if (mp->sys->pictureStructure != 3) ret = _decodeOrSkipField(mp, data, count);
	else ret = _decodeOrSkipFrame(mp, data, count);
	return ret;
}

int MPEG_SECTION(sceMpegClearRefBuff) sceMpegClearRefBuff(mpeg_t *mp)
{
	mpegInternal_t *sys = mp->sys;
	if (sys->refs.pastFrame) sys->refs.pastFrame->state = 0;
	if (sys->refs.pastTop) sys->refs.pastTop->state = 0;
	if (sys->refs.pastBottom) sys->refs.pastBottom->state = 0;
	if (sys->refs.futureFrame) sys->refs.futureFrame->state = 0;
	if (sys->refs.futureTop) sys->refs.futureTop->state = 0;
	if (sys->refs.futureBottom) sys->refs.futureBottom->state = 0;
	return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00142420);

int MPEG_SECTION(_decPicture) _decPicture(mpegInternal_t *sys)
{
	mpegPicture_t *image;
	int ret;
	if (sys->pictureStructure == 3 && sys->secondField) {
		_sceMpegError(sys, sdkMpegErrPictureData);
		sys->secondField = 0;
	}
	switch (sys->pictureStructure) {
	case 3:
		image = sys->refs.currentFrame;
		break;
	case 1:
		image = sys->refs.currentTop;
		break;
	case 2:
		image = sys->refs.currentBottom;
		break;
	default:
		image = sys->refs.currentFrame;
		_sceMpegError(sys, sdkMpegErrPictureStructure);
	}
	ret = _sceMpegPictureData0(sys);
	if (ret) image->state = 1;
	return ret;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00142514);

void MPEG_SECTION(_sceMpegAlalcInit) _sceMpegAlalcInit(mpegAlalc_t *a, unsigned int base, int size)
{
	a->base = base;
	a->size = size;
	a->ptr = base;
	a->dynamic = base;
}

void MPEG_SECTION(_sceMpegAlalcSetDynamic) _sceMpegAlalcSetDynamic(mpegAlalc_t *a)
{
	a->dynamic = a->ptr;
}

void MPEG_SECTION(_sceMpegAlalcFree) _sceMpegAlalcFree(mpegAlalc_t *a)
{
	a->ptr = a->dynamic;
}

unsigned int MPEG_SECTION(_sceMpegAlalcAlloc) _sceMpegAlalcAlloc(mpegInternal_t *sys, mpegAlalc_t *a, unsigned int size, unsigned int align)
{
	unsigned int p = (a->ptr + align - 1) / align * align;
	unsigned int end = p + size;
	if (a->base + a->size >= end) {
		a->ptr = end;
		return p;
	}
	_sceMpegError(sys, sdkMpegErrAlloc);
	return 0;
}

int MPEG_SECTION(_sceMpegDefaultStopDMA) _sceMpegDefaultStopDMA(mpeg_t *mp)
{
	sceIpuStopDMA(&mp->sys->dmaEnv);
	return 1;
}

int MPEG_SECTION(_sceMpegDefaultRestartDMA) _sceMpegDefaultRestartDMA(mpeg_t *mp)
{
	sceIpuRestartDMA(&mp->sys->dmaEnv);
	return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_0014260C);




int MPEG_SECTION(_sceMpegFlush) _sceMpegFlush(mpeg_t *mp)
{
	mpegInternal_t *sys = mp->sys;
	int ret = 0;
	if (sys->pendingCount && sys->outputState) {
		int count = sys->pictureIndex;
		if (sys->secondField) {
			_sceMpegError(sys, sdkMpegErrFlush);
		} else if (sys->pictureStructure == 3) {
			_dispRefImage(sys, sys->refs.futureFrame, count - 1);
		} else {
			_dispRefImageField(sys, sys->refs.futureTop, sys->refs.futureBottom, count - 1);
		}
		ret = 1;
		sys->secondField = 0;
		mp->frameCount = sys->pictureIndex - sys->firstOutputIndex;
		sys->pendingCount = 0;
	}
	return ret;
}

void MPEG_SECTION(_sceMpegOutputFrame) _sceMpegOutputFrame(mpegInternal_t *sys, int count, int output)
{
	if (output) {
		if (sys->pictureStructure == 3) {
			mpegPicture_t *image;
			if (sys->pictureCodingType == 3) image = sys->refs.bFrame;
			else image = sys->refs.pastFrame;
			_dispRefImage(sys, image, count - 1);
		} else {
			mpegPicture_t *top, *bottom;
			if (sys->pictureCodingType == 3) {
				top = sys->refs.bTop;
				bottom = sys->refs.bBottom;
			} else {
				top = sys->refs.pastTop;
				bottom = sys->refs.pastBottom;
			}
			_dispRefImageField(sys, top, bottom, count - 1);
		}
	}
	if (sys->outputStatus == 1) sys->outputStatus = 2;
}





INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/sdk/mpeg/libmpeg", func_00143984);


/* The 16-byte field-bit-count table is copied as a whole; a struct type is
 * needed for the exact 16-byte block copy. */
typedef struct mpegFieldBitCounts {
	unsigned char b[16];
} mpegFieldBitCounts_t;

/* Local view of a stream handler table entry: the callback $gp is a pointer,
 * which is what the $gp swap below takes and what the scheduler's alias
 * analysis expects for loads from the table. */
typedef struct mpegDemuxHandler {
	/* 0x00 */ unsigned long id;
	/* 0x08 */ unsigned long mask;
	/* 0x10 */ int (*func)(void *, void *, int);
	/* 0x14 */ int data;
	/* 0x18 */ void *gp;
	/* 0x1c */ int pad;
} mpegDemuxHandler_t;

extern int _pack_header(mpegBitReader_t *, mpegPackHeader_t *);
extern int _PES_packet(mpegInternal_t *, mpegBitReader_t *, mpegPacket_t *);
extern int _system_header(mpegBitReader_t *, mpegPackHeader_t *);
extern void _sceMpegError(mpegInternal_t *, const char *);
extern const char sdkMpegErrPackHeaderFlag[];
extern const mpegFieldBitCounts_t sdkMpegPackFieldBitCounts;

/* Swap $gp around a stream handler callback, returning the old value. */
static inline void *swapGp(void *gp)
{
	void *old;
	__asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
	return old;
}

static inline void demuxFill(mpegBitReader_t *bs)
{
	while (bs->validBits < 57) {
		bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->validBits);
		if (bs->ptr >= bs->end) bs->ptr = bs->top;
		bs->validBits += 8;
	}
}

static inline void demuxInit(mpegBitReader_t *bs, unsigned char *start, unsigned char *bufstart, int bufsize)
{
	bs->size = bufsize;
	bs->base = start;
	bs->ptr = start;
	bs->pos = 0;
	bs->top = bufstart;
	bs->end = bufstart + bufsize;
	bs->buf = 0;
	bs->validBits = 0;
	demuxFill(bs);
	bs->pos = 0;
}

static inline unsigned int demuxShow(mpegBitReader_t *bs, int count)
{
	return bs->buf >> (64 - count);
}

static inline unsigned char *demuxPointer(mpegBitReader_t *bs, int bitPosition)
{
	unsigned char *address = bs->base + (bitPosition >> 3);
	if (address >= bs->end) address -= bs->size;
	return address;
}

int MPEG_SECTION(sceMpegDemuxPssRing) sceMpegDemuxPssRing(mpeg_t *mpeg, unsigned char *start, int available_bytes, unsigned char *bufstart, int bufsize)
{
	mpegBitReader_t bs;
	mpegDemuxPack_t hdr;
	mpegBitReader_t *bitstream;
	mpegDemuxPack_t *pss_header;
	mpegCbStream_t cb;
	int (*fallback)(void *, void *, int) = 0;
	int fallbackData = 0;
	mpegDemuxHandler_t *tbl;
	int consumed_bytes;
	void *fallbackGp;
	int i;
	int keepReading;
	mpegInternal_t *sys;

	keepReading = 1;
	consumed_bytes = 0;
	pss_header = &hdr;
	fallbackGp = 0;
	sys = mpeg->sys;
	tbl = (mpegDemuxHandler_t *)sys->streamHandlers;
	demuxInit(&bs, start, bufstart, bufsize);
	bitstream = &bs;
	i = 0;
	if (sys->streamHandlerCount > 0) {
		do {
			if (tbl[i].id == 0xBDFF000000ULL) {
				fallback = tbl[i].func;
				fallbackData = tbl[i].data;
				fallbackGp = tbl[i].gp;
			}
			if (fallback != 0) {
				break;
			}
			i++;
		} while (i < sys->streamHandlerCount);
	}
	for (;;) {
		if (demuxShow(bitstream, 32) == 0x1BA) {
			_pack_header(bitstream, &pss_header->header);
		}
		while (demuxShow(bitstream, 24) == 1 && demuxShow(bitstream, 32) != 0x1BA &&
		       demuxShow(bitstream, 32) != 0x1B9 && (int)bitstream->pos < available_bytes * 8 && keepReading) {
			_PES_packet(sys, bitstream, &pss_header->packet);
			if ((int)bitstream->pos > available_bytes * 8) {
				continue;
			}
			for (i = 0; i < sys->streamHandlerCount; i++) {
				if (tbl[i].id == (pss_header->packet.id & tbl[i].mask)) {
					void *gp;
					int headerpos = pss_header->packet.pktpos;
					cb.type = 6;
					cb.header = demuxPointer(bitstream, headerpos);
					cb.data = demuxPointer(bitstream, pss_header->packet.datapos);
					cb.len = pss_header->packet.datalen;
					cb.pts = pss_header->packet.pts;
					cb.dts = pss_header->packet.dts;
					gp = swapGp(tbl[i].gp);
					keepReading = tbl[i].func(mpeg, &cb, tbl[i].data);
					swapGp(gp);
					break;
				}
			}
			if (i == sys->streamHandlerCount && fallback != 0) {
				void *gp;
				int headerpos = pss_header->packet.pktpos;
				cb.type = 6;
				cb.header = demuxPointer(bitstream, headerpos);
				cb.data = demuxPointer(bitstream, pss_header->packet.datapos);
				cb.len = pss_header->packet.datalen;
				cb.pts = pss_header->packet.pts;
				cb.dts = pss_header->packet.dts;
				gp = swapGp(fallbackGp);
				keepReading = fallback(mpeg, &cb, fallbackData);
				swapGp(gp);
			}
			if (keepReading) {
				consumed_bytes = bitstream->pos >> 3;
			}
		}
		if ((int)bitstream->pos > available_bytes * 8 || demuxShow(bitstream, 32) != 0x1BA) {
			break;
		}
	}
	return consumed_bytes;
}

static inline void packShift(mpegBitReader_t *bs, int n)
{
	bs->buf <<= n;
	bs->validBits -= n;
	while (bs->validBits <= 56) {
		bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->validBits);
		if (bs->ptr >= bs->end) bs->ptr = bs->top;
		bs->validBits += 8;
	}
	bs->pos += n;
}

static inline unsigned int packGet(mpegBitReader_t *bs, int n)
{
	unsigned int v = bs->buf >> (64 - n);
	packShift(bs, n);
	return v;
}

int MPEG_SECTION(_pack_header) _pack_header(mpegBitReader_t *stream, mpegPackHeader_t *header)
{
	unsigned int a, b, c, n, i;

	packShift(stream, 34);
	a = packGet(stream, 3);
	packShift(stream, 1);
	b = packGet(stream, 15);
	packShift(stream, 1);
	c = packGet(stream, 15);
	packShift(stream, 1);
	header->clockExtension = packGet(stream, 9);
	packShift(stream, 30);
	n = packGet(stream, 3);
	header->scr = (a << 30) | (b << 15) | c;
	header->scrTopBit = a >> 2;
	for (i = 0; i < n; i++) {
		packShift(stream, 8);
	}
	if ((int)(stream->buf >> 32) == 0x1BB) {
		header->hasSystemHeader = 1;
		_system_header(stream, header);
	} else {
		header->hasSystemHeader = 0;
	}
	return 1;
}

static inline void pesFill(mpegBitReader_t *bs)
{
	while (bs->validBits < 57) {
		bs->buf |= (unsigned long)*bs->ptr++ << (56 - bs->validBits);
		if (bs->ptr >= bs->end) bs->ptr = bs->top;
		bs->validBits += 8;
	}
}

static inline unsigned int pesGetBits(mpegBitReader_t *bs, int n)
{
	unsigned int v;

	v = bs->buf >> (64 - n);
	bs->buf <<= n;
	bs->validBits -= n;
	pesFill(bs);
	bs->pos += n;
	return v;
}

static inline void pesSkipBits(mpegBitReader_t *bs, int n)
{
	bs->buf <<= n;
	bs->validBits -= n;
	pesFill(bs);
	bs->pos += n;
}

static inline void pesSeek(mpegBitReader_t *bs, int n)
{
	bs->buf = 0;
	bs->validBits = 0;
	bs->pos += n * 8;
	bs->ptr = bs->base + (int)(bs->pos >> 3);
	if (bs->ptr >= bs->end) bs->ptr -= bs->size;
	pesSkipBits(bs, 0);
}

int MPEG_SECTION(_PES_packet) _PES_packet(mpegInternal_t *decoder, mpegBitReader_t *stream, mpegPacket_t *packet)
{
	mpegFieldBitCounts_t tbl = sdkMpegPackFieldBitCounts;
	unsigned int v;
	unsigned int ptsdts, escr, flags, ext, hlen;
	int start;
	int len;

	packet->pktpos = stream->pos;
	pesSkipBits(stream, 24);
	packet->id = (unsigned long)pesGetBits(stream, 8) << 32;
	v = pesGetBits(stream, 16);
	packet->len = v;
	packet->dts = -1;
	packet->pts = -1;
	if (packet->id != 0xBC00000000 && packet->id != 0xBE00000000 && packet->id != 0xBF00000000
	    && packet->id != 0xF000000000 && packet->id != 0xF100000000 && packet->id != 0xFF00000000
	    && packet->id != 0xF200000000 && packet->id != 0xF800000000) {
		pesSkipBits(stream, 2);
		v = pesGetBits(stream, 2);
		packet->scrambling = v;
		pesSkipBits(stream, 4);
		ptsdts = pesGetBits(stream, 2);
		escr = pesGetBits(stream, 1);
		flags = pesGetBits(stream, 4);
		ext = pesGetBits(stream, 1);
		hlen = pesGetBits(stream, 8);
		start = stream->pos;
		if (ptsdts & 2) {
			unsigned int a, b, c, lo;

			pesSkipBits(stream, 4);
			a = pesGetBits(stream, 3);
			pesSkipBits(stream, 1);
			b = pesGetBits(stream, 15);
			pesSkipBits(stream, 1);
			c = pesGetBits(stream, 15);
			pesSkipBits(stream, 1);
			lo = (a << 30) | (b << 15) | c;
			packet->pts = (((unsigned long)(a >> 2)) << 32) | lo;
		}
		if (ptsdts == 3) {
			unsigned int a, b, c, lo;

			pesSkipBits(stream, 4);
			a = pesGetBits(stream, 3);
			pesSkipBits(stream, 1);
			b = pesGetBits(stream, 15);
			pesSkipBits(stream, 1);
			c = pesGetBits(stream, 15);
			pesSkipBits(stream, 1);
			lo = (a << 30) | (b << 15) | c;
			packet->dts = (((unsigned long)(a >> 2)) << 32) | lo;
		}
		if (escr == 1) {
			pesSkipBits(stream, 48);
		}
		if (flags) {
			int n = tbl.b[flags];

			pesSkipBits(stream, n);
		}
		if (ext == 1) {
			unsigned int priv, pack, seq, pstd, ext2;

			priv = pesGetBits(stream, 1);
			pack = pesGetBits(stream, 1);
			seq = pesGetBits(stream, 1);
			pstd = pesGetBits(stream, 1);
			pesSkipBits(stream, 3);
			ext2 = pesGetBits(stream, 1);
			if (priv == 1) {
				pesSkipBits(stream, 48);
				pesSkipBits(stream, 48);
				pesSkipBits(stream, 32);
			}
			if (pack == 1) {
				_sceMpegError(decoder, sdkMpegErrPackHeaderFlag);
				return 0;
			}
			if (seq == 1) {
				pesSkipBits(stream, 16);
			}
			if (pstd == 1) {
				pesSkipBits(stream, 16);
			}
			if (ext2 == 1) {
				unsigned int n, i;

				pesSkipBits(stream, 1);
				n = pesGetBits(stream, 7);
				for (i = 0; i < n; i++) {
					pesSkipBits(stream, 8);
				}
			}
		}
		{
			int k = hlen - (int)((stream->pos - start) >> 3);

			if (k) {
				pesSeek(stream, k);
			}
		}
		len = packet->len - hlen - 3;
		packet->datalen = len;
		packet->datapos = stream->pos;
		if (packet->id == 0xBD00000000) {
			packet->id |= pesGetBits(stream, 32);
			len -= 4;
		}
		if (len) {
			pesSeek(stream, len);
		}
	} else if (packet->id == 0xBC00000000 || packet->id == 0xBF00000000 || packet->id == 0xF000000000
		   || packet->id == 0xF100000000 || packet->id == 0xFF00000000 || packet->id == 0xF200000000
		   || packet->id == 0xF800000000) {
		int n = packet->len;

		if (packet->id == 0xBF00000000) {
			packet->id |= pesGetBits(stream, 32);
			n -= 4;
		}
		if (n) {
			pesSeek(stream, n);
		}
	} else if (packet->id == 0xBE00000000) {
		int n = packet->len;

		if (n) {
			pesSeek(stream, n);
		}
	}
	return 1;
}




/* Stream id for a type and stream number (inlined into sceMpegAddStrCallback). */
static inline unsigned long _strId(unsigned int type, int stream)
{
	unsigned long id = 0;
	int shift;
	if (type < 10) {
		switch (sdkMpegStrIds[type].mask) {
		case 0xffffffffff:
			shift = 0;
			break;
		case 0xffff000000:
			shift = 0x18;
			break;
		case 0xff00000000:
			shift = 0x20;
			break;
		default:
			return 0;
		}
		id = sdkMpegStrIds[type].value | ((long)stream << shift);
	}
	return id;
}

void *MPEG_SECTION(sceMpegAddStrCallback) sceMpegAddStrCallback(mpeg_t *mp, unsigned int type, int stream, void *func, void *data)
{
	mpegInternal_t *sys = mp->sys;
	mpegStrEntry_t *table = (mpegStrEntry_t *)sys->streamHandlers;
	void *old = 0;
	unsigned long id = _strId(type, stream);
	int i;
	int gp, count;
	for (i = 0; i < sys->streamHandlerCount; i++) {
		if (id == table[i].id) {
			old = (void *)table[i].func;
			break;
		}
	}
	if (i < 0x40) {
		table[i].id = id;
		table[i].func = (mpegStrHandler)func;
		table[i].data = data;
		table[i].mask = sdkMpegStrIds[type].mask;
		GET_GP_MEM(gp);
		count = sys->streamHandlerCount;
		table[i].gp = gp;
		sys->streamHandlerCount = count + 1;
	}
	return old;
}

void MPEG_SECTION(_ErrMessage) _ErrMessage(const char *message)
{
	scePrintf(sdkMpegErrFormat, message);
}

void MPEG_SECTION(_sceMpegStopIpuDma) _sceMpegStopIpuDma(void)
{
	int intr = DIntr();
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 | 0x10000;
	*(volatile unsigned int *)0x1000b000 = 0;
	*(volatile unsigned int *)0x1000b400 = 0;
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 & ~0x10000;
	if (intr) EIntr();
	*(volatile unsigned int *)0x1000b020 = 0;
	*(volatile unsigned int *)0x1000b420 = 0;
	*(volatile unsigned int *)0x10002010 = 0x40000000;
}

void MPEG_SECTION(_sceMpegErrorBdec) _sceMpegErrorBdec(mpegInternal_t *sys)
{
	struct { int type; int data[5]; } cb;
	int intr;
	_sceMpegError(sys, sdkMpegErrBdec);
	cb.type = 2;
	_sceMpegDispatchMpegCallback(sys->mp, (mpegCbData_t *)&cb);
	*(volatile unsigned int *)0x10002010 = 0x40000000;
	cb.type = 3;
	_sceMpegDispatchMpegCallback(sys->mp, (mpegCbData_t *)&cb);
	intr = DIntr();
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 | 0x10000;
	*(volatile unsigned int *)0x1000b000 = 0;
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 & ~0x10000;
	if (intr) EIntr();
	*(volatile unsigned int *)0x1000b020 = 0;
}

void MPEG_SECTION(_sceMpegError) _sceMpegError(mpegInternal_t *sys, const char *message)
{
	mpegCbError_t cb;
	if (sys->mp && sys && sys->callbacks[0].func) {
		cb.message = message;
		cb.type = 0;
		_sceMpegDispatchMpegCallback(sys->mp, (mpegCbData_t *)&cb);
		return;
	}
	_ErrMessage(message);
}

void MPEG_SECTION(_sceMpegError1) _sceMpegError1(mpegInternal_t *sys, const char *format, int value)
{
	char buffer[0x100];
	sceSnprintf(buffer, 0x100, format, value);
	_sceMpegError(sys, buffer);
}

void MPEG_SECTION(setD3_CHCR) setD3_CHCR(unsigned int value)
{
	int intr = DIntr();
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 | 0x10000;
	*(volatile unsigned int *)0x1000b000 = value;
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 & ~0x10000;
	if (intr) EIntr();
}

void MPEG_SECTION(setD4_CHCR) setD4_CHCR(unsigned int value)
{
	int intr = DIntr();
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 | 0x10000;
	*(volatile unsigned int *)0x1000b400 = value;
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 & ~0x10000;
	if (intr) EIntr();
}

void MPEG_SECTION(sceIpuStopDMA) sceIpuStopDMA(mpegIpuDmaEnv_t *env)
{
	setD4_CHCR(1);
	env->d4madr = *(volatile unsigned int *)0x1000b410;
	env->d4tadr = *(volatile unsigned int *)0x1000b430;
	env->d4qwc = *(volatile unsigned int *)0x1000b420;
	env->d4chcr = *(volatile unsigned int *)0x1000b400;
	while (*(volatile unsigned int *)0x10002010 & 0xf0) {}
	setD3_CHCR(0);
	env->d3madr = *(volatile unsigned int *)0x1000b010;
	env->d3qwc = *(volatile unsigned int *)0x1000b020;
	env->d3chcr = *(volatile unsigned int *)0x1000b000;
	env->ipubp = *(volatile unsigned int *)0x10002020;
	env->ipuctrl = *(volatile unsigned int *)0x10002010;
}

void MPEG_SECTION(sceIpuRestartDMA) sceIpuRestartDMA(mpegIpuDmaEnv_t *env)
{
	int bp = env->ipubp & 0x7f;
	int count = ((env->ipubp >> 16) & 3) + ((env->ipubp >> 8) & 0xf);
	unsigned int madr = env->d4madr - (count << 4);
	unsigned int qwc = env->d4qwc + count;
	if (env->d3madr && env->d3qwc) {
		*(volatile unsigned int *)0x1000b010 = env->d3madr;
		*(volatile unsigned int *)0x1000b020 = env->d3qwc;
		setD3_CHCR(env->d3chcr | 0x100);
	}
	while (*(volatile int *)0x10002010 < 0) {}
	*(volatile unsigned int *)0x10002000 = bp;
	while (*(volatile int *)0x10002010 < 0) {}
	if (madr && qwc) {
		*(volatile unsigned int *)0x1000b410 = madr;
		*(volatile unsigned int *)0x1000b430 = env->d4tadr;
		*(volatile unsigned int *)0x1000b420 = qwc;
		setD4_CHCR(env->d4chcr | 0x100);
	}
}

int MPEG_SECTION(sceIpuSync) sceIpuSync(int mode, int timeout)
{
	int ret = 0;
	switch (mode) {
	case 0:
		while (*(volatile int *)0x10002010 < 0) {}
		ret = 0;
		break;
	case 1:
		ret = *(volatile unsigned int *)0x10002010 >> 31;
		break;
	}
	return ret;
}

void MPEG_SECTION(setD4_CHCR___dupe2) setD4_CHCR___dupe2(unsigned int value)
{
	int intr = DIntr();
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 | 0x10000;
	*(volatile unsigned int *)0x1000b400 = value;
	*(volatile unsigned int *)0x1000f590 = *(volatile unsigned int *)0x1000f520 & ~0x10000;
	if (intr) EIntr();
}

void MPEG_SECTION(sceIpuInit) sceIpuInit(void)
{
	setD4_CHCR___dupe2(1);
	IPU_CTRL = 0x40000000;
	while (IPU_CTRL < 0) {}
	IPU_CMD = 0;
	while (IPU_CTRL < 0) {}
	IPU_IN_FIFO = sdkIpuVlcTable[0];
	IPU_IN_FIFO = sdkIpuVlcTable[1];
	IPU_IN_FIFO = sdkIpuVlcTable[2];
	IPU_IN_FIFO = sdkIpuVlcTable[3];
	IPU_IN_FIFO = sdkIpuVlcTable[4];
	IPU_IN_FIFO = sdkIpuVlcTable[4];
	IPU_IN_FIFO = sdkIpuVlcTable[4];
	IPU_IN_FIFO = sdkIpuVlcTable[4];
	IPU_CMD = 0x50000000;
	while (IPU_CTRL < 0) {}
	IPU_CMD = 0x58000000;
	while (IPU_CTRL < 0) {}
	IPU_IN_FIFO = sdkIpuCscTable[0];
	IPU_IN_FIFO = sdkIpuCscTable[1];
	IPU_CMD = 0x60000000;
	while (IPU_CTRL < 0) {}
	IPU_CMD = 0x90000000;
	while (IPU_CTRL < 0) {}
	IPU_CTRL = 0x40000000;
	while (IPU_CTRL < 0) {}
	IPU_CMD = 0;
	while (IPU_CTRL < 0) {}
}
