#include "common.h"
#include "game_section.h"
#include "types.h"
#include "nw.h"
typedef enum {
    kAsyncOp_None = -1,
    kAsyncOp_Read = 0,
    kAsyncOp_Write = 1
} AsyncOp;

typedef enum {
    kAsyncOpState_Idle = 0,
    kAsyncOpState_Busy = 1
} AsyncOpState;

typedef struct Schedule { // 0x14
    /* 0x00 */ int threadId;
    /* 0x04 */ int remaining;
    /* 0x08 */ int frequency;
    /* 0x0c */ int alarmId;
    /* 0x10 */ int inUse;
} Schedule;

typedef struct ThreadParam { // 0x30
    /* 0x00 */ int status;
    /* 0x04 */ void (*entry)(void *);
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
} ThreadParam;

typedef struct SemaParam { // 0x18
    /* 0x00 */ int currentCount;
    /* 0x04 */ int maxCount;
    /* 0x08 */ int initCount;
    /* 0x0c */ int numWaitThreads;
    /* 0x10 */ unsigned int attr;
    /* 0x14 */ unsigned int option;
} SemaParam;


#define REG_RCNT1_COUNT (*(volatile u32 *)0x10000800)

s32 gUSBAudioDevice __asm__("gUSBAudioDevice") GAME_GP_DATA = 0;
s32 gUSBAudioDeviceChangeHint __asm__("D_21E02C") GAME_GP_DATA = 0;
s32 gbRecording __asm__("D_21E024") GAME_GP_DATA = 0;
s32 gbPlaying __asm__("D_21E028") GAME_GP_DATA = 0;
s32 gAsyncBytesRead __asm__("D_21DBF8") GAME_GP_DATA = 0;
s32 gAsyncBytesWritten __asm__("D_21E040") GAME_GP_DATA = 0;
s32 gAsyncOpValue[2] __asm__("gAsyncOpValue") GAME_GP_DATA = {0, 0};
s32 gAudioRemaining __asm__("gAudioRemaining") GAME_GP_DATA = 0;
s32 gAsyncPlayLast __asm__("gAsyncPlayLast") GAME_GP_DATA = 0;
s32 gAsyncPlayFirst __asm__("gAsyncPlayFirst") GAME_GP_DATA = 0;
s32 gAsyncRecordFirst __asm__("gAsyncRecordFirst") GAME_GP_DATA = 0;
s32 gAsyncRecordLast __asm__("gAsyncRecordLast") GAME_GP_DATA = 0;
s32 gAsyncPlayRemaining __asm__("gAsyncPlayRemaining") GAME_GP_DATA = 0;
s32 gAsyncRecordRemaining __asm__("gAsyncRecordRemaining") GAME_GP_DATA = 0;
s32 gbVoiceActive __asm__("gbVoiceActive") GAME_GP_DATA = 0;
s32 gbVoiceInitialized __asm__("gbVoiceInitialized") GAME_GP_DATA = 0;
u64 frm_vsync_time __asm__("frm_vsync_time") GAME_GP_DATA = 0;
s32 gAsyncOpsPerTick[2] __asm__("D_21E068") GAME_GP_DATA = {0, 0};
volatile s32 gVoiceFrame __asm__("gVoiceFrame") GAME_GP_DATA = 0;
AsyncOp gLastOp __asm__("gLastOp") GAME_GP_DATA = kAsyncOp_Read;
s32 gVoiceHandlerId __asm__("gVoiceHandlerId") GAME_GP_DATA = 0;

