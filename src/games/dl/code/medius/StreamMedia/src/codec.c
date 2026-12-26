#include "common.h"

#define MEDIUS_CODEC_SECTION(name) __attribute__((section(".medius_codec_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_codec_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef int RT_4BYTE;
typedef short RT_2BYTE;
typedef unsigned char RT_U1BYTE;
typedef void *CODEC_HANDLE;
typedef int NetStreamMediaAudioType;
typedef int CODEC_MODE;
typedef void (*CODEC_INIT_FUNC)(CODEC_HANDLE);
typedef void (*CODEC_DESTROY_FUNC)(CODEC_HANDLE);
typedef RT_4BYTE (*ENCODE_FRAME_FUNC)(CODEC_HANDLE, RT_2BYTE *, RT_U1BYTE *);
typedef RT_4BYTE (*DECODE_FRAME_FUNC)(CODEC_HANDLE, RT_U1BYTE *, RT_2BYTE *);

// Layout from the retail ELF debug information.
typedef struct { // 0xA1C
    /* 0x000 */ NetStreamMediaAudioType eMedia;
    /* 0x004 */ CODEC_MODE eMode;
    /* 0x008 */ RT_4BYTE nBytesPerFrame;
    /* 0x00C */ RT_4BYTE nBytesEncodedFrame;
    /* 0x010 */ RT_4BYTE nEncodeBytesPerUpdate;
    /* 0x014 */ RT_4BYTE nDecodeBytesPerUpdate;
    /* 0x018 */ RT_4BYTE nEncodeBytesLast;
    /* 0x01C */ RT_4BYTE nDecodeBytesLast;
    /* 0x020 */ CODEC_INIT_FUNC initFunc;
    /* 0x024 */ CODEC_DESTROY_FUNC destroyFunc;
    /* 0x028 */ ENCODE_FRAME_FUNC encodeFunc;
    /* 0x02C */ DECODE_FRAME_FUNC decodeFunc;
    /* 0x030 */ RT_4BYTE m_RawSizeBytes;
    /* 0x034 */ RT_4BYTE m_EncodedBytes;
    /* 0x038 */ CODEC_HANDLE hCodec;
    /* 0x03C */ RT_U1BYTE m_Encoded[480];
    /* 0x21C */ RT_U1BYTE m_RawBuff[2048];
} CODEC;

// Handle counter handed out by the stub codec.
extern int mediusStubCodecHandle;
extern int rt_memory_free(void **pointer);

typedef struct {
    /* 0x00 */ CODEC_HANDLE (*create)(void);
    /* 0x04 */ CODEC_INIT_FUNC init;
    /* 0x08 */ CODEC_DESTROY_FUNC destroy;
    /* 0x0C */ ENCODE_FRAME_FUNC encode;
    /* 0x10 */ DECODE_FRAME_FUNC decode;
} ACODEC_INTERFACE;

extern ACODEC_INTERFACE *mediusACodecGSMInterfacePtr;
extern ACODEC_INTERFACE *gACodecLPCInterfacePtr;
extern ACODEC_INTERFACE *gACodecLPC10InterfacePtr;
extern int rt_memory_allocate_init_zero(void **pointer, unsigned long size);
void DestroyCodec(CODEC *pCodec);
CODEC_HANDLE stubCreate(void);
void stubDestroy(CODEC_HANDLE hCodec);
void stubInit(CODEC_HANDLE hCodec);
RT_4BYTE stubEncode(CODEC_HANDLE hCodec, RT_2BYTE *pIn, RT_U1BYTE *pOut);
RT_4BYTE stubDecode(CODEC_HANDLE hCodec, RT_U1BYTE *pIn, RT_2BYTE *pOut);

#define SETUP_CODEC(IFACE, FRAME, ENC) \
    pCodec->nBytesPerFrame = FRAME; \
    pCodec->nBytesEncodedFrame = ENC; \
    pCodec->nEncodeBytesPerUpdate = FRAME; \
    pCodec->nDecodeBytesPerUpdate = FRAME; \
    pCodec->nEncodeBytesLast = FRAME; \
    pCodec->nDecodeBytesLast = FRAME; \
    if (IFACE) { \
        pCodec->hCodec = IFACE->create(); \
        pCodec->initFunc = IFACE->init; \
        pCodec->destroyFunc = IFACE->destroy; \
        pCodec->encodeFunc = IFACE->encode; \
        pCodec->decodeFunc = IFACE->decode; \
    }

