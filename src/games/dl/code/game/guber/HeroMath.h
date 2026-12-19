#ifndef HERO_MATH_H
#define HERO_MATH_H

// Retail scalar load/store exceptions for underwater transitions, lava jumps and splash particles.
/* PredictLand sets up the frame transfer and collision argument together. */
#define HERO_LAND_ARGS(wide, arg, frames, pos) \
	__asm__ volatile("daddu %0, %2, $0\n\tdaddu %1, %3, $0" : "=r"(wide), "=r"(arg) : "r"(frames), "r"(pos))
#define HERO_LAND_MASK(mask) __asm__ volatile("addiu %0, $0, %1" : "=r"(mask) : "i"(0x22))

#define HERO_LOAD_FLOAT(out, value) __asm__("lwc1 %0, %1" : "=f"(out) : "m"(value))
#define HERO_LOAD_FLOAT_ORDERED(out, value) __asm__ volatile("lwc1 %0, %1" : "=f"(out) : "m"(value))
/* SpawnLavaDeathParts passes elevation and speed after loading &MU. */
#define HERO_LAVA_ARGS(elevation, magnitude, elv, speed) \
	__asm__ volatile("mov.s %0, %2\n\tmov.s %1, %3" : "=f"(elevation), "=f"(magnitude) : "f"(elv), "f"(speed))
#define HERO_STORE_TRIG(value, src) __asm__ volatile("swc1 %1, %0" : "=m"(value) : "f"(src))

// Only SpawnWaterBubbles and ToggleFPSMode build these immediate VU transfer sources.
#define HERO_BUBBLE_SCALE(out) __asm__("li %0, %1" : "=r"(out) : "i"(0x3f933333))
#define HERO_FPS_OFFSET(raw, axis, position) \
	VU0_OP("li %0, %2\n\tlqc2 %1, %3" : "=r"(raw), "=j"(axis) : "i"(0xc0c00000), "m"(position))

// SwimSurfTransition loads the collision exclusion before computing the hit height.
#define HERO_LOAD_SURFACE_MOBY(out, value) __asm__ volatile("lw %0, %1" : "=r"(out) : "m"(value))

// DoBehavior_Swim reads the previous state immediately after transferring the taper length.
#define HERO_SWIM_LENGTH_STATE(bits, prev, length, state) \
	VU0_ASM("qmfc2.ni %0, %2\n\tlw %1, %3" : "=r"(bits), "=r"(prev) : "j"(length), "m"(state))

// Read the cosine lane after loading the destination vector.
#define HERO_READ_COSINE(out,value) __asm__("mtc1 %1, %0" : "=f"(out) : "r"(value) : "memory")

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
