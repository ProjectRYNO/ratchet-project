#include "common.h"
#include "game_section.h"
#include "path.h"
#include "game_vu0.h"
#include "mobyutil.h"
#include "navsysglobal.h"


typedef struct navgWp {
	/* 0x00 */ int unk00[3];
	/* 0x0c */ unsigned int node:16;
	unsigned int nodePad:16;
} navgWp_t;
void NAVG_WpSetPos(void *, int, int) __asm__("NAVG_WpSetPos");
int NAVG_WpGetNode(navgWp_t *wp) __asm__("NAVG_WpGetNode");
void NAVG_ResetNavigationVars(char *vars, int a, int b) __asm__("NAVG_ResetNavigationVars");
/* A waypoint is a vec4 whose w word holds the node handle. */
struct navgWaypoint {
	/* 0x00 */ float x;
	/* 0x04 */ float y;
	/* 0x08 */ float z;
	/* 0x0c */ int node;
};
int NAVG_SetTargetWp(NavigationVars *navVars, vec4 &wp) __asm__("NAVG_SetTargetWp");
void NAVG_WpSet(vec4 &wp, vec4 &iPos, unsigned short node) __asm__("NAVG_WpSet");
char *navg_AllocMemory(int size, char **ptr, char *end) __asm__("navg_AllocMemory");


int NAVG_NodeGetType(unsigned short node) __asm__("NAVG_NodeGetType");
int NAVG_EdgeGetType(unsigned short edge) __asm__("NAVG_EdgeGetType");

/* Retail re-reads g_navSys and the new array pointer after storing it, before the null test. A
 * volatile store reproduces that reload; a plain store lets GCC test the returned value directly. */
#define NAVG_STORE(type, field) (*(type * volatile *)&g_navSys->field)
void FastMemCopy(void *, const void *, int) __asm__("FastMemCopy");
int navg_LoadNodes(char *, char *&, void *) __asm__("navg_LoadNodes");
int navg_LoadNeighbors(char *, char *&, void *) __asm__("navg_LoadNeighbors");
int navg_LoadEdges(char *, char *&, void *) __asm__("navg_LoadEdges");
int navg_LoadPaths(char *, char *&, void *) __asm__("navg_LoadPaths");
int navg_LoadCuboids(char *, char *&, void *) __asm__("navg_LoadCuboids");
int navg_LoadSpheres(char *, char *&, void *) __asm__("navg_LoadSpheres");
int navg_LoadCylinders(char *, char *&, void *) __asm__("navg_LoadCylinders");
int navg_LoadBoundPaths(char *, char *&, void *) __asm__("navg_LoadBoundPaths");
int NAVG_NodeGetTraversalFlags(unsigned short) __asm__("NAVG_NodeGetTraversalFlags");
int NAVG_NodeGet3DSpline(unsigned short) __asm__("NAVG_NodeGet3DSpline");

int navg_LoadPathLists(char *, char *&, void *) __asm__("navg_LoadPathLists");
int navg_LoadClusterPathLists(char *, char *&, void *) __asm__("navg_LoadClusterPathLists");
int navg_LoadClusterPaths(char *, char *&, void *) __asm__("navg_LoadClusterPaths");
int navg_LoadPartitions(char *, char *&, void *) __asm__("navg_LoadPartitions");
int navg_LoadClusters(char *, char *&, void *) __asm__("navg_LoadClusters");

void navg_FindBestIntraClusterPath(unsigned short, unsigned short, int, unsigned short &, unsigned short &, int &) __asm__("navg_FindBestIntraClusterPath");
#define NAVG_VSET(type, lvalue, value) (*(type volatile *)&(lvalue) = (value))
int navg_LoadSectors(char *, char *&, void *) __asm__("navg_LoadSectors");

