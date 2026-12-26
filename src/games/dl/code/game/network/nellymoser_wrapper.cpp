// GAME_EXTRA_FLAGS: -G16
#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"

typedef struct NetAudioBlock { u8 bytes[8]; } NetAudioBlock;

s32 BufferStateBase __asm__("D_21E0D8") GAME_GP_DATA = 0;
extern s32 BufferState[3] __asm__("D_21E0D8");
extern s32 BufferState1 __asm__("D_21E0DC");
extern s32 BufferState2 __asm__("D_21E0E0");
extern s8 InStreamBufferTermSlot0 __asm__("InStreamBufferTerm");
extern s8 InStreamBufferTermSlot1 __asm__("D_21DC21");
extern s8 InStreamBufferTermSlot2 __asm__("D_21DC22");

extern NMS gsNms __asm__("D_21D8B0");
extern s16 EncodePcmBuffer[] __asm__("D_21D610");
extern u8 EncodeNellyBuffer __asm__("D_21DC28");
extern s16 DecodePcmBuffer[] __asm__("D_21D390");
extern u8 DecodeNellyBuffer[3][10] __asm__("D_0021D890");
extern NetAudioBlock InStreamBuffer[3][256] __asm__("D_0021BB90");
extern u8 InStreamBufferCount[] __asm__("InStreamBufferCount");
extern u8 InStreamBufferTerm[3] __asm__("InStreamBufferTerm");
extern u8 gSilenceBuffer[0x140] __asm__("D_21BA50");
extern char gNmsEncodeErrorFormat[] __asm__("D_1A4EF8");
extern char gNmsVadErrorFormat[] __asm__("D_1A4F18");
extern char gNmsReadyFormat[] __asm__("D_1A4F40");
extern char gNmsDecodeErrorFormat[] __asm__("D_1A4F70");
extern char gNmsZeroDecodeFormat[] __asm__("D_1A4F90");
extern char gNmsNoSamplesFormat[] __asm__("D_1A4FE8");
extern char gNmsNoOutputFormat[] __asm__("D_1A5018");
extern s32 gVoiceFrame __asm__("gVoiceFrame");

extern void *memset(void *, s32, s32) __asm__("memset");
extern s32 printf(const char *, ...) __asm__("printf");
extern void __assert(const char *, s32, const char *) __asm__("__assert");
extern void *memmove(void *, const void *, u32) __asm__("memmove");
extern void *memcpy(void *, const void *, u32) __asm__("memcpy");
extern s32 memcmp(const void *, const void *, u32) __asm__("memcmp");
extern void nciFrameInit(void) __asm__("nciFrameInit");
extern s32 nciGetInfoSase3200(NCI_CODEC_INFO_BLOCK *) __asm__("nciGetInfoSase3200");
extern void nciEnableVu0Optimizations(s32) __asm__("nciEnableVu0Optimizations");
extern void nciInitDecodeSase3200(void **, void **, void **) __asm__("nciInitDecodeSase3200");
extern void nciInitEncodeSase3200(NMS *) __asm__("nciInitEncodeSase3200");
extern void nciEnableVAD(void *) __asm__("nciEnableVAD");
extern s32 nciDisableVAD(void *) __asm__("nciDisableVAD");
extern s32 nciFreeDecodeSase3200(void **, void **, void **) __asm__("nciFreeDecodeSase3200");
extern s32 nciFreeEncodeSase3200(void **) __asm__("nciFreeEncodeSase3200");
extern void nciEncodeFrameInit(void) __asm__("nciEncodeFrameInit");
extern s32 nciGetVADVoiceActivity(void *, s16 *) __asm__("nciGetVADVoiceActivity");
extern s32 nciEncodeSase3200(void *, NCI_CODEC_IO_BLOCK *) __asm__("nciEncodeSase3200");
extern s32 nciDecodeFrameInit(void *, void *, void *) __asm__("nciDecodeFrameInit");
extern s32 nciTripleDecodeSase3200(void *, void *, void *, NCI_CODEC_IO_BLOCK *, NCI_CODEC_IO_BLOCK *, NCI_CODEC_IO_BLOCK *) __asm__("nciTripleDecodeSase3200");
extern s32 nciDecodeNeedsInputSase3200(void *, u8 *) __asm__("nciDecodeNeedsInputSase3200");
extern void nciDecodeFrameDeinit(void *, void *, void *) __asm__("nciDecodeFrameDeinit");
extern u16 nciSetVADSilenceDuration(void *, u16) __asm__("nciSetVADSilenceDuration");
extern u16 nciSetVADEnergyTrigLevel(void *, u16) __asm__("nciSetVADEnergyTrigLevel");

