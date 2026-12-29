// Included for the spawn and final rotations. Retail uses different registers and row store order.
static inline void RESET_ROTATION(MobyInstance *moby, vec4f &trig)
{
	register MobyInstance *out __asm__(RESET_REG("$9", "$7")) = moby;
#ifdef RESET_FINAL
	s32 zero = 0;
#else
	register s32 zero __asm__("$10") = 0;
#endif
	vec4f *rotation = &out->rot;
	register s128 angle __asm__("$4") = vecFromFloatFree(rotation->x);
	register s128 x __asm__("$4") = vecSinCosFree(angle);
	s128 xCos = wordsYzx(x);
	register float sx __asm__(RESET_REG("$f9", "$f8"));
	VEC_LOW_ORDERED(sx, x);
	register float cx __asm__("$f4");
	VEC_LOW_ORDERED(cx, xCos);
	trig.x = sx;
	trig.y = cx;
	angle = vecFromFloat(rotation->y);
	register s128 y __asm__("$4") = vecSinCos(angle);
	s128 yCos = wordsYzx(y);
	register float sy __asm__("$f0");
	VEC_LOW_ORDERED(sy, y);
	register float cy __asm__("$f6");
	cy = vecLowFloat(yCos);
	trig.x = sy;
	trig.y = cy;
	register float sxsy __asm__("$f3") = sx * trig.x;
	register float cxsy __asm__("$f5") = cx * sy;
	register s32 padding __asm__("$2") = 0;
	register float minusSy __asm__("$f0") = -sy;
	register s32 zAngle __asm__("$5");
	FLOAT_BITS_ORDERED(zAngle, rotation->z);
	register float z1 __asm__("$f2") = trig.y * sx;
	register s128 arg __asm__("vf15") = vecFromBits(zAngle);
	register float z2 __asm__(RESET_REG("$f8", "$f9")) = cx * cy;
	register s32 z0Bits __asm__(RESET_REG("$6", "$8"));
	FLOAT_BITS_ORDERED(z0Bits, minusSy);
	register s128 z __asm__("$5") = vecSinCos(arg);
	register s128 row0 __asm__(RESET_REG("$8", "$6"));
	MMI_ASM("pextlw %0, %1, %2" : "=r"(row0) : "r"(padding), "r"(z0Bits));
	float sz;
	VEC_LOW_ORDERED(sz, z);
	s128 zCos = wordsYzx(z);
	register s32 z1Bits __asm__(RESET_REG("$4", "$10"));
	FLOAT_BITS_ORDERED(z1Bits, z1);
	register float cz __asm__("$f0");
	VEC_LOW_ORDERED(cz, zCos);
	register float cross1 __asm__("$f10") = sxsy * sz;
	register float neg __asm__("$f1") = -cz;
#ifdef RESET_FINAL
	register s128 row1 __asm__(RESET_REG("$7", "$5")) = wordsMergeLowNew(zero, z1Bits);
#else
	// The shared merge loses the spawn path t2 binding for the zero lane.
	register s128 row1 __asm__("$7");
	MMI_ASM("pextlw %0, %1, %2" : "=&r"(row1) : "r"(zero), "r"(z1Bits));
#endif
	float cross2 = cx * sz;
	trig.y = cz;
	sxsy = cz * sxsy;
	trig.x = sz;
	cx = cx * cz;
	float cross3 = cxsy * sz;
	neg = neg * sx;
	cxsy = cxsy * cz;
	sx = sx * sz;
	sxsy -= cross2;
	cx += cross1;
	register s32 z2Bits __asm__(RESET_REG("$5", "$8"));
	FLOAT_BITS_ORDERED(z2Bits, z2);
#ifdef RESET_FINAL
	register s128 row2 __asm__("$4") = wordsMergeLowNew(zero, z2Bits);
#else
	// The template loses the spawn path t2 binding for the zero lane.
	register s128 row2 __asm__("$6");
	MMI_ASM("pextlw %0, %1, %2" : "=&r"(row2) : "r"(zero), "r"(z2Bits));
#endif
	cxsy += sx;
	neg += cross3;
	register s32 y1Bits __asm__(RESET_REG("$10", "$9"));
	FLOAT_BITS_ORDERED(y1Bits, cx);
	register s32 x1Bits __asm__(RESET_REG("$5", "$10"));
	FLOAT_BITS_ORDERED(x1Bits, sxsy);
	register s128 xy1 __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy1) : "r"(y1Bits), "r"(x1Bits));
	cz = cy * cz;
	row1 = wordsJoinLow(row1, xy1);
	register s32 y2Bits __asm__(RESET_REG("$10", "$9"));
	FLOAT_BITS_ORDERED(y2Bits, neg);
	register s32 x2Bits __asm__(RESET_REG("$5", "$10"));
	FLOAT_BITS_ORDERED(x2Bits, cxsy);
	cy = cy * sz;
	register s128 xy2 __asm__("$2");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy2) : "r"(y2Bits), "r"(x2Bits));
	row2 = wordsJoinLow(row2, xy2);
#ifndef RESET_FINAL
	out->rMtx.m_v1.v = row1;
#endif
	register s32 x0Bits __asm__(RESET_REG("$2", "$10"));
	FLOAT_BITS_ORDERED(x0Bits, cz);
#ifdef RESET_FINAL
	out->rMtx.m_v2.v = row2;
#endif
	register s32 y0Bits __asm__(RESET_REG("$10", "$2"));
	FLOAT_BITS_ORDERED(y0Bits, cy);
	register s128 xy0 __asm__("$3");
	MMI_ASM("pextlw %0, %1, %2" : "=r"(xy0) : "r"(y0Bits), "r"(x0Bits));
#ifdef RESET_FINAL
	out->rMtx.m_v1.v = row1;
#else
	out->rMtx.m_v2.v = row2;
#endif
	row0 = wordsJoinLow(row0, xy0);
	out->rMtx.m_v0.v = row0;
}