unsigned short NAVG_WpGetNode(vec4 &wp) __asm__("NAVG_WpGetNode");
/* Integer w word of a vec4; retail reads it as a full word (lw + andi), which a volatile read keeps. */
inline int vec4GetWi(vec4 &v)
{
	return *(volatile int *)&((navgWaypoint *)&v)->node;
}
void NAVG_WpSetPos(vec4 &wp, vec4 &iPos) __asm__("NAVG_WpSetPos");
void NAVG_WpMovePos(vec4 &wp, vec4 &newPos) __asm__("NAVG_WpMovePos");
unsigned short NAVG_FindClosestNode(vec4 &pos, float *dist) __asm__("NAVG_FindClosestNode");
unsigned short NAVG_NodeFindClosestNode(unsigned short node, vec4 &pos, float *dist) __asm__("NAVG_NodeFindClosestNode");
void NAVG_NodeGetCenter(unsigned short node, vec4 &oPos) __asm__("NAVG_NodeGetCenter");

float navg_CollideLineSegmentBoxLocalZeroVec(vec4f &start) __asm__("navg_CollideLineSegmentBoxLocalZeroVec");
float navg_CollideLineSegmentSphereLocal(vec4 &start, vec4 &end) __asm__("navg_CollideLineSegmentSphereLocal");
float navg_CollideLineSegmentCylinderLocal(vec4f &start, vec4f &end) __asm__("navg_CollideLineSegmentCylinderLocal");
float navg_NodeGetDistSqr(navg_node *node, vec4 &pos, vec4 &lpoint) __asm__("navg_NodeGetDistSqr");


























extern Path *Paths[] __asm__("Paths");
int SegmentIntersect2D(vec4, vec4, vec4, vec4, float *) __asm__("SegmentIntersect2D");
float navg_CollideLineSegmentPath(vec4, vec4, int, int) __asm__("navg_CollideLineSegmentPath");
int NAVG_EdgeGetCliffSpline(unsigned short) __asm__("NAVG_EdgeGetCliffSpline");




























