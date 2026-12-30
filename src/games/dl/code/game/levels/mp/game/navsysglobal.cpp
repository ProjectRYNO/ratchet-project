// Level image mp, .text piece game/navsysglobal at 0x00521958 (0x4d18 bytes).
// Written by tools/level_sources.py init; edit freely. See DOCS/levels/README.md,
// "Level sources". SAME_AS_BOOT(name, boot_name) marks a function that is the boot
// function boot_name byte for byte: decompile it in boot's source. The build links
// boot's compiled function, or the split's assembly. INCLUDE_ASM lines are this image's own.
#include "common.h"
#include "game_section.h"
#include "level_source.h"

SAME_AS_BOOT(navg_CollideLineSegmentBoxLocalZeroVec, navg_CollideLineSegmentBoxLocalZeroVec);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", func_00521A00);
SAME_AS_BOOT(navg_CollideLineSegmentSphereLocal, navg_CollideLineSegmentSphereLocal);
SAME_AS_BOOT(navg_SphereContainsLineSegment__FG4vec4T0i, func_00459750);
SAME_AS_BOOT(navg_CollideLineSegmentCylinderLocal, navg_CollideLineSegmentCylinderLocal);
SAME_AS_BOOT(navg_CylinderContainsLineSegment__FG4vec4T0i, func_00459750);
SAME_AS_BOOT(navg_CollideLineSegmentPath, navg_CollideLineSegmentPath);
SAME_AS_BOOT(func_00522058, func_0048B560);
SAME_AS_BOOT(navg_NodeGetDistSqr, navg_NodeGetDistSqr);
SAME_AS_BOOT(navg_TestInside, navg_TestInside);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", navg_RestartPathCreation__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", navg_ClearPaths__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", navg_ReCreatePaths__Fv);
SAME_AS_BOOT(navg_CreatePaths__Fv, func_00438C80);
SAME_AS_BOOT(navg_AllocMemory, navg_AllocMemory);
SAME_AS_BOOT(navg_LoadClusters, navg_LoadClusters);
SAME_AS_BOOT(navg_LoadNodes, navg_LoadNodes);
SAME_AS_BOOT(navg_LoadNeighbors, navg_LoadEdges);
SAME_AS_BOOT(navg_LoadEdges, navg_LoadEdges);
SAME_AS_BOOT(navg_LoadClusterPaths, navg_LoadClusterPaths);
SAME_AS_BOOT(navg_LoadPaths, navg_LoadEdges);
SAME_AS_BOOT(navg_LoadClusterPathLists, navg_LoadClusterPathLists);
SAME_AS_BOOT(navg_LoadPathLists, navg_LoadClusterPathLists);
SAME_AS_BOOT(navg_LoadCuboids, navg_LoadBoundPaths);
SAME_AS_BOOT(navg_LoadSpheres, navg_LoadBoundPaths);
SAME_AS_BOOT(navg_LoadCylinders, navg_LoadBoundPaths);
SAME_AS_BOOT(navg_LoadBoundPaths, navg_LoadBoundPaths);
SAME_AS_BOOT(navg_LoadPartitions, navg_LoadPartitions);
SAME_AS_BOOT(navg_LoadSectors, navg_LoadSectors);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", NAVG_InitNavSys__Fv);
INCLUDE_ASM("build/levels/mp/asm/nonmatchings/game/navsysglobal", NAVG_UpdateNavSys__Fv);
SAME_AS_BOOT(NAVG_LoadFile, NAVG_LoadFile);
SAME_AS_BOOT(func_00524A28, func_0048D028);
SAME_AS_BOOT(NAVG_ResetNavigationVars, MB_BobMotion);
SAME_AS_BOOT(func_00524A58, func_00438C80);
SAME_AS_BOOT(NAVG_FindClosestNode, NAVG_FindClosestNode);
SAME_AS_BOOT(NAVG_UpdateNavigationEasy__FP14NavigationVarsR4vec4T1i, func_0044D930);
SAME_AS_BOOT(navg_FindBestIntraClusterPath, navg_FindBestIntraClusterPath);
SAME_AS_BOOT(navg_FindBestInterClusterPath, navg_FindBestInterClusterPath);
SAME_AS_BOOT(navg_FindBestInterSectorPathStep, navg_FindBestInterSectorPathStep);
SAME_AS_BOOT(navg_FindBestInterSectorPath, navg_FindBestInterSectorPath);
SAME_AS_BOOT(NAVG_UpdateNavigationWpEasy, NAVG_UpdateNavigationWpEasy);
SAME_AS_BOOT(NAVG_SetTargetWp, NAVG_SetTargetWp);
SAME_AS_BOOT(NAVG_UpdateMe, NAVG_UpdateMe);
SAME_AS_BOOT(NAVG_UpdateNavigation, NAVG_UpdateNavigation);
SAME_AS_BOOT(func_00526050, func_0048E650);
SAME_AS_BOOT(NAVG_NodeFindClosestNode, NAVG_NodeFindClosestNode);
SAME_AS_BOOT(NAVG_NodeGetType, NAVG_NodeGetTraversalFlags);
SAME_AS_BOOT(NAVG_NodeGetTraversalFlags, NAVG_NodeGetTraversalFlags);
SAME_AS_BOOT(NAVG_NodeGetCenter, NAVG_NodeGetCenter);
SAME_AS_BOOT(func_005264B0, func_0048EAB0);
SAME_AS_BOOT(NAVG_NodeGet3DSpline, NAVG_NodeGet3DSpline);
SAME_AS_BOOT(NAVG_EdgeGetType, NAVG_EdgeGetType);
SAME_AS_BOOT(NAVG_EdgeGetCliffSpline, NAVG_EdgeGetCliffSpline);
SAME_AS_BOOT(NAVG_WpSet, NAVG_WpSet);
SAME_AS_BOOT(NAVG_WpSetPos, NAVG_WpSetPos);
SAME_AS_BOOT(NAVG_WpMovePos, NAVG_WpMovePos);
SAME_AS_BOOT(NAVG_WpGetPos__FR4vec4T0, func_0048EC58);
SAME_AS_BOOT(NAVG_WpGetNode, NAVG_WpGetNode);