#define SETUP_STUB \
    pCodec->hCodec = stubCreate(); \
    pCodec->initFunc = stubInit; \
    pCodec->destroyFunc = stubDestroy; \
    pCodec->nBytesPerFrame = 0; \
    pCodec->nBytesEncodedFrame = 0; \
    pCodec->nEncodeBytesPerUpdate = 0; \
    pCodec->nDecodeBytesPerUpdate = 0; \
    pCodec->nEncodeBytesLast = 0; \
    pCodec->nDecodeBytesLast = 0; \
    pCodec->encodeFunc = stubEncode; \
    pCodec->decodeFunc = stubDecode;

CODEC *MEDIUS_CODEC_SECTION(CreateCodec) CreateCodec(NetStreamMediaAudioType eMedia, CODEC_MODE eMode)
{
    CODEC *pCodec = 0;

    rt_memory_allocate_init_zero((void **)&pCodec, sizeof(CODEC));
    if (!pCodec) return 0;
    {
        pCodec->eMedia = eMedia;
        pCodec->eMode = eMode;
        if (pCodec->eMode == 1) {
            switch (pCodec->eMedia) {
            case 0:
            case 1:
                SETUP_STUB
                break;
            case 2:
                SETUP_CODEC(mediusACodecGSMInterfacePtr, 0x140, 0x21)
                break;
            case 4:
                SETUP_CODEC(gACodecLPC10InterfacePtr, 0x168, 7)
                break;
            case 3:
                SETUP_CODEC(gACodecLPCInterfacePtr, 0x140, 8)
                break;
            }
        } else if (pCodec->eMode == 2) {
            switch (pCodec->eMedia) {
            case 0:
            case 1:
                SETUP_STUB
                break;
            case 2:
                SETUP_CODEC(mediusACodecGSMInterfacePtr, 0x140, 0x21)
                break;
            case 4:
                SETUP_CODEC(gACodecLPC10InterfacePtr, 0x168, 7)
                break;
            case 3:
                SETUP_CODEC(gACodecLPCInterfacePtr, 0x140, 8)
                break;
            }
        } else {
            DestroyCodec(pCodec);
            pCodec = 0;
        }
        if (pCodec && !pCodec->hCodec) {
            DestroyCodec(pCodec);
            pCodec = 0;
        }
    }
    return pCodec;
}

void MEDIUS_CODEC_SECTION(DestroyCodec) DestroyCodec(CODEC *pCodec)
{
    if (pCodec) {
        if (pCodec->destroyFunc) pCodec->destroyFunc(pCodec->hCodec);
        rt_memory_free((void **)&pCodec);
    }
}

RT_4BYTE MEDIUS_CODEC_SECTION(InitCodec) InitCodec(CODEC *pCodec)
{
    RT_4BYTE result;

    if (!pCodec || !pCodec->hCodec) {
        result = -1;
    } else {
        if (pCodec->initFunc) pCodec->initFunc(pCodec->hCodec);
        pCodec->m_RawSizeBytes = 0;
        result = 0;
        pCodec->m_EncodedBytes = 0;
    }
    return result;
}

NetStreamMediaAudioType MEDIUS_CODEC_SECTION(GetCodecType) GetCodecType(CODEC *pCodec)
{
    return pCodec->eMedia;
}

RT_4BYTE MEDIUS_CODEC_SECTION(GetEncodedFrameSize) GetEncodedFrameSize(CODEC *pCodec)
{
    return pCodec->nBytesEncodedFrame;
}