GAME_SECTION(navg_CollideLineSegmentBoxLocalZeroVec) float navg_CollideLineSegmentBoxLocalZeroVec(vec4f &start)
{
	float fst = 0.0f;
	float *ps = &start.x;
	int i;
	for (i = 2; i >= 0; i--) {
		float si = *ps;
		float di = -si;
		float st;
		if (si < 0.0f) {
			if (si < -1.0f) st = (-1.0f - si) / di;
			else st = 0.0f;
		} else {
			if (1.0f < si) st = (1.0f - si) / di;
			else st = 0.0f;
		}
		if (fst < st) fst = st;
		ps++;
	}
	return fst;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", navg_CollideLineSegmentSphereLocal);

JUNK_ASM(func_0048B1C0,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", navg_CollideLineSegmentCylinderLocal);

JUNK_ASM(func_0048B468,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

GAME_SECTION(navg_CollideLineSegmentPath) float navg_CollideLineSegmentPath(vec4 a, vec4 b, int path, int loop)
{
	Path *p = Paths[path];
	float t;
	int i;
	for (i = 1; i < p->nNodes; i++) {
		if (SegmentIntersect2D(a, b, p->nodes[i - 1], p->nodes[i], &t)) return t;
	}
	if (loop && SegmentIntersect2D(a, b, p->nodes[p->nNodes - 1], p->nodes[0], &t)) return t;
	return -1.0f;
}

JUNK_ASM(func_0048B560,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\tsqc2 $vf1, 0x0($6)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x70\n"
	"\tnop\n");

GAME_SECTION(navg_NodeGetDistSqr) float navg_NodeGetDistSqr(navg_node *node, vec4 &pos, vec4 &lpoint)
{
	float t;
	if (node->type == 1) {
		t = navg_CollideLineSegmentBoxLocalZeroVec(*(vec4f *)&lpoint);
	} else if (node->type == 2) {
		vec4 zero;
		register s128 xy __asm__("$2");
		MMI_OP("addiu $4, $0, 0\n\taddiu $3, $0, 0\n\tpextlw %0, $4, $3" : "=r"(xy) : : "$3", "$4");
		MMI_OP("pcpyld %0, %1, %1" : "=r"(xy) : "r"(xy));
		zero.v = xy;
		t = navg_CollideLineSegmentSphereLocal(lpoint, zero);
	} else if (node->type == 3) {
		vec4f zero;
		zero.x = 0.0f;
		zero.y = 0.0f;
		zero.z = 0.0f;
		zero.w = 0.0f;
		t = navg_CollideLineSegmentCylinderLocal(*(vec4f *)&lpoint, zero);
	} else if (node->type == 4) {
		t = navg_CollideLineSegmentPath(pos, node->centroid, node->infolink, 1);
	} else {
		t = 1.0f;
	}
	{
		s128 lenSq[1];
		register s128 c __asm__("vf3") = node->centroid.v;
		register s128 one __asm__("vf2");
		register s128 d __asm__("vf1");
		register s128 s __asm__("vf3");
		s128 acc;
		register long bits __asm__("$2");
		register int ib __asm__("$3");
		VU0_ASM("vmaxw.xyzw %0, vf0, vf0w" : "=j"(one));
		VU0_ASM("lqc2 %0, %1" : "=j"(d) : "m"(pos.v));
		ib = floatBits(t);
		VU0_ASM("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(c));
		bits = ib;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "r"(bits));
		VU0_OP("vmulx.xyz %0, %0, %1x" : "+j"(d) : "j"(s));
		VU0_OP("vmul.xyzw %0, %0, %0" : "+j"(d));
		VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(d));
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(d), "j"(acc));
		lenSq[0] = one;
		return vecLowFloat(one);
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", navg_TestInside);

JUNK_ASM(func_0048B800,
	"\tsw $0, 0x3054($3)\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(navg_AllocMemory) char *navg_AllocMemory(int size, char **ptr, char *end)
{
	char *mem = *ptr;
	char *next = mem + ((size + 0xf) & -0x10);
	*ptr = next;
	if (next >= end) mem = 0;
	return mem;
}

GAME_SECTION(navg_LoadClusters) int navg_LoadClusters(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numClusters, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_cluster, clusterArray) = (navg_cluster *)navg_AllocMemory(g_navSys->numClusters * 12, &dataMem, (char *)endMemory);
	if (g_navSys->clusterArray == 0) return 1;
	for (i = 0; i < g_navSys->numClusters; i++) {
		if (g_navSys->version >= 2) {
			FastMemCopy(&g_navSys->clusterArray[i], fileData, 12);
			fileData += 12;
		} else {
			FastMemCopy(&g_navSys->clusterArray[i], fileData, 8);
			fileData += 8;
			g_navSys->clusterArray[i].sector = 0;
		}
	}
	return 0;
}

GAME_SECTION(navg_LoadNodes) int navg_LoadNodes(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numNodes, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_node, nodeArray) = (navg_node *)navg_AllocMemory(g_navSys->numNodes << 5, &dataMem, (char *)endMemory);
	if (g_navSys->nodeArray == 0) return 1;
	for (i = 0; i < g_navSys->numNodes; i++) {
		FastMemCopy(&g_navSys->nodeArray[i], fileData, 32);
		fileData += 32;
	}
	return 0;
}

GAME_SECTION(navg_LoadNeighbors) int navg_LoadNeighbors(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numNeighbors, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_neighbor, neighborArray) = (navg_neighbor *)navg_AllocMemory(g_navSys->numNeighbors << 3, &dataMem, (char *)endMemory);
	if (g_navSys->neighborArray == 0) return 1;
	for (i = 0; i < g_navSys->numNeighbors; i++) {
		FastMemCopy(&g_navSys->neighborArray[i], fileData, 8);
		fileData += 8;
	}
	return 0;
}

GAME_SECTION(navg_LoadEdges) int navg_LoadEdges(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numEdges, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_edge, edgeArray) = (navg_edge *)navg_AllocMemory(g_navSys->numEdges << 3, &dataMem, (char *)endMemory);
	if (g_navSys->edgeArray == 0) return 1;
	for (i = 0; i < g_navSys->numEdges; i++) {
		FastMemCopy(&g_navSys->edgeArray[i], fileData, 8);
		fileData += 8;
	}
	return 0;
}

