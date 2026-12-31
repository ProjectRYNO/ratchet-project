// Level image 00, .text piece game/ige/core/Canvas at 0x00697558 (0x13f0 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(SetIgeData, SetIgeData);
SAME_AS_BOOT(GetIgeData, GetIgeData);
SAME_AS_BOOT(SetIgeDataLayer, SetIgeDataLayer);
SAME_AS_BOOT(GetIgeDataLayer, GetIgeDataLayer);
SAME_AS_BOOT(IsObjectIdInUse, IsObjectIdInUse);
SAME_AS_BOOT(Canvas, Canvas);
SAME_AS_BOOT(GetCanvasData, GetCanvasData);
SAME_AS_BOOT(InitCanvas, InitCanvas);
SAME_AS_BOOT(GetCanvasId, GetCanvasId);
INCLUDE_ASM("build/levels/00/asm/nonmatchings/game/ige/core/Canvas", func_00697808);
SAME_AS_BOOT(func_00697820, func_004FFB80);
SAME_AS_BOOT(ResetTimeLineMemory, ResetTimeLineMemory);
SAME_AS_BOOT(ResetStatesAndTheirMemory, ResetStatesAndTheirMemory);
SAME_AS_BOOT(GetCurrentThread, GetCurrentThread);
SAME_AS_BOOT(func_00697918, func_004FFC78);
SAME_AS_BOOT(SetLayer, SetLayer);
SAME_AS_BOOT(func_006979F8, func_0044A408);
SAME_AS_BOOT(ClearLayer, ClearLayer);
SAME_AS_BOOT(func_00697A90, func_00452A90);
SAME_AS_BOOT(ResetFrameLayerMemory, ResetFrameLayerMemory);
SAME_AS_BOOT(ResetCanvasRect, ResetCanvasRect);
SAME_AS_BOOT(Reset___dupe4, Reset___dupe4);
SAME_AS_BOOT(Update___dupe99, Update___dupe99);
SAME_AS_BOOT(Render, Render);
SAME_AS_BOOT(StartThread___dupe2, StartThread___dupe2);
SAME_AS_BOOT(SwapTo, SwapTo);
SAME_AS_BOOT(func_00698240, func_0044A408);
SAME_AS_BOOT(AddObject, AddObject);
SAME_AS_BOOT(GetEventQue, GetEventQue);
SAME_AS_BOOT(GetObject, GetObject);
SAME_AS_BOOT(GetTimeline, GetTimeline);
SAME_AS_BOOT(DestroyCB, DestroyCB);
SAME_AS_BOOT(GetGarbageCollector, GetGarbageCollector);
SAME_AS_BOOT(Init___dupe35, Init___dupe35);
SAME_AS_BOOT(HashTable, HashTable);
SAME_AS_BOOT(Init___dupe36, Init___dupe36);
SAME_AS_BOOT(HashTable___dupe2, HashTable);
SAME_AS_BOOT(Find, Find);
SAME_AS_BOOT(SafeDownCast_iFrame_, SafeDownCast_Widget3d_2D_);
SAME_AS_BOOT(Find___dupe2, Find___dupe2);
SAME_AS_BOOT(Insert___dupe2, Insert___dupe2);
SAME_AS_BOOT(Remove, Remove);
SAME_AS_BOOT(func_00698940, func_00500CA0);
