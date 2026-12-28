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

static inline float gppLaneW(s128 v)
{
	float r;
	s128 a, b;
	__asm__("lwc1 %0, 12+%3" : "=f"(r), "=r"(a), "=r"(b) : "m*r"(v));
	return r;
}
#define gppNodeLen(path, node) gppLaneW(((vec4 *)(path))[(node) + 1].v)
static inline s128 gppSubXyz(s128 a, s128 b)
{
	__asm__("vsub.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 gppAddXyz(s128 a, s128 b)
{
	__asm__("vadd.xyz %0, %0, %1" : "+j"(a) : "j"(b));
	return a;
}
static inline s128 gppOnes()
{
	s128 v;
	__asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(v));
	return v;
}
static inline s128 gppMul(s128 a, s128 b)
{
	s128 product;
	__asm__("vmul.xyzw %0, %1, %2" : "=j"(product) : "j"(a), "j"(b));
	return product;
}
static inline s128 gppSumLoXyz(s128 v, s128 weight)
{
	s128 sum;
	int acc;
	__asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(v));
	__asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(v), "l"(acc));
	return sum;
}
/* one source line, like retail's macro: debug line labels between these instructions change the assembler's VU0 hazard padding */
#define gppResizeBegin(v, length, squared, r, out, sum, q) { s128 scale_; int word_; r = *(v); __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(length)); __asm__("qmtc2.ni %1, %0" : "=j"(scale_) : "r"(word_)); out = r; sum = squared; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale_), "j"(sum)); }
/* v scaled to a length; a zero vector stays zero */
static inline s128 gppResizeAt(const s128 *v, float length)
{
	s128 out, r, sum;
	s128 saved[2];
	int bits, q;

	gppResizeBegin(v, length, gppSumLoXyz(gppMul(out, out), gppOnes()), r, out, sum, q);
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
	float old;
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
		next = direction == 1 ? gppNodeLen(path, node) < offset + distance : offset < distance;
		old = offset;
		if (next) {
			next = node + direction;
			if (next >= path->nNodes || next < 0) {
				next = (next + path->nNodes) % path->nNodes;
			}
			if (direction == 1) {
				distance -= gppNodeLen(path, segment) - old;
				offset = 0.0f;
				distance = distance < offset ? offset : distance;
			} else {
				distance -= old;
				offset = gppNodeLen(path, next);
			}
			if ((direction == 1 && segment == path->nNodes - 1) || (direction == -1 && segment == 0)) {
				passedEnd = 1;
			}
			segment = next;
		} else {
			offset = direction == 1 ? old + distance : old - distance;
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
	step = gppSubXyz(((vec4 *)path)[there + 1].v, from);
	step = gppResizeAt(&step, offset);
	out.v = gppAddXyz(out.v, step);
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
static inline float cpsSqrt(float x)
{
	qSqrt(vecFromBits(floatBits(x)));
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* VU0 reciprocal square root of x (vrsqrt Q, vf0w). */
static inline float cpsInvSqrt(float x)
{
	qInvSqrt(vecFromBits(floatBits(x)));
	return vecXFloat(vecToGprFree(qWaitRead()));
}

/* Projects P onto the 2D line p0-p1 (z cleared); off the segment, Q snaps to the nearer end. Returns |P - Q| in xy. */
/* Not byte-exact yet: 207 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(ClosestPointOnSegment2D) float ClosestPointOnSegment2D(vec4 &Q, vec4 &P, vec4 &p0, vec4 &p1)
{
	vec4f &q = *(vec4f *)&Q;
	vec4f &p = *(vec4f *)&P;
	vec4f &a = *(vec4f *)&p0;
	vec4f &b = *(vec4f *)&p1;
	float nx = -(a.y - b.y);
	float ny = a.x - b.x;
	float lenSq = nx * nx + ny * ny;
	float t;
	float dx;
	float dy;
	int i;

	if (lenSq != 0.0f) {
		float inv = cpsInvSqrt(lenSq);
		nx *= inv;
		ny *= inv;
	} else {
		nx = 0.0f;
		ny = 0.0f;
	}
	t = (nx * p.x + ny * p.y) - (nx * a.x + ny * a.y);
	*(s128 *)&q = *(s128 *)&p;
	q.x = p.x - nx * t;
	q.y = p.y - ny * t;
	q.z = 0.0f;
	for (i = 0; i < 2; i++) {
		float qi = (&q.x)[i];
		if ((&a.x)[i] + 0.001f < qi && (&b.x)[i] + 0.001f < qi)
			break;
		if (qi < (&a.x)[i] - 0.001f && qi < (&b.x)[i] - 0.001f)
			break;
	}
	if (i < 2) {
		float d0;
		float d1;
		dx = q.x - a.x;
		dy = q.y - a.y;
		d0 = cpsSqrt(dx * dx + dy * dy);
		dx = q.x - b.x;
		dy = q.y - b.y;
		d1 = cpsSqrt(dx * dx + dy * dy);
		if (d0 < d1)
			*(s128 *)&q = *(s128 *)&a;
		else
			*(s128 *)&q = *(s128 *)&b;
		q.z = 0.0f;
	}
	dx = p.x - q.x;
	dy = p.y - q.y;
	return cpsSqrt(dx * dx + dy * dy);
}

/* Projects P onto the segment p0-p1. When both ends sit within zTol of P in z the 2D projection is used and z is
   interpolated along the segment; otherwise Q is the 3D projection, snapped to the nearer end when off the segment. */
/* Not byte-exact yet: 258 instruction words differ from retail (register allocation/scheduling only). */
GAME_SECTION(ClosestPointOnSegment) float ClosestPointOnSegment(vec4 &Q, vec4 &P, vec4 &p0, vec4 &p1, float zTol)
{
	vec4f &q = *(vec4f *)&Q;
	vec4f &p = *(vec4f *)&P;
	vec4f &a = *(vec4f *)&p0;
	vec4f &b = *(vec4f *)&p1;
	float dx;
	float dy;
	float dz;
	float t;
	int i;

	if (zTol > 0.0f) {
		if (fabsf(p.z - a.z) < zTol && fabsf(p.z - b.z) < zTol) {
			float ret = ClosestPointOnSegment2D(Q, P, p0, p1);
			float d0;
			float len;
			dx = a.x - q.x;
			dy = a.y - q.y;
			d0 = cpsSqrt(dx * dx + dy * dy);
			dx = a.x - b.x;
			dy = a.y - b.y;
			len = cpsSqrt(dx * dx + dy * dy);
			t = d0 / len;
			q.x = a.x + (b.x - a.x) * t;
			q.y = a.y + (b.y - a.y) * t;
			q.z = a.z + (b.z - a.z) * t;
			q.w = a.w;
			return ret;
		}
	}
	{
		float nx = b.x - a.x;
		float ny = b.y - a.y;
		float nz = b.z - a.z;
		float lenSq = nx * nx + ny * ny + nz * nz;
		if (lenSq != 0.0f) {
			float inv = cpsInvSqrt(lenSq);
			nx *= inv;
			ny *= inv;
			nz *= inv;
		} else {
			nx = 0.0f;
			ny = 0.0f;
			nz = 0.0f;
		}
		t = ((nx * p.x + ny * p.y + nz * p.z) - (nx * a.x + ny * a.y + nz * a.z)) / (nx * nx + ny * ny + nz * nz);
		q.x = a.x + nx * t;
		q.y = a.y + ny * t;
		q.z = a.z + nz * t;
	}
	for (i = 0; i < 3; i++) {
		float qi = (&q.x)[i];
		float ai = (&a.x)[i];
		float bi = (&b.x)[i];
		if ((ai < qi && bi < qi) || (qi < ai && qi < bi))
			break;
	}
	if (i < 3) {
		float d0;
		float d1;
		dx = q.x - a.x;
		dy = q.y - a.y;
		dz = q.z - a.z;
		d0 = cpsSqrt(dx * dx + dy * dy + dz * dz);
		dx = q.x - b.x;
		dy = q.y - b.y;
		dz = q.z - b.z;
		d1 = cpsSqrt(dx * dx + dy * dy + dz * dz);
		if (d0 < d1)
			*(s128 *)&q = *(s128 *)&a;
		else
			*(s128 *)&q = *(s128 *)&b;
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