GAME_SECTION(navg_LoadClusterPaths) int navg_LoadClusterPaths(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numClusterPaths, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_clusterPath, clusterPathArray) = (navg_clusterPath *)navg_AllocMemory(g_navSys->numClusterPaths * 12, &dataMem, (char *)endMemory);
	if (g_navSys->clusterPathArray == 0) return 1;
	for (i = 0; i < g_navSys->numClusterPaths; i++) {
		FastMemCopy(&g_navSys->clusterPathArray[i], fileData, 12);
		fileData += 12;
	}
	return 0;
}

GAME_SECTION(navg_LoadPaths) int navg_LoadPaths(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numPaths2, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_path, pathArray2) = (navg_path *)navg_AllocMemory(g_navSys->numPaths2 << 3, &dataMem, (char *)endMemory);
	if (g_navSys->pathArray2 == 0) return 1;
	for (i = 0; i < g_navSys->numPaths2; i++) {
		FastMemCopy(&g_navSys->pathArray2[i], fileData, 8);
		fileData += 8;
	}
	return 0;
}

GAME_SECTION(navg_LoadClusterPathLists) int navg_LoadClusterPathLists(char *fileData, char *&dataMem, void *endMemory)
{
	int count;
	int i;
	FastMemCopy(&count, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_clusterPathList, clusterPaths) = (navg_clusterPathList *)navg_AllocMemory(count << 2, &dataMem, (char *)endMemory);
	if (g_navSys->clusterPaths == 0) return 1;
	for (i = 0; i < count; i++) {
		FastMemCopy(&g_navSys->clusterPaths[i], fileData, 4);
		fileData += 4;
	}
	return 0;
}

GAME_SECTION(navg_LoadPathLists) int navg_LoadPathLists(char *fileData, char *&dataMem, void *endMemory)
{
	int count;
	int i;
	FastMemCopy(&count, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_pathList, nodePaths2) = (navg_pathList *)navg_AllocMemory(count << 2, &dataMem, (char *)endMemory);
	if (g_navSys->nodePaths2 == 0) return 1;
	for (i = 0; i < count; i++) {
		FastMemCopy(&g_navSys->nodePaths2[i], fileData, 4);
		fileData += 4;
	}
	return 0;
}

GAME_SECTION(navg_LoadCuboids) int navg_LoadCuboids(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numCuboids, fileData, 4);
	fileData += 4;
	NAVG_STORE(int, cuboids) = (int *)navg_AllocMemory(g_navSys->numCuboids << 2, &dataMem, (char *)endMemory);
	if (g_navSys->cuboids == 0) return 1;
	for (i = 0; i < g_navSys->numCuboids; i++) {
		FastMemCopy(&g_navSys->cuboids[i], fileData, 4);
		fileData += 4;
	}
	return 0;
}

GAME_SECTION(navg_LoadSpheres) int navg_LoadSpheres(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numSpheres, fileData, 4);
	fileData += 4;
	NAVG_STORE(int, spheres) = (int *)navg_AllocMemory(g_navSys->numSpheres << 2, &dataMem, (char *)endMemory);
	if (g_navSys->spheres == 0) return 1;
	for (i = 0; i < g_navSys->numSpheres; i++) {
		FastMemCopy(&g_navSys->spheres[i], fileData, 4);
		fileData += 4;
	}
	return 0;
}

GAME_SECTION(navg_LoadCylinders) int navg_LoadCylinders(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numCylinders, fileData, 4);
	fileData += 4;
	NAVG_STORE(int, cylinders) = (int *)navg_AllocMemory(g_navSys->numCylinders << 2, &dataMem, (char *)endMemory);
	if (g_navSys->cylinders == 0) return 1;
	for (i = 0; i < g_navSys->numCylinders; i++) {
		FastMemCopy(&g_navSys->cylinders[i], fileData, 4);
		fileData += 4;
	}
	return 0;
}

