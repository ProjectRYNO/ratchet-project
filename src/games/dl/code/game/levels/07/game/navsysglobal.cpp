// Level image 07, .text piece game/navsysglobal at 0x00553ee8 (0x4e18 bytes).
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
SHARED(func_00553F90, func_00521A00);
SAME_AS_BOOT(navg_CollideLineSegmentSphereLocal, navg_CollideLineSegmentSphereLocal);
SAME_AS_BOOT(func_00554248, func_00459750);
SAME_AS_BOOT(navg_CollideLineSegmentCylinderLocal, navg_CollideLineSegmentCylinderLocal);
SAME_AS_BOOT(func_005544F0, func_00459750);
SAME_AS_BOOT(navg_CollideLineSegmentPath, navg_CollideLineSegmentPath);
SAME_AS_BOOT(func_005545E8, func_0048B560);
SAME_AS_BOOT(navg_NodeGetDistSqr, navg_NodeGetDistSqr);
SAME_AS_BOOT(navg_TestInside, navg_TestInside);
SHARED(navg_RestartPathCreation__Fv, navg_RestartPathCreation__Fv);
SHARED(navg_ClearPaths__Fv, navg_ClearPaths__Fv);
SHARED(navg_ReCreatePaths__Fv, navg_ReCreatePaths__Fv);
SAME_AS_BOOT(func_005556A8, func_00438C80);
SAME_AS_BOOT(navg_AllocMemory, navg_AllocMemory);
SAME_AS_BOOT(navg_LoadClusters, navg_LoadClusters);
SAME_AS_BOOT(navg_LoadNodes, navg_LoadNodes);
SAME_AS_BOOT(func_005558E8, navg_LoadEdges);
SAME_AS_BOOT(func_005559D0, navg_LoadEdges);
SAME_AS_BOOT(navg_LoadClusterPaths, navg_LoadClusterPaths);
SAME_AS_BOOT(navg_LoadPaths, navg_LoadEdges);
SAME_AS_BOOT(func_00555C88, navg_LoadClusterPathLists);
SAME_AS_BOOT(func_00555D58, navg_LoadClusterPathLists);
SAME_AS_BOOT(func_00555E28, navg_LoadBoundPaths);
SAME_AS_BOOT(func_00555F10, navg_LoadBoundPaths);
SAME_AS_BOOT(func_00555FF8, navg_LoadBoundPaths);
SAME_AS_BOOT(func_005560E0, navg_LoadBoundPaths);
SAME_AS_BOOT(navg_LoadPartitions, navg_LoadPartitions);
SAME_AS_BOOT(navg_LoadSectors, navg_LoadSectors);
SHARED(NAVG_InitNavSys__Fv, NAVG_InitNavSys__Fv);
SHARED(NAVG_UpdateNavSys__Fv, NAVG_UpdateNavSys__Fv);
SAME_AS_BOOT(func_00556550, NAVG_LoadFile);
SHARED(func_00556FB8, func_01_005BAE58);
SHARED(func_00557020, func_01_005BAEC0);
SAME_AS_BOOT(NAVG_ResetNavigationVars, MB_BobMotion);
SAME_AS_BOOT(func_005570E8, func_00438C80);
SAME_AS_BOOT(NAVG_FindClosestNode, NAVG_FindClosestNode);
SAME_AS_BOOT(func_005572B0, func_0044D930);
SAME_AS_BOOT(navg_FindBestIntraClusterPath, navg_FindBestIntraClusterPath);
SAME_AS_BOOT(navg_FindBestInterClusterPath, navg_FindBestInterClusterPath);
SAME_AS_BOOT(navg_FindBestInterSectorPathStep, navg_FindBestInterSectorPathStep);
SAME_AS_BOOT(navg_FindBestInterSectorPath, navg_FindBestInterSectorPath);
SAME_AS_BOOT(NAVG_UpdateNavigationWpEasy, NAVG_UpdateNavigationWpEasy);
SAME_AS_BOOT(NAVG_SetTargetWp, NAVG_SetTargetWp);
SAME_AS_BOOT(NAVG_UpdateMe, NAVG_UpdateMe);
SAME_AS_BOOT(NAVG_UpdateNavigation, NAVG_UpdateNavigation);
SAME_AS_BOOT(func_005586E0, func_0048E650);
SAME_AS_BOOT(NAVG_NodeFindClosestNode, NAVG_NodeFindClosestNode);
SAME_AS_BOOT(NAVG_NodeGetType, NAVG_NodeGetTraversalFlags);
SAME_AS_BOOT(NAVG_NodeGetTraversalFlags, NAVG_NodeGetTraversalFlags);
SAME_AS_BOOT(NAVG_NodeGetCenter, NAVG_NodeGetCenter);
SAME_AS_BOOT(func_00558B40, func_0048EAB0);
SAME_AS_BOOT(NAVG_NodeGet3DSpline, NAVG_NodeGet3DSpline);
SAME_AS_BOOT(NAVG_EdgeGetType, NAVG_EdgeGetType);
SAME_AS_BOOT(NAVG_EdgeGetCliffSpline, NAVG_EdgeGetCliffSpline);
SAME_AS_BOOT(NAVG_WpSet, NAVG_WpSet);
SAME_AS_BOOT(NAVG_WpSetPos, NAVG_WpSetPos);
SAME_AS_BOOT(NAVG_WpMovePos, NAVG_WpMovePos);
SAME_AS_BOOT(func_00558CE8, func_0048EC58);
SAME_AS_BOOT(NAVG_WpGetNode, NAVG_WpGetNode);