int MEDIUS_CODEC_SECTION(EncodeData) EncodeData(CODEC *pCodec, const unsigned char *src, int inputCount, unsigned char *dst, int capacity) {
    int produced = 0;
    int count;
    if (pCodec->nBytesPerFrame == 0) {
        const int inputLimit = sizeof(pCodec->m_RawBuff);
        while (inputCount > 0 || capacity > 0) {
            if (capacity <= 0) {
                int pending = pCodec->m_RawSizeBytes;
                count = inputLimit - pending;
                if (inputCount < count)
                    count = inputCount;
                if (count > 0) {
                    memcpy(pCodec->m_RawBuff + pending, src, count);
                    pCodec->m_RawSizeBytes += count;
                }
                break;
            }
            if (pCodec->m_RawSizeBytes > 0) {
                unsigned char *buffer = pCodec->m_RawBuff;
                count = pCodec->m_RawSizeBytes;
                if (capacity < count)
                    count = capacity;
                memcpy(dst, buffer, count);
                dst += count;
                pCodec->m_RawSizeBytes -= count;
                capacity -= count;
                produced += count;
                if (pCodec->m_RawSizeBytes > 0)
                    memmove(buffer, pCodec->m_RawBuff + count, pCodec->m_RawSizeBytes);
            } else {
                if (inputCount <= 0)
                    break;
                count = capacity < inputCount ? capacity : inputCount;
                memcpy(dst, src, count);
                src += count;
                dst += count;
                capacity -= count;
                inputCount -= count;
                produced += count;
            }
        }
        return produced;
    }

    if (capacity > 0x1E0)
        capacity = 0x1E0;
    while (inputCount > 0 || capacity >= pCodec->nBytesEncodedFrame) {
        int pending;
        if (inputCount > 0 && (pending = pCodec->m_RawSizeBytes) < 0x800) {
            const unsigned char *current = src;
            count = 0x800 - pending;
            if (inputCount < count)
                count = inputCount;
            src += count;
            memcpy(pCodec->m_RawBuff + pending, current, count);
            inputCount -= count;
            pCodec->m_RawSizeBytes += count;
        } else if (capacity >= pCodec->nBytesEncodedFrame &&
                   capacity < pCodec->m_EncodedBytes + pCodec->nBytesEncodedFrame) {
            count = pCodec->m_EncodedBytes;
            while (capacity < count)
                count -= pCodec->nBytesEncodedFrame;
            memcpy(dst, pCodec->m_Encoded, count);
            dst += count;
            capacity -= count;
            pCodec->m_EncodedBytes -= count;
            produced += count;
            if (pCodec->m_EncodedBytes > 0)
                memmove(pCodec->m_Encoded, pCodec->m_Encoded + count, pCodec->m_EncodedBytes);
        } else {
            int consumed = 0;
            while (pCodec->m_RawSizeBytes - consumed >= pCodec->nBytesPerFrame &&
                   pCodec->m_EncodedBytes + pCodec->nBytesEncodedFrame <= 0x1E0) {
                pCodec->encodeFunc(pCodec->hCodec, (RT_2BYTE *)(pCodec->m_RawBuff + consumed),
                                  pCodec->m_Encoded + pCodec->m_EncodedBytes);
                pCodec->m_EncodedBytes += pCodec->nBytesEncodedFrame;
                consumed += pCodec->nBytesPerFrame;
            }
            if (consumed <= 0)
                return produced;
            pCodec->m_RawSizeBytes -= consumed;
            if (pCodec->m_RawSizeBytes > 0)
                memmove(pCodec->m_RawBuff, pCodec->m_RawBuff + consumed, pCodec->m_RawSizeBytes);
        }
    }
    return produced;
}


extern void *memcpy(void *, const void *, unsigned int);
extern void *memmove(void *, const void *, unsigned int);

