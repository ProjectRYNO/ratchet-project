#ifndef FASTFUNC_H
#define FASTFUNC_H

// D24: SN GCC does not emit sqrt.s from sqrtf the way retail does.
static inline float fastSqrt(float f)
{
	float res;
	__asm__("sqrt.s %0, %1" : "=f"(res) : "f"(f));
	return res;
}

// D25: retail abs.s; SN GCC moves __builtin_fabsf into branch delay slots, which retail never does.
#define FAST_ABS_REG(out, value) __asm__("abs.s %0, %1" : "=f"(out) : "f"(value))
static inline float fastAbs(float f)
{
	float res;
	FAST_ABS_REG(res, f);
	return res;
}

// Retail truncates inside the FPU (cvt.w.s, then cvt.s.w); SN GCC's (float)(int)f goes
// through a GPR (mfc1/mtc1). The assembler encodes cvt.w.s as the R5900 trunc.w.s.
static inline float fastTrunc(float f)
{
	float res;
	__asm__("cvt.w.s %0, %1" : "=f"(res) : "f"(f));
	__asm__("cvt.s.w %0, %0" : "+f"(res));
	return res;
}

// Retail max.s; SN GCC compiles a > b ? a : b to a compare and branch.
static inline float fastMax(float a, float b)
{
	float res;
	__asm__("max.s %0, %1, %2" : "=f"(res) : "f"(a), "f"(b));
	return res;
}

// D25: a zero retail builds with addiu $x, $0, 0 (SN GCC emits daddu $x, $0, $0).
static inline int fastZero(void)
{
	int res;
	__asm__("addiu %0, $0, 0" : "=r"(res));
	return res;
}

// D25a: M4265_SetupStripSTs, M4265_GetStripVerts and M4265_SetupStripVerts use rows in [-3, 3].
// GuiMain_PrintCommaNumber also needs retail signed subtraction, including the INT_MIN trap.
// SN GCC's __builtin_abs emits bltzl and subu instead of retail's blezl and sub.
static inline int shieldAbsRow(int row)
{
	__asm__(
		".set push\n\t"
		".set noreorder\n\t"
		"blezl %0, 1f\n\t"
		"sub %0, $0, %0\n"
		"1:\n\t"
		".set pop"
		: "+r"(row));
	return row;
}

#endif