extern AsyncOp gAsyncResult __asm__("D_21DBFC");
extern Schedule gSchedule __asm__("gSchedule");
extern s32 gMultiDecMap[10] __asm__("gMultiDecMap");
extern s32 gVoiceIgnore[10] __asm__("D_212738");
extern s32 gFramesRemaining __asm__("gFramesRemaining");
extern u8 gpVoiceThreadStackMem[2048] __asm__("D_2128B0");
extern u8 gAsyncPlayBuffer[16][1920] __asm__("D_002130B0");
extern u8 gAsyncRecordBuffer[8][320] __asm__("D_21A8B0");
extern u8 gAudioEnumData[] __asm__("D_212760");
extern u8 gDecodedBufferScratch[6][320] __asm__("D_0021B2D0");
extern u64 frm_vsync_cnt __asm__("frm_vsync_cnt");
extern u64 frm_clock_time __asm__("frm_clock_time");
extern s32 gIntelligentFrameRate __asm__("gIntelligentFrameRate");
extern void *D_22597F __asm__("D_0022597F");

extern s32 lgAudInit(s32, s32) __asm__("lgAudInit");
extern s32 lgAudOpen(s32, lgAudOpenParam *, s32 *) __asm__("lgAudOpen");
extern s32 lgAudEnumerate(s32, void *) __asm__("lgAudEnumerate");
extern s32 lgAudClose(s32) __asm__("lgAudClose");
extern s32 lgAudSetPlaybackVolume(s32, s32, s32) __asm__("lgAudSetPlaybackVolume");
extern s32 lgAudSetRecordingVolume(s32, s32, s32) __asm__("lgAudSetRecordingVolume");
extern s32 lgAudASync(s32, s32 *) __asm__("lgAudASync");
extern void lgAudEnumHint(s32 *) __asm__("lgAudEnumHint");
extern void lgAudStopRecording(s32) __asm__("lgAudStopRecording");
extern s32 lgAudStartPlayback(s32) __asm__("lgAudStartPlayback");
extern s32 lgAudStopPlayback(s32) __asm__("lgAudStopPlayback");
extern s32 lgAudDeInit(void) __asm__("lgAudDeInit");
extern s32 lgAudRead(s32, s32, void *, s32 *) __asm__("lgAudRead");
extern s32 lgAudWrite(s32, s32, void *, s32 *) __asm__("lgAudWrite");
extern s32 lgAudARead(s32, s32, void *, s32 *) __asm__("lgAudARead");
extern s32 lgAudAWrite(s32, s32, void *, s32 *) __asm__("lgAudAWrite");
extern s32 lgAudStartRecording(void) __asm__("lgAudStartRecording");
extern void *memset(void *, s32, s32) __asm__("memset");
extern void nmsMultiDecodeFlush(void) __asm__("nmsMultiDecodeFlush");
extern s32 sceGsSyncVCallback(void *) __asm__("sceGsSyncVCallback");
extern void SleepThread(void) __asm__("SleepThread");
extern s32 CreateThread(ThreadParam *) __asm__("CreateThread");
extern s32 StartThread(s32, s32) __asm__("StartThread");
extern s32 TerminateThread(s32) __asm__("TerminateThread");
extern s32 DeleteThread(s32) __asm__("DeleteThread");
extern s32 iWakeupThread(s32) __asm__("iWakeupThread");
extern s32 iSetTimerAlarm(u64, void *, void *) __asm__("iSetTimerAlarm");
extern u64 TimerUSec2BusClock(u32, u32) __asm__("TimerUSec2BusClock");
extern s32 DIntr(void) __asm__("DIntr");
extern s32 EIntr(void) __asm__("EIntr");
extern void vsync_callback(void) __asm__("vsync_callback");

