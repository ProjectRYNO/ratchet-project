#include "common.h"
#include "game_section.h"
#include "group_control.h"
#include "fastfunc.h"
#include "path.h"
#include "game_vu0.h"
#include "mathfunc_inline.h"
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
void FastMemSet(void *, int, int) __asm__("FastMemSet");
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
/* The same full-word read, free to move: GCC narrows a plain read to lhu, and a volatile one
   stays behind every store. */
inline int vec4GetWiFree(vec4 &v)
{
	int res;
	__asm__("lw %0, %1" : "=r"(res) : "m"(((navgWaypoint *)&v)->node));
	return res;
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




























int navg_TestInside(navg_node *node, vec4 &pos, vec4 &lpoint) __asm__("navg_TestInside");

void navg_FindBestInterSectorPathStep(navg_hnode source, navg_hnode destination, int traversalFlags, navg_hnode &bestPath, navg_hedge &bestEdge, int &shortestDist) __asm__("navg_FindBestInterSectorPathStep");
void navg_FindBestInterClusterPath(navg_hnode source, navg_hnode destination, int traversalFlags, navg_hnode &bestPath, navg_hedge &bestEdge, int &shortestDist) __asm__("navg_FindBestInterClusterPath");
void navg_FindBestInterSectorPath(navg_hnode source, navg_hnode destination, int traversalFlags, navg_hnode &bestPath, navg_hedge &bestEdge, int &shortestDist) __asm__("navg_FindBestInterSectorPath");
int NAVG_UpdateMe(NavigationVars *navVars, vec4 &myPos) __asm__("NAVG_UpdateMe");
int NAVG_UpdateNavigation(NavigationVars *navVars) __asm__("NAVG_UpdateNavigation");
typedef struct navgBest {
	/* 0x00 */ navg_hnode path;
	/* 0x02 */ navg_hedge edge;
	/* 0x04 */ int dist;
} navgBest_t;
typedef struct navgFlag {
	/* 0x00 */ u8 value;
} navgFlag_t;
static inline navgFlag_t navg_IsRepathing(void)
{
	navgFlag_t flag;
	flag.value = g_navSys->repathCurrentNode < g_navSys->numNodes || g_navSys->repathStackSize > 0;
	return flag;
}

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

static inline s128 navgSum2After(s128 v, s128 prev)
{
	s128 acc;
	VU0_OP("vadday.x ACC, %1, %1y" : "=j"(acc) : "j"(v), "j"(prev));
	return acc;
}
/* Not byte-exact yet: 21 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(navg_CollideLineSegmentSphereLocal) float navg_CollideLineSegmentSphereLocal(vec4 &start, vec4 &end)
{
	float a;
	float b;
	float c;
	float det;
	float fst;
	float fet;
	float oo2a;
	vec4 tmp;
	register s128 s __asm__("vf2") = start.v;
	register s128 one __asm__("vf3") = vecOneFree();
	register s128 d __asm__("vf1") = end.v;
	register s128 ss __asm__("vf5");
	VU0_OP("vmul.xyzw %0, %1, %1" : "=j"(ss) : "j"(s));
	VU0_OP("vsub.xyz %0, %0, %1" : "+j"(d) : "j"(s));
	register s128 dd __asm__("vf4") = vecSquareFree(d);
	s = vecProductFree(s, d);
	s128 acc = accSum2Free(dd);
	dd = accAddZSelfFree(dd, one, acc);
	VU0_OP("sqc2 %1, %0" : "=m"(tmp.v) : "j"(dd));
	a = vecXFloat(dd);
	acc = navgSum2After(s, dd);
	s = accAddZSelfFree(s, one, acc);
	VU0_OP("sqc2 %1, %0" : "=m"(tmp.v) : "j"(s));
	b = vecXFloat(s);
	b = b + b;
	acc = navgSum2After(ss, s);
	one = accAddZFree(one, ss, acc);
	VU0_OP("sqc2 %1, %0" : "=m"(tmp.v) : "j"(one));
	c = vecXFloat(one) - 1.0f;
	det = b * b - a * 4.0f * c;
	if (a <= 0.0f || det < 0.0f) return -1.0f;
	float sq = fastSqrt(det);
	oo2a = 0.5f / a;
	fst = (-b - sq) * oo2a;
	fet = (-b + sq) * oo2a;
	if (fst > 1.0f) return -1.0f;
	if (fst < 0.0f) {
		if (fet < 0.0f || fet > 1.0f) return -1.0f;
		return fet;
	}
	return fst;
}

JUNK_ASM(func_0048B1C0,
	"\taddiu $29, $29, 0x50\n"
	"\tnop\n");

GAME_SECTION(navg_CollideLineSegmentCylinderLocal) float navg_CollideLineSegmentCylinderLocal(vec4f &start, vec4f &end)
{
	float st = 0.0f;
	float et = 1.0f;
	float fst;
	float fet;
	float sl2;
	float el2;
	float com;
	float a;
	float b;
	float c;
	float det;
	float det2;
	float oo2a;

	if (start.z < end.z) {
		if (start.z > 1.0f || end.z < -1.0f) return -1.0f;
		float di = end.z - start.z;
		if (start.z < -1.0f) fst = (-1.0f - start.z) / di;
		else fst = 0.0f;
		if (end.z > 1.0f) fet = (1.0f - start.z) / di;
		else fet = 1.0f;
	} else {
		if (end.z > 1.0f || start.z < -1.0f) return -1.0f;
		float di = end.z - start.z;
		if (start.z > 1.0f) fst = (1.0f - start.z) / di;
		else fst = 0.0f;
		if (end.z < -1.0f) fet = (-1.0f - start.z) / di;
		else fet = 1.0f;
	}
	if (fst > st) st = fst;
	if (fet < et) et = fet;
	if (st > et) return -1.0f;
	sl2 = start.x * start.x + start.y * start.y;
	el2 = end.x * end.x + end.y * end.y;
	com = start.x * end.x + start.y * end.y;
	a = sl2 + el2 - 2.0f * com;
	b = 2.0f * (com - sl2);
	c = sl2 - 1.0f;
	det = b * b - 4.0f * a * c;
	if (det < 0.0f || a == 0.0f) return -1.0f;
	oo2a = 0.5f / a;
	det2 = fastSqrt(det);
	if (sl2 > 1.0f) fst = (-b - det2) * oo2a;
	else fst = 0.0f;
	if (el2 > 1.0f) fet = (-b + det2) * oo2a;
	else fet = 1.0f;
	if (fst > st) st = fst;
	if (fet < et) et = fet;
	if (st > et) return -1.0f;
	return st;
}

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
		s128 xy;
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
		s128 c = node->centroid.v;
		register s128 one __asm__("vf2");
		s128 d;
		s128 s;
		s128 acc;
		register long bits __asm__("$2");
		register int ib __asm__("$3");
		one = vecOneFree();
		d = vecLoad(pos.v);
		ib = floatBits(t);
		d = vecSub3Free(d, c);
		bits = ib;
		VU0_OP("qmtc2.ni %1, %0" : "=j"(s) : "r"(bits));
		d = vecScale3Free(d, s);
		d = vecSquareSelfFree(d);
		acc = accSum2Free(d);
		VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(d), "j"(acc));
		lenSq[0] = one;
		return vecLowFloat(one);
	}
}

extern Cuboid *Cuboids __asm__("Cuboids");
int FastPointInCuboid(Cuboid *pCuboid, vec4 &pos, vec4 *lpoint) __asm__("FastPointInCuboid");
int MB_IsPntInPath(vec4 pnt, int path, int error) __asm__("MB_IsPntInPath");

/* Not byte-exact yet: 42 instruction words differ from retail (register allocation, scheduling and branch layout only). */
GAME_SECTION(navg_TestInside) int navg_TestInside(navg_node *node, vec4 &pos, vec4 &lpoint)
{
	Cuboid *CuboidLists[4] = { 0, Cuboids, (Cuboid *)Spheres, (Cuboid *)Cylinders };
	int inside;
	if (node->type < 4) {
		inside = FastPointInCuboid(CuboidLists[node->type] + node->infolink, pos, &lpoint);
		if (node->type == 1) return inside; { s128 lp = lpoint.v; if (node->type == 2) { s128 lenSq[1]; s128 one = vecOneFree(); lp = vecSquareSelfFree(lp); VU0_OP("vadday.x ACC, %0, %0y" : : "j"(lp)); inside = 1; VU0_OP("vmaddz.x %0, %0, %1z" : "+j"(one) : "j"(lp)); lenSq[0] = one; if (!(vecLowFloat(one) < 1.0f)) inside = 0; return inside; } else { inside = 0; if (fabsf(vecZFloat(lp)) < 1.0f) { s128 lenSq[1]; lp = vecSquareSelfFree(lp); lp = vecSum2Free(lp); lenSq[0] = lp; if (vecLowFloat(lp) < 1.0f) inside = 1; } return inside; } }
	}
	return MB_IsPntInPath(pos, node->infolink, 0);
}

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

/* proto bootutil.h */
extern int CuboidCnt;
void *NAVG_LoadFile(void *fileMemory, void *systemMemory, void *endMemory) __asm__("NAVG_LoadFile");

static inline s128 nlfJoin(s128 xy, s128 zw)
{
	s128 r;
	__asm__("pcpyld %0, %z1, %z2" : "=r"(r) : "rJ"(zw), "rJ"(xy));
	return r;
}
#define NLF_XY_CONST(xWord, yWord) __extension__({ s128 pair_; int x_, y_; \
	__asm__("li %0, %3\n\tli %1, %4\n\tpextlw %2, %1, %0" : "=r"(x_), "=r"(y_), "=r"(pair_) : "i"(xWord), "i"(yWord)); \
	pair_; })