void nmsFrameInit(void) __asm__("nmsFrameInit");
void nmsFrameDeInit(void) __asm__("nmsFrameDeInit");
NMS *nmsCreate(void) __asm__("nmsCreate");
void nmsDestroy(NMS *pNMS) __asm__("nmsDestroy");
s32 nmsEncode(NMS *nms, s16 *pIn, u8 *pOut, s16 *pVoiced) __asm__("nmsEncode");
s32 nmsReadyForMultiDecode(void) __asm__("nmsReadyForMultiDecode");
s32 nmsMultiDecode(NMS *nms, u8 *output) __asm__("nmsMultiDecode");
void setVad(void *a0) __asm__("setVad");
s32 nmsAddBlockToBuffer(s32 slot, u8 *arg1) __asm__("nmsAddBlockToBuffer");
void nmsMultiDecodeFlush(void) __asm__("nmsMultiDecodeFlush");
s32 nmsFindFreeBuffer(void) __asm__("nmsFindFreeBuffer");
s32 nmsBufferIsFree(s32 slot) __asm__("nmsBufferIsFree");
void nmsMultiDecodeUpdate(void) __asm__("nmsMultiDecodeUpdate");

GAME_SECTION(nmsFrameInit) void nmsFrameInit(void) {
    nciFrameInit();
}

GAME_SECTION(nmsFrameDeInit) void nmsFrameDeInit(void) {
}