eCOMMON_RESULT AppInitAudio(void) __asm__("AppInitAudio");
eCOMMON_RESULT AppAudioEnumerate(void) __asm__("AppAudioEnumerate");
eCOMMON_RESULT AppAudioOnFrame(void) __asm__("AppAudioOnFrame");
s32 AppAudioIsHeadsetAttached(void) __asm__("AppAudioIsHeadsetAttached");
void AppStopRecording(void) __asm__("AppStopRecording");
s32 StartPlayback(void) __asm__("StartPlayback");
eCOMMON_RESULT AppShutdownAudio(void) __asm__("AppShutdownAudio");
s32 AudioInput(u8 *pBuffer, s32 cbSize) __asm__("AudioInput");
s32 AudioOutput(u8 *pBuffer, s32 cbSize) __asm__("AudioOutput");
s32 _audioAsyncRequestOp(AsyncOp op, u8 *buffer, s32 size) __asm__("_audioAsyncRequestOp");
AsyncOp _voiceGetNextOp(void) __asm__("_voiceGetNextOp");
void voiceThread(void *arg) __asm__("voiceThread");
u8 *VoiceGetNextOutputBuffer(void) __asm__("VoiceGetNextOutputBuffer");
u8 *VoiceGetNextInputBuffer(void) __asm__("VoiceGetNextInputBuffer");
void VoiceReset(void) __asm__("VoiceReset");
void VoiceStart(u32 scheduleFreq) __asm__("VoiceStart");
s32 VoiceInit(void) __asm__("VoiceInit");
void VoiceProcess(void) __asm__("VoiceProcess");
s32 AppStartRecording(s32 *bCanRecord) __asm__("AppStartRecording");
s32 intc_voiceReset(s32 unused) __asm__("intc_voiceReset");
s32 intc_voiceAlarm(s32 alarmId, u64 scheduledTime, u64 actualTime, void *arg, void *pc) __asm__("intc_voiceAlarm");
void VoiceStop(void) __asm__("VoiceStop");
void VoiceShutdown(void) __asm__("VoiceShutdown");

GAME_SECTION(AppInitAudio) eCOMMON_RESULT AppInitAudio(void) {
    gUSBAudioDevice = -1;
    lgAudInit(0, 0);
    return eCOMMON_RESULT_OK;
}

GAME_SECTION(AppAudioEnumerate) eCOMMON_RESULT AppAudioEnumerate(void) {
    lgAudOpenParam openParam;

    if (gUSBAudioDevice != -1) {
        lgAudClose(gUSBAudioDevice);
        gUSBAudioDevice = -1;
    }
    gUSBAudioDeviceChangeHint = 2;
    if (lgAudEnumerate(0, gAudioEnumData) != 0) {
        return eCOMMON_RESULT_ERROR;
    }
    openParam.Mode = 3;
    openParam.PlaybackFormat.Channels = 1;
    openParam.PlaybackFormat.BitResolution = 0x10;
    openParam.PlaybackFormat.SamplingRate = 0x1F40;
    openParam.PlaybackFormat.BufferMilliseconds = 0x7D0;
    openParam.RecordingFormat.Channels = 1;
    openParam.RecordingFormat.BitResolution = 0x10;
    openParam.RecordingFormat.SamplingRate = 0x1F40;
    openParam.RecordingFormat.BufferMilliseconds = 0x7D0;
    if (lgAudOpen(0, &openParam, &gUSBAudioDevice) != 0) {
        return eCOMMON_RESULT_ERROR;
    }
    lgAudSetPlaybackVolume(gUSBAudioDevice, 0, 0x5E);
    lgAudSetRecordingVolume(gUSBAudioDevice, 0, 0x15);
    return eCOMMON_RESULT_OK;
}

GAME_SECTION(AppAudioOnFrame) eCOMMON_RESULT AppAudioOnFrame(void) {
    s32 result = 0;

    if (lgAudASync(1, &result) == 1) {
        return eCOMMON_RESULT_OK;
    }
    if (gUSBAudioDeviceChangeHint == 1) {
        result = AppAudioEnumerate();
    }
    lgAudEnumHint(&gUSBAudioDeviceChangeHint);
    return (eCOMMON_RESULT)result;
}

GAME_SECTION(AppAudioIsHeadsetAttached) s32 AppAudioIsHeadsetAttached(void) {
    s32 active = gUSBAudioDevice != -1;

    g_nwInfo.MyStats.headsetAttached = active;
    return active;
}

GAME_SECTION(AppStopRecording) void AppStopRecording(void) {
    s32 device;

    if (gbRecording == 1) {
        device = gUSBAudioDevice;
        if (device != -1) {
            lgAudStopRecording(device);
            gbRecording = 0;
        }
    }
}