#define NLF_Z_CONST(zWord) __extension__({ s128 pair_; int z_; \
	__asm__("li %1, %2\n\tpextlw %0, $0, %1" : "=r"(pair_), "=r"(z_) : "i"(zWord)); \
	pair_; })
#define NLF_CONST_X(word) __extension__({ s128 x_; __asm__("li %0, %1" : "=r"(x_) : "i"(word)); x_; })
static inline s128 nlfAddXyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 nlfScaleXyz(s128 v, s128 scale)
{
	__asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(scale));
	return v;
}
static inline s128 nlfFloatX(float value)
{
	s128 x;
	__asm__("move %0, %1" : "=r"(x) : "r"(value));
	return x;
}
static inline void nlfAddTo(s128 *sum, s128 *v)
{
	*sum = nlfAddXyz(*sum, *v);
}
/* the mean of a path's points */
static inline s128 nlfMiddle(Path *path)
{
	s128 sum = nlfJoin(NLF_XY_CONST(0, 0), NLF_Z_CONST(0));
	int i;

	for (i = 0; i < path->nNodes; i++) {
		nlfAddTo(&sum, &path->nodes[i].v);
	}
	return nlfScaleXyz(sum, nlfFloatX(1.0f / i));
}
/* whether a and b differ by more than the tolerance in x, y or z; the MAC flags are read five vnops after vsubx */
static inline int nlfMoved(s128 a, s128 b, s128 tolerance)
{
	int flags;
	int state;
	s128 gap;

	__asm__("vsub.xyz %0, %1, %2" : "=j"(gap) : "j"(a), "j"(b));
	__asm__("vabs.xyz %0, %0" : "+j"(gap));
	__asm__("vsubx.xyz $vf0, %1, %2x\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop" : "=h"(state) : "j"(gap), "j"(tolerance));
	__asm__("cfc2.ni %0, $vi17" : "=r"(flags) : "h"(state));
	flags |= flags >> 4;
	return (flags & 0xe) != 0xe;
}
/* whether two points differ by more than 0.01 on an axis */
static inline int nlfApart(s128 a, s128 b)
{
	return nlfMoved(a, b, NLF_CONST_X(0x3c23d70a));
}
static inline int nlfFindCuboid(navg_node *node)
{
	int k;

	for (k = 0; k < CuboidCnt; k++) {
		if (!nlfApart(Cuboids[k].pos.v, node->centroid.v)) {
			node->infolink = k;
			return k;
		}
	}
	return k;
}
static inline int nlfFindSphere(navg_node *node)
{
	int k;

	for (k = 0; k < SphereCnt; k++) {
		if (!nlfApart(Spheres[k].pos.v, node->centroid.v)) {
			node->infolink = k;
			return k;
		}
	}
	return k;
}
static inline int nlfFindCylinder(navg_node *node)
{
	int k;

	for (k = 0; k < CylinderCnt; k++) {
		if (!nlfApart(Cylinders[k].pos.v, node->centroid.v)) {
			node->infolink = k;
			return k;
		}
	}
	return k;
}
static inline int nlfFindPath(navg_node *node)
{
	int k;

	for (k = 0; k < PathCnt; k++) {
		if (!nlfApart(nlfMiddle(Paths[k]), node->centroid.v)) {
			node->infolink = k;
			return k;
		}
	}
	return k;
}
/* reads the parts of the graph behind the cursor; not 0 when the memory does not suffice */
static inline int nlfLoad(char *data, char **cursor, char *limit)
{
	int *head = (int *)data;
	int failed;

	g_navSys = (navg_system *)navg_AllocMemory(sizeof(navg_system), cursor, limit);
	if (g_navSys != 0) {
		FastMemSet(g_navSys, 0, sizeof(navg_system));
		g_navSys->version = head[0];
		failed = navg_LoadClusters(data + head[4], *cursor, limit);
		failed |= navg_LoadNodes(data + head[5], *cursor, limit);
		failed |= navg_LoadNeighbors(data + head[6], *cursor, limit);
		failed |= navg_LoadEdges(data + head[7], *cursor, limit);
		failed |= navg_LoadClusterPaths(data + head[8], *cursor, limit);
		failed |= navg_LoadPaths(data + head[9], *cursor, limit);
		failed |= navg_LoadClusterPathLists(data + head[10], *cursor, limit);
		failed |= navg_LoadPathLists(data + head[11], *cursor, limit);
		failed |= navg_LoadCuboids(data + head[12], *cursor, limit);
		failed |= navg_LoadSpheres(data + head[13], *cursor, limit);
		failed |= navg_LoadCylinders(data + head[14], *cursor, limit);
		failed |= navg_LoadBoundPaths(data + head[15], *cursor, limit);
		failed |= navg_LoadPartitions(data + head[17], *cursor, limit);
		failed |= navg_LoadSectors(data + head[18], *cursor, limit);
	} else {
		failed = 1;
	}
	return failed;
}
#define NLF_STALL(code) { \
	int step; \
	int n; \
	\
	wait = 4; \
	for (step = code; step > 0; step--) { \
		for (wait = 0; wait < 70000000; wait++) { \
		} \
		if (step == (code + 1) / 2) { \
			for (wait = 0; wait < 70000000; wait++) { \
			} \
		} \
		for (n = 10; n > step; n--) { \
		} \
	} \
	}
