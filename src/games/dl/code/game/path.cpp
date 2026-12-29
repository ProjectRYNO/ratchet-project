// GAME_EXTRA_FLAGS: -ffast-math
/* retail path code was built with -ffast-math (matching retail flags; GetPathPoint fits its slot only with it) */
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

static inline float vecMemWFloat(s128 v)
{
	float r;
	s128 a, b;
	__asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "m*r"(v));
	return r;
}
#define PATH_NODE_LENGTH(path, node) vecMemWFloat(((vec4 *)(path))[(node) + 1].v)
static inline s128 vecSumXyzAcc(s128 v, s128 weight)
{
	s128 sum;
	int acc;
	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}
/* one source line, like retail's macro: debug line labels between these instructions change the assembler's VU0 hazard padding */
#define VEC_RESIZE_BEGIN(v, length, squared, r, out, sum, q) { s128 scale_; int word_; r = *(v); __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(length)); __asm__("qmtc2.ni %1, %0" : "=j"(scale_) : "r"(word_)); out = r; sum = squared; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale_), "j"(sum)); }
/* v scaled to a length; a zero vector stays zero */
static inline s128 vecResizeTo(const s128 *v, float length)
{
	s128 out, r, sum;
	s128 saved[2];
	int bits, q;

	VEC_RESIZE_BEGIN(v, length, vecSumXyzAcc(vecProductFree(out, out), vecOneFree()), r, out, sum, q);
	saved[0] = sum;
	__asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
	if (bits) {
		__asm__("vwaitq" : : "h"(q));
		__asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r));
	} else {
		__asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
	}
	return out;
}
GAME_SECTION(GetPathPoint) int GetPathPoint(Path *path, vec4 &out, int &segment, float &offset, float distance, int wrap)
{
	int passedEnd = 0;
	int direction = 1;
	int node;
	float prevOffset;
	int next;
	int here;
	int there;
	s128 from;
	s128 step;

	if (distance < 0.0f) {
		distance = -distance;
		direction = -1;
	}
	node = segment;
	while (distance != 0.0f) {
		if (node == path->nNodes - 1 && !wrap) {
			break;
		}
		next = direction == 1 ? PATH_NODE_LENGTH(path, node) < offset + distance : offset < distance;
		prevOffset = offset;
		if (next) {
			next = node + direction;
			if (next >= path->nNodes || next < 0) {
				next = (next + path->nNodes) % path->nNodes;
			}
			if (direction == 1) {
				distance -= PATH_NODE_LENGTH(path, segment) - prevOffset;
				offset = 0.0f;
				distance = distance < offset ? offset : distance;
			} else {
				distance -= prevOffset;
				offset = PATH_NODE_LENGTH(path, next);
			}
			if ((direction == 1 && segment == path->nNodes - 1) || (direction == -1 && segment == 0)) {
				passedEnd = 1;
			}
			segment = next;
		} else {
			offset = direction == 1 ? prevOffset + distance : prevOffset - distance;
			distance = 0.0f;
		}
		node = segment;
	}
	out.v = ((vec4 *)path)[node + 1].v;
	if (segment == path->nNodes - 1 && !wrap) {
		if (direction == -1) {
			segment = 0;
			out.v = ((vec4 *)path)[1].v;
			offset = 0.0f;
		}
		return 1;
	}
	here = segment;
	there = here + 1;
	if (there >= path->nNodes) {
		there %= path->nNodes;
	}
	from = ((vec4 *)path)[here + 1].v;
	step = vecSub3Free(((vec4 *)path)[there + 1].v, from);
	step = vecResizeTo(&step, offset);
	out.v = vecAdd3Free(out.v, step);
	return passedEnd;
}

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

float ClosestPointOnSegment2D(vec4 &Q, vec4 &P, vec4 &p0, vec4 &p1) __asm__("ClosestPointOnSegment2D");

