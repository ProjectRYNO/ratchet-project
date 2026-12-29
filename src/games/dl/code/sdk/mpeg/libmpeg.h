#ifndef SDK_MPEG_LIBMPEG_H
#define SDK_MPEG_LIBMPEG_H

/* 128-bit quadword (IPU FIFO writes). */
typedef unsigned int mpegQword __attribute__((mode(TI)));

struct mpeg;
struct mpegInternal;

/* MPEG picture_coding_type values. */
enum {
	MPEG_PICTURE_CODING_I = 1,
	MPEG_PICTURE_CODING_P = 2,
	MPEG_PICTURE_CODING_B = 3
};

/* MPEG picture_structure values. */
enum {
	MPEG_PICTURE_STRUCTURE_TOP_FIELD = 1,
	MPEG_PICTURE_STRUCTURE_BOTTOM_FIELD = 2,
	MPEG_PICTURE_STRUCTURE_FRAME = 3
};

/* Decoder callback numbers (the public sceMpegCbType values). */
enum {
	MPEG_CB_ERROR = 0,
	MPEG_CB_NODATA = 1,
	MPEG_CB_STOP_DMA = 2,
	MPEG_CB_RESTART_DMA = 3,
	MPEG_CB_BACKGROUND = 4,
	MPEG_CB_TIME_STAMP = 5,
	MPEG_CB_STREAM = 6
};

/* Decoder callback registration (sceMpegAddCallback). */
typedef struct mpegCallback {
	/* 0x00 */ void *func;
	/* 0x04 */ void *data;
	/* 0x08 */ int gp;
} mpegCallback_t;

/* Error callback payload (type 0; public sceMpegCbDataError). */
typedef struct mpegCbError {
	/* 0x00 */ int type;
	/* 0x04 */ const char *message;
} mpegCbError_t;

/* Timestamp callback payload (type 5; public sceMpegCbDataTimeStamp).
 * The same shape is used for the DMA before/after events (types 2 and 3). */
typedef struct mpegCbTimeStamp {
	/* 0x00 */ int type;
	/* 0x04 */ int pad;
	/* 0x08 */ long pts;
	/* 0x10 */ long dts;
} mpegCbTimeStamp_t;

/* Stream callback payload (type 6; public sceMpegCbDataStr). */
typedef struct mpegCbStream {
	/* 0x00 */ int type;
	/* 0x04 */ unsigned char *header;
	/* 0x08 */ unsigned char *data;
	/* 0x0c */ int len;
	/* 0x10 */ long pts;
	/* 0x18 */ long dts;
} mpegCbStream_t;

/* Generic callback payload; the first word selects the handler and the
 * concrete layout is one of mpegCbError_t, mpegCbTimeStamp_t or mpegCbStream_t. */
typedef struct mpegCbData {
	/* 0x00 */ int type;
	/* 0x04 */ int unk04[7];
} mpegCbData_t;

/* Decoded picture / reference frame / frame buffer descriptor (0x68 bytes).
 * The same descriptor is used for the nine reference slots, the frame buffer
 * descriptors and the Picture argument of the output functions. */
typedef struct mpegPicture {
	/* 0x00 */ unsigned char *data;	/* frame or macroblock data base */
	/* 0x04 */ int width;
	/* 0x08 */ int height;
	/* 0x0c */ int mbWidth;
	/* 0x10 */ int mbHeight;
	/* 0x14 */ int pad14;		/* padding before the 64-bit timestamps */
	/* 0x18 */ long pts;
	/* 0x20 */ long dts;
	/* 0x28 */ int state;		/* 0 = free, 1 = decoded picture present */
	/* 0x2c */ int codingType;	/* picture_coding_type */
	/* 0x30 */ int structure;	/* picture_structure */
	/* 0x34 */ int progressiveSequence;
	/* 0x38 */ int progressiveFrame;
	/* 0x3c */ int topFieldFirst;
	/* 0x40 */ int repeatFirstField;
	/* 0x44 */ int firstHorizontalOffset;
	/* 0x48 */ int secondHorizontalOffset;
	/* 0x4c */ int thirdHorizontalOffset;
	/* 0x50 */ int firstVerticalOffset;
	/* 0x54 */ int secondVerticalOffset;
	/* 0x58 */ int thirdVerticalOffset;
	/* 0x5c */ int displayWidth;
	/* 0x60 */ int displayHeight;
	/* 0x64 */ int pad64;		/* tail padding; descriptor stride is 0x68 */
} mpegPicture_t;