GAME_SECTION(navg_LoadBoundPaths) int navg_LoadBoundPaths(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	FastMemCopy(&g_navSys->numBoundPaths, fileData, 4);
	fileData += 4;
	NAVG_STORE(int, boundPaths) = (int *)navg_AllocMemory(g_navSys->numBoundPaths << 2, &dataMem, (char *)endMemory);
	if (g_navSys->boundPaths == 0) return 1;
	for (i = 0; i < g_navSys->numBoundPaths; i++) {
		FastMemCopy(&g_navSys->boundPaths[i], fileData, 4);
		fileData += 4;
	}
	return 0;
}

GAME_SECTION(navg_LoadPartitions) int navg_LoadPartitions(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	if (g_navSys->version < 2) {
		NAVG_STORE(navg_partition, partitionArray) = 0;
		g_navSys->numPartitions = 0;
		return 0;
	}
	FastMemCopy(&g_navSys->numPartitions, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_partition, partitionArray) = (navg_partition *)navg_AllocMemory(g_navSys->numPartitions << 2, &dataMem, (char *)endMemory);
	if (g_navSys->partitionArray == 0) return 1;
	for (i = 0; i < g_navSys->numPartitions; i++) {
		FastMemCopy(&g_navSys->partitionArray[i], fileData, 4);
		fileData += 4;
	}
	return 0;
}

