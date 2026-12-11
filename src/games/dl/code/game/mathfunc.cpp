#include "common.h"
#include "game_section.h"
#include "vector.h"
#include "fastfunc.h"
































void NormalizeColumns(mtx3 *self) __asm__("NormalizeColumns");

GAME_SECTION(NormalizeColumns) void NormalizeColumns(mtx3 *self)
{
	__asm__ volatile(
		".set noreorder\n.set noat\n"
		"\taddiu $29, $29, -0x30\n"
		"\tdaddu $8, $4, $0\n"
		"\taddiu $9, $29, 0x20\n"
		"\tvmaxw.xyzw $vf4, $vf0, $vf0w\n"
		"\tvsub.xyz $vf3, $vf0, $vf0\n"
		"\tdaddu $13, $0, $0\n"
		"\taddiu $12, $0, 0x4\n"
		"\taddiu $11, $0, 0x8\n"
		"\taddiu $10, $0, 0x2\n"
		"\tnop\n"
		".L004fdd38:\n"
		"\tlw $5, 0x10($8)\n"
		"\tlw $4, 0x0($8)\n"
		"\tpextlw $3, $5, $4\n"
		"\tlqc2 $vf1, 0x20($29)\n"
		"\tlui $4, %%hi(D_220A78)\n"
		"\taddiu $4, $4, %%lo(D_220A78)\n"
		"\tlw $7, 0x0($4)\n"
		"\tlw $6, 0x20($8)\n"
		"\tpextlw $2, $7, $6\n"
		"\tpcpyld $2, $2, $3\n"
		"\tqmtc2.ni $2, $vf2\n"
		"\tvmove.xyz $vf1, $vf2\n"
		"\tvmul.xyzw $vf2, $vf1, $vf1\n"
		"\tsqc2 $vf1, 0x20($29)\n"
		"\tvadday.x ACC, $vf2, $vf2y\n"
		"\tvmaddz.x $vf2, $vf4, $vf2z\n"
		"\tqmfc2.ni $2, $vf2\n"
		"\tsqc2 $vf2, 0x0($29)\n"
		"\tnop\n"
		"\tnop\n"
		"\tvrsqrt Q, $vf0w, $vf2x\n"
		"\tbeql $2, $0, .L004fdda8\n"
		"\tsqc2 $vf3, 0x10($29)\n"
		"\tvwaitq\n"
		"\tlqc2 $vf1, 0x0($9)\n"
		"\tvmulq.xyz $vf1, $vf1, Q\n"
		"\tb .L004fddac\n"
		"\tsqc2 $vf1, 0x0($9)\n"
		".L004fdda8:\n"
		"\tsqc2 $vf3, 0x20($29)\n"
		".L004fddac:\n"
		"\tlq $2, 0x20($29)\n"
		"\taddiu $10, $10, -0x1\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tmtsab $13, 0x0\n"
		"\tqfsrv $3, $2, $2\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tmtsab $11, 0x0\n"
		"\tqfsrv $6, $2, $2\n"
		"\tsq $3, 0x0($29)\n"
		"\tnop\n"
		"\tnop\n"
		"\tnop\n"
		"\tmtsab $12, 0x0\n"
		"\tqfsrv $2, $2, $2\n"
		"\tsw $3, 0x0($8)\n"
		"\tsw $2, 0x10($8)\n"
		"\tsw $6, 0x20($8)\n"
		"\tsq $2, 0x0($29)\n"
		"\taddiu $8, $8, 0x4\n"
		"\tbgez $10, .L004fdd38\n"
		"\tsq $6, 0x0($29)\n"
		"\tjr $31\n"
		"\taddiu $29, $29, 0x30\n"
		".set at\n.set reorder\n" GAME_ASM_TAIL(NormalizeColumns) : : : "memory");
}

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
