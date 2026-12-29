#ifndef IGE_MEMORY_H
#define IGE_MEMORY_H

#include "../ige.h"

struct FreeNode { // 0x4
	/* 0x0 */ FreeNode *next;
};

struct ConstantBlockSizeMemoryManager : iHeap { // 0x1c
	/* 0x04 */ unsigned char *mpStaticBlock;
	/* 0x08 */ unsigned int mHeapSize;
	/* 0x0c */ unsigned int mAllocSize;
	/* 0x10 */ unsigned int mUsed;
	/* 0x14 */ unsigned int mCurrentlyAllocated;
	/* 0x18 */ FreeNode *mFreeList;
};

// memory/ConstantBlockSize.cpp
void ConstantBlockSizeMemoryManager_Construct(ConstantBlockSizeMemoryManager *manager, unsigned int allocation_size,
	void *base_adr, unsigned int heap_size) __asm__("Construct___dupe2");
ConstantBlockSizeMemoryManager *ConstantBlockSizeMemoryManager_ConstantBlockSizeMemoryManager(
	ConstantBlockSizeMemoryManager *manager) __asm__("ConstantBlockSizeMemoryManager");
void *ConstantBlockSizeMemoryManager_Allocate(ConstantBlockSizeMemoryManager *manager) __asm__("Allocate");
void *ConstantBlockSizeMemoryManager_AllocateSize(ConstantBlockSizeMemoryManager *manager, unsigned int x) __asm__("Allocate___dupe2");
void ConstantBlockSizeMemoryManager_Free(ConstantBlockSizeMemoryManager *manager, void *ptr) __asm__("Free___dupe3");

#endif