/* NLF_STALL counts to 70 million once for each number from code to 1, twice at the middle one */

GAME_SECTION(NAVG_LoadFile) void *NAVG_LoadFile(void *fileMemory, void *systemMemory, void *endMemory)
{
	char *curMemPtr = (char *)systemMemory + (-((int)systemMemory & 0xf) & 0xf);
	volatile int wait;
	navg_node *n;
	int i;
	int k;
	int invalidFile;
	int stillInvalid;

	if (nlfLoad((char *)fileMemory, &curMemPtr, (char *)endMemory)) {
		NLF_STALL(4);
		g_navSys = 0;
		return systemMemory;
	}
	invalidFile = 0;
	for (i = 0, n = g_navSys->nodeArray; i < g_navSys->numNodes && !invalidFile; i++, n++) {
		switch (n->type) {
		case 1:
			k = g_navSys->cuboids[n->infolink];
			if (k > CuboidCnt || nlfApart(Cuboids[k].pos.v, n->centroid.v)) {
				invalidFile = 1;
			} else {
				n->infolink = k;
			}
			break;
		case 2:
			k = g_navSys->spheres[n->infolink];
			if (k > SphereCnt || nlfApart(Spheres[k].pos.v, n->centroid.v)) {
				invalidFile = 1;
			} else {
				n->infolink = k;
			}
			break;
		case 3:
			k = g_navSys->cylinders[n->infolink];
			if (k > CylinderCnt || nlfApart(Cylinders[k].pos.v, n->centroid.v)) {
				invalidFile = 1;
			} else {
				n->infolink = k;
			}
			break;
		case 4:
		case 5: {
			int path = g_navSys->boundPaths[n->infolink];

			if (path > PathCnt) {
				invalidFile = 1;
			} else if (nlfApart(nlfMiddle(Paths[path]), n->centroid.v)) {
				invalidFile = 1;
			}
			if (!invalidFile) {
				n->infolink = g_navSys->boundPaths[n->infolink];
			}
			break;
		}
		}
	}
	stillInvalid = 0;
	if (invalidFile) {
		navg_node *lost;
		int j;
		int found;

		for (j = 0, lost = g_navSys->nodeArray; j < g_navSys->numNodes && !stillInvalid; j++, lost++) {
			switch (lost->type) {
			case 1:
				found = nlfFindCuboid(lost);
				if (found >= CuboidCnt) {
					stillInvalid = 1;
				}
				break;
			case 2:
				found = nlfFindSphere(lost);
				if (found >= SphereCnt) {
					stillInvalid = 1;
				}
				break;
			case 3:
				found = nlfFindCylinder(lost);
				if (found >= CylinderCnt) {
					stillInvalid = 1;
				}
				break;
			case 4:
			case 5:
				found = nlfFindPath(lost);
				if (found >= PathCnt) {
					stillInvalid = 1;
				}
				break;
			}
		}
	}
	if (stillInvalid) {
		NLF_STALL(9);
		g_navSys = 0;
		return systemMemory;
	}
	/* an int store at the address as a number: it may alias g_navSys, so retail loads the pointer again */
	*(int *)((int)g_navSys + 0x3058) = g_navSys->numNodes;
	g_navSys->isLive = 1;
	return curMemPtr;
}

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

