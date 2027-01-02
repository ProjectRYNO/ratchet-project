#ifndef PROJECTGUI_MENUCONTROLS_H
#define PROJECTGUI_MENUCONTROLS_H

#include "types.h"

typedef struct controlsOption {
	/* 0x00 */ u8 enabled;
	/* 0x04 */ int frame;
	/* 0x08 */ int label;
	/* 0x0c */ int value;
	/* 0x10 */ void (*command)(void *);
} controlsOption_t;

#endif
