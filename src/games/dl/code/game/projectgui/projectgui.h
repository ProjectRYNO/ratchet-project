#ifndef PROJECTGUI_PROJECTGUI_H
#define PROJECTGUI_PROJECTGUI_H

// Recovered data layouts from dltypes.txt and the prototype sources.
// Sizes/offsets use the PS2 ABI. See DOCS/types/RECOVERED_TYPES.md.

#ifndef __cplusplus
#include <stdbool.h>
#endif

#include "types.h"

// dltypes.txt:13709; ghidra-layout.
typedef struct { // 0xc
	/* 0x00 */ int state;
	/* 0x04 */ int counter;
	/* 0x08 */ u8 trigger;
} HudState_State;

#endif