GAME_SECTION(StartPlayback) s32 StartPlayback(void) {
    if (gUSBAudioDevice == -1) {
        return 0x80000000;
    }
    if (gbPlaying == 1) {
        return 0;
    }
    if (lgAudStartPlayback(gUSBAudioDevice) == 0) {
        gbPlaying = 1;
        return 0;
    }
    return 0x80000000;
}

GAME_SECTION(AppShutdownAudio) eCOMMON_RESULT AppShutdownAudio(void) {
    if (gUSBAudioDevice != -1) {
        AppStopRecording();
        if (gbPlaying == 1) {
            lgAudStopPlayback(gUSBAudioDevice);
            gbPlaying = 0;
        }
        lgAudClose(gUSBAudioDevice);
        gUSBAudioDevice = -1;
    }
    lgAudDeInit();
    return eCOMMON_RESULT_OK;
}

GAME_SECTION(AudioInput) s32 AudioInput(u8 *pBuffer, s32 cbSize) {
    if (gbRecording == 1) {
        if (cbSize > 0) {
            if (pBuffer != 0) {
                gAsyncBytesRead = cbSize;
                if (lgAudRead(gUSBAudioDevice, 1, pBuffer, &gAsyncBytesRead) != 0) {
                    gAsyncBytesRead = 0;
                }
            }
        }
    }
    return gAsyncBytesRead;
}

GAME_SECTION(AudioOutput) s32 AudioOutput(u8 *pBuffer, s32 cbSize) {
    s32 written = 0;

    if (gbPlaying == 0) {
        StartPlayback();
    }
    if (gbPlaying == 1) {
        gAsyncBytesWritten = cbSize;
        lgAudWrite(gUSBAudioDevice, 1, pBuffer, &gAsyncBytesWritten);
        written = gAsyncBytesWritten;
    }
    return written;
}

GAME_SECTION(_audioAsyncRequestOp) s32 _audioAsyncRequestOp(AsyncOp op, u8 *buffer, s32 size) {
    s32 v;

    gAsyncOpValue[op] = size;
    if (op == kAsyncOp_Read) {
        v = lgAudARead(gUSBAudioDevice, 0, buffer, &gAsyncOpValue[0]);
    } else if (op == kAsyncOp_Write) {
        v = lgAudAWrite(gUSBAudioDevice, 1, buffer, &gAsyncOpValue[1]);
    } else {
        return 0;
    }
    if (v >= 0) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

GAME_SECTION(_voiceGetNextOp) AsyncOp _voiceGetNextOp(void) {
    if (gAudioRemaining <= 99999) {
        if (gAsyncPlayLast != gAsyncPlayFirst) {
            return kAsyncOp_Write;
        }
    }
    return kAsyncOp_Read;
}

GAME_SECTION(voiceThread) void voiceThread(void *arg) {
    for (;;) {
        SleepThread();
        VoiceProcess();
    }
}

GAME_SECTION(VoiceGetNextOutputBuffer) u8 *VoiceGetNextOutputBuffer(void) {
    s32 current = gAsyncPlayLast;
    s32 next = current + 1;
    u8 *result = gAsyncPlayBuffer[current];
    s32 wrapped;

    if (next >= 0) {
        wrapped = (next == 16) ? 0 : next;
    } else {
        wrapped = 16;
    }
    gAsyncPlayLast = wrapped;
    return result;
}

GAME_SECTION(VoiceGetNextInputBuffer) u8 *VoiceGetNextInputBuffer(void) {
    s32 current = gAsyncRecordFirst;
    u8 *result = 0;
    s32 next;
    s32 wrapped;

    if (current != gAsyncRecordLast) {
        next = current + 1;
        result = gAsyncRecordBuffer[current];
        if (next >= 0) {
            wrapped = (next == 8) ? 0 : next;
        } else {
            wrapped = 8;
        }
        gAsyncRecordFirst = wrapped;
    }
    return result;
}

GAME_SECTION(VoiceReset) void VoiceReset(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        gMultiDecMap[i] = -1;
    }
    nmsMultiDecodeFlush();
    memset(gDecodedBufferScratch, 0, sizeof(gDecodedBufferScratch));
    gFramesRemaining = 6;
    gAsyncRecordFirst = 0;
    gAsyncRecordLast = 0;
    gAsyncPlayFirst = 0;
    gAsyncPlayLast = 0;
    for (i = 0; i < 16; i++) {
        memset(gAsyncPlayBuffer[i], 0, sizeof(gAsyncPlayBuffer[i]));
    }
    gAsyncRecordRemaining = 0x140;
    gAsyncPlayRemaining = 0x780;
    gAsyncOpValue[0] = 0;
    gAsyncOpValue[1] = 0;
}

