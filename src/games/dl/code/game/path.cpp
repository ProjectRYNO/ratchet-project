#include "common.h"
#include "game_section.h"
#include "path.h"
#include "mathfunc_inline.h"
#include "fastfunc.h"
#include "game_vu0.h"


int StepPathNode(Path *, int, int, int) __asm__("StepPathNode");

int GetPathPoint(Path *, vec4 &, int &, float &, float, int) __asm__("GetPathPoint");
float DistBetweenPoints(vec4, vec4, float) __asm__("DistBetweenPoints");
float ClosestPointOnSegment(vec4 &, vec4 &, vec4 &, vec4 &, float) __asm__("ClosestPointOnSegment");
int NearestPointOnPath(Path *pPath, vec4 &target, vec4 &closestPoint, int &closestNode, float &closestNodeSegLen, float ignoreThresh, int wrap, float stepLen, float use2Dthresh) __asm__("NearestPointOnPath");

GAME_SECTION(StepPathNode) int StepPathNode(Path *path, int node, int step, int wrap)
{
	if (wrap) {
		node = (node + step + path->nNodes) % path->nNodes;
	} else {
		node += step;
		if (step < 0) {
			if (node < 0) node = 0;
		} else {
			if (node > path->nNodes - 1) node = path->nNodes - 1;
		}
	}
	return node;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/path", GetPathPoint);

/* Nonzero when a and b are within thresh of each other in z. Retail returns int and
   narrows it into a u8 (andi 0xff); a bool here compiles to sltu or no mask at all. */
static inline int zWithin(s128 a, s128 b, float thresh)
{
	return fastAbs(vecZFloat(a) - vecZFloat(b)) < thresh;
}

GAME_SECTION(DistBetweenPoints) float DistBetweenPoints(vec4 a, vec4 b, float use2Dthresh)
{
	s128 lenSq[1];
	s128 res[1];
	float dist;
	s128 pa = a.v;
	s128 pb = b.v;
	if (use2Dthresh > 0.0f) {
		u8 flat = zWithin(a.v, b.v, use2Dthresh);
		if (flat) {
			/* Nearly level: measure in the xy plane only. */
			s128 d;
			s128 s;
			d = vecSub3(pa, pb);
			s = vecSquare(d);
			s = vecSum2(s);
			qSqrt(s);
			lenSq[0] = s;
			qWait();
			VU0_OP("vaddq.x %0, vf0, Q" : "=j"(s));
			dist = vecLowFloat(s);
			res[0] = s;
			return dist;
		}
	}
	{
		s128 d;
		s128 one;
		d = vecSub3(pa, pb);
		d = vecSquareSelf(d);
		one = vecOne();
		one = vecSum3(one, d);
		qSqrt(one);
		lenSq[0] = one;
		qWait();
		VU0_OP("vaddq.x %0, vf0, Q" : "=j"(one));
		res[0] = one;
		dist = vecLowFloat(vecToGprFree(one));
	}
	return dist;
}

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/path", ClosestPointOnSegment2D);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/path", ClosestPointOnSegment);

GAME_SECTION(NearestPointOnPath) int NearestPointOnPath(Path *pPath, vec4 &target, vec4 &closestPoint, int &closestNode, float &closestNodeSegLen, float ignoreThresh, int wrap, float stepLen, float use2Dthresh)
{
	int curNode;
	float curSegLen;
	vec4 curPoint;
	int bestNode;
	float bestSegLen;
	float bestDist;
	int startNode;
	int endNode;
	float dist;
	vec4 testPoint;
	int done;
	/* The prototype debug data lists this register variable; retail stores $0 as a quadword. */
	register s128 zero __asm__("$0");
	curPoint = pPath->nodes[0];
	curNode = 0;
	curSegLen = 0.0f;
	bestNode = 0;
	bestSegLen = 0.0f;
	bestDist = DistBetweenPoints(curPoint, target, use2Dthresh);
	if (pPath->nNodes == 0) {
		closestPoint.v = zero;
		return 0;
	}
	do {
		done = GetPathPoint(pPath, curPoint, curNode, curSegLen, stepLen, wrap);
		dist = DistBetweenPoints(curPoint, target, use2Dthresh);
		if (dist < bestDist) {
			bestNode = curNode;
			bestDist = dist;
			bestSegLen = curSegLen;
		}
	} while (!done);
	if (stepLen + ignoreThresh < bestDist) return 0;
	startNode = bestNode;
	curSegLen = bestSegLen;
	GetPathPoint(pPath, curPoint, startNode, curSegLen, -stepLen, wrap);
	curSegLen = bestSegLen;
	endNode = bestNode;
	GetPathPoint(pPath, curPoint, endNode, curSegLen, stepLen, wrap);
	endNode = StepPathNode(pPath, endNode, 1, wrap);
	bestDist = 1.0e9f;
	curNode = startNode;
	while (1) {
		dist = DistBetweenPoints(pPath->nodes[curNode], target, use2Dthresh);
		if (dist < bestDist) {
			bestNode = curNode;
			bestDist = dist;
		}
		if (curNode == endNode) break;
		curNode = (curNode + 1) % pPath->nNodes;
	}
	bestDist = 1.0e9f;
	if (bestNode > 0 || wrap) {
		int prev = (bestNode - 1 + pPath->nNodes) % pPath->nNodes;
		bestDist = ClosestPointOnSegment(closestPoint, target, pPath->nodes[prev], pPath->nodes[bestNode], use2Dthresh);
		closestNode = prev;
		closestNodeSegLen = DistBetweenPoints(pPath->nodes[prev], closestPoint, 0.0f);
	}
	if (bestNode < pPath->nNodes - 1 || wrap) {
		dist = ClosestPointOnSegment(testPoint, target, pPath->nodes[bestNode], pPath->nodes[(bestNode + 1) % pPath->nNodes], use2Dthresh);
		if (dist < bestDist) {
			closestPoint = testPoint;
			closestNode = bestNode;
			closestNodeSegLen = DistBetweenPoints(pPath->nodes[bestNode], closestPoint, 0.0f);
		}
	}
	return 1;
}
