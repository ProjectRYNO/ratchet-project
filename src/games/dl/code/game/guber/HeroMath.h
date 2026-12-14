#ifndef HERO_MATH_H
#define HERO_MATH_H

// GetAnimScaledVal keeps the integral frame word in the FPU until conversion back to float.
#define HERO_FRAME_TO_WORD(out, frame) __asm__("cvt.w.s %0, %1" : "=f"(out) : "f"(frame))
#define HERO_WORD_TO_FRAME(out, word) __asm__("cvt.s.w %0, %1" : "=f"(out) : "f"(word))

// Keep both zero lanes distinct when building the thrust vector.
static inline s32 fastZeroOrdered()
{
	s32 bits;
	__asm__ volatile ("addiu %0, $0, 0" : "=r"(bits));
	return bits;
}

#endif