GAME_SECTION(VoiceStart) void VoiceStart(u32 scheduleFreq) {
    VoiceReset();
    if (scheduleFreq != 0) {
        gSchedule.frequency = scheduleFreq;
        gSchedule.inUse = 1;
    }
    sceGsSyncVCallback((void *)intc_voiceReset);
    gbVoiceActive = 1;
}

GAME_SECTION(VoiceInit) s32 VoiceInit(void) {
    ThreadParam threadParam;
    s32 tid;
    s32 i;

    if (gbVoiceInitialized == 0) {
        memset(gpVoiceThreadStackMem, 0, 0x800);
        threadParam.entry = voiceThread;
        threadParam.stackSize = 0x800;
        threadParam.stack = gpVoiceThreadStackMem;
        threadParam.gpReg = &D_22597F;
        threadParam.initPriority = 1;
        threadParam.option = 0;
        tid = CreateThread(&threadParam);
        gSchedule.threadId = tid;
        if (tid == -1) {
            return 0;
        }
        StartThread(tid, 0);
        for (i = 9; i >= 0; i--) {
            gVoiceIgnore[i] = 0;
        }
        gbVoiceInitialized = 1;
    }
    return 1;
}

GAME_SECTION(VoiceProcess) void VoiceProcess(void) {
    u8 *buffer;
    s32 op;
    s32 value;
    s32 remaining;
    s32 nextRecord;
    s32 playIndex;
    s32 playValue;
    s32 playRemaining;
    s32 nextPlay;
    s32 wrappedPlay;
    s32 requestSize;
    s32 wrappedRecord;
    s32 *opValue;

    if (AppAudioIsHeadsetAttached() == 0) {
        return;
    }
    if (lgAudASync(1, (s32 *)&gAsyncResult) == 1) {
        return;
    }
    op = _voiceGetNextOp();
    if (op == -1) {
        return;
    }
    if (op == 0) {
        value = gAsyncOpValue[0];
        gAsyncOpValue[0] = 0;
        remaining = gAsyncRecordRemaining - value;
        gAsyncRecordRemaining = remaining;
        if (remaining == 0) {
            nextRecord = gAsyncRecordLast + 1;
            if (nextRecord >= 0) {
                wrappedRecord = ((nextRecord ^ 8) == 0) ? 0 : nextRecord;
            } else {
                wrappedRecord = 8;
            }
            gAsyncRecordLast = wrappedRecord;
            gAsyncRecordRemaining = 0x140;
        }
        requestSize = gAsyncRecordRemaining;
        buffer = (u8 *)((gAsyncRecordLast * 0x140) + (s32)gAsyncRecordBuffer);
    } else {
        playIndex = gAsyncPlayFirst;
        opValue = &gAsyncOpValue[0] + gLastOp;
        playValue = *opValue;
        *opValue = 0;
        playRemaining = gAsyncPlayRemaining - playValue;
        buffer = (u8 *)((playIndex * 0x780) + (s32)gAsyncPlayBuffer);
        gAsyncPlayRemaining = playRemaining;
        if (playRemaining == 0) {
            nextPlay = playIndex + 1;
            if (nextPlay >= 0) {
                wrappedPlay = ((nextPlay ^ 0x10) == 0) ? 0 : nextPlay;
            } else {
                wrappedPlay = 0x10;
            }
            gAsyncPlayFirst = wrappedPlay;
            gAsyncPlayRemaining = 0x780;
        }
        requestSize = gAsyncPlayRemaining;
    }
    _audioAsyncRequestOp((AsyncOp)op, buffer, requestSize);
    if (op == 1) {
        gAudioRemaining = gAudioRemaining + ((requestSize / 320) * 0x4E20);
    }
}