GAME_SECTION(NAVG_FindClosestNode) unsigned short NAVG_FindClosestNode(vec4 &pos, float *dist)
{
	int nearestNode;
	float nearestSubDist2;
	float nearestDist2;
	navg_node *n;
	navg_node *end;
	vec4 lpoint;
	int i;
	if (!g_navSys) return 0xffff;
	nearestNode = 0xffff;
	n = g_navSys->nodeArray;
	i = 0;
	end = n + g_navSys->numNodes;
	nearestDist2 = 1000000.0f;
	nearestSubDist2 = nearestDist2;
	for (; n < end; n++, i++) {
		if (!(*(unsigned char *)&n->flags & 1)) continue;
		if (n->type == 5) continue;
		if (navg_TestInside(n, pos, lpoint)) {
			s128 res[1];
			s128 c = n->centroid.v;
			register s128 one __asm__("vf3");
			register s128 d __asm__("vf1");
			register s128 sq __asm__("vf2");
			s128 acc;
			one = vecOne();
			d = pos.v;
			d = vecSub3Free(d, c);
			sq = vecSquareNew(d);
			acc = accSum2Free(sq);
			VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(d) : "j"(one), "j"(sq), "j"(acc));
			res[0] = d;
			if (vecLowFloat(d) < nearestSubDist2) {
				nearestNode = i;
				nearestDist2 = 0.0f;
				{
					s128 t;
					t = vecToGpr(d);
					nearestSubDist2 = vecLowFloat(t);
				}
			}
		} else if (0.0f < nearestDist2) {
			float dist2 = navg_NodeGetDistSqr(n, pos, lpoint);
			if (dist2 < nearestDist2) {
				nearestDist2 = dist2;
				nearestNode = i;
			}
		}
	}
	if (dist) {
		if (0.0f < nearestDist2) *dist = fastSqrt(nearestDist2);
		else *dist = 0.0f;
	}
	return nearestNode;
}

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

/* Paths from node from to node to inside cluster cl. */
static inline navg_pathList *navgIntraPaths(navg_cluster *cl, int from, int to)
{
	return &((navg_pathList *)g_navSys->nodePaths2)[cl->firstPath + (from - cl->firstNode) * cl->numNodes + (to - cl->firstNode)];
}

/* Best first step from source to destination in another cluster: each cluster path is extended by the intra-cluster
   paths needed at either end, keeping the shortest whose combined traversal flags are allowed. */