GAME_SECTION(navg_LoadSectors) int navg_LoadSectors(char *fileData, char *&dataMem, void *endMemory)
{
	int i;
	if (g_navSys->version < 2) {
		NAVG_STORE(navg_sector, sectorArray) = (navg_sector *)navg_AllocMemory(0xc, &dataMem, (char *)endMemory);
		if (g_navSys->sectorArray == 0) return 1;
		NAVG_VSET(int, g_navSys->numSectors, 1);
		NAVG_VSET(short, g_navSys->sectorArray->firstCluster, 0);
		NAVG_VSET(short, g_navSys->sectorArray->numClusters, g_navSys->numClusters);
		NAVG_VSET(short, g_navSys->sectorArray->firstPartition, 0);
		NAVG_VSET(short, g_navSys->sectorArray->numPartitions, 0);
		g_navSys->sectorArray->flags = 0;
		return 0;
	}
	FastMemCopy(&g_navSys->numSectors, fileData, 4);
	fileData += 4;
	NAVG_STORE(navg_sector, sectorArray) = (navg_sector *)navg_AllocMemory(g_navSys->numSectors * 12, &dataMem, (char *)endMemory);
	if (g_navSys->sectorArray == 0) return 1;
	for (i = 0; i < g_navSys->numSectors; i++) {
		FastMemCopy(&g_navSys->sectorArray[i], fileData, 12);
		fileData += 12;
	}
	return 0;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", NAVG_LoadFile);

JUNK_ASM(func_0048D028,
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(NAVG_ResetNavigationVars) void NAVG_ResetNavigationVars(char *vars, int a, int b)
{
	NAVG_WpSetPos(vars + 0x10, a, b);
}

JUNK_ASM(func_0048D058,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", NAVG_FindClosestNode);

JUNK_ASM(func_0048D220,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(navg_FindBestIntraClusterPath) void navg_FindBestIntraClusterPath(unsigned short source, unsigned short destination, int traversalFlags, unsigned short &bestPath, unsigned short &bestEdge, int &shortestDist)
{
	navg_cluster *cl;
	navg_pathList *pl;
	navg_path *path;
	navg_path *end;
	bestPath = 0xffff;
	bestEdge = 0xffff;
	shortestDist = 0xffffff;
	navg_node *n = &((navg_node *)g_navSys->nodeArray)[source];
	cl = (navg_cluster *)(n->cluster * 12 + (int)g_navSys->clusterArray);
	pl = &((navg_pathList *)g_navSys->nodePaths2)[cl->firstPath + (source - cl->firstNode) * cl->numNodes + (destination - cl->firstNode)];
	path = &((navg_path *)g_navSys->pathArray2)[pl->firstPath];
	end = path + pl->numPaths;
	for (; path < end; path++) {
		if (path->dist < shortestDist && path->nextNode != 0xffff && (path->traversalFlags & traversalFlags) == path->traversalFlags) {
			bestPath = path->nextNode;
			bestEdge = path->nextEdge;
			shortestDist = path->dist;
		}
	}
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", navg_FindBestInterClusterPath);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", navg_FindBestInterSectorPathStep);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", navg_FindBestInterSectorPath);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", NAVG_UpdateNavigationWpEasy);

GAME_SECTION(NAVG_SetTargetWp) int NAVG_SetTargetWp(NavigationVars *navVars, vec4 &wp)
{
	navVars->targetLoc = wp;
	return 1;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", NAVG_UpdateMe);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", NAVG_UpdateNavigation);

JUNK_ASM(func_0048E650,
	"\tori $2, $0, 0xffff\n"
	"\tnop\n"
	"\tori $2, $0, 0xffff\n"
	"\tnop\n"
	"\tori $2, $0, 0xffff\n"
	"\tnop\n"
	"\tori $2, $0, 0xffff\n"
	"\tnop\n");

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", NAVG_NodeFindClosestNode);

GAME_SECTION(NAVG_NodeGetType) int NAVG_NodeGetType(unsigned short node)
{
	if (!g_navSys || g_navSys->numNodes < node) return -1;
	return g_navSys->nodeArray[node].type;
}

GAME_SECTION(NAVG_NodeGetTraversalFlags) int NAVG_NodeGetTraversalFlags(unsigned short node)
{
	if (!g_navSys || g_navSys->numNodes < node) return -1;
	return g_navSys->nodeArray[node].traversalFlags;
}

GAME_SECTION(NAVG_NodeGetCenter) void NAVG_NodeGetCenter(unsigned short node, vec4 &oPos)
{
	if (g_navSys && node <= g_navSys->numNodes) oPos = g_navSys->nodeArray[node].centroid;
}

JUNK_ASM(func_0048EAB0,
	"\tdaddu $2, $7, $0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

GAME_SECTION(NAVG_NodeGet3DSpline) int NAVG_NodeGet3DSpline(unsigned short node)
{
	navg_node *n;
	if (!g_navSys || g_navSys->numNodes < node) return -1;
	n = &g_navSys->nodeArray[node];
	if (n->type != 5) return -1;
	return n->infolink;
}

GAME_SECTION(NAVG_EdgeGetType) int NAVG_EdgeGetType(unsigned short edge)
{
	if (!g_navSys || g_navSys->numEdges < edge) return -1;
	return g_navSys->edgeArray[edge].type;
}

GAME_SECTION(NAVG_EdgeGetCliffSpline) int NAVG_EdgeGetCliffSpline(unsigned short edge)
{
	navg_edge *n;
	if (!g_navSys || g_navSys->numEdges < edge) return -1;
	if (g_navSys->edgeArray[edge].type != 0x100) return -1;
	return g_navSys->edgeArray[edge].infolink;
}

GAME_SECTION(NAVG_WpSet) void NAVG_WpSet(vec4 &wp, vec4 &iPos, unsigned short node)
{
	vec4 ret = iPos;
	((navgWaypoint *)&ret)->node = node;
	wp = ret;
}

GAME_SECTION(NAVG_WpSetPos) void NAVG_WpSetPos(vec4 &wp, vec4 &iPos)
{
	vec4 ret;
	unsigned short node;
	wp = iPos;
	node = NAVG_FindClosestNode(iPos, 0);
	ret = wp;
	((navgWaypoint *)&ret)->node = node;
	wp = ret;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/navsysglobal", NAVG_WpMovePos);

JUNK_ASM(func_0048EC58,
	"\tsq $2, 0x0($5)\n"
	"\tnop\n");

GAME_SECTION(NAVG_WpGetNode) unsigned short NAVG_WpGetNode(vec4 &wp)
{
	return vec4GetWi(wp);
}