GAME_SECTION(AppStartRecording) s32 AppStartRecording(s32 *bCanRecord) {
    /* Retail keeps the result pointer in $16 and the status constants in $2/$4. */
    register s32 *p __asm__("$16");
    register s32 minusOne __asm__("$2");
    register s32 device __asm__("$4");
    __asm__("" : "=r"(p) : "0"(bCanRecord));
    minusOne = -1;
    *p = 0;
    __asm__("" : "=r"(device) : "0"(gUSBAudioDevice));
    if (device == minusOne) return 1;
    if (gbRecording == 1) return 0;
    if (lgAudStartRecording() == 0) {
        *p = 1;
        gbRecording = 1;
        return 0;
    }
    return 1;
}

JUNK_ASM(func_00161628,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
);

GAME_SECTION(intc_voiceReset) s32 intc_voiceReset(s32 unused) {
    register u64 cnt __asm__("$2") = frm_vsync_cnt + 1;
    frm_vsync_cnt = cnt;
    frm_vsync_time = frm_clock_time + (u64)REG_RCNT1_COUNT;
    if ((gVoiceFrame & 7) == 0) {
        gAsyncOpsPerTick[0] = 6;
        gAsyncOpsPerTick[1] = 8;
        gLastOp = kAsyncOp_Write;
    }
    gVoiceFrame = gVoiceFrame + 1;
    gAudioRemaining = gAudioRemaining - 0x413C;
    if (gAudioRemaining < 0) {
        gAudioRemaining = 0;
    }
    if (gSchedule.inUse != 0) {
        gSchedule.remaining = gSchedule.frequency - 1;
        gSchedule.alarmId = iSetTimerAlarm(0, (void *)intc_voiceAlarm, &gSchedule);
    }
    __asm__ volatile("sync" : : : "memory");
    __asm__ volatile("ei" : : : "memory");
    return 0;
}

GAME_SECTION(intc_voiceAlarm) s32 intc_voiceAlarm(s32 alarmId, u64 scheduledTime, u64 actualTime, void *arg, void *pc) {
    Schedule *schedule = (Schedule *)arg;

    if (schedule->inUse != 0) {
        iWakeupThread(schedule->threadId);
        if (schedule->remaining != 0) {
            schedule->remaining -= 1;
            u64 bus = TimerUSec2BusClock(0, 0x411A / schedule->frequency);
            schedule->alarmId = iSetTimerAlarm(bus, (void *)intc_voiceAlarm, schedule);
        }
    }
    __asm__ volatile("sync" : : : "memory");
    __asm__ volatile("ei" : : : "memory");
    return 0;
}

GAME_SECTION(VoiceStop) void VoiceStop(void) {
    if (gbVoiceActive != 0) {
        volatile s32 *inUse = &gSchedule.inUse;
        sceGsSyncVCallback((void *)vsync_callback);
        DIntr();
        EIntr();
        if (*inUse != 0) {
            volatile s32 *remaining = &gSchedule.remaining;
            DIntr();
            EIntr();
            while (*remaining != 0) {
            }
            gSchedule.frequency = 0;
            gSchedule.remaining = 0;
            gSchedule.alarmId = 0;
            gSchedule.inUse = 0;
        }
        gbVoiceActive = 0;
        gVoiceHandlerId = -1;
    }
}

GAME_SECTION(VoiceShutdown) void VoiceShutdown(void) {
    if (gbVoiceInitialized != 0) {
        volatile s32 *remaining = &gSchedule.remaining;
        DIntr();
        EIntr();
        while (*remaining != 0) {
        }
        TerminateThread(gSchedule.threadId);
        DeleteThread(gSchedule.threadId);
        gbVoiceInitialized = 0;
        gSchedule.threadId = -1;
    }
}
