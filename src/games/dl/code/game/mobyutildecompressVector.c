// GAME_EXTRA_FLAGS: -mvu0-use-vf0-vf2
// SPDX-License-Identifier: GPL-3.0-only
// License text in drawCamera.LICENSE
/*
 * Adapted on 2027-01-02 from OpenRAC rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/vector_unpack_scaled_bytes.c
 * ProjectRYNO types, symbol bindings, vector helpers and boot section layout.
 */
#include "mobyutilVector.h"

extern void FastVectorFromPackedChars(s128 *out, u32 packed);

/* Center the unpacked XYZ bytes at 127.0f and scale by W / 10000. */
GAME_SECTION(MB_decompressVector) s128 MB_decompressVector(const u32 *packed)
{
	s128 raw;
	u64 xy = vu0_pair_const(0x42fe0000, 0x42fe0000);
	u64 zw = vu0_pair_const(0x42fe0000, 0);
	s128 bias = vu0_pack(xy, zw);
	f32 scale;

	FastVectorFromPackedChars(&raw, *packed);
	scale = vec_w(raw) * 0.0001f;
	raw = vu0_sub_xyz(raw, bias);
	return vu0_scale_f(raw, scale);
}
