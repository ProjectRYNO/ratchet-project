#include "common.h"

#define MEDIUS_DMETRICS_SECTION(name) __attribute__((section(".medius_dmetrics_" #name)))

// Retained assembly and compiled functions keep their original retail slots.
#if !defined(M2CTX) && !defined(PERMUTER) && !defined(ALLOW_NONMATCHING)
#undef INCLUDE_ASM
#define INCLUDE_ASM(FOLDER, NAME) \
    __asm__(".section .medius_dmetrics_" #NAME ",\"ax\",@progbits\n" \
            ".set noat\n.set noreorder\n" \
            ".include \"" FOLDER "/" #NAME ".s\"\n" \
            ".set reorder\n.set at\n.text\n")
#endif

typedef struct {
    int LatencyMin;
    int LatencyMax;
    int LatencyAvg;
} NetLatencyMetrics;

typedef struct {
    int ConnectionHandle;
    int ClientIndex;
    int LatencyMax;
    int LatencyMin;
    int LatencyAvg;
    int pad14;
    int pUserData;
} NetLatencyMetricsDataArgs;

typedef struct {
    void (*pfCallback)(NetLatencyMetricsDataArgs *pArgs);
    void *pUserData;
} NetLatencyMetricsCallback;

extern NetLatencyMetricsCallback D_167F80;
extern void *memset(void *, int, unsigned int);

void MEDIUS_DMETRICS_SECTION(MetricsEvent) MetricsEvent(void *pConnInfo, int ClientIndex, void *pData, unsigned int Event)
{
    NetLatencyMetrics m;
    NetLatencyMetricsDataArgs args;
    if (Event < 2) {
        if (Event == 1) {
        memset(&args, 0, sizeof(args));
        __builtin_memcpy(&m, pData, sizeof(m));
        args.ConnectionHandle = (int)pConnInfo;
        args.ClientIndex = ClientIndex;
        args.LatencyMin = m.LatencyMin;
        args.pUserData = (int)D_167F80.pUserData;
        args.LatencyMax = m.LatencyMax;
        args.LatencyAvg = m.LatencyAvg;
        D_167F80.pfCallback(&args);
        }
    }
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/medius/dme_client/src/DmeMetrics", func_01EA6250);