/* One motion-compensation copy operation (0x1c bytes). The luma and chroma
 * routines in sdkMpegLumaMotionTable / sdkMpegChromaMotionTable take a
 * pointer to this structure. */
typedef struct mpegMcCopy {
	/* 0x00 */ unsigned char *dst;
	/* 0x04 */ int x;		/* source byte shift inside the macroblock */
	/* 0x08 */ int firstRows;
	/* 0x0c */ int secondRows;
	/* 0x10 */ int stride;		/* destination row stride in bytes */
	/* 0x14 */ unsigned char *src0;
	/* 0x18 */ unsigned char *src1;
} mpegMcCopy_t;

typedef void (*mpegMcOpFunc)(void *);

/* One macroblock's motion-compensation work block (0x140 bytes). Two of these
 * follow one another at 0x5a0; the word at 0x820 selects the active one.
 *
 * Several recovered functions view only a tail of this structure starting at
 * 0x128 (the old MacroblockState views): destination=0x128, count=0x12c,
 * intra=0x130, fC=0x134, predicted=0x138, not_coded=0x13c. */
typedef struct mpegMcBlock {
	/* 0x000 */ unsigned char *refBuffer;	/* reference fetch target / buffer */
	/* 0x004 */ unsigned char *blockBuffer;	/* decoded block bytes / residual source */
	/* 0x008 */ void *refMb0[4];		/* reference macroblock pointers */
	/* 0x018 */ void *refMb1[4];
	/* 0x028 */ mpegMcOpFunc lumaOp[4];	/* selected luma copy routine */
	/* 0x038 */ mpegMcOpFunc chromaOp[4];	/* selected chroma copy routine */
	/* 0x048 */ mpegMcCopy_t luma[4];
	/* 0x0b8 */ mpegMcCopy_t chroma[4];
	/* 0x128 */ unsigned char *destination;	/* destination macroblock in the picture */
	/* 0x12c */ int count;		/* number of queued motion-compensation copies */
	/* 0x130 */ int intra;		/* macroblock is intra */
	/* 0x134 */ int fieldMotion;	/* old fC field: regular MB with mb_type bit 1 */
	/* 0x138 */ int predicted;	/* prediction copies are queued */
	/* 0x13c */ int notCoded;	/* macroblock has no coded data */
} mpegMcBlock_t;

/* The twelve reference-image pointers at 0x1c8: frame, top field and bottom
 * field each have post/past, pre/future, current and B-picture slots. */
typedef struct mpegRefImages {
	/* 0x00 */ mpegPicture_t *pastFrame;
	/* 0x04 */ mpegPicture_t *futureFrame;
	/* 0x08 */ mpegPicture_t *currentFrame;
	/* 0x0c */ mpegPicture_t *bFrame;
	/* 0x10 */ mpegPicture_t *pastTop;
	/* 0x14 */ mpegPicture_t *futureTop;
	/* 0x18 */ mpegPicture_t *currentTop;
	/* 0x1c */ mpegPicture_t *bTop;
	/* 0x20 */ mpegPicture_t *pastBottom;
	/* 0x24 */ mpegPicture_t *futureBottom;
	/* 0x28 */ mpegPicture_t *currentBottom;
	/* 0x2c */ mpegPicture_t *bBottom;
} mpegRefImages_t;