GAME_SECTION(nmsCreate) NMS *nmsCreate(void) {
    NMS *nms = &gsNms;
    NCI_CODEC_INFO_BLOCK infoBlock;
    s32 charsPerFrame;
    s32 i;

    if (nms != NULL) {
        memset(nms, 0, sizeof(NMS));
        nms->pEncoderMem = 0;
        nms->pDecoderMem1 = 0;
        nms->pDecoderMem2 = 0;
        nms->pDecoderMem3 = 0;
        nciGetInfoSase3200(&infoBlock);
        charsPerFrame = (s32)(infoBlock.dwMaxPacketBits >> 3);
        if ((infoBlock.dwMaxPacketBits & 7) != 0) {
            charsPerFrame++;
        }
        nms->IOBlockEncode.pPCMBuffer = EncodePcmBuffer;
        if (nms->IOBlockEncode.pPCMBuffer == NULL) {
            __assert("network/nellymoser_wrapper.cpp", 0x1DB, "pNMS->IOBlockEncode.pPCMBuffer");
        }
        memset(nms->IOBlockEncode.pPCMBuffer, 0, infoBlock.wNumSamplesPerFrame * 2);
        nms->IOBlockEncode.wSamplesInPCMBuffer = infoBlock.wNumSamplesPerFrame;
        nms->IOBlockEncode.pNellyBuffer = &EncodeNellyBuffer;
        if (nms->IOBlockEncode.pNellyBuffer == NULL) {
            __assert("network/nellymoser_wrapper.cpp", 0x1E1, "pNMS->IOBlockEncode.pNellyBuffer");
        }
        charsPerFrame += 2;
        memset(nms->IOBlockEncode.pNellyBuffer, 0, charsPerFrame);
        nms->IOBlockEncode.wNellyBufferSize = charsPerFrame;
        nms->IOBlockEncode.wNellyBufferReadByteOffset = 0;
        nms->IOBlockEncode.chNellyBufferReadBitOffset = 0;
        nms->IOBlockEncode.wNellyBufferWriteByteOffset = 0;
        nms->IOBlockEncode.chNellyBufferWriteBitOffset = 0;
        nms->IOBlockDecode[0].pPCMBuffer = DecodePcmBuffer;
        if (nms->IOBlockDecode[0].pPCMBuffer == NULL) {
            __assert("network/nellymoser_wrapper.cpp", 0x1EF, "pNMS->IOBlockDecode[0].pPCMBuffer");
        }
        memset(nms->IOBlockDecode[0].pPCMBuffer, 0, infoBlock.wNumSamplesPerFrame * 2);
        nms->IOBlockDecode[0].pNellyBuffer = DecodeNellyBuffer[0];
        if (nms->IOBlockDecode[0].pNellyBuffer == NULL) {
            __assert("network/nellymoser_wrapper.cpp", 0x1F5, "pNMS->IOBlockDecode[0].pNellyBuffer");
        }
        memset(nms->IOBlockDecode[0].pNellyBuffer, 0, charsPerFrame);
        nms->IOBlockDecode[0].wNellyBufferSize = charsPerFrame;
        nms->IOBlockDecode[1].pPCMBuffer = nms->IOBlockDecode[0].pPCMBuffer;
        nms->IOBlockDecode[0].wNellyBufferReadByteOffset = 0;
        nms->IOBlockDecode[0].chNellyBufferReadBitOffset = 0;
        nms->IOBlockDecode[0].wNellyBufferWriteByteOffset = 0;
        nms->IOBlockDecode[0].chNellyBufferWriteBitOffset = 0;
        nms->IOBlockDecode[1].pNellyBuffer = DecodeNellyBuffer[1];
        if (nms->IOBlockDecode[1].pNellyBuffer == NULL) {
            __assert("network/nellymoser_wrapper.cpp", 0x207, "pNMS->IOBlockDecode[1].pNellyBuffer");
        }
        memset(nms->IOBlockDecode[1].pNellyBuffer, 0, charsPerFrame);
        nms->IOBlockDecode[1].wNellyBufferSize = charsPerFrame;
        nms->IOBlockDecode[2].pPCMBuffer = nms->IOBlockDecode[0].pPCMBuffer;
        nms->IOBlockDecode[1].wNellyBufferReadByteOffset = 0;
        nms->IOBlockDecode[1].chNellyBufferReadBitOffset = 0;
        nms->IOBlockDecode[1].wNellyBufferWriteByteOffset = 0;
        nms->IOBlockDecode[1].chNellyBufferWriteBitOffset = 0;
        nms->IOBlockDecode[2].pNellyBuffer = DecodeNellyBuffer[2];
        if (nms->IOBlockDecode[2].pNellyBuffer == NULL) {
            __assert("network/nellymoser_wrapper.cpp", 0x217, "pNMS->IOBlockDecode[2].pNellyBuffer");
        }
        memset(nms->IOBlockDecode[2].pNellyBuffer, 0, charsPerFrame);
        nms->IOBlockDecode[2].wNellyBufferSize = charsPerFrame;
        nms->IOBlockDecode[2].wNellyBufferReadByteOffset = 0;
        nms->IOBlockDecode[2].chNellyBufferReadBitOffset = 0;
        nms->IOBlockDecode[2].wNellyBufferWriteByteOffset = 0;
        nms->IOBlockDecode[2].chNellyBufferWriteBitOffset = 0;
        nciEnableVu0Optimizations(4);
        nciInitDecodeSase3200(&nms->pDecoderMem1, &nms->pDecoderMem2, &nms->pDecoderMem3);
        nciInitEncodeSase3200(nms);
        for (i = 0; i < 3; i++) {
            memset(InStreamBuffer[i], 0, 0x800);
            InStreamBufferCount[i] = 0;
        }
        nciEnableVAD(nms->pEncoderMem);
        setVad(nms->pEncoderMem);
    }
    return nms;
}

