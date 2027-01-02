#include "common.h"
#include "game_section.h"
#include "memory.h"

GAME_SECTION(Construct___dupe2) void ConstantBlockSizeMemoryManager_Construct(ConstantBlockSizeMemoryManager *manager,
	unsigned int allocation_size, void *base_adr, unsigned int heap_size)
{
	manager->mpStaticBlock = (unsigned char *)base_adr;
	manager->mHeapSize = heap_size;
	manager->mAllocSize = allocation_size;
	manager->mFreeList = 0;
	manager->mUsed = 0;
	manager->mCurrentlyAllocated = 0;
}

extern iHeapVtable ConstantBlockSizeMemoryManager_vtable __asm__("D_3D37A0");

GAME_SECTION(ConstantBlockSizeMemoryManager) ConstantBlockSizeMemoryManager *ConstantBlockSizeMemoryManager_ConstantBlockSizeMemoryManager(
	ConstantBlockSizeMemoryManager *manager)
{
	manager->mpStaticBlock = 0;
	manager->__vtable = &ConstantBlockSizeMemoryManager_vtable;
	manager->mHeapSize = 0;
	manager->mAllocSize = 0;
	manager->mFreeList = 0;
	manager->mUsed = 0;
	manager->mCurrentlyAllocated = 0;
	return manager;
}

GAME_SECTION(Allocate) void *ConstantBlockSizeMemoryManager_Allocate(ConstantBlockSizeMemoryManager *manager)
{
	FreeNode *node = manager->mFreeList;

	if (node != 0) {
		manager->mFreeList = node->next;
		manager->mCurrentlyAllocated++;
		return node;
	}
	{
		unsigned int offset = manager->mUsed;
		unsigned int end = offset + manager->mAllocSize;

		if (manager->mHeapSize < end) {
			return 0;
		}
		unsigned char *result = manager->mpStaticBlock + offset;

		manager->mUsed = end;
		manager->mCurrentlyAllocated++;
		return result;
	}
}

GAME_SECTION(Allocate___dupe2) void *ConstantBlockSizeMemoryManager_AllocateSize(ConstantBlockSizeMemoryManager *manager, unsigned int size)
{
	if (manager->mAllocSize < size || size == 0) {
		return 0;
	}
	return ConstantBlockSizeMemoryManager_Allocate(manager);
}

GAME_SECTION(Free___dupe3) void ConstantBlockSizeMemoryManager_Free(ConstantBlockSizeMemoryManager *manager, void *ptr)
{
	FreeNode *node = (FreeNode *)ptr;

	if (node != 0) {
		node->next = manager->mFreeList;
		manager->mFreeList = node;
		manager->mCurrentlyAllocated = manager->mCurrentlyAllocated - 1;
	}
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00510B90,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsw $2, 0x8($4)\n"
	"\tnop\n"
	"\tsw $2, 0x14($4)\n"
	"\tnop\n"
	"\tdaddu $2, $4, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");