/* Linear allocator / arena state (_sceMpegAlalc*; the arena at 0x118). */
typedef struct mpegAlalc {
	/* 0x00 */ unsigned int base;
	/* 0x04 */ unsigned int size;
	/* 0x08 */ unsigned int ptr;
	/* 0x0c */ unsigned int dynamic;
} mpegAlalc_t;

/* sceIpuDmaEnv: IPU DMA state saved by sceIpuStopDMA and restored by sceIpuRestartDMA. */
typedef struct mpegIpuDmaEnv {
	/* 0x00 */ unsigned int d4madr;
	/* 0x04 */ unsigned int d4tadr;
	/* 0x08 */ unsigned int d4qwc;
	/* 0x0c */ unsigned int d4chcr;
	/* 0x10 */ unsigned int d3madr;
	/* 0x14 */ unsigned int d3qwc;
	/* 0x18 */ unsigned int d3chcr;
	/* 0x1c */ unsigned int ipubp;
	/* 0x20 */ unsigned int ipuctrl;
} mpegIpuDmaEnv_t;

/* Stream id and mask per stream type, at sdkMpegStrIds. */
typedef struct mpegStrId {
	/* 0x00 */ unsigned long value;
	/* 0x08 */ unsigned long mask;
} mpegStrId_t;

/* Stream callback handler signature (public sceMpegCallback shape). */
typedef int (*mpegStrHandler)(struct mpeg *mp, mpegCbStream_t *event, void *data);

/* Stream callback table entry (table pointer at mpegInternal_t.streamHandlers). */
typedef struct mpegStrEntry {
	/* 0x00 */ unsigned long id;
	/* 0x08 */ unsigned long mask;
	/* 0x10 */ mpegStrHandler func;
	/* 0x14 */ void *data;
	/* 0x18 */ int gp;
	/* 0x1c */ int pad;
} mpegStrEntry_t;

/* Extension parser table copied to the stack by _extensionAndUserData. */
typedef void (*mpegExtFunc)(struct mpegInternal *);
typedef struct mpegExtTable {
	/* 0x00 */ mpegExtFunc funcs[11];
} mpegExtTable_t;

/* Program stream bit reader used by the demux/header functions (0x28 bytes). */
typedef struct mpegBitReader {
	/* 0x00 */ unsigned long buf;	/* 64-bit, MSB-aligned shift buffer */
	/* 0x08 */ unsigned long pos;	/* bit position from the packet start */
	/* 0x10 */ unsigned char *base;	/* start of the current packet */
	/* 0x14 */ unsigned char *ptr;	/* next byte to load */
	/* 0x18 */ int validBits;	/* valid bits in buf */
	/* 0x1c */ unsigned char *top;	/* ring buffer start */
	/* 0x20 */ unsigned char *end;	/* ring buffer end */
	/* 0x24 */ int size;		/* ring buffer size in bytes */
} mpegBitReader_t;

/* One parsed PES packet (0x30 bytes). id is the 8-bit start-code stream id
 * shifted into the high word (private stream 1 also ORs in the sub-stream id). */
typedef struct mpegPacket {
	/* 0x00 */ unsigned long id;
	/* 0x08 */ unsigned int len;
	/* 0x0c */ unsigned int scrambling;
	/* 0x10 */ unsigned long pts;
	/* 0x18 */ unsigned long dts;
	/* 0x20 */ int datapos;		/* payload start bit position */
	/* 0x24 */ int datalen;		/* payload length in bytes */
	/* 0x28 */ int pktpos;		/* packet start bit position */
	/* 0x2c */ int pad2C;
} mpegPacket_t;

/* Program stream pack header (0x10 bytes). */
typedef struct mpegPackHeader {
	/* 0x00 */ unsigned int clockExtension;
	/* 0x04 */ unsigned int scr;
	/* 0x08 */ unsigned int scrTopBit;
	/* 0x0c */ unsigned int hasSystemHeader;
} mpegPackHeader_t;