/* VU0 square root of x (vsqrt Q). */
static inline float vuSqrtf(float x)
{
	qSqrt(vecFromBits(floatBits(x)));
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* VU0 reciprocal square root of x (vrsqrt Q, vf0w). */
static inline float vuInvSqrtf(float x)
{
	qInvSqrt(vecFromBits(floatBits(x)));
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* Projects P onto the 2D line p0-p1 (z cleared); off the segment, Q snaps to the nearer end. Returns |P - Q| in xy. */
/* Not byte-exact yet: 207 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(ClosestPointOnSegment2D) float ClosestPointOnSegment2D(vec4 &Q, vec4 &P, vec4 &p0, vec4 &p1)
{
	vec4f &closest = *(vec4f *)&Q;
	vec4f &point = *(vec4f *)&P;
	vec4f &start = *(vec4f *)&p0;
	vec4f &end = *(vec4f *)&p1;
	float normX = -(start.y - end.y);
	float normY = start.x - end.x;
	float lenSq = normX * normX + normY * normY;
	float offset;
	float dx;
	float dy;
	int i;

	if (lenSq != 0.0f) {
		float invLen = vuInvSqrtf(lenSq);
		normX *= invLen;
		normY *= invLen;
	} else {
		normX = 0.0f;
		normY = 0.0f;
	}
	offset = (normX * point.x + normY * point.y) - (normX * start.x + normY * start.y);
	*(s128 *)&closest = *(s128 *)&point;
	closest.x = point.x - normX * offset;
	closest.y = point.y - normY * offset;
	closest.z = 0.0f;
	for (i = 0; i < 2; i++) {
		float closestI = (&closest.x)[i];
		if ((&start.x)[i] + 0.001f < closestI && (&end.x)[i] + 0.001f < closestI)
			break;
		if (closestI < (&start.x)[i] - 0.001f && closestI < (&end.x)[i] - 0.001f)
			break;
	}
	if (i < 2) {
		float distStart;
		float distEnd;
		dx = closest.x - start.x;
		dy = closest.y - start.y;
		distStart = vuSqrtf(dx * dx + dy * dy);
		dx = closest.x - end.x;
		dy = closest.y - end.y;
		distEnd = vuSqrtf(dx * dx + dy * dy);
		if (distStart < distEnd)
			*(s128 *)&closest = *(s128 *)&start;
		else
			*(s128 *)&closest = *(s128 *)&end;
		closest.z = 0.0f;
	}
	dx = point.x - closest.x;
	dy = point.y - closest.y;
	return vuSqrtf(dx * dx + dy * dy);
}

/* Projects P onto the segment p0-p1. When both ends sit within zTol of P in z the 2D projection is used and z is
   interpolated along the segment; otherwise Q is the 3D projection, snapped to the nearer end when off the segment. */
/* Not byte-exact yet: 258 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(ClosestPointOnSegment) float ClosestPointOnSegment(vec4 &Q, vec4 &P, vec4 &p0, vec4 &p1, float use2Dthresh)
{
	vec4f &closest = *(vec4f *)&Q;
	vec4f &point = *(vec4f *)&P;
	vec4f &start = *(vec4f *)&p0;
	vec4f &end = *(vec4f *)&p1;
	float dx;
	float dy;
	float dz;
	float t;
	int i;

	if (use2Dthresh > 0.0f) {
		if (fabsf(point.z - start.z) < use2Dthresh && fabsf(point.z - end.z) < use2Dthresh) {
			float dist2D = ClosestPointOnSegment2D(Q, P, p0, p1);
			float distStart;
			float segLen;
			dx = start.x - closest.x;
			dy = start.y - closest.y;
			distStart = vuSqrtf(dx * dx + dy * dy);
			dx = start.x - end.x;
			dy = start.y - end.y;
			segLen = vuSqrtf(dx * dx + dy * dy);
			t = distStart / segLen;
			closest.x = start.x + (end.x - start.x) * t;
			closest.y = start.y + (end.y - start.y) * t;
			closest.z = start.z + (end.z - start.z) * t;
			closest.w = start.w;
			return dist2D;
		}
	}
	{
		float dirX = end.x - start.x;
		float dirY = end.y - start.y;
		float dirZ = end.z - start.z;
		float lenSq = dirX * dirX + dirY * dirY + dirZ * dirZ;
		if (lenSq != 0.0f) {
			float invLen = vuInvSqrtf(lenSq);
			dirX *= invLen;
			dirY *= invLen;
			dirZ *= invLen;
		} else {
			dirX = 0.0f;
			dirY = 0.0f;
			dirZ = 0.0f;
		}
		t = ((dirX * point.x + dirY * point.y + dirZ * point.z) - (dirX * start.x + dirY * start.y + dirZ * start.z)) / (dirX * dirX + dirY * dirY + dirZ * dirZ);
		closest.x = start.x + dirX * t;
		closest.y = start.y + dirY * t;
		closest.z = start.z + dirZ * t;
	}
	for (i = 0; i < 3; i++) {
		float closestI = (&closest.x)[i];
		float startI = (&start.x)[i];
		float endI = (&end.x)[i];
		if ((startI < closestI && endI < closestI) || (closestI < startI && closestI < endI))
			break;
	}
	if (i < 3) {
		float distStart;
		float distEnd;
		dx = closest.x - start.x;
		dy = closest.y - start.y;
		dz = closest.z - start.z;
		distStart = vuSqrtf(dx * dx + dy * dy + dz * dz);
		dx = closest.x - end.x;
		dy = closest.y - end.y;
		dz = closest.z - end.z;
		distEnd = vuSqrtf(dx * dx + dy * dy + dz * dz);
		if (distStart < distEnd)
			*(s128 *)&closest = *(s128 *)&start;
		else
			*(s128 *)&closest = *(s128 *)&end;
	}
	return DistBetweenPoints(P, Q, 0.0f);
}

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
