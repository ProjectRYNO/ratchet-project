// Level image 06, .text piece game/navsysglobal at 0x00560920 (0x4ed8 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. SHARED(name,
// shared_name) marks one that other level images have too: decompile it once, in
// code/game/levels/shared/. The build links the compiled function, or the split's
// assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(navg_CollideLineSegmentBoxLocalZeroVec, navg_CollideLineSegmentBoxLocalZeroVec);
SHARED(func_005609C8, func_00521A00);
SAME_AS_BOOT(navg_CollideLineSegmentSphereLocal, navg_CollideLineSegmentSphereLocal);
SAME_AS_BOOT(func_00560C80, func_00459750);
SAME_AS_BOOT(navg_CollideLineSegmentCylinderLocal, navg_CollideLineSegmentCylinderLocal);
SAME_AS_BOOT(func_00560F28, func_00459750);
SAME_AS_BOOT(navg_CollideLineSegmentPath, navg_CollideLineSegmentPath);
SAME_AS_BOOT(func_00561020, func_0048B560);
SAME_AS_BOOT(navg_NodeGetDistSqr, navg_NodeGetDistSqr);
SAME_AS_BOOT(navg_TestInside, navg_TestInside);
SHARED(navg_RestartPathCreation__Fv, navg_RestartPathCreation__Fv);
SHARED(navg_ClearPaths__Fv, navg_ClearPaths__Fv);
SHARED(navg_ReCreatePaths__Fv, navg_ReCreatePaths__Fv);
SAME_AS_BOOT(func_005620E0, func_00438C80);
SAME_AS_BOOT(navg_AllocMemory, navg_AllocMemory);
SAME_AS_BOOT(navg_LoadClusters, navg_LoadClusters);
SAME_AS_BOOT(navg_LoadNodes, navg_LoadNodes);
SAME_AS_BOOT(func_00562320, navg_LoadEdges);
SAME_AS_BOOT(func_00562408, navg_LoadEdges);
SAME_AS_BOOT(navg_LoadClusterPaths, navg_LoadClusterPaths);
SAME_AS_BOOT(navg_LoadPaths, navg_LoadEdges);
SAME_AS_BOOT(func_005626C0, navg_LoadClusterPathLists);
SAME_AS_BOOT(func_00562790, navg_LoadClusterPathLists);
SAME_AS_BOOT(func_00562860, navg_LoadBoundPaths);
SAME_AS_BOOT(func_00562948, navg_LoadBoundPaths);
SAME_AS_BOOT(func_00562A30, navg_LoadBoundPaths);
SAME_AS_BOOT(func_00562B18, navg_LoadBoundPaths);
SAME_AS_BOOT(navg_LoadPartitions, navg_LoadPartitions);
SAME_AS_BOOT(navg_LoadSectors, navg_LoadSectors);
SHARED(NAVG_InitNavSys__Fv, NAVG_InitNavSys__Fv);
SHARED(NAVG_UpdateNavSys__Fv, NAVG_UpdateNavSys__Fv);
SAME_AS_BOOT(func_00562F88, NAVG_LoadFile);
SHARED(func_005639F0, func_01_005BAE58);
SHARED(func_00563A58, func_01_005BAEC0);
SAME_AS_BOOT(NAVG_ResetNavigationVars, MB_BobMotion);
SAME_AS_BOOT(func_00563B20, func_00438C80);
SAME_AS_BOOT(NAVG_FindClosestNode, NAVG_FindClosestNode);
SAME_AS_BOOT(func_00563CE8, func_0044D930);
SAME_AS_BOOT(navg_FindBestIntraClusterPath, navg_FindBestIntraClusterPath);
SAME_AS_BOOT(navg_FindBestInterClusterPath, navg_FindBestInterClusterPath);
SAME_AS_BOOT(navg_FindBestInterSectorPathStep, navg_FindBestInterSectorPathStep);
SAME_AS_BOOT(navg_FindBestInterSectorPath, navg_FindBestInterSectorPath);
SAME_AS_BOOT(NAVG_UpdateNavigationWpEasy, NAVG_UpdateNavigationWpEasy);
SAME_AS_BOOT(NAVG_SetTargetWp, NAVG_SetTargetWp);
SAME_AS_BOOT(NAVG_UpdateMe, NAVG_UpdateMe);
SAME_AS_BOOT(NAVG_UpdateNavigation, NAVG_UpdateNavigation);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/navsysglobal", func_00565118);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/navsysglobal", func_00565170);
SAME_AS_BOOT(NAVG_NodeFindClosestNode, NAVG_NodeFindClosestNode);
SAME_AS_BOOT(NAVG_NodeGetType, NAVG_NodeGetTraversalFlags);
SAME_AS_BOOT(func_00565558, NAVG_NodeGetTraversalFlags);
SAME_AS_BOOT(NAVG_NodeGetCenter, NAVG_NodeGetCenter);
SAME_AS_BOOT(func_005655C8, func_0048EAB0);
SAME_AS_BOOT(NAVG_NodeGet3DSpline, NAVG_NodeGet3DSpline);
INCLUDE_ASM("build/levels/06/asm/nonmatchings/game/navsysglobal", func_00565628);
SAME_AS_BOOT(NAVG_EdgeGetType, NAVG_EdgeGetType);
SAME_AS_BOOT(NAVG_EdgeGetCliffSpline, NAVG_EdgeGetCliffSpline);
SAME_AS_BOOT(NAVG_WpSet, NAVG_WpSet);
SAME_AS_BOOT(NAVG_WpSetPos, NAVG_WpSetPos);
SAME_AS_BOOT(NAVG_WpMovePos, NAVG_WpMovePos);
SAME_AS_BOOT(func_005657E0, func_0048EC58);
SAME_AS_BOOT(NAVG_WpGetNode, NAVG_WpGetNode);
