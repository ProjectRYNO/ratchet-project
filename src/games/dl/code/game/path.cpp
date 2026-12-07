#include "common.h"
#include "game_section.h"
#include "path.h"


int StepPathNode(Path *, int, int, int) __asm__("StepPathNode");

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

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/path", DistBetweenPoints);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/path", ClosestPointOnSegment2D);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/path", ClosestPointOnSegment);

INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/path", NearestPointOnPath);