/* Not byte-exact yet: 24 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(navg_FindBestInterClusterPath) void navg_FindBestInterClusterPath(navg_hnode source, navg_hnode destination, int traversalFlags, navg_hnode &bestPath, navg_hedge &bestEdge, int &shortestDist)
{
	navg_node *srcNode;
	navg_node *dstNode;
	navg_clusterPathList *cpl;
	navg_clusterPath *cp;
	navg_clusterPath *cpEnd;

	bestPath = 0xffff;
	bestEdge = 0xffff;
	shortestDist = 0xffffff;
	srcNode = &((navg_node *)g_navSys->nodeArray)[source];
	dstNode = &((navg_node *)g_navSys->nodeArray)[destination];
	cpl = &((navg_clusterPathList *)g_navSys->clusterPaths)[srcNode->cluster * g_navSys->numClusters + dstNode->cluster];
	cp = &((navg_clusterPath *)g_navSys->clusterPathArray)[cpl->firstPath];
	cpEnd = cp + cpl->numPaths;
	for (; cp < cpEnd; cp++) {
		if (cp->nextNode == 0xffff)
			continue;
		if (source == cp->exitNode) {
			if (destination == cp->entryNode) {
				int d = cp->dist;
				if (d > 0xffff)
					d = 0xffff;
				if (d < shortestDist && (cp->traversalFlags & traversalFlags) == cp->traversalFlags) {
					bestPath = cp->nextNode;
					bestEdge = cp->nextEdge;
					shortestDist = d;
				}
			} else {
				navg_pathList *pl = navgIntraPaths((navg_cluster *)(dstNode->cluster * 12 + (int)g_navSys->clusterArray), cp->entryNode, destination);
				navg_path *p = &((navg_path *)g_navSys->pathArray2)[pl->firstPath];
				navg_path *pEnd = p + pl->numPaths;
				for (; p < pEnd; p++) {
					int d;
					int fl;
					if (p->nextNode == 0xffff)
						continue;
					d = cp->dist + p->dist;
					if (d > 0xffff)
						d = 0xffff;
					fl = cp->traversalFlags | p->traversalFlags;
					if (d < shortestDist && (fl & traversalFlags) == fl) {
						bestPath = cp->nextNode;
						bestEdge = cp->nextEdge;
						shortestDist = d;
					}
				}
			}
		} else {
			navg_pathList *pl = navgIntraPaths((navg_cluster *)(srcNode->cluster * 12 + (int)g_navSys->clusterArray), source, cp->exitNode);
			navg_path *p1 = &((navg_path *)g_navSys->pathArray2)[pl->firstPath];
			navg_path *p1End = p1 + pl->numPaths;
			for (; p1 < p1End; p1++) {
				if (p1->nextNode == 0xffff)
					continue;
				if (destination == cp->entryNode) {
					int d = p1->dist + cp->dist;
					int fl;
					if (d > 0xffff)
						d = 0xffff;
					fl = p1->traversalFlags | cp->traversalFlags;
					if (d < shortestDist && (fl & traversalFlags) == fl) {
						bestPath = p1->nextNode;
						bestEdge = p1->nextEdge;
						shortestDist = d;
					}
				} else {
					navg_pathList *pl2 = navgIntraPaths((navg_cluster *)(dstNode->cluster * 12 + (int)g_navSys->clusterArray), cp->entryNode, destination);
					navg_path *p2 = &((navg_path *)g_navSys->pathArray2)[pl2->firstPath];
					navg_path *p2End = p2 + pl2->numPaths;
					for (; p2 < p2End; p2++) {
						int d;
						int fl;
						if (p2->nextNode == 0xffff)
							continue;
						d = p1->dist + cp->dist + p2->dist;
						if (d > 0xffff)
							d = 0xffff;
						fl = p1->traversalFlags | cp->traversalFlags | p2->traversalFlags;
						if (d < shortestDist && (fl & traversalFlags) == fl) {
							bestPath = p1->nextNode;
							bestEdge = p1->nextEdge;
							shortestDist = d;
						}
					}
				}
			}
		}
	}
}

GAME_SECTION(navg_FindBestInterSectorPathStep) void navg_FindBestInterSectorPathStep(navg_hnode source, navg_hnode destination, int traversalFlags, navg_hnode &bestPath, navg_hedge &bestEdge, int &shortestDist)
{
	bestPath = 0xffff;
	bestEdge = 0xffff;
	shortestDist = 0xffffff;
	navg_node *sNode = &g_navSys->nodeArray[source];
	navg_node *dNode = &g_navSys->nodeArray[destination];
	navg_cluster *sClus = &g_navSys->clusterArray[sNode->cluster];
	navg_cluster *dClus = &g_navSys->clusterArray[dNode->cluster];
	navg_sector *s = &g_navSys->sectorArray[sClus->sector];
	if (s->flags & 0x1000) return;
	*(unsigned short *)&s->flags |= 0x1000; /* scalar access: retail reloads g_navSys after this store */
	if (source == destination) {
		bestPath = source;
		bestEdge = 0;
		shortestDist = 0;
	} else if (sClus->sector == dClus->sector) {
		navg_hnode testNode;
		navg_hedge testEdge;
		int testDist;
		if (sNode->cluster == dNode->cluster) {
			navg_FindBestIntraClusterPath(source, destination, traversalFlags, testNode, testEdge, testDist);
		} else {
			navg_FindBestInterClusterPath(source, destination, traversalFlags, testNode, testEdge, testDist);
		}
		if (testNode != 0xffff && testDist < shortestDist) {
			bestPath = testNode;
			bestEdge = testEdge;
			shortestDist = testDist;
		}
	} else {
		navg_hnode testNode;
		navg_hedge testEdge;
		navg_hnode testNode2;
		navg_hedge testEdge2;
		int testDist;
		int testDist2;
		navg_partition *p = &g_navSys->partitionArray[s->firstPartition];
		navg_partition *pend = p + s->numPartitions;
		for (; p != pend; p++) {
			navg_FindBestInterSectorPathStep(p->nodeB, destination, traversalFlags, testNode, testEdge, testDist);
			if (testNode == 0xffff) continue;
			navg_node *n2 = &g_navSys->nodeArray[p->nodeA];
			if (source == p->nodeA) {
				navg_neighbor *nbor = &g_navSys->neighborArray[n2->firstNeighbor];
				navg_neighbor *end = nbor + n2->numNeighbors;
				for (; nbor != end; nbor++) {
					if (nbor->node == p->nodeB) {
						testNode2 = nbor->node;
						navg_hedge *pEdge = &nbor->edge;
						testEdge2 = *pEdge;
						unsigned short *pDist = &nbor->dist;
						testDist2 = *pDist;
						break;
					}
				}
				if (nbor == end) testNode2 = 0xffff;
			} else if (sNode->cluster == n2->cluster) {
				navg_FindBestIntraClusterPath(source, p->nodeA, traversalFlags, testNode2, testEdge2, testDist2);
			} else {
				navg_FindBestInterClusterPath(source, p->nodeA, traversalFlags, testNode2, testEdge2, testDist2);
			}
			if (testNode2 != 0xffff) {
				int d = testDist + testDist2;
				if (d > 0xffff) d = 0xffff;
				if (d < shortestDist) {
					bestPath = testNode2;
					bestEdge = testEdge2;
					shortestDist = d;
				}
			}
		}
	}
	s->flags &= 0xefff;
}

GAME_SECTION(navg_FindBestInterSectorPath) void navg_FindBestInterSectorPath(navg_hnode source, navg_hnode destination, int traversalFlags, navg_hnode &bestPath, navg_hedge &bestEdge, int &shortestDist)
{
	navg_hnode testNode;
	navg_hedge testEdge;
	navg_hnode testNode2;
	navg_hedge testEdge2;
	int testDist;
	int testDist2;

	bestPath = 0xffff;
	bestEdge = 0xffff;
	shortestDist = 0xffffff;
	navg_node *sNode = &g_navSys->nodeArray[source];
	navg_cluster *sClus = &g_navSys->clusterArray[sNode->cluster];
	navg_sector *s = &g_navSys->sectorArray[sClus->sector];
	*(unsigned short *)&s->flags |= 0x1000; /* scalar access: retail reloads g_navSys after this store */
	navg_partition *p = &g_navSys->partitionArray[s->firstPartition];
	navg_partition *pend = p + s->numPartitions;
	for (; p != pend; p++) {
		navg_FindBestInterSectorPathStep(p->nodeB, destination, traversalFlags, testNode, testEdge, testDist);
		if (testNode == 0xffff) continue;
		navg_node *n2 = &g_navSys->nodeArray[p->nodeA];
		if (source == p->nodeA) {
			navg_neighbor *nbor = &g_navSys->neighborArray[n2->firstNeighbor];
			navg_neighbor *end = nbor + n2->numNeighbors;
			for (; nbor != end; nbor++) {
				if (nbor->node == p->nodeB) {
					testNode2 = nbor->node;
					navg_hedge *pEdge = &nbor->edge;
					testEdge2 = *pEdge;
					unsigned short *pDist = &nbor->dist;
					testDist2 = *pDist;
					break;
				}
			}
			if (nbor == end) testNode2 = 0xffff;
		} else if (sNode->cluster == n2->cluster) {
			navg_FindBestIntraClusterPath(source, p->nodeA, traversalFlags, testNode2, testEdge2, testDist2);
		} else {
			navg_FindBestInterClusterPath(source, p->nodeA, traversalFlags, testNode2, testEdge2, testDist2);
		}
		if (testNode2 != 0xffff) {
			int d = testDist + testDist2;
			if (d > 0xffff) d = 0xffff;
			if (d < shortestDist) {
				bestPath = testNode2;
				bestEdge = testEdge2;
				shortestDist = d;
			}
		}
	}
	s->flags &= 0xefff;
}

