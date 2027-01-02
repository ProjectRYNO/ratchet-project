#include "common.h"
#include "game_section.h"
#include "fs.h"
#include "globals.h"
#include "ige/core/core.h"
#include "wad.h"

#include "imagebuffer.h"

struct imageBufferVtable : DataSourceVtable {
	/* 0x18 */ void *(*GetData)(DataSource *source);
};

struct PIBData_s {
	/* 0x00 */ u8 bInUse;
	/* 0x04 */ char *pBuffer;
	/* 0x08 */ int iBlocks;
	/* 0x0c */ u8 bPause;
};

struct PIBHandle_s {
	/* 0x00 */ PIBData_s *pPIB;
	/* 0x04 */ ConcretePreLoadedImageBuffer *pDSBuffer;
	/* 0x08 */ int iRefs;
	/* 0x0c */ int iSector;
	/* 0x10 */ fileblock *pFileblock;
};

struct PendingLoads_s {
	/* 0x00 */ int iNext;
	/* 0x04 */ int iLast;
	/* 0x08 */ int iCount;
	/* 0x0c */ PIBHandle_s *vLoads[8];
};

struct pibStorage {
	/* 0x000 */ char guiMain[0xc8];
	/* 0x0c8 */ ConcretePreLoadedImageBuffer buffers[32];
};

extern PendingLoads_s PendingLoads __asm__("PendingLoads");
int imageLoadRetries[1] __asm__("D_21F5F0") GAME_GP_DATA = {};

extern pibStorage guiStorage __asm__("GuiMain_MPData");
extern PIBData_s pibEntries[32] __asm__("D_002F3750");
extern PIBHandle_s PIBHandles[32] __asm__("PIBHandles");
int buffersInitialized __asm__("D_221538") GAME_GP_DATA = 0;
extern wadinfo g_wad __asm__("D_001C2040");

void initBuffer(ConcretePreLoadedImageBuffer *) __asm__("ConcretePreLoadedImageBuffer");
void FastMemCopy(void *, void *, int) __asm__("FastMemCopy");
extern "C" {
	extern int gameMode;
	extern int Level;
	extern MEMSLOTS D_0023AB00;
	extern char pibBase[] __asm__("D_002F3C00");
	void FastMemSet(void *, int, int);
}

extern "C" void PIB_LoadNextImage(void);
extern "C" PIBData_s *PIB_Alloc(int, bool);
extern "C" void PIB_QueueHandleLoad(PIBHandle_s *);

extern "C" GAME_SECTION(PIB_GetDSBuffer) ConcretePreLoadedImageBuffer *PIB_GetDSBuffer(int i)
{
	if (!buffersInitialized) {
		ConcretePreLoadedImageBuffer *p = guiStorage.buffers;
		for (int j = 31; j != -1; --j) {
			initBuffer(p);
			++p;
		}
		buffersInitialized = 1;
	}
	return &guiStorage.buffers[i];
}

extern "C" GAME_SECTION(PIB_Alloc) PIBData_s *PIB_Alloc(int size, bool allowPause)
{
	PIBData_s *best = 0;
	int blocks = (size - 1) / 0x4c00 + 1;
	for (int i = 0; i < 32; ++i) {
		if (pibEntries[i].bInUse || pibEntries[i].iBlocks < blocks)
			continue;
		if ((gameMode != 3 || !allowPause) && pibEntries[i].bPause)
			continue;
		if (!best || pibEntries[i].iBlocks < best->iBlocks)
			best = &pibEntries[i];
	}
	if (best)
		best->bInUse = true;
	return best;
}

extern "C" GAME_SECTION(PIB_Free) void PIB_Free(PIBData_s *pData)
{
	pData->bInUse = false;
}

extern "C" GAME_SECTION(PIB_AllocHandle) PIBHandle_s *PIB_AllocHandle(fileblock *pFB, int iSector)
{
	PIBHandle_s *pHandle = 0;
	for (int i = 0; i < 32; i++) {
		if (PIBHandles[i].pFileblock == pFB) {
			PIBHandles[i].iRefs++;
			return &PIBHandles[i];
		}
		if (!PIBHandles[i].iRefs && !pHandle)
			pHandle = &PIBHandles[i];
	}
	if (pHandle) {
		PIBData_s *pPIB = PIB_Alloc(pFB->length << 11, true);
		if (pPIB) {
			pHandle->iRefs++;
			pHandle->iSector = iSector;
			pHandle->pFileblock = pFB;
			pHandle->pDSBuffer->SetDataParams(0, 0);
			pHandle->pPIB = pPIB;
			PIB_QueueHandleLoad(pHandle);
		} else {
			pHandle = 0;
		}
	}
	return pHandle;
}