RT_4BYTE MEDIUS_CODEC_SECTION(DecodeData) DecodeData(CODEC *pCodec, RT_U1BYTE *pIn, RT_4BYTE nIn_, RT_U1BYTE *pOut, RT_4BYTE nOut)
{
    register RT_4BYTE nIn __asm__("$20") = nIn_; // fake match: register pinning
    RT_4BYTE count = 0;
    RT_4BYTE n;
    RT_U1BYTE *pEnc;
    register RT_4BYTE nFrame __asm__("$22") = pCodec->nBytesPerFrame; // fake match: register pinning
    RT_4BYTE nEnc;

    nEnc = pCodec->nBytesEncodedFrame;
    if (nFrame == 0) {
        nEnc = 0x800;
        goto test;
        do {
            if (pCodec->m_RawSizeBytes > 0) {
                n = pCodec->m_RawSizeBytes;
                if (nOut < n) n = nOut;
                memcpy(pOut, pCodec->m_RawBuff, n);
                pCodec->m_RawSizeBytes -= n;
                pOut += n;
                count += n;
                nOut -= n;
                if (pCodec->m_RawSizeBytes > 0) memmove(pCodec->m_RawBuff, pCodec->m_RawBuff + n, pCodec->m_RawSizeBytes);
            } else {
                if (nIn <= 0) return count;
                n = nIn;
                if (nOut < nIn) n = nOut;
                memcpy(pOut, pIn, n);
                pOut += n;
                pIn += n;
                nOut -= n;
                nIn -= n;
                count += n;
            }
        test:
            if (nIn <= 0 && nOut <= 0) goto done;
        } while (nOut > 0);
        n = nEnc - pCodec->m_RawSizeBytes;
        if (nIn < n) n = nIn;
        if (n <= 0) goto done;
        memcpy(pCodec->m_RawBuff + pCodec->m_RawSizeBytes, pIn, n);
        pCodec->m_RawSizeBytes += n;
    } else {
        if (nOut > 0 && pCodec->m_RawSizeBytes > 0) {
            n = pCodec->m_RawSizeBytes;
            if (nOut < n) n = nOut;
            memcpy(pOut, pCodec->m_RawBuff, n);
            pOut += n;
            nOut -= n;
            pCodec->m_RawSizeBytes -= n;
            count += n;
            if (pCodec->m_RawSizeBytes > 0) memmove(pCodec->m_RawBuff, pCodec->m_RawBuff + n, pCodec->m_RawSizeBytes);
        }
        if (pCodec->m_EncodedBytes >= nEnc) {
            pEnc = (RT_U1BYTE *)pCodec + nEnc;
            while (pCodec->m_EncodedBytes >= nEnc) {
                if (nOut >= nFrame) {
                    pCodec->decodeFunc(pCodec->hCodec, pCodec->m_Encoded, (RT_2BYTE *)pOut);
                    nOut -= nFrame;
                    pOut += nFrame;
                    count += nFrame;
                    pCodec->m_EncodedBytes -= nEnc;
                    if (pCodec->m_EncodedBytes > 0) memmove(pCodec->m_Encoded, ((CODEC *)pEnc)->m_Encoded, pCodec->m_EncodedBytes);
                } else {
                    if (pCodec->m_RawSizeBytes + nFrame > 0x800) break;
                    pCodec->decodeFunc(pCodec->hCodec, pCodec->m_Encoded, (RT_2BYTE *)(pCodec->m_RawBuff + pCodec->m_RawSizeBytes));
                    pCodec->m_RawSizeBytes += nFrame;
                    pCodec->m_EncodedBytes -= nEnc;
                    if (pCodec->m_EncodedBytes > 0) memmove(pCodec->m_Encoded, ((CODEC *)pEnc)->m_Encoded, pCodec->m_EncodedBytes);
                }
            }
        }
        while (nIn > 0) {
            if (nOut >= nFrame) {
                pCodec->decodeFunc(pCodec->hCodec, pIn, (RT_2BYTE *)pOut);
                nIn -= nEnc;
                nOut -= nFrame;
                pOut += nFrame;
                pIn += nEnc;
                count += nFrame;
            } else if (pCodec->m_RawSizeBytes + nFrame <= 0x800) {
                pCodec->decodeFunc(pCodec->hCodec, pIn, (RT_2BYTE *)(pCodec->m_RawBuff + pCodec->m_RawSizeBytes));
                nIn -= nEnc;
                pIn += nEnc;
                pCodec->m_RawSizeBytes += nFrame;
            } else {
                if (pCodec->m_EncodedBytes + nEnc > 0x1E0) break;
                if (nIn < nEnc) break;
                nIn -= nEnc;
                memcpy(pCodec->m_Encoded + pCodec->m_EncodedBytes, pIn, nEnc);
                pIn += nEnc;
                pCodec->m_EncodedBytes += nEnc;
            }
        }
    }
done:
    return count;
}

CODEC_HANDLE MEDIUS_CODEC_SECTION(stubCreate) stubCreate(void)
{
    return (CODEC_HANDLE)++mediusStubCodecHandle;
}

void MEDIUS_CODEC_SECTION(stubDestroy) stubDestroy(CODEC_HANDLE hCodec)
{
}

void MEDIUS_CODEC_SECTION(stubInit) stubInit(CODEC_HANDLE hCodec)
{
}

RT_4BYTE MEDIUS_CODEC_SECTION(stubEncode) stubEncode(CODEC_HANDLE hCodec, RT_2BYTE *pIn, RT_U1BYTE *pOut)
{
    return 0;
}

RT_4BYTE MEDIUS_CODEC_SECTION(stubDecode) stubDecode(CODEC_HANDLE hCodec, RT_U1BYTE *pIn, RT_2BYTE *pOut)
{
    return 0;
}