int NAVG_UpdateNavigationWpEasy(NavigationVars *navVars, vec4 &myPos, vec4 &targetWp) __asm__("NAVG_UpdateNavigationWpEasy");
GAME_SECTION(NAVG_UpdateNavigationWpEasy) int NAVG_UpdateNavigationWpEasy(NavigationVars *navVars, vec4 &myPos, vec4 &targetWp)
{
	navg_hnode targetNode;
	navg_hnode curNode;

	NAVG_UpdateMe(navVars, myPos);
	NAVG_SetTargetWp(navVars, targetWp);
	if (g_navSys == 0) {
		navVars->edge = navVars->nextNode = 0xffff;
		navVars->waypointPos = navVars->targetLoc;
		return 0;
	}
	targetNode = NAVG_WpGetNode(navVars->targetLoc);
	curNode = NAVG_WpGetNode(navVars->location);
	if (navg_IsRepathing().value) {
		if (navVars->nextNode == 0xffff) {
			navVars->nextNode = curNode;
			navVars->edge = 0;
		}
	} else if (curNode != targetNode) {
		navgBest_t best;
		best.path = 0xffff;
		best.edge = 0xffff;
		best.dist = 0x7fffffff;
		navg_node *myNode = &g_navSys->nodeArray[curNode];
		navg_node *tNode = &g_navSys->nodeArray[targetNode];
		if (myNode->cluster == tNode->cluster) {
			navg_FindBestIntraClusterPath(curNode, targetNode, navVars->traversalFlags, best.path, best.edge, best.dist);
		} else {
			navg_cluster *sClus = &g_navSys->clusterArray[myNode->cluster];
			navg_cluster *dClus = &g_navSys->clusterArray[tNode->cluster];
			if (sClus->sector == dClus->sector) {
				navg_FindBestInterClusterPath(curNode, targetNode, navVars->traversalFlags, best.path, best.edge, best.dist);
			} else {
				navg_FindBestInterSectorPath(curNode, targetNode, navVars->traversalFlags, best.path, best.edge, best.dist);
			}
		}
		if (best.path == 0xffff) {
			navVars->waypointPos = myPos;
			navVars->nextNode = navVars->edge = 0xffff;
			return 2;
		}
		navVars->nextNode = best.path;
		navVars->edge = best.edge;
	} else {
		navVars->nextNode = targetNode;
		navVars->edge = 0;
	}
	return NAVG_UpdateNavigation(navVars);
}

GAME_SECTION(NAVG_SetTargetWp) int NAVG_SetTargetWp(NavigationVars *navVars, vec4 &wp)
{
	navVars->targetLoc = wp;
	return 1;
}

/* |a - b|^2 over xyz. */
static inline float navgUmDist2(s128 a, s128 b, s128 one)
{
	s128 d = vecSub3(a, b);
	s128 sq;
	VU0_OP("vmul.xyzw %0, %1, %1\n\tvadday.x ACC, %0, %0y\n\tvmaddz.x %0, %2, %0z" : "=&j"(sq) : "j"(d), "j"(one));
	return vecXFloat(sq);
}

/* Moves navVars' waypoint along as myPos advances: point by point along a 3D spline node's path, or
   otherwise onto whichever of the current and next nodes myPos is closer to. */