extern "C" GAME_SECTION(PIB_FreeHandle) void PIB_FreeHandle(PIBHandle_s *pHandle)
{
	if (--pHandle->iRefs == 0) {
		pHandle->pDSBuffer->SetDataParams(0, 0);
		pHandle->pFileblock = 0;
		pHandle->iSector = 0;
		PIB_Free(pHandle->pPIB);
		pHandle->pPIB = 0;
	}
}

extern "C" GAME_SECTION(PIB_QueueHandleLoad) void PIB_QueueHandleLoad(PIBHandle_s *handle)
{
	for (int i = PendingLoads.iNext; i != PendingLoads.iLast; ++i, i %= 8) {
		if (PendingLoads.vLoads[i] == handle)
			return;
	}
	PendingLoads.vLoads[PendingLoads.iLast] = handle;
	PendingLoads.iLast = (PendingLoads.iLast + 1) % 8;
	++PendingLoads.iCount;
	PIB_LoadNextImage();
}

void PIB_RescuePause(void) __asm__("FUN_004995f0");
GAME_SECTION(FUN_004995f0) void PIB_RescuePause(void)
{
	for (int i = 0; i < 32; ++i) {
		PIBHandle_s *p = &PIBHandles[i];
		PIBData_s *pPIB = p->pPIB;
		if (p->iRefs && pPIB->bPause) {
			PIBData_s *pNew = PIB_Alloc(p->pFileblock->length << 11, false);
			if (pNew) {
				FastMemCopy(pNew->pBuffer, pPIB->pBuffer, p->pFileblock->length << 11);
				p->pPIB = pNew;
				if (((imageBufferVtable *)p->pDSBuffer->__vtable)->GetData(p->pDSBuffer))
					p->pDSBuffer->SetDataParams(pNew->pBuffer, 0);
			} else {
				p->pDSBuffer->SetDataParams(0, 0);
			}
			PIB_Free(pPIB);
		}
	}
}

extern "C" GAME_SECTION(PIB_FinishImageLoadCB) void PIB_FinishImageLoadCB(void *, int status)
{
	if (status == 1) {
		if (++imageLoadRetries[0] >= 6) {
			imageLoadRetries[0] = 0;
			Fs::Abort();
		}
		return;
	}
	if (status == 0) {
		PIBHandle_s *handle = PendingLoads.vLoads[PendingLoads.iNext];
		if (handle->pPIB)
			handle->pDSBuffer->SetDataParams(handle->pPIB->pBuffer, 0);
	}
	PendingLoads.iNext = (PendingLoads.iNext + 1) % 8;
	imageLoadRetries[0] = 0;
	--PendingLoads.iCount;
}

extern "C" GAME_SECTION(PIB_LoadNextImage) void PIB_LoadNextImage(void)
{
	if (PendingLoads.iNext == PendingLoads.iLast || Fs::IsLoading())
		return;
	PIBHandle_s *handle = PendingLoads.vLoads[PendingLoads.iNext];
	if (!handle->pPIB) {
		PendingLoads.iNext = (PendingLoads.iNext + 1) % 8;
		--PendingLoads.iCount;
		if (PendingLoads.iNext == PendingLoads.iLast)
			return;
		handle = PendingLoads.vLoads[PendingLoads.iNext];
		while (!handle->pPIB) {
			PendingLoads.iNext = (PendingLoads.iNext + 1) % 8;
			--PendingLoads.iCount;
			if (PendingLoads.iNext == PendingLoads.iLast)
				break;
			handle = PendingLoads.vLoads[PendingLoads.iNext];
		}
		if (PendingLoads.iNext == PendingLoads.iLast)
			return;
	}
	fileblock *file = handle->pFileblock;
	Fs::LoadAsync(0, (u32)handle->pPIB->pBuffer, handle->iSector + file->offset, file->length,
		(u32)file, PIB_FinishImageLoadCB, 0);
	Fs::Sync(1);
}

// PIB storage uses fixed 0x4c00-byte blocks.
#define PIB_BLOCK_BYTES (0x4c00)

static inline bool isLevelActive(const int *level)
{
	return *level > 0;
}