GAME_SECTION(nmsDestroy) void nmsDestroy(NMS *pNMS) {
    if (pNMS != NULL) {
        nciDisableVAD(pNMS->pEncoderMem);
        nciFreeDecodeSase3200(&pNMS->pDecoderMem1, &pNMS->pDecoderMem2, &pNMS->pDecoderMem3);
        nciFreeEncodeSase3200(&pNMS->pEncoderMem);
    }
}

GAME_SECTION(nmsEncode) s32 nmsEncode(NMS *nms, s16 *pIn, u8 *pOut, s16 *pVoiced) {
    s32 value;

    nciEncodeFrameInit();
    memset(&nms->IOBlockEncode, 0, 0x18);
    nms->IOBlockEncode.pPCMBuffer = pIn;
    nms->IOBlockEncode.pNellyBuffer = pOut;
    nms->IOBlockEncode.wNellyBufferSize = 9;
    value = nciEncodeSase3200(nms->pEncoderMem, &nms->IOBlockEncode);
    if (value != 0) {
        printf(gNmsEncodeErrorFormat, value);
        return 0;
    }
    value = nciGetVADVoiceActivity(nms->pEncoderMem, pVoiced);
    if (value != 0) printf(gNmsVadErrorFormat, value);
    return 8;
}

GAME_SECTION(nmsReadyForMultiDecode) s32 nmsReadyForMultiDecode(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if ((&BufferStateBase)[i] == 1) {
            if (InStreamBufferCount[i] != 0) {
                return 1;
            }
        } else if (InStreamBufferCount[i] >= 5) {
            return 1;
        }
    }
    return 0;
}

GAME_SECTION(nmsMultiDecode) s32 nmsMultiDecode(NMS *nms, u8 *output) {
    s32 length = 0;
    s32 i;
    u8 done;

    if (!nmsReadyForMultiDecode()) {
        printf(gNmsReadyFormat, gVoiceFrame);
        return 0;
    }
    for (i = 0; i < 3; i++) {
        u8 pending = InStreamBufferCount[i];

        if (pending >= 4 || BufferState[i] == 1) {
            if (pending == 0) {
                memset(nms->IOBlockDecode[i].pNellyBuffer, 0, 8);
            } else {
                BufferState[i] = 1;
                InStreamBufferTerm[i] = 4;
                *(NetAudioBlock *)nms->IOBlockDecode[i].pNellyBuffer = InStreamBuffer[i][0];
                --InStreamBufferCount[i];
                memmove((u8 *)InStreamBuffer[i], (u8 *)InStreamBuffer[i] + 8, 0x7F8);
            }
        } else {
            memset(nms->IOBlockDecode[i].pNellyBuffer, 0, 8);
        }
    }
    if (BufferState[0] == 0 && BufferState1 == 0 && BufferState2 == 0) {
        return 0;
    }
    nciDecodeFrameInit(nms->pDecoderMem1, nms->pDecoderMem2, nms->pDecoderMem3);
    nms->IOBlockDecode[0].wNellyBufferReadByteOffset = 0;
    nms->IOBlockDecode[1].wNellyBufferReadByteOffset = 0;
    nms->IOBlockDecode[2].wNellyBufferReadByteOffset = 0;
    do {
        s32 result = nciTripleDecodeSase3200(nms->pDecoderMem1, nms->pDecoderMem2, nms->pDecoderMem3,
                                   &nms->IOBlockDecode[0], &nms->IOBlockDecode[1], &nms->IOBlockDecode[2]);
        if (result != 0) {
            printf(gNmsDecodeErrorFormat, gVoiceFrame, result);
            return 0;
        }
        if (nms->IOBlockDecode[0].wSamplesInPCMBuffer != 0) {
            memset(gSilenceBuffer, 0, 0x140);
            if (memcmp(nms->IOBlockDecode[0].pPCMBuffer, gSilenceBuffer, 0x140) == 0) {
                printf(gNmsZeroDecodeFormat, gVoiceFrame, InStreamBufferCount[0]);
            }
            memcpy(output + length, nms->IOBlockDecode[0].pPCMBuffer, nms->IOBlockDecode[0].wSamplesInPCMBuffer * 2);
            length += nms->IOBlockDecode[0].wSamplesInPCMBuffer * 2;
        } else {
            printf(gNmsNoSamplesFormat, gVoiceFrame);
        }
        nciDecodeNeedsInputSase3200(nms->pDecoderMem1, &done);
    } while (done == 0);
    nciDecodeFrameDeinit(nms->pDecoderMem1, nms->pDecoderMem2, nms->pDecoderMem3);
    if (length == 0) {
        printf(gNmsNoOutputFormat, gVoiceFrame);
    }
    return length;
}