/* Not byte-exact yet: 293 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(NAVG_UpdateMe) int NAVG_UpdateMe(NavigationVars *navVars, vec4 &myPos)
{
	unsigned short curNode;
	vec4 &wp = navVars->location;

	if (g_navSys == 0) {
		navVars->waypointPos = myPos;
		return 1;
	}
	if (NAVG_NodeGetType(navVars->nextNode) == 5 && navVars->pathCurIndex < 0) {
		Path *p = Paths[NAVG_NodeGet3DSpline(navVars->nextNode)];
		s128 one = vecOneFree();
		s128 pos = myPos.v;
		if (navgUmDist2(pos, p->nodes[0].v, one) < navgUmDist2(pos, p->nodes[p->nNodes - 1].v, one))
			navVars->pathCurIndex = 0;
		else
			navVars->pathCurIndex = p->nNodes - 1;
		curNode = navVars->nextNode;
	} else {
		curNode = NAVG_WpGetNode(wp);
	}
	if (navVars->pathCurIndex >= 0) {
		Path *p;
		s128 one;
		int cur;
		if (NAVG_NodeGet3DSpline(curNode) < 0)
			goto reset;
		one = vecOneFree();
		p = Paths[NAVG_NodeGet3DSpline(curNode)];
		NAVG_WpSet(wp, myPos, curNode);
		if (curNode != navVars->nextNode) {
			vec4 center;
			short oldDest = navVars->pathDestIndex;
			NAVG_NodeGetCenter(navVars->nextNode, center);
			if (navgUmDist2(center.v, p->nodes[p->nNodes - 1].v, one) < navgUmDist2(center.v, p->nodes[0].v, one))
				navVars->pathDestIndex = p->nNodes - 1;
			else
				navVars->pathDestIndex = 0;
			if (oldDest >= 0 && oldDest != navVars->pathDestIndex) {
				if (navVars->pathDestIndex < navVars->pathCurIndex) {
					navVars->pathCurIndex--;
				} else if (navVars->pathCurIndex < navVars->pathDestIndex) {
					navVars->pathCurIndex++;
				} else {
					navVars->pathCurIndex = -1;
					navVars->pathDestIndex = -1;
					NAVG_WpSet(wp, myPos, navVars->nextNode);
				}
			}
		}
		cur = navVars->pathCurIndex;
		if (navgUmDist2(p->nodes[cur].v, myPos.v, one) < navVars->toleranceSqr) {
			if (navVars->pathDestIndex < cur)
				navVars->pathCurIndex--;
			else if (cur < navVars->pathDestIndex)
				navVars->pathCurIndex++;
			else
				goto reset;
		}
		return 1;
	reset:
		navVars->pathCurIndex = -1;
		navVars->pathDestIndex = -1;
		NAVG_WpSet(wp, myPos, navVars->nextNode);
		return 1;
	}
	if (curNode == 0xffff || navVars->nextNode == 0xffff || navVars->edge == 0xffff) {
		NAVG_WpMovePos(wp, myPos);
		return 1;
	}
	{
		navg_node *node = &g_navSys->nodeArray[curNode];
		navg_node *next = &g_navSys->nodeArray[navVars->nextNode];
		vec4 lpoint;
		float dist2;
		int inside;
		if (!(next->flags & g_navSys->edgeArray[navVars->edge].flags & node->flags & 1)) {
			NAVG_WpMovePos(wp, myPos);
			return 1;
		}
		inside = navg_TestInside(node, myPos, lpoint);
		if (inside)
			dist2 = navgUmDist2(myPos.v, node->centroid.v, vecOneFree());
		else
			dist2 = navg_NodeGetDistSqr(node, myPos, lpoint);
		if (navg_TestInside(next, myPos, lpoint)) {
			if (!inside || navgUmDist2(myPos.v, next->centroid.v, vecOneFree()) < dist2)
				curNode = navVars->nextNode;
		} else if (!inside && navg_NodeGetDistSqr(next, myPos, lpoint) < dist2) {
			curNode = navVars->nextNode;
		}
		NAVG_WpSet(wp, myPos, curNode);
	}
	return 1;
}

GAME_SECTION(NAVG_UpdateNavigation) int NAVG_UpdateNavigation(NavigationVars *navVars)
{
	navg_hnode myNode;
	navg_hnode targetNode;
	s128 tmp[3];
	vec4 center;
	vec4 unit;
	navg_node *n;
	navg_neighbor *nbor;
	int i;
	float t;
	vec4 *pUnit;

	if (!g_navSys) {
		navVars->waypointPos = navVars->targetLoc;
		return 0;
	}
	myNode = NAVG_WpGetNode(navVars->location);
	targetNode = NAVG_WpGetNode(navVars->targetLoc);
	navVars->command = 0;
	if (NAVG_NodeGetTraversalFlags(myNode) & 1) navVars->command = 2;
	if (navVars->pathCurIndex != -1) {
		Path *p = Paths[NAVG_NodeGet3DSpline(myNode)];
		navVars->waypointPos = p->nodes[navVars->pathCurIndex];
	} else if (myNode == targetNode) {
		navVars->waypointPos = navVars->targetLoc;
	} else if (navVars->nextNode == targetNode) {
		navVars->waypointPos = navVars->targetLoc;
	} else {
		NAVG_NodeGetCenter(navVars->nextNode, center);
		navVars->waypointPos = center;
	}
	if (NAVG_EdgeGetType(navVars->edge) == 0x100) {
		n = &g_navSys->nodeArray[myNode];
		nbor = &g_navSys->neighborArray[n->firstNeighbor];
		for (i = 0; i < n->numNeighbors; i++, nbor++) {
			if (nbor->node != navVars->nextNode) continue;
			if (nbor->edge != navVars->edge) continue;
			if (nbor->traversalFlags & 0x100) {
				navVars->command = 4;
				goto done;
			}
			if (!(nbor->traversalFlags & 0x200)) return 0;
			{
				/* Named arguments: calling directly lets the loop pass hoist the float and int constants. */
				vec4 a = navVars->location;
				vec4 b = navVars->waypointPos;
				int path = NAVG_EdgeGetCliffSpline(navVars->edge);
				t = navg_CollideLineSegmentPath(a, b, path, 0);
			}
			if (!(t >= 0.0f)) return 0;
			{
				s128 l0 = navVars->location.v;
				register s128 loc __asm__("vf4") = l0;
				register s128 ones __asm__("vf5");
				register s128 dif __asm__("vf3");
				s128 prod;
				register s128 sum __asm__("vf1");
				s128 d2;
				s128 acc; /* stands for ACC, so the operation can stay non-volatile */
				float dist2;
				ones = vecOne();
				s128 w0 = navVars->waypointPos.v;
				dif = w0;
				dif = vecSub3Free(dif, loc);
				prod = vecSquareFree(dif);
				acc = accSum2Free(prod);
				VU0_OP("vmaddz.x %0, %2, %3z" : "=j"(sum) : "j"(acc), "j"(ones), "j"(prod));
				float tSqr = t * t;
				float jumpSqr = navVars->jumpDistance * navVars->jumpDistance;
				d2 = sum;
				dist2 = vecLowFloatOrdered(d2);
				tmp[0] = sum;
				if (!(tSqr * dist2 < jumpSqr)) break;
				{
					s128 ts;
					register s128 pos __asm__("vf1");
					register s128 prod2 __asm__("vf2");
					register s128 sum2 __asm__("vf2");
					s64 len;
					s128 acc2; /* ACC */
					register int one __asm__("$3");
					{
						register int bits __asm__("$3") = floatBits(t);
						register long c __asm__("$2") = bits;
						VU0_ASM("qmtc2.ni %1, %0" : "=j"(ts) : "r"(c));
						one = 1;
					}
					dif = vecScale3Free(dif, ts);
					navVars->command = one;
					prod2 = vecSquareNew(dif);
					acc2 = accSum2Free(prod2);
					pos = dif;
					VU0_OP("vadd.xyz %0, %0, %1" : "+j"(pos) : "j"(loc));
					VU0_OP("vmaddz.x %0, %2, %3z" : "=j"(sum2) : "j"(acc2), "j"(ones), "j"(prod2));
					navVars->waypointPos.v = pos;
					len = vecBits(sum2);
					pUnit = &unit;
					unit.v = dif;
					qInvSqrt(sum2);
					tmp[1] = sum2;
					if (len) {
						s128 u;
						qWait();
						u = pUnit->v;
						u = qScale3Free(u);
						pUnit->v = u;
					} else {
						s128 zero;
						zero = vecZero3Free();
						tmp[2] = zero;
						unit.v = zero;
					}
				}
				{
					s128 w1 = navVars->waypointPos.v;
					s128 u1 = unit.v;
					s128 w = w1;
					register s128 u __asm__("vf3") = u1;
					u = vecAdd3Free(u, w);
					navVars->waypointPos.v = u;
				}
			}
			break;
		}
	}