#define PIB_ENTRY(offset, count, pause) \
	{ \
		pibEntries[index].pBuffer = base + (offset) * PIB_BLOCK_BYTES; \
		pibEntries[index].iBlocks = (count); \
		pibEntries[index++].bPause = (pause); \
	}

extern "C" GAME_SECTION(PIB_Init) void PIB_Init()
{
	FastMemSet(PIBHandles, 0, sizeof(PIBHandles));
	FastMemSet(pibEntries, 0, sizeof(pibEntries));
	for (int i = 0; i < 32; ++i)
		PIBHandles[i].pDSBuffer = PIB_GetDSBuffer(i);
	char *base = pibBase;
	int index = 0;
	PIB_ENTRY(0, 2, false);
	PIB_ENTRY(2, 1, false);
	PIB_ENTRY(3, 1, false);

	base = (char *)D_0023AB00.vu1_chain[0] + 0x6c000;
	PIB_ENTRY(0, 8, isLevelActive(&Level));
	PIB_ENTRY(8, 4, isLevelActive(&Level));
	PIB_ENTRY(12, 4, isLevelActive(&Level));
	PIB_ENTRY(16, 4, isLevelActive(&Level));
	PIB_ENTRY(20, 2, isLevelActive(&Level));
	PIB_ENTRY(22, 2, isLevelActive(&Level));
	PIB_ENTRY(24, 2, isLevelActive(&Level));
	PIB_ENTRY(26, 2, isLevelActive(&Level));
	PIB_ENTRY(28, 2, isLevelActive(&Level));
	PIB_ENTRY(30, 2, isLevelActive(&Level));
	PIB_ENTRY(32, 2, isLevelActive(&Level));
	PIB_ENTRY(34, 2, isLevelActive(&Level));
	PIB_ENTRY(36, 2, isLevelActive(&Level));
	PIB_ENTRY(38, 2, isLevelActive(&Level));
	PIB_ENTRY(40, 2, isLevelActive(&Level));
	PIB_ENTRY(42, 2, isLevelActive(&Level));
	PIB_ENTRY(44, 2, isLevelActive(&Level));
	PIB_ENTRY(46, 2, isLevelActive(&Level));
	PIB_ENTRY(48, 2, isLevelActive(&Level));
	PIB_ENTRY(50, 2, isLevelActive(&Level));

	base = (char *)D_0023AB00.vu1_chain[1] + 0x11c000;
	PIB_ENTRY(0, 2, isLevelActive(&Level));
	PIB_ENTRY(2, 2, isLevelActive(&Level));
	PIB_ENTRY(4, 2, isLevelActive(&Level));
	PIB_ENTRY(6, 2, isLevelActive(&Level));
	PIB_ENTRY(8, 2, isLevelActive(&Level));
}

#undef PIB_ENTRY
#undef PIB_BLOCK_BYTES

extern "C" GAME_SECTION(PIB_Update) void PIB_Update(void)
{
	PIB_LoadNextImage();
}

extern "C" GAME_SECTION(PIB_GetImage) DataSourceImageBuffer *PIB_GetImage(fileblock *pFB, int iSector)
{
	if (iSector < 0)
		iSector = g_wad.hud.sector;
	PIBHandle_s *pHandle = PIB_AllocHandle(pFB, iSector);
	if (pHandle)
		return pHandle->pDSBuffer;
	return 0;
}

extern "C" GAME_SECTION(PIB_DropImage) void PIB_DropImage(DataSourceImageBuffer *pBuffer)
{
	for (int i = 0; i < 32; ++i) {
		PIBHandle_s *p = &PIBHandles[i];
		if (p->pDSBuffer == pBuffer) {
			PIB_FreeHandle(p);
			return;
		}
	}
}

extern "C" GAME_SECTION(PIB_RefreshAll) void PIB_RefreshAll(void)
{
	for (int i = 0; i < 32; ++i) {
		PIBHandle_s *p = &PIBHandles[i];
		if (p->pPIB && p->pPIB->bInUse)
			PIB_QueueHandleLoad(p);
	}
}

extern "C" GAME_SECTION(PIB_ReloadBuffer) void PIB_ReloadBuffer(void *pBuffer)
{
	for (int i = 0; i < 32; ++i) {
		PIBHandle_s *p = &PIBHandles[i];
		if (p->pPIB && p->pPIB->pBuffer == pBuffer) {
			p->pDSBuffer->SetDataParams(0, 0);
			PIB_QueueHandleLoad(p);
			break;
		}
	}
}
