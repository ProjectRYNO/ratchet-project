#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "fastfunc.h"
















INCLUDE_ASM("/ProjectRYNO/dl/code/asm/nonmatchings/game/mathfunc", NormalizeColumns);

int quatNext[3] __asm__("D_220A80") GAME_GP_DATA = {1, 2, 0};
void SetFromMat3(quat *pQuat, mtx3 &m) __asm__("SetFromMat3");
GAME_SECTION(SetFromMat3) void SetFromMat3(quat *pQuat, mtx3 &m)
{
	float (*a)[4] = (float (*)[4])&m;
	float q[4];
	float trace = a[0][0] + a[1][1] + a[2][2];
	if (trace > 0.0f) {
		float s = fastSqrt(trace + 1.0f);
		float t = 0.5f / s;
		q[3] = s * 0.5f;
		q[0] = (a[2][1] - a[1][2]) * t;
		q[1] = (a[0][2] - a[2][0]) * t;
		q[2] = (a[1][0] - a[0][1]) * t;
	} else {
		int i = 0;
		if (a[0][0] < a[1][1]) i = 1;
		if (a[i][i] < a[2][2]) i = 2;
		int j = quatNext[i];
		int k = quatNext[j];
		float s = fastSqrt(a[i][i] - (a[j][j] + a[k][k]) + 1.0f);
		q[i] = s * 0.5f;
		s = 0.5f / s;
		q[3] = (a[k][j] - a[j][k]) * s;
		q[j] = (a[i][j] + a[j][i]) * s;
		q[k] = (a[i][k] + a[k][i]) * s;
	}
	pQuat->q = *(s128 *)q;
}

JUNK_ASM(func_004FDFF8,
	"\tdaddu $2, $5, $0\n"
	"\tnop\n"
	"\tdaddu $2, $5, $0\n"
	"\tnop\n"
	"\tdaddu $2, $3, $0\n"
	"\tnop\n"
	"\tdaddu $2, $3, $0\n"
	"\tnop\n"
	"\tdaddu $2, $3, $0\n"
	"\tnop\n"
	"\tdaddu $2, $3, $0\n"
	"\tnop\n");