done:
	return 0;
}

JUNK_ASM(func_0048E650,
	"\tori $2, $0, 0xffff\n"
	"\tnop\n"
	"\tori $2, $0, 0xffff\n"
	"\tnop\n"
	"\tori $2, $0, 0xffff\n"
	"\tnop\n"
	"\tori $2, $0, 0xffff\n"
	"\tnop\n");

/* Not byte-exact yet: 175 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(NAVG_NodeFindClosestNode) unsigned short NAVG_NodeFindClosestNode(unsigned short node, vec4 &pos, float *dist)
{
	navg_node *n;
	navg_node *n0;
	unsigned short nearestNode;
	float nearestSubDist2;
	float nearestDist2;
	navg_neighbor *nbor;
	navg_neighbor *end;
	navg_hedge edge;
	unsigned short nodeIndex;
	vec4 lpoint;
	navg_system *sys = g_navSys;
	if (!sys || node == 0xffff) return 0xffff;
	n0 = &sys->nodeArray[node];
	nbor = &sys->neighborArray[n0->firstNeighbor];
	end = nbor + n0->numNeighbors;
	nbor--;
	nearestDist2 = 1000000.0f;
	nearestSubDist2 = nearestDist2;
	nearestNode = 0xffff;
	nodeIndex = node;
	n = n0;
	edge = 0;
	while (nbor < end) {
		navg_neighbor *next = nbor + 1;
		if (!(*(unsigned char *)&n->flags & 1)) goto next;
		if (edge && !(*(unsigned char *)&sys->edgeArray[edge].flags & 1)) goto next;
		if (n->type == 5) {
			navg_neighbor *nbor2;
			navg_neighbor *end2;
			if (n == n0) goto next;
			nbor2 = &sys->neighborArray[n->firstNeighbor];
			end2 = nbor2 + n->numNeighbors;
			for (; nbor2 < end2; nbor2++, sys = g_navSys) {
				navg_node *n3;
				if (nbor2->edge && !(*(unsigned char *)&sys->edgeArray[nbor2->edge].flags & 1)) continue;
				n3 = &g_navSys->nodeArray[nbor->node];
				if (n3->type == 5) continue;
				if (navg_TestInside(n3, pos, lpoint)) {
					s128 res[1];
					s128 c = n->centroid.v;
					register s128 one __asm__("vf3");
					register s128 d __asm__("vf1");
					register s128 sq __asm__("vf2");
					s128 acc;
					one = vecOne();
					d = pos.v;
					d = vecSub3Free(d, c);
					sq = vecSquareNew(d);
					acc = accSum2Free(sq);
					VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(d) : "j"(one), "j"(sq), "j"(acc));
					res[0] = d;
					if (vecLowFloat(d) < nearestSubDist2) {
						nearestNode = nbor2->node;
						{
							s128 t;
							t = vecToGpr(d);
							nearestSubDist2 = vecLowFloat(t);
						}
						nearestDist2 = 0.0f;
					}
				} else if (0.0f < nearestDist2) {
					float dist2 = navg_NodeGetDistSqr(n3, pos, lpoint);
					if (dist2 < nearestDist2) {
						nearestNode = nbor2->node;
						nearestDist2 = dist2;
					}
				}
			}
		} else if (navg_TestInside(n, pos, lpoint)) {
			s128 res[1];
			s128 c = n->centroid.v;
			register s128 one __asm__("vf3");
			register s128 d __asm__("vf1");
			register s128 sq __asm__("vf2");
			s128 acc;
			one = vecOne();
			d = pos.v;
			d = vecSub3Free(d, c);
			sq = vecSquareNew(d);
			acc = accSum2Free(sq);
			VU0_OP("vmaddz.x %0, %1, %2z" : "=j"(d) : "j"(one), "j"(sq), "j"(acc));
			res[0] = d;
			if (vecLowFloat(d) < nearestSubDist2) {
				nearestNode = nodeIndex;
				nearestDist2 = 0.0f;
				{
					s128 t;
					t = vecToGpr(d);
					nearestSubDist2 = vecLowFloat(t);
				}
			}
		} else if (0.0f < nearestDist2) {
			float dist2 = navg_NodeGetDistSqr(n, pos, lpoint);
			if (dist2 < nearestDist2) {
				nearestNode = nodeIndex;
				nearestDist2 = dist2;
			}
		}
	next:
		nbor = next;
		sys = g_navSys;
		nodeIndex = nbor->node;
		edge = nbor->edge;
		n = &sys->nodeArray[nodeIndex];
	}
	if (dist) {
		if (0.0f < nearestDist2) *dist = fastSqrt(nearestDist2);
		else *dist = 0.0f;
	}
	return nearestNode;
}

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

/* Like NAVG_WpSetPos, but the closest-node search starts from the waypoint's old node. */
GAME_SECTION(NAVG_WpMovePos) void NAVG_WpMovePos(vec4 &wp, vec4 &newPos)
{
	vec4 ret;
	unsigned short node;
	int start = vec4GetWiFree(wp) & 0xffff;
	wp = newPos;
	node = NAVG_NodeFindClosestNode(start, newPos, 0);
	ret = wp;
	((navgWaypoint *)&ret)->node = node;
	wp = ret;
}

JUNK_ASM(func_0048EC58,
	"\tsq $2, 0x0($5)\n"
	"\tnop\n");

GAME_SECTION(NAVG_WpGetNode) unsigned short NAVG_WpGetNode(vec4 &wp)
{
	return vec4GetWi(wp);
}