/* Stack layout used by sceMpegDemuxPssRing (0x48 bytes): the pack header is
 * followed by the PES packet at 0x18. */
typedef struct mpegDemuxPack {
	/* 0x00 */ mpegPackHeader_t header;
	/* 0x10 */ int reserved[2];
	/* 0x18 */ mpegPacket_t packet;
} mpegDemuxPack_t;

/* State passed to the IPU output (CSC) DMA handler and to mpeg_convert_dma_handler. */
typedef struct mpegIpuOutputDma {
	/* 0x00 */ volatile int chunksDone;
	/* 0x04 */ int error;		/* handler's finished flag */
	/* 0x08 */ int macroblockCount;
	/* 0x0c */ unsigned int destination;
	/* 0x10 */ int chunkCount;
} mpegIpuOutputDma_t;

/* State passed to the IPU input DMA handler and to mpeg_ipu_input_dma_handler.
 * leftQuadwords is the transfer size in quadwords, sourceAddress the MADR. */
typedef struct mpegIpuInputDma {
	/* 0x00 */ unsigned int leftQuadwords;
	/* 0x04 */ unsigned int sourceAddress;
} mpegIpuInputDma_t;

/* Internal decoder state at sceMpeg.sys (0x19a0 bytes). All words up to the
 * arena at 0x118 are fixed by the recovery of the existing functions. */