GAME_SECTION(setVad) void setVad(void *a0) {
    nciSetVADSilenceDuration(a0, 0x113U);
    nciSetVADEnergyTrigLevel(a0, 0xA0U);
}

GAME_SECTION(nmsAddBlockToBuffer) s32 nmsAddBlockToBuffer(s32 slot, u8 *arg1) {
    switch (slot) {
    case 0:
        InStreamBuffer[0][InStreamBufferCount[0]] = *(NetAudioBlock *)arg1;
        InStreamBufferCount[0] += 1;
        return 8;
    case 1:
        InStreamBuffer[1][InStreamBufferCount[1]] = *(NetAudioBlock *)arg1;
        InStreamBufferCount[1] += 1;
        return 8;
    case 2:
        InStreamBuffer[2][InStreamBufferCount[2]] = *(NetAudioBlock *)arg1;
        InStreamBufferCount[2] += 1;
        return 8;
    }
    return 0;
}

GAME_SECTION(nmsMultiDecodeFlush) void nmsMultiDecodeFlush(void) {
    BufferStateBase = 0;
    InStreamBufferCount[0] = 0;
    InStreamBufferCount[2] = 0;
    InStreamBufferCount[1] = 0;
    BufferState1 = 0;
    BufferState2 = 0;
    InStreamBufferTermSlot2 = 0;
    InStreamBufferTermSlot1 = 0;
    InStreamBufferTermSlot0 = 0;
}

GAME_SECTION(nmsFindFreeBuffer) s32 nmsFindFreeBuffer(void) {
    s32 ret = -1;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (InStreamBufferCount[i] == 0 && InStreamBufferTerm[i] == 0) {
            ret = i;
            break;
        }
    }
    return ret;
}

GAME_SECTION(nmsBufferIsFree) s32 nmsBufferIsFree(s32 slot) {
    if (BufferState[slot] == 1) {
        if (InStreamBufferCount[slot] == 0 && InStreamBufferTerm[slot] == 0) {
            return 1;
        }
        return 0;
    }
    if (InStreamBufferCount[slot] == 0) {
        return 1;
    }
    return 0;
}

GAME_SECTION(nmsMultiDecodeUpdate) void nmsMultiDecodeUpdate(void) {
    s32 slot;

    for (slot = 0; slot < 3; slot++) {
        if (BufferState[slot] == 1 && InStreamBufferCount[slot] == 0) {
            if (InStreamBufferTerm[slot] == 0) {
                BufferState[slot] = 0;
            } else {
                InStreamBufferTerm[slot]--;
            }
        }
    }
}

JUNK_ASM(func_00162C98,
	"\taddiu $29, $29, 0x60\n"
);
/* skipped 00162C98: missing */
JUNK_ASM(func_00163370,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $2, $2, 0x0\n"
	"\tnop\n"
	"\taddiu $2, $2, 0x0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
);
/* skipped 00163370: missing */