typedef struct mpegInternal {
	/* 0x000 */ int isEnd;			/* sequence_ended; read by sceMpegIsEnd */
	/* 0x004 */ int pendingCount;		/* old refBuffCount; pictures ready for output */
	/* 0x008 */ int outputState;		/* 0/1/2 output start state */
	/* 0x00c */ mpegCallback_t callbacks[7];
	/* 0x060 */ mpegStrEntry_t *streamHandlers;
	/* 0x064 */ int streamHandlerCount;
	/* 0x068 */ mpegIpuDmaEnv_t dmaEnv;
	/* 0x08c */ int interpolateTimeStamps;
	/* 0x090 */ long frameDuration;
	/* 0x098 */ int lastPts;
	/* 0x09c */ int roundingCount;
	/* 0x0a0 */ long lastFieldCount;
	/* 0x0a8 */ int iPictureLimit;
	/* 0x0ac */ int pPictureLimit;
	/* 0x0b0 */ int bPictureLimit;
	/* 0x0b4 */ int iPictureCount;
	/* 0x0b8 */ int pPictureCount;
	/* 0x0bc */ int bPictureCount;
	/* 0x0c0 */ int firstOutputIndex;
	/* 0x0c4 */ int convertOutput;
	/* 0x0c8 */ int outputHOffset[3];
	/* 0x0d4 */ int outputVOffset[3];
	/* 0x0e0 */ int displayWidth;
	/* 0x0e4 */ int displayHeight;
	/* 0x0e8 */ int firstStructure;
	/* 0x0ec */ unsigned int outputBuffer;	/* old outAddr */
	/* 0x0f0 */ int outputWidth;
	/* 0x0f4 */ int outputHeight;
	/* 0x0f8 */ int outputMaxMacroblocks;	/* old mbCount */
	/* 0x0fc */ int resetReferences;	/* old unkFC / flagFC */
	/* 0x100 */ long pendingPts;
	/* 0x108 */ int outputStatus;		/* pending_pts_state / output_frame status */
	/* 0x10c */ int firstFrameMemory;
	/* 0x110 */ int secondFrameMemory;
	/* 0x114 */ int thirdFrameMemory;
	/* 0x118 */ mpegAlalc_t alalc;
	/* 0x128 */ int pictureIndex;
	/* 0x12c */ int error;
	/* 0x130 */ int secondField;
	/* 0x134 */ int horizontalSize;
	/* 0x138 */ int verticalSize;
	/* 0x13c */ int mbWidth;
	/* 0x140 */ int mbHeight;
	/* 0x144 */ int bitRate;
	/* 0x148 */ int vbvBufferSize;
	/* 0x14c */ int progressiveSequence;
	/* 0x150 */ int chromaFormat;
	/* 0x154 */ int matrixCoefficients;
	/* 0x158 */ int sequenceDisplayWidth;
	/* 0x15c */ int sequenceDisplayHeight;
	/* 0x160 */ int pictureCodingType;
	/* 0x164 */ int fullPelForward;
	/* 0x168 */ int forwardFCode;
	/* 0x16c */ int fullPelBackward;
	/* 0x170 */ int backwardFCode;
	/* 0x174 */ int forwardHorizontalFCode;
	/* 0x178 */ int forwardVerticalFCode;
	/* 0x17c */ int backwardHorizontalFCode;
	/* 0x180 */ int backwardVerticalFCode;
	/* 0x184 */ int pictureStructure;
	/* 0x188 */ int topFieldFirst;
	/* 0x18c */ int framePredFrameDct;
	/* 0x190 */ int concealmentVectors;
	/* 0x194 */ int repeatFirstField;
	/* 0x198 */ int progressiveFrame;
	/* 0x19c */ int frameHOffset[3];	/* center_horizontal_offset[3] */
	/* 0x1a8 */ int frameVOffset[3];	/* center_vertical_offset[3] */
	/* 0x1b4 */ int closedGop;
	/* 0x1b8 */ int brokenLink;
	/* 0x1bc */ int displayNumber;
	/* 0x1c0 */ int resetDc;
	/* 0x1c4 */ int quantizerScaleCode;
	/* 0x1c8 */ mpegRefImages_t refs;
	/* 0x1f8 */ mpegPicture_t refImages[9];
	/* 0x5a0 */ mpegMcBlock_t mcBlocks[2];
	/* 0x820 */ int currentBuffer;
	/* 0x824 */ int unk824;
	/* 0x828 */ int bitsInvalid;		/* reference: refill_needed */
	/* 0x82c */ unsigned int ipuCmd;	/* reference: last_command */
	/* 0x830 */ unsigned char *pictureBuffer;
	/* 0x834 */ int pictureOutput;
	/* 0x838 */ long pts;			/* reference: input_pts */
	/* 0x840 */ long dts;			/* reference: input_dts */
	/* 0x848 */ unsigned int bitBuffer;	/* reference: next_bits */
	/* 0x84c */ int bitCount;		/* reference: bits_valid */
	/* 0x850 */ int loadIntraMatrix;
	/* 0x854 */ int loadNonIntraMatrix;
	/* 0x858 */ int isMpeg2;
	/* 0x85c */ int gopBaseNumber;
	/* 0x860 */ int maxDisplayNumber;
	/* 0x864 */ int newGop;
	/* 0x868 */ struct mpeg *mp;
	/* 0x86c */ int unk86C[3];
	/* 0x878 */ int aborted;
	/* 0x87c */ int bufferType;		/* 0 = scratchpad work buffers, 1 = internal */
	/* 0x880 */ unsigned char blockBuffers[2][0x300];
	/* 0xe80 */ unsigned char pictureBufferStorage[0xb20];
} mpegInternal_t;

/* sceMpeg handle. The output functions also use it as their "handle/Mpeg"
 * argument: width/height are at 0x00/0x04, frameCount at 0x08 and the decoder
 * state pointer is at 0x40. The timestamp triples at 0x10 and 0x28 are the
 * first and second field outputs. */
typedef struct mpeg {
	/* 0x00 */ int width;
	/* 0x04 */ int height;
	/* 0x08 */ int frameCount;
	/* 0x0c */ int unk0C;
	/* 0x10 */ long pts;
	/* 0x18 */ long dts;
	/* 0x20 */ unsigned long flags;
	/* 0x28 */ long pts2nd;
	/* 0x30 */ long dts2nd;
	/* 0x38 */ unsigned long flags2nd;
	/* 0x40 */ mpegInternal_t *sys;
} mpeg_t;

#endif
